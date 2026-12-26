"""Make a playable disc folder from your own GDI. Run in WSL or Linux:
python3 port/tools/disc.py a|b|c "/path/to/game.gdi"
  a  the original game file in its original place: the new tracks must equal yours
  b  the original game file in the free space of track 3
  c  build/port/Q3_USA.BIN, the GCC build, in the free space of track 3"""
import concurrent.futures
import hashlib
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
OUT = ROOT / 'build/port'
GAME = 'QUAKE3/Q3_USA.BIN'
# Track 3 has no file from this sector on; see docs/port.md.
FREE, FREE_SECTORS = 45096, 194983


def digest(path):
    with open(path, 'rb') as file:
        return hashlib.file_digest(file, 'sha256').hexdigest()


def tool():
    program, sources = OUT / 'gdi', sorted((ROOT / 'port/gdi').glob('*.[ch]'))
    if not program.exists() or program.stat().st_mtime < max(s.stat().st_mtime for s in sources):
        subprocess.run(['cc', '-O2', '-std=c99', '-o', program, *[s for s in sources if s.suffix == '.c']], check=True)
    return program


def files(gdi):
    """Each file of the disc: its first sector and its size."""
    lines = subprocess.run([tool(), 'map', gdi], check=True, capture_output=True, text=True).stdout.splitlines()
    rows = [line.split(None, 3) for line in lines]
    found = {r[3].removesuffix(' (boot)'): (int(r[0]), int(r[2])) for r in rows if len(r) == 4 and r[2].isdigit()}
    free = [int(r[1]) for r in rows if r[0] == str(FREE) and r[2] == 'unreferenced']
    return found, free[0] if free else 0


def main(kind, gdi):
    pins = dict(reversed(line.split()) for line in (ROOT / 'config/SHA256SUMS').read_text().splitlines() if line)
    before, free = files(gdi)
    if free != FREE_SECTORS:
        raise SystemExit(f'the free space at sector {FREE} is {free} sectors, not {FREE_SECTORS}: this is another disc')
    dest, new, check = OUT / f'disc-{kind}', OUT / f'disc-{kind}.new', OUT / f'disc-{kind}.check'
    marker = dest / '.generated'
    if dest.exists() and not marker.is_file():
        raise SystemExit(f'{dest} is not a folder that this tool made')
    for folder in (new, check):
        if folder.exists():
            shutil.rmtree(folder)
    subprocess.run([tool(), 'extract', gdi, check / 'before', *pins], check=True)
    for name, pin in pins.items():
        if digest(check / 'before' / name) != pin:
            raise SystemExit(f'{name} on this disc is not the file that config/SHA256SUMS names')
    program = OUT / 'Q3_USA.BIN' if kind == 'c' else check / 'before' / GAME
    place = [] if kind == 'a' else ['--place', GAME, str(FREE)]
    subprocess.run([tool(), 'rebuild', gdi, new, '--replace', GAME, program, *place], check=True)

    made, = new.glob('*.gdi')
    subprocess.run([tool(), 'extract', made, check / 'after', *pins], check=True)
    for name, pin in pins.items():
        if digest(check / 'after' / name) != (digest(program) if name == GAME else pin):
            raise SystemExit(f'{name} is wrong on the new disc')
    after, _ = files(made)
    want = before | {GAME: (before[GAME][0] if kind == 'a' else FREE, program.stat().st_size)}
    if after != want:
        raise SystemExit(f'another file moved: {dict(after.items() ^ want.items())}')
    tracks = sorted(p.name for p in Path(gdi).parent.iterdir() if p.suffix in ('.bin', '.raw'))
    with concurrent.futures.ThreadPoolExecutor(4) as pool:
        sums = list(pool.map(digest, [folder / t for t in tracks for folder in (Path(gdi).parent, new)]))
    changed = [t for t, a, b in zip(tracks, sums[::2], sums[1::2]) if a != b]
    allowed = set() if kind == 'a' else {'track03.bin', 'track20.bin'}
    if set(changed) - allowed or made.read_bytes() != Path(gdi).read_bytes():
        raise SystemExit(f'tracks that must not change: {sorted(set(changed) - allowed)}')
    (new / '.generated').touch()
    if dest.exists():
        shutil.rmtree(dest)
    new.rename(dest)
    shutil.rmtree(check)
    print(f'{dest.relative_to(ROOT)}: {len(after)} files, {GAME} at sector {after[GAME][0]}, '
          f'{after[GAME][1]:,} bytes; changed tracks: {", ".join(changed) or "none"}')


if __name__ == '__main__':
    if len(sys.argv) != 3 or sys.argv[1] not in ('a', 'b', 'c'):
        sys.exit(__doc__)
    main(sys.argv[1], sys.argv[2])
