"""Run a native Kodachi driver or the stock Hitachi driver in an empty directory."""
from __future__ import annotations

from functools import lru_cache
import hashlib
import io
import os
from pathlib import Path
import platform
import re
import shutil
import subprocess
import sys
import tarfile
import tempfile
import urllib.request

from .disc import BUILD, ROOT

LOCAL = ROOT / 'local'
NATIVE = LOCAL / 'kodachi'
STOCK = LOCAL / 'r13'
# SHC 5.1 R11 from a supplied Katana R11b SDK; units name it with "compiler": "r11".
R11 = LOCAL / 'r11'
# SHC 5.0 R27 (Katana R4) for modem.lib; read from the katana-shc Docker volume, never the host.
R27 = Path(os.environ.get('SHC_R27', '/opt/katana-shc/R4/utl/Dev/Hitachi')).expanduser().resolve()
RELEASES = ('r13', 'r11', 'r27')
WIBO = LOCAL / 'wibo-i686'
# Hitachi's assembler from the supplied Katana R11b SDK, for the inline_asm units only.
ASMSH = Path(os.environ.get('ASMSH', LOCAL / 'katana/sdk/UtlDevHitachi/asmsh.exe')).expanduser().resolve()
# SDK modules proved to be C with #pragma inline_asm (docs/recovery.md). No other unit may use it.
INLINE_ASM = {ROOT / 'src/sdk' / name for name in ('shinobi/syCache.c', 'shinobi/syIntCtrl.c', 'sofdec/adx_fcch.c')}
FLAGS = ['-cpu=sh4', '-endian=little', '-fpu=single', '-round=zero', '-speed', '-macsave=0']
STRATEGIES = ('speed', 'size', 'plain', 'debug', 'runtime', 'runtime64', 'modem', 'cri', 'crispeed', 'crilib', 'cri0', 'ginsu')
# Hitachi's C runtime: default optimization and nearest rounding; runtime64 keeps double precision.
RUNTIME = {'runtime': ['-cpu=sh4', '-endian=little', '-fpu=single', '-round=nearest'],
           'runtime64': ['-cpu=sh4', '-endian=little'],
           # modem.lib: a=400 adds the SH-4 nop after a copy into r0 outside a delay slot.
           'modem': ['-cpu=sh4', '-endian=little', '-fpu=single', '-round=nearest', '-size',
                     '-macsave=0', '-extra=a=400']}
# CRI's Sofdec and middleware libraries, linked only by INTRO.BIN: nearest rounding in all of them.
RUNTIME.update(cri=[*RUNTIME['runtime'], '-size', '-macsave=0'], crispeed=[*RUNTIME['runtime'], '-speed'],
               crilib=[*RUNTIME['runtime'], '-speed', '-noinline', '-noloop', '-macsave=0'],
               cri0=[*RUNTIME['runtime'], '-optimize=0', '-macsave=0'],
               # Ginsu.lib: a=800 puts each pool, and the code after it, on a cache line.
               ginsu=[*FLAGS, '-extra=a=800'])


def strategy_flags(strategy='speed'):
    """FLAGS with -speed swapped for -size, or dropped for plain; the runtime sets are fixed."""
    if strategy not in STRATEGIES:
        raise ValueError(f'Unknown strategy {strategy!r}')
    if strategy in RUNTIME:
        return list(RUNTIME[strategy])
    flags = list(FLAGS)
    if strategy == 'plain':
        flags.remove('-speed')
    elif strategy == 'debug':
        # NexGen.lib: -size with -debug, which keeps parameter stack homes and drops tail calls.
        flags[flags.index('-speed')] = '-size'
        flags.append('-debug')
    else:
        flags[flags.index('-speed')] = '-' + strategy
    return flags
# Same artifacts and SHA-256 pins as sonic-adventure-2/tools/SHA256SUMS.
DOWNLOADS = {
    'wibo': ('https://github.com/decompals/wibo/releases/download/1.2.0/wibo-i686',
             '2575d3b0a2f408b2c2b0850db56f1af5d005a138394a6774eba77b6708ecc304'),
    'r13': ('https://github.com/decompme/compilers/releases/download/compilers/shc-v5.1r13.tar.gz',
            '0da9982adc576171d93ceeeedff15c946fc570b0473e39b388e18d9e4ee1427a'),
}


def download(key):
    url, expected = DOWNLOADS[key]
    print(f'Downloading {url}', flush=True)
    with urllib.request.urlopen(url, timeout=60) as response:
        data = response.read(16 * 1024**2)
    if hashlib.sha256(data).hexdigest() != expected:
        raise ValueError(f'{key} download failed its SHA-256 check. Nothing installed.')
    return data


def fetch():
    unix = sys.platform != 'win32'
    if unix and (sys.platform != 'linux' or platform.machine() not in ('x86_64', 'amd64')):
        raise ValueError('Use Linux x86-64 or Windows for stock SHC, or build Kodachi on macOS.')
    need_wibo = unix and not WIBO.exists()
    if STOCK.exists() and not need_wibo:
        raise ValueError('Local stock tool files already exist. Try python3 q3.py match.')
    archive = None if STOCK.exists() else download('r13')
    wibo = download('wibo') if need_wibo else None
    LOCAL.mkdir(exist_ok=True)
    with tempfile.TemporaryDirectory(dir=LOCAL) as tmp:
        path = Path(tmp) / 'r13'
        if archive:
            path.mkdir()
            with tarfile.open(fileobj=io.BytesIO(archive), mode='r:gz') as tar:
                for entry in tar:
                    name = Path(entry.name)
                    if entry.isfile() and name.parent == Path('bin') and name.name.lower().startswith('shc'):
                        (path / name.name.lower()).write_bytes(tar.extractfile(entry).read())
            if not (path / 'shc.exe').is_file():
                raise ValueError('Incomplete SHC archive')
        if wibo:
            temp = Path(tmp) / WIBO.name
            temp.write_bytes(wibo)
            temp.chmod(0o755)
            temp.rename(WIBO)
        if archive:
            path.rename(STOCK)


def build_kodachi(checkout):
    source = checkout.expanduser().resolve()
    if not (source / 'tools/standalone_build.py').is_file():
        raise ValueError('Pass a shcdecomp (Kodachi) source directory after --kodachi.')
    if NATIVE.exists():
        raise ValueError('local/kodachi already exists. Try python3 q3.py match.')
    make = shutil.which('gmake') or shutil.which('make')
    if not make:
        raise ValueError('Building Kodachi needs GNU make, Python 3.11+ and a C compiler.')
    LOCAL.mkdir(exist_ok=True)
    with tempfile.TemporaryDirectory() as tmp:
        subprocess.run([make, '-C', str(source), '-j4', 'BUILD=' + tmp,
                        'PYTHON=' + sys.executable, 'shc-r13-toolchain-native'], check=True)
        shutil.copytree(Path(tmp) / 'native/v5.1r13', NATIVE)


def loader(exe):
    """Arguments that go before exe: Wibo for a Windows program on another system, else none."""
    with exe.open('rb') as f:
        windows = f.read(2) == b'MZ'
    if not windows or sys.platform == 'win32':
        return []
    found = shutil.which(os.getenv('WIBO', str(WIBO)))
    if not found:
        raise ValueError(f'Set WIBO to the wibo executable to run {exe.name}.')
    return [str(Path(found).resolve())]


def driver(release='r13'):
    """SHC_DIR explicitly selects a directory, including for a multi-release sweep."""
    if release not in RELEASES:
        raise ValueError(f'Unknown compiler release {release!r}')
    if release == 'r11':
        folder = R11
    elif release == 'r27':
        folder = R27
    elif 'SHC_DIR' in os.environ:
        folder = Path(os.environ['SHC_DIR']).expanduser().resolve()
    else:
        folder = NATIVE if NATIVE.is_dir() else STOCK
    exe = next((p for p in (folder / 'shc.exe', folder / 'SHC.EXE') if p.is_file()), None)
    if not exe and release == 'r27':
        raise ValueError(f'SHC 5.0 R27 is missing at {R27}. Set SHC_R27 to the utl/Dev/Hitachi folder '
                         'of a Katana R4 SDK, or mount the katana-shc volume (dk.sh).')
    if not exe and release == 'r11':
        raise ValueError('SHC 5.1 R11 is missing. Copy the shc* files of the Katana R11b SDK folder '
                         'UtlDevHitachi to local/r11/. See README.md.')
    if not exe:
        raise ValueError('No compiler found. See README.md for compiler --kodachi or compiler --fetch.')
    return [*loader(exe), str(exe)]


@lru_cache(maxsize=None)
def toolchain_digest(programs):
    """Hash the programs and every file beside the last one, which is the SHC driver."""
    stages = sorted(p for p in Path(programs[-1]).parent.rglob('*')
                    if p.is_file() and p.suffix.lower() != '.tmp')
    digest = hashlib.sha256()
    for path in [*programs[:-1], *stages]:
        digest.update(hashlib.sha256(Path(path).read_bytes()).digest())
    return digest.hexdigest()


def cache_key(source, flags, programs):
    # Units are self-contained (SHC_INC='.'), so the source, flags and programs fix the object.
    text = '\0'.join([toolchain_digest(tuple(programs)), *flags,
                      hashlib.sha256(Path(source).read_bytes()).hexdigest()])
    return hashlib.sha256(text.encode()).hexdigest()


def compile_unit(source, flags=FLAGS, relocs=False, release='r13'):
    if Path(source).suffix == '.s':
        from .assembler import assemble_unit
        return assemble_unit(source, relocs)
    command = driver(release)
    inline = 'inline_asm' in Path(source).read_text(encoding='latin-1')
    if inline and Path(source).resolve() not in INLINE_ASM:
        raise ValueError(f'#pragma inline_asm is not allowed in {source}. See INLINE_ASM in tools/compiler.py.')
    if inline:
        if not ASMSH.is_file():
            raise ValueError(f'asmsh.exe is missing at {ASMSH}. Set ASMSH.')
        flags = [*flags, '-code=asmcode']
    BUILD.mkdir(exist_ok=True)
    programs = [*loader(ASMSH), str(ASMSH), *command] if inline else command
    cached = BUILD / 'cache' / (cache_key(source, flags, programs) + '.obj')
    if cached.is_file():
        return (linkable if relocs else program)(cached.read_bytes())
    with tempfile.TemporaryDirectory(dir=BUILD) as tmp:
        work = Path(tmp)
        shutil.copyfile(source, work / 'unit.c')
        folder = Path(command[-1]).parent
        lib = os.path.relpath(folder, work) if os.name == 'posix' else str(folder)
        # Legacy compiler stages parse spaces in SHC_LIB as argument breaks.
        if ' ' in lib and os.name == 'posix':
            (work / 'bin').symlink_to(folder, target_is_directory=True)
            lib = 'bin'
        env = dict(os.environ, SHC_LIB=lib, SHC_TMP='.', SHC_INC='.')
        result = subprocess.run([*command, *flags, 'unit.c'], cwd=work, env=env,
                                stdout=subprocess.PIPE, stderr=subprocess.STDOUT, timeout=45)
        obj = work / 'unit.obj'
        if inline and not result.returncode:
            result = subprocess.run([*loader(ASMSH), str(ASMSH), 'unit.src', '-cpu=sh4', '-endian=little',
                                     '-object=unit.obj'], cwd=work, env=env,
                                    stdout=subprocess.PIPE, stderr=subprocess.STDOUT, timeout=45)
        if result.returncode or not obj.exists():
            raise ValueError(f'SHC failed for {source} (exit {result.returncode})\n' +
                             result.stdout.decode('utf-8', errors='replace')[-2400:])
        cached.parent.mkdir(exist_ok=True)
        tmp_obj = cached.with_suffix(f'.{os.getpid()}.{id(work)}.tmp')
        shutil.copyfile(obj, tmp_obj)
        os.replace(tmp_obj, cached)
        return (linkable if relocs else program)(obj.read_bytes())


def records(data):
    """SYSROF records include type, length and checksum. No ignored tail."""
    pos = 0
    while pos + 3 <= len(data):
        kind, length = data[pos:pos+2]
        raw = data[pos:pos+length]
        if length < 3 or len(raw) != length or sum(raw) & 255 != 255:
            raise ValueError(f'Invalid SYSROF record at {pos:#x}')
        pos += length
        if kind == 0xff:
            if pos != len(data) or length != 3:
                raise ValueError('Malformed SYSROF end or trailing bytes')
            return
        yield kind, raw[2:-1]
    raise ValueError('Missing SYSROF end')


# P, or a data section: its letter, then what #pragma section adds, such as DSG_INIT_.
SECTION = re.compile(rb'P|[CDB][A-Z0-9_]*')
# SHC's 32-bit absolute fixup: offset, this fixed expression, then 02 import or 00 section.
RELOC = bytes.fromhex('18081008080800080402')[:-1]


def fixup_entries(body):
    """(offset, 2 import or 0 section, index, addend). SHC writes 0x34 entries, asmsh 0x35 ones."""
    pos = 0
    while pos < len(body):
        entry = body[pos:pos+18]
        if (len(entry) == 18 and entry[0] in (0x34, 0x35) and entry[5:14] == RELOC
                and entry[14] in ((0, 2) if entry[0] == 0x34 else (2,)) and entry[17] == 0xff):
            yield int.from_bytes(entry[1:5], 'big'), entry[14], entry[16] | entry[15] << 8, 0
            pos += 18
            continue
        entry = body[pos:pos+25]
        # asmsh, local address: the expression names the section, then a 32-bit addend.
        if (len(entry) != 25 or entry[0] != 0x35 or entry[5:13] != RELOC[:8] or entry[13:15] != b'\x0b\0'
                or entry[17:19] != b'\x03\x04' or entry[23:] != b'\x20\xff'):
            raise ValueError('Unsupported SYSROF fixup. Only 32-bit absolute words.')
        yield (int.from_bytes(entry[1:5], 'big'), 0, int.from_bytes(entry[15:17], 'big'),
               int.from_bytes(entry[19:23], 'big'))
        pos += 25


def program(obj):
    """Accept a single dense relocation-free P section. Never strip fixups."""
    code, exports, relocs, data = linkable(obj)
    if relocs or data:
        raise ValueError('Unsupported SYSROF record 0x8c. Use one self-contained '
                         'P section with no relocations, imports or separate data.')
    return code, exports


def linkable(obj):
    """A dense P section, optional C, D and B sections and 32-bit absolute fixups. SHC leaves P out of a
    file without code. Fixups are (section, offset, target such as _Com_Error or $C); data exports 'D+0x8'."""
    sections, data, names, selected = [], [], bytearray(), None
    imports, fixups, pending = [], [], None
    for kind, body in records(obj):
        if kind in (0x80, 0x84, 0x86) or 0x30 <= kind & 0x7f <= 0x50:
            continue  # 0x30..0x50: -debug symbol and line records.
        # A long import list comes as 0x0c chunks closed by one 0x8c record.
        if kind == 0x0c and not imports and body:
            pending = (pending or b'') + bytes(body)
        elif kind == 0x8c and not imports and body:
            rest, pending = (pending or b'') + bytes(body), b''
            while rest:
                if len(rest) < 3 or rest[0] != 0xc0 or len(rest) < 2 + rest[1]:
                    raise ValueError('Malformed SYSROF import list')
                imports.append(rest[2:2+rest[1]].decode('ascii'))
                rest = rest[2+rest[1]:]
        elif kind == 0xa0 and body and selected is not None:
            fixups.extend((selected, *fix) for fix in fixup_entries(body))
        elif (kind == 0x88 and len(body) > 17 and len(body) == 17 + body[16] and
              SECTION.fullmatch(body[17:]) and (body[17:] != b'P' or not sections) and
              body[17:].decode('ascii') not in (n for n, _ in sections)):
            if body[17:] == b'P':
                align = int.from_bytes(body[9:13], 'big')
            sections.append((body[17:].decode('ascii'), int.from_bytes(body[5:9], 'big')))
            data.append(bytearray())
        elif kind in (0x14, 0x94):
            names.extend(body)
        elif kind == 0x9a and len(body) == 4 and int.from_bytes(body, 'big') < len(sections):
            selected = int.from_bytes(body, 'big')
        elif kind in (0x1c, 0x9c) and selected is not None and len(body) >= 6 and body[0] == 0x80:
            part = data[selected]
            gap = int.from_bytes(body[1:5], 'big') - len(part)
            # SHC skips up to three alignment bytes before a pool or string; they stay zero.
            if not 0 <= gap <= 3 or body[5] != len(body)-6:
                raise ValueError('Sparse or malformed SYSROF program')
            part.extend(bytes(gap) + body[6:])
        elif kind in (0x1c, 0x9c) and selected is not None and len(body) == 11 and body[:1] == b'\xc0':
            # Fill record: offset, byte count, then a one-byte pattern (the zero tail of a table).
            part = data[selected]
            gap = int.from_bytes(body[1:5], 'big') - len(part)
            count = int.from_bytes(body[5:9], 'big')
            if not 0 <= gap <= 3 or body[9] != 1 or not 0 < count <= 0x10000:
                raise ValueError('Sparse or malformed SYSROF fill')
            part.extend(bytes(gap) + body[10:11] * count)
        else:
            raise ValueError(f'Unsupported SYSROF record {kind:#04x}. Use one self-contained '
                             'P section with no relocations, imports or separate data.')
    # -extra=a=800 rounds the size of P up to its alignment, 32 bytes, and leaves the end without a record.
    if sections and sections[0][0] == 'P' and 0 < sections[0][1] - len(data[0]) < align and not sections[0][1] % align:
        data[0].extend(bytes(sections[0][1] - len(data[0])))
    if pending or not sections or any(len(d) != (0 if n[0] == 'B' else s)
                                      for d, (n, s) in zip(data, sections)):
        raise ValueError('Incomplete SYSROF program')
    first, size = sections[0]
    has_code = first == 'P'
    if not data[0] or (has_code and size % 2):
        raise ValueError('Incomplete SYSROF program')
    exports = {}
    while names:
        # P exports start 00 00 00 (asmsh: 00 00 20); data exports name their section: 00 index 20.
        where = names[1]
        if len(names) < 10 or names[0] or names[8] != ord('_') or where >= len(sections):
            raise ValueError('Unexpected SHC export')
        in_code = sections[where][0] == 'P'
        if names[2] not in ((0, 0x20) if in_code else (0x20,)):
            raise ValueError('Unexpected SHC export')
        end = 8 + names[7]
        name = names[9:end].decode('ascii')
        off = int.from_bytes(names[3:7], 'big')
        if (end > len(names) or not name or name in exports or off >= sections[where][1]
                or (in_code and off % 2)):
            raise ValueError('Invalid SHC export')
        exports[name] = off if in_code else f'{sections[where][0]}+{off:#x}'
        del names[:end]
    # A module may open with a static function, so P needs an export, not one at 0.
    if has_code and not any(isinstance(off, int) for off in exports.values()):
        raise ValueError('Missing code export in P')
    relocs = []
    for where, off, kind, index, addend in fixups:
        section, limit = sections[where]
        if section[0] == 'B' or off % 4 or off + 4 > limit:
            raise ValueError('Invalid SYSROF fixup')
        if kind == 2 and index < len(imports):
            relocs.append((section, off, imports[index]))
        elif kind == 0 and 0 <= index < len(sections):
            # The index can be P itself: a pool word or table entry that holds a function in the unit.
            relocs.append((section, off, '$' + sections[index][0]))
            if addend:
                # asmsh keeps the addend in the fixup; SHC stores it in the word.
                part = data[where]
                part[off:off+4] = (int.from_bytes(part[off:off+4], 'little') + addend).to_bytes(4, 'little')
        else:
            raise ValueError('Invalid SYSROF fixup target')
    if len({(s, off) for s, off, _ in relocs}) != len(relocs):
        raise ValueError('Duplicate SYSROF fixup')
    # A call that SHC folds away (a constant assert) leaves its import with no fixup and no bytes.
    # Uninitialised B sections have only a size; C and D sections carry bytes.
    order = 'PCDB'
    relocs.sort(key=lambda r: (order.index(r[0][0]), r[0], r[1]))
    found = {n: s if n[0] == 'B' else bytes(d) for (n, s), d in zip(sections, data)}
    return found.pop('P', b''), exports, relocs, found
