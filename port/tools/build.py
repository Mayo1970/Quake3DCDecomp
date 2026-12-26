"""Build the GCC port. Run in the q3-gccport container: python3 port/tools/build.py compile [UNIT...] | link"""
import collections
import concurrent.futures
import hashlib
import json
import os
import re
import subprocess
import sys
from pathlib import Path

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).parent))
import mathrules  # noqa: E402
from adapt import adapt  # noqa: E402

ROOT = Path(__file__).resolve().parents[2]
PREFIX = Path(os.environ.get('SH_ELF', '/opt/q3/sh-elf'))
WORK = Path(os.environ.get('PORT_WORK', '/opt/q3/obj'))
OUT = ROOT / 'build/port'
JOBS = int(os.environ.get('JOBS', str(max(1, (os.cpu_count() or 4) - 2))))

# -mrenesas is SHC's calling convention: arguments after the last named one go on the stack.
# -mnomacsave: calls can change MACH and MACL, as in libgcc and in SHC's -macsave=0.
TARGET = ['-ml', '-m4-single-only', '-mrenesas', '-mnomacsave']
# At -O2 GCC makes a possible division by 0 a trap, and trusts array bounds that the source ignores. It also merges
# equal functions with a jump to a cached address, which breaks the cache setup that must run uncached.
SAFE_O2 = ['-fno-isolate-erroneous-paths-dereference', '-fno-aggressive-loop-optimizations', '-fno-ipa-icf']
CFLAGS = [*TARGET, '-std=gnu89', '-O2', *SAFE_O2, '-g', '-ffreestanding', '-fno-strict-aliasing', '-fwrapv',
          '-fno-delete-null-pointer-checks', '-fno-math-errno', '-fno-tree-loop-distribute-patterns',
          '-ffunction-sections', '-fdata-sections', '-I', str(ROOT / 'port/include'), '-include', 'shc.h',
          '-Wall', '-Wextra', '-Wno-unused', '-Wno-unused-parameter', '-Wno-sign-compare', '-Wno-missing-braces',
          '-Wno-parentheses', '-Wno-unknown-pragmas', '-Wno-missing-field-initializers', '-Wno-type-limits']
# sh4zam needs C11. As with SHC, the float math does not depend on the sign of zero, and a comparison is one FCMP:
# without -ffinite-math-only GCC also calls a function to find a NaN.
MATHFLAGS = ['-std=gnu11', '-fno-signed-zeros', '-fno-trapping-math', '-ffinite-math-only', '-DNDEBUG',
             '-I', str(ROOT / 'port/include/shims'), '-isystem', str(ROOT / 'port/sh4zam/include')]
ASFLAGS = ['--isa=sh4', '--little']


def units():
    found = json.loads((ROOT / 'config/units.json').read_text())
    return found if isinstance(found, list) else found['units']


def headers(*places):
    """All that an object depends on besides its own text: the headers it can include and the compiler."""
    found = [p for place in places for p in sorted((ROOT / 'port').glob(place))]
    return hashlib.sha256(b''.join(p.read_bytes() for p in found)
                          + (PREFIX / 'bin/sh-elf-gcc').read_bytes()).hexdigest()


if (PREFIX / 'bin/sh-elf-gcc').exists():
    if not (ROOT / 'port/sh4zam/include').is_dir():
        sys.exit('port/sh4zam is empty: run git submodule update --init port/sh4zam')
    HEADERS = headers('include/[!p]*.h')
    MATH_HEADERS = headers('include/**/*.h', 'sh4zam/include/**/*.h')


def compile_unit(source):
    """Compile or assemble one unit, if its input changed. Returns (source, exit code, GCC's messages)."""
    target = WORK / Path(source).with_suffix('.o')
    target.parent.mkdir(parents=True, exist_ok=True)
    math = False
    text = (ROOT / source).read_text(encoding='latin-1')
    if source.endswith('.s'):
        # GNU as has no brk; tools/assembler.py uses the same opcode.
        text = re.sub(r'(?m)^(\s+)brk\s*$', r'\1.short 0x003b', text)
        if source == mathrules.DC_MATH:
            text = mathrules.without_math(text)
        command = [PREFIX / 'bin/sh-elf-as', *ASFLAGS, '-o', target, '-']
    else:
        try:
            text = adapt(source, text)
        except ValueError as error:
            return source, 1, f'{source}:1:1: error: adapter: {error}\n'
        math = mathrules.HEADER in text
        flags = [*CFLAGS, *MATHFLAGS] if math else CFLAGS
        command = [PREFIX / 'bin/sh-elf-gcc', *flags, '-c', '-x', 'c', '-o', target, '-']
        target.with_suffix('.i.c').write_text(text, encoding='latin-1')
    included = MATH_HEADERS if math else HEADERS
    key = hashlib.sha256('\0'.join([included, *map(str, command), text]).encode('latin-1')).hexdigest()
    stamp = target.with_suffix('.stamp')
    if target.exists() and stamp.exists():
        old = json.loads(stamp.read_text(encoding='utf-8'))
        if old['key'] == key and old['object'] == hashlib.sha256(target.read_bytes()).hexdigest():
            return source, 0, old['messages']
    done = subprocess.run([str(c) for c in command], input=text.encode('latin-1'), capture_output=True, cwd=ROOT)
    messages = done.stderr.decode('utf-8', 'replace')
    if not done.returncode:
        stamp.write_text(json.dumps({'key': key, 'object': hashlib.sha256(target.read_bytes()).hexdigest(),
                                     'messages': messages}), encoding='utf-8')
    return source, done.returncode, messages


def kind(message):
    """The type of a message: its -W option, or its text without the names."""
    option = re.search(r'\[(-W[^]]+)\]$', message)
    return option[1] if option else re.sub(r"[‘'][^’']*[’']", 'X', message)


def compile_all(only):
    sources = [u['source'] for u in units() if not only or u['source'] in only or Path(u['source']).name in only]
    with concurrent.futures.ThreadPoolExecutor(JOBS) as pool:
        results = list(pool.map(compile_unit, sources))
    log, counts = [], {'error': collections.defaultdict(list), 'warning': collections.defaultdict(list)}
    for source, _, messages in results:
        log.append(messages)
        for level, message in re.findall(r'^[^\n]*?\b(error|warning): ([^\n]*)', messages, re.M):
            counts[level][kind(message)].append(source)
    failed = [source for source, code, _ in results if code]
    OUT.mkdir(parents=True, exist_ok=True)
    (OUT / 'compile.log').write_text(''.join(log), encoding='utf-8')
    for level, kinds in counts.items():
        print(f'{level}s:')
        for name, where in sorted(kinds.items(), key=lambda item: -len(item[1])):
            print(f'  {len(where):5} in {len(set(where)):3} units  {name[:110]}  ({where[0]})')
    print(f'{len(results) - len(failed)} of {len(results)} units compiled. Log: build/port/compile.log')
    for source in failed[:40]:
        print('  failed:', source)
    return 1 if failed else 0


if __name__ == '__main__':
    if sys.argv[1:2] == ['compile']:
        sys.exit(compile_all(set(sys.argv[2:])))
    if sys.argv[1:] == ['link']:
        import link
        sys.exit(link.link(units()))
    sys.exit(__doc__)
