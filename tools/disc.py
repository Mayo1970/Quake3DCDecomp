"""Small, release-specific GD-ROM reader. Only persist the six pinned inputs."""
from __future__ import annotations

import csv
import hashlib
import io
import json
import os
import re
import shlex
import shutil
import subprocess
import tempfile
from collections import Counter
from pathlib import Path
from zipfile import ZipFile

ROOT = Path(__file__).resolve().parents[1]
BUILD = ROOT / 'build'
ORIG = ROOT / 'orig'
MAIN = 'QUAKE3/Q3_USA.BIN'
SIZE = 1316164
INTRO = 'QUAKE3/INTRO.BIN'
SIZES = {MAIN: SIZE, INTRO: 354724}
RELEASE = 'Quake III Arena USA MK-51061 V0.800'
HASHES = {name: digest for digest, name in
          (line.split() for line in (ROOT / 'config/SHA256SUMS').read_text().splitlines())}


def checked(name, data):
    got = hashlib.sha256(data).hexdigest()
    if got != HASHES[name]:
        raise ValueError(f'{name} does not match {RELEASE}. SHA-256 was {got}. '
                         'Check the region, version and whether the file was modified.')
    return data


def read_game(name=MAIN):
    path = ORIG / name
    if not path.is_file() and name != MAIN:
        raise ValueError(f'No verified {name} yet. Run python3 q3.py start with a CHD or GDI of the US disc.')
    if not path.is_file():
        raise ValueError('No verified game yet. Put a CHD, GDI or Q3_USA.BIN in input/ '
                         'and run python3 q3.py start.')
    if path.stat().st_size != SIZES[name]:
        raise ValueError(f'Wrong size for {path}. Expected {SIZES[name]} bytes.')
    return checked(name, path.read_bytes())


def install(files):
    # Check *all* inputs and existing destinations before creating any files.
    for name, data in files.items():
        checked(name, data)
        path = ORIG / name
        if path.exists():
            checked(name, path.read_bytes())
    for name, data in files.items():
        path = ORIG / name
        if not path.exists():
            path.parent.mkdir(parents=True, exist_ok=True)
            # An interrupted write must not leave a partial file under the final name.
            temp = path.with_name(path.name + '.tmp')
            temp.write_bytes(data)
            temp.replace(path)


def tracks(gdi):
    lines = gdi.read_text(encoding='utf-8-sig').strip().splitlines()
    if not lines or lines[0].strip() != '20' or len(lines) != 21:
        raise ValueError(f'Expected the 20-track GDI of {RELEASE}.')
    result = {}
    for i, line in enumerate(lines[1:], 1):
        fields = shlex.split(line)
        if len(fields) not in (5, 6) or int(fields[0]) != i:
            raise ValueError(f'Bad GDI track {i}')
        if i not in (3, 20):
            continue
        start, kind, size = map(int, fields[1:4])
        path = (gdi.parent / fields[4]).resolve()
        offset = int(fields[5]) if len(fields) == 6 else 0
        if (start != {3: 45000, 20: 437360}[i] or kind != 4 or size not in (2048, 2352)
                or offset < 0 or not path.is_relative_to(gdi.parent.resolve())):
            raise ValueError(f'Unsupported data track {i}. Keep tracks beside the US GDI.')
        if not path.is_file():
            raise ValueError(f'Missing track {i}. Keep {path.name} beside the GDI.')
        result[start] = (path, size, offset)
    return result


def extent(volume, lba, length):
    # ISO extents are absolute LBAs. The audio gap is not in either track file.
    base = 437360 if lba >= 437360 else 45000
    limit = 549150 if base == 437360 else 240811
    sectors = (length + 2047) // 2048
    if lba < base or lba + sectors > limit or not 0 <= length <= 64 * 1024**2:
        raise ValueError(f'Bad extent at LBA {lba} ({length} bytes)')
    path, size, offset = volume[base]
    with path.open('rb') as f:
        f.seek(offset + (lba - base) * size)
        data = f.read(size * sectors)
    if len(data) != size * sectors:
        raise ValueError(f'Truncated track {path.name} at LBA {lba}')
    if size == 2352:
        data = b''.join(data[j+16:j+2064] for j in range(0, len(data), 2352))
    return data[:length]


def record(row):
    if len(row) < 34 or row[0] != len(row) or row[32] + 33 > len(row):
        raise ValueError('Damaged ISO directory record')
    return int.from_bytes(row[2:6], 'little'), int.from_bytes(row[10:14], 'little')


def inventory(volume):
    boot = extent(volume, 45000, 256)
    if boot[64:80] != b'MK-51061  V0.800' or boot[96:108] != b'1ST_READ.BIN':
        raise ValueError(f'Expected {RELEASE}. Boot ID was {boot[64:80]!r}.')
    pvd = extent(volume, 45016, 2048)
    if pvd[:7] != b'\x01CD001\x01' or pvd[40:72].rstrip() != b'QUAKE31':
        raise ValueError('Missing high-density QUAKE31 ISO volume')
    pending = [('', *record(pvd[156:190]))]
    seen, files = set(), {}
    while pending:
        prefix, sector, length = pending.pop()
        if sector in seen or len(seen) > 128 or length > 65536:
            raise ValueError('Unexpected ISO directory structure')
        seen.add(sector)
        data = extent(volume, sector, length)
        pos = 0
        while pos < len(data):
            if not data[pos]:
                pos += 2048 - pos % 2048
                continue
            row = data[pos:pos+data[pos]]
            pos += len(row)
            lba, size = record(row)
            raw = row[33:33+row[32]]
            if raw in (b'\0', b'\1'):
                continue
            name = raw.split(b';')[0].decode('ascii')
            if not re.fullmatch(r'[A-Z0-9_]+(?:\.[A-Z0-9_]+)?', name):
                raise ValueError(f'Unexpected ISO name {name!r}')
            if row[25] & 2:
                pending.append((prefix + name + '/', lba, size))
            else:
                if prefix + name in files:
                    raise ValueError(f'Duplicate ISO entry {prefix + name}')
                files[prefix + name] = (lba, size)
    if len(files) != 477 or not HASHES.keys() <= files.keys():
        raise ValueError('Incomplete or unexpected high-density volume')
    return files


def catalog(volume, files):
    """Inspect ZIP directories without unpacking any asset paths to the host."""
    outer, nested, copies, demos = Counter(), Counter(), Counter(), []
    with (BUILD / 'disc.tsv').open('w', newline='') as f, (BUILD / 'archives.tsv').open(
            'w', newline='', encoding='utf-8') as z:
        disc = csv.writer(f, delimiter='\t', lineterminator='\n')
        entries = csv.writer(z, delimiter='\t', lineterminator='\n')
        disc.writerow(['lba', 'size', 'path'])
        entries.writerow(['archive', 'member', 'size', 'crc32'])
        for path, (lba, size) in sorted(files.items(), key=lambda item: item[1]):
            disc.writerow([lba, size, path])
            if path.endswith('.DM3'):
                header = extent(volume, lba, min(size, 512))
                fields = dict(re.findall(rb'\\(mapname|protocol|version)\\([^\\\x00]+)', header))
                demos.append({k.decode(): v.decode() for k, v in fields.items()})
            if not path.endswith('.ZIP'):
                continue
            with ZipFile(io.BytesIO(extent(volume, lba, size))) as archive:
                for item in archive.infolist():
                    entries.writerow([path, item.filename, item.file_size, f'{item.CRC:08x}'])
                    suffix = Path(item.filename).suffix.lower()
                    outer[suffix] += 1
                    if suffix != '.zip':
                        continue
                    if item.file_size > 4 * 1024**2:
                        raise ValueError('Unexpected nested archive size')
                    data = archive.read(item)
                    digest = hashlib.sha256(data).hexdigest()
                    copies[digest] += 1
                    if copies[digest] == 1:
                        with ZipFile(io.BytesIO(data)) as inner:
                            for child in inner.infolist():
                                entries.writerow([digest, child.filename, child.file_size,
                                                  f'{child.CRC:08x}'])
                                nested[Path(child.filename).suffix.lower()] += 1
    counts = Counter(Path(p).suffix for p in files)
    summary = dict(volume='QUAKE31', files=len(files), types=counts, zip_members=outer,
                   unique_nested_members=nested, nested_copies=copies, demos=demos)
    (BUILD / 'disc.json').write_text(json.dumps(summary, indent=2, sort_keys=True) + '\n')
    print(f'{len(files)} files, {counts[".ZIP"]} ZIPs, {outer[".bsp"]} BSPs, '
          f'{outer[".aas"]} AAS files. See build/disc.json.')


def import_gdi(path):
    volume = tracks(path)
    files = inventory(volume)
    selected = {name: checked(name, extent(volume, *files[name])) for name in HASHES}
    catalog(volume, files)
    install(selected)


def chdman():
    for name in (os.getenv('CHDMAN'), 'chdman', '/usr/games/chdman', 'chdman.exe'):
        if name and (found := shutil.which(name)):
            return found


def start(source=None):
    BUILD.mkdir(exist_ok=True)
    if source is None and (ORIG / MAIN).exists():
        print('Using the local copy in orig/. Give start a path to re-read a disc.')
        return read_game()
    if source is None:
        options = [p for p in (ROOT / 'input').rglob('*') if p.is_file() and
                   (p.suffix.lower() in ('.chd', '.gdi') or p.name.lower() == 'q3_usa.bin')]
        if len(options) != 1:
            raise ValueError(f'Found {len(options)} inputs. Put one US CHD, GDI with tracks, '
                             'or Q3_USA.BIN in input/, or pass its path after start.')
        source = options[0]
    source = Path(source).expanduser().resolve()
    if not source.is_file():
        raise ValueError(f'File not found at {source}')
    if source.suffix.lower() == '.chd':
        tool = chdman()
        if not tool:
            raise ValueError('CHD needs chdman from MAME. See README.md or use a GDI or Q3_USA.BIN.')
        if shutil.disk_usage(BUILD).free < 1_500_000_000:
            raise ValueError('Free at least 1.5 GB for temporary tracks, or use a GDI or Q3_USA.BIN.')
        print('Unpacking temporary tracks with chdman. This can take a minute.', flush=True)
        with tempfile.TemporaryDirectory(dir=BUILD) as tmp:
            gdi = Path(tmp) / 'disc.gdi'
            subprocess.run([tool, 'extractcd', '-i', str(source), '-o', str(gdi)], check=True)
            import_gdi(gdi)
    elif source.suffix.lower() == '.gdi':
        import_gdi(source)
    elif source.suffix.lower() == '.bin' and source.stat().st_size == SIZE:
        install({MAIN: source.read_bytes()})
    else:
        raise ValueError('Use the US CHD, GDI or the 1,316,164-byte Q3_USA.BIN. '
                         '1ST_READ.BIN is just the launcher.')
    return read_game()
