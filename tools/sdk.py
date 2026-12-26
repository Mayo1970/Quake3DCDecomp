"""Optional local experiment with dreamcomp's SYSROF reader and Katana libraries."""
import argparse
import csv
from pathlib import Path
import sys

LIBRARIES = {
    'shinobi', 'shinobi2', 'kamui2', 'audio64', 'nexgen', 'modem',
    'sh4nlfzn', 'sh4nlfzz', 'ginsu', 'kmutil', 'mdmapi',
}


def locate(game, data, relocs):
    """Require a unique full-section match outside explicit 32-bit fixups."""
    spans = []
    pos = 0
    for off in sorted(relocs):
        if off < pos or off + 4 > len(data):
            return
        spans.append((pos, data[pos:off]))
        pos = off + 4
    spans.append((pos, data[pos:]))
    start, key = max(spans, key=lambda span: len(span[1]))
    if len(key) < 16 or sum(len(s) for _, s in spans) < 32:
        return
    only = None
    index = game.find(key)
    while index >= 0:
        base = index - start
        if (0 <= base <= len(game) - len(data) and base % 2 == 0
                and all(game.startswith(s, base + off) for off, s in spans)):
            if only is not None:
                return
            only = base
        index = game.find(key, index + 1)
    return only


def scan(game, dreamcomp, folders):
    sys.path.insert(0, str(dreamcomp.resolve()))
    from dreamcomp.formats.sysrof import parse_library, SysrofError
    from dreamcomp.formats.sysrof_records import object_layout
    for root in folders:
        for path in sorted(root.iterdir()):
            if path.suffix.lower() != '.lib' or path.stem.lower() not in LIBRARIES:
                continue
            skipped = 0
            for member in parse_library(path.read_bytes()).members:
                if not member.extracted_bytes:
                    skipped += 1
                    continue
                try:
                    obj = object_layout(member.extracted_bytes)
                except SysrofError:
                    skipped += 1
                    continue
                for section in obj.images:
                    if not section.name.startswith('P') or not all(section.known):
                        continue
                    offsets = [r.offset for r in obj.relocations if r.section == section.name]
                    at = locate(game, section.data, offsets)
                    if at is None:
                        continue
                    names = ','.join(f'{d.name}+{d.offset:#x}' for d in obj.definitions
                                     if d.section == section.name)
                    yield (at, len(section.data), len(offsets), root.name, path.name,
                           member.module_name, section.name, names)
            if skipped:
                print(f'{path.name} skipped {skipped} unsupported members', file=sys.stderr)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('dreamcomp', type=Path)
    parser.add_argument('sdk_dirs', type=Path, nargs='+')
    args = parser.parse_args()
    from disc import read_game, BUILD
    game = read_game()
    rows = sorted(scan(game, args.dreamcomp, args.sdk_dirs))
    BUILD.mkdir(exist_ok=True)
    with (BUILD / 'sdk.tsv').open('w', newline='') as f:
        w = csv.writer(f, delimiter='\t', lineterminator='\n')
        w.writerow(['offset', 'size', 'fixups', 'sdk', 'library', 'member', 'section', 'exports'])
        w.writerows((hex(r[0]), *r[1:]) for r in rows)
    covered = bytearray(len(game))
    for off, size, *_ in rows:
        covered[off:off+size] = b'\1' * size
    print(f'{len(rows)} hits, {len(set(r[:2] for r in rows))} distinct spans, '
          f'{sum(covered):,} bytes including fixups. Hints only. See build/sdk.tsv.')


if __name__ == '__main__':
    main()
