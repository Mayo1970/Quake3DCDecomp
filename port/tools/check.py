"""Check the linked port without a console. In the q3-gccport container: python3 port/tools/check.py"""
import collections
import concurrent.futures
import re
import subprocess
import sys

import build
import mathrules
from adapt import adapt

sys.path.insert(0, str(build.ROOT / 'port/tests/sh4'))
import elf  # noqa: E402

BASE, OLD_END, HEAP_END = 0x8c010000, 0x8c54b460, 0x8cff0000
# Words that look like an address in the old image but are not: (object, section): reason.
NOT_ADDRESSES = {
    ('src/botlib/precomp.o', '.rodata.CSWTCH.107'): 'the table that GCC makes of a switch: operator priorities',
    ('src/sdk/audio64/acsystem.o', '.rodata.acg_volumeTable'): 'bytes',
    ('src/sdk/nexgen/ngppp_appp_dio.o', '.data.nexgenPppFcsTable'): 'the CRC table of PPP',
    ('src/sdk/shinobi/pdLcd.o', '.rodata.owner'): 'bytes',
    ('src/sdk/shinobi/pdVib.o', '.rodata.owner'): 'bytes',
    ('src/sdk/modem/roc_k56.o', '.rodata.v90Index'): 'bytes',
    ('src/sdk/modem/roc_k56.o', '.rodata.v34Index'): 'bytes',
    ('src/sdk/modem/atcom.o', '.rodata.activeList'): 'bytes',
    ('src/sdk/modem/ee_drver.o', '.rodata.defaultHeader'): 'bytes',
    ('src/sdk/modem/ee_drver.o', '.rodata.profileRegs'): 'bytes',
}
# Functions with a loop that has no end in the source either.
ENDLESS = {
    'Sys_Quit': 'the end of the program',
    'kmyInitializeHardware': 'stops on an unknown graphics chip',
    '_set_dumb_bit__Fv': 'stops when a table has no entry for S49',
    '_v14_transmit__FUc': 'the case for a phase that does not exist',
}
# Declarations that disagree with the definition, but do no harm: (function, unit): reason.
DECLARATIONS = {
    ('kmSetPALEXTCallback', 'src/dc/dc_init.c'): 'one argument more than the function reads',
    ('ngIofDevOpen', 'src/sdk/nexgen/ngos_du_open.c'): 'variadic: the third argument is on the stack, where flags is',
    ('ngIofDevOpen', 'src/sdk/nexgen/ngppp_appp_drv.c'): 'the same',
    ('ngIofDevOpen', 'src/sdk/nexgen/ngppp_appp_drv_b2684.c'): 'the same, and no call',
    ('ngIofDevOpen', 'src/sdk/nexgen/ngos_yield.c'): 'no call',
    ('ngApppDevioUpcall', 'src/sdk/nexgen/ngos_yield.c'): 'no call',
    ('ngApppDevioUpcall', 'src/sdk/nexgen/ngppp_appp_drv.c'): 'only stored as a callback; the first three match',
    ('kmiInitializeDisplayModule', 'src/sdk/kamui/kmyInit.c'): 'the caller of this callback drops the result',
    ('kmySetDMACallback', 'src/sdk/kamui/kmFlowControl.c'): 'result not used',
    ('kmySetDMAValue', 'src/sdk/kamui/kmFlowControl.c'): 'result not used',
    ('syIntAdrChk_getchar', 'src/sdk/shinobi/syIntChkDump.c'): 'the caller casts the result to char',
}


def reviewed(found, known, what):
    """Print what is new. A known entry that no longer occurs is an error too, so the list stays true."""
    new = [f'{key}: {text}' for key, text in found.items() if key not in known]
    gone = [f'{key}: not found any more' for key in known if key not in found]
    print(f'{"FAIL" if new or gone else "ok  "} {what}: {len(found)} found, {len(found) - len(new)} reviewed')
    for line in new + gone:
        print('      ', line)
    return not new and not gone


def layout():
    """The entry point, the entry block, the order of the sections, and the space for the heap."""
    found = elf.read((build.OUT / 'q3.elf').read_bytes(), 'q3.elf')
    entry = int.from_bytes((build.OUT / 'q3.elf').read_bytes()[24:28], 'little')
    sections = [s for s in found.sections if s.flags & elf.ALLOC and s.size]
    names = {s.name: s.value for s in found.symbols}
    image = (build.OUT / 'Q3_USA.BIN').read_bytes()
    original = (build.ROOT / 'orig/QUAKE3/Q3_USA.BIN').read_bytes()
    problems = []
    if entry != BASE or names['__START_SYS'] != BASE:
        problems.append(f'the entry point is {entry:#x}')
    if [s.name for s in sections] != ['.entry', '.text', '.data', '.bss']:
        problems.append(f'sections: {[s.name for s in sections]}')
    if image[0x30:0x40] != original[0x30:0x40] or image[0x60:0x80] != original[0x60:0x80]:
        problems.append('the library markers in the entry block differ')
    if len(image) != sections[-2].address + sections[-2].size - BASE:
        problems.append('the file does not end with .data')
    end = sections[-1].address + sections[-1].size
    if names['__END_BSG32'] != end:
        problems.append('__END_BSG32 is not the end of .bss')
    for section in sections:
        print(f'       {section.name:7} {section.address:#x} to {section.address + section.size:#x}')
    print(f'       heap    {end:#x} to {HEAP_END:#x}, {(HEAP_END - end) // 1024:,} KiB')
    print('FAIL' if problems else 'ok  ', 'layout', '; '.join(problems))
    return not problems


def addresses():
    """Words in the range of the old image, or of its other two views, that have no relocation."""
    found = {}
    for name in (build.WORK / 'objects.txt').read_text().split():
        parts = elf.read((build.WORK / name).read_bytes(), name)
        for section in parts.sections:
            if not section.flags & elf.ALLOC or section.kind == elf.NOBITS or section.name == '.data.modem':
                continue
            moved = {r.offset for r in parts.relocations.get(section.index, ())}
            # In code, only a word that a MOV.L loads is data; the others are instructions.
            loaded = {(at & ~3) + 4 + section.data[at] * 4 for at in range(0, len(section.data) - 1, 2)
                      if section.data[at + 1] >> 4 == 0xd} if section.name.startswith('.text') else None
            for at in range(0, len(section.data) - 3, 4):
                if loaded is not None and at not in loaded:
                    continue
                word = int.from_bytes(section.data[at:at + 4], 'little')
                if at not in moved and word >> 29 in (0, 4, 5) and BASE <= word & 0x1fffffff | 0x80000000 < OLD_END:
                    found.setdefault((name, section.name), []).append(f'+{at:#x} {word:#010x}')
    return reviewed({k: ' '.join(v[:6]) for k, v in found.items()}, NOT_ADDRESSES, 'old addresses')


SETS_T = re.compile(r'(cmp/\w+|tst(\.b)?|dt|sh[la][lr]|rot\w+|addc|subc|negc|div\w+|fcmp/\w+|tas\.b|addv|subv|sett|clrt)$')


def endless(body):
    """True if no instruction of a loop's body changes the result of its exit tests."""
    if any(re.match(r'(jsr|bsr|bsrf|braf|jmp|rts|rte|trapa|ldc|\.word)', line) for line in body):
        return False
    written, used, tests = set(), set(), 0
    for line in body:
        name, _, operands = line.partition(' ')
        parts = re.split(r',(?![^(]*\))', operands) if operands else []
        written |= {f'r{n}' for n in re.findall(r'@-r(\d+)|@r(\d+)\+', operands) for n in n if n}
        if SETS_T.match(name):
            tests += 1
            if '@' in operands or name[:2] in ('di', 'ro', 'ad', 'su', 'ne') or name[:2] == 'sh' or name == 'dt':
                return False
            used |= set(re.findall(r'\bf?r\d+\b', operands))
        elif parts and not name.startswith('b') and '@' not in parts[-1]:
            written.add(parts[-1])
    leaves = sum(line.startswith(('bt', 'bf')) for line in body)
    return not leaves or not tests or not used & written


def loops():
    """Loops that can never end, because GCC reads a value only once. The scan follows straight loops only."""
    listing = subprocess.run([str(build.PREFIX / 'bin/sh-elf-objdump'), '-d', '--no-show-raw-insn', '-j', '.text',
                              str(build.OUT / 'q3.elf')], capture_output=True, text=True).stdout
    found = {}
    for block in re.split(r'\n\n(?=[0-9a-f]{8} <)', listing):
        name = re.search(r'^[0-9a-f]{8} <_?(.+)>:', block, re.M)
        code = [(int(a, 16), ' '.join(re.sub(r'\s*(<.*>|!.*)', '', line).split()))
                for a, line in re.findall(r'^\s*([0-9a-f]+):\t(.+)$', block, re.M)]
        place = {address: i for i, (address, _) in enumerate(code)}
        for i, (address, line) in enumerate(code):
            jump = re.match(r'(bra|bt\.s|bf\.s|bt|bf) ([0-9a-f]+)$', line)
            start = place.get(int(jump[2], 16)) if jump else None
            if start is None or start > i:
                continue
            body = [text for _, text in code[start:i + 1 + (jump[1] not in ('bt', 'bf'))]]
            # A jump out of the middle means that this is not a straight loop.
            if any(text.startswith('bra') for text in body[:i - start]):
                continue
            if endless(body):
                found[name[1]] = f'{address:#x}: ' + '; '.join(body[-8:])
    return reviewed(found, ENDLESS, 'endless loops')


def prototypes(source):
    """Each function that a unit declares or defines: name, 'C' or 'F' (definition), and its types as (class, size)."""
    text = adapt(source, (build.ROOT / source).read_text(encoding='latin-1'))
    aux = (build.WORK / source).with_suffix('.aux')
    flags = [*build.CFLAGS, *(build.MATHFLAGS if mathrules.HEADER in text else ())]
    command = [str(build.PREFIX / 'bin/sh-elf-gcc'), *flags, '-w', '-x', 'c', '-o', '-', '-']
    subprocess.run([*command[:-3], '-fsyntax-only', '-aux-info', str(aux), '-'], input=text.encode('latin-1'),
                   cwd=build.ROOT, check=True)
    rows = re.findall(r'^/\* ([^*]*):\d+:(\w)(\w) \*/ extern (.*?);(?: /\* \(([^)]*)\))?', aux.read_text(encoding='latin-1'), re.M)
    kept, probes = [], []
    for where, _, kind, declaration, inside in rows:
        if '/port/include/' in where or '/port/sh4zam/' in where or 'shc.h' in where or where.startswith('<'):
            continue
        name = re.search(r'\b(\w+) \((.*)\)$', declaration)
        # A function that returns a pointer to a function is written around its name.
        if not name or '(*' in declaration[:name.start()]:
            kept.append((declaration, kind, None, None))
            continue
        depth, types = 0, ['']
        for letter in name[2]:
            depth += (letter in '([') - (letter in ')]')
            if letter == ',' and not depth:
                types.append('')
            else:
                types[-1] += letter
        types = [re.sub(r'\bregister ', '', t).strip() for t in types]
        # A definition is listed with the names of its parameters.
        for i, inner in enumerate(re.findall(r'\w+', inside)):
            types[i] = re.sub(rf'^(.*)\b{inner}\b', r'\1', types[i]).strip()
        kept.append((name[1], kind, declaration[:name.start()].strip(), types))
        probes += [t for t in [kept[-1][2], *types] if t not in ('void', '...') and '???' not in t]
    probes = sorted(set(probes))
    lines = ''.join(f'\nconst int port_probe_{i}[2] = {{ __builtin_classify_type(*(__typeof__({t}) *)0), '
                    f'sizeof(__typeof__({t})) }};' for i, t in enumerate(probes))
    out = subprocess.run([*command, '-S', '-O0'], input=text + lines, cwd=build.ROOT,
                         capture_output=True, text=True, encoding='latin-1')
    if out.returncode:
        raise SystemExit(f'{source}: {out.stderr[:800]}')
    values = {probes[int(i)]: (int(a), int(b)) for i, a, b in
              re.findall(r'^_port_probe_(\d+):\s+\.long\s+(-?\d+)\s+\.long\s+(-?\d+)', out.stdout, re.M)}

    def group(t):
        if t in ('void', '...'):
            return t
        if '???' in t:
            return '?'
        kind, size = values[t]
        # 8 is a floating-point type; 12 and 13 are a structure and a union.
        return ('float' if kind == 8 else 'struct' if kind in (12, 13) else 'int') + str(size)
    return source, [(n, k, r and group(r), t and [group(x) for x in t]) for n, k, r, t in kept]


def disagreement(defined, declared):
    """Why a call through this declaration does not fit the definition, or None."""
    (returns, takes), (result, passes) = defined, declared
    why = []
    if result != 'void' and result != returns and (returns == 'void' or returns[:3] != result[:3] or returns < result):
        why.append(f'returns {returns}, declared {result}')
    if result == 'void' and returns.startswith('struct'):
        why.append(f'returns {returns}, declared void')
    if '?' in takes or '?' in passes:
        return '; '.join(why)
    takes, passes = ([t for t in x if t != 'void'] for x in (takes, passes))
    if ('...' in takes) != ('...' in passes):
        why.append(f'takes {takes}, declared {passes}')
    elif len(passes) != len(takes):
        why.append(f'takes {len(takes)} arguments, declared {len(passes)}')
    # A narrow argument leaves the upper bits of its register undefined.
    for i, (want, got) in enumerate(zip(takes, passes)):
        if want != got and (want[:3] != got[:3] or want[:3] != 'int' or got < want or '8' in want + got):
            why.append(f'argument {i + 1} is {want}, declared {got}')
    return '; '.join(why)


def declarations():
    """Compare each declaration of a function with its definition."""
    sources = [u['source'] for u in build.units() if u['source'].endswith('.c')]
    with concurrent.futures.ThreadPoolExecutor(build.JOBS) as pool:
        units = dict(pool.map(prototypes, sources))
    defined = {}
    for source, rows in units.items():
        for name, kind, returns, takes in rows:
            if kind == 'F' and takes is not None:
                defined[name] = (source, (returns, takes))
    found, unknown = {}, collections.Counter()
    for source, rows in units.items():
        for name, kind, returns, takes in rows:
            if kind == 'F' or takes is None or name not in defined:
                unknown[name] += takes is None
                continue
            if why := disagreement(defined[name][1], (returns, takes)):
                found[(name, source)] = f'{why} ({defined[name][0]})'
    for name in +unknown:
        print('       not compared:', name[:120])
    return reviewed(found, DECLARATIONS, 'declarations')


CHECKS = {'layout': layout, 'addresses': addresses, 'loops': loops, 'declarations': declarations}

if __name__ == '__main__':
    results = [CHECKS[name]() for name in sys.argv[1:] or CHECKS]
    sys.exit(not all(results))
