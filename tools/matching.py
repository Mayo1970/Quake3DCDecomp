"""Exact whole-section comparisons for small C units. No claiming unowned disc data."""
from __future__ import annotations

from concurrent.futures import ThreadPoolExecutor
from dataclasses import dataclass
from hashlib import sha256
import json
import os
from pathlib import Path
import re

from . import compiler
from .analysis import BASE, WINDOWS, longword, word
from .disc import ROOT, BUILD, INTRO, MAIN, ORIG, SIZE, SIZES, checked, read_game


# Linker-made start or end of a section, named as in the CodeWarrior build of the SDK's strt1.
BOUND = re.compile('__(START|END)_[A-Z0-9_]+')


@dataclass(frozen=True)
class Image:
    """One program on the disc. Both programs load at BASE."""
    name: str
    size: int
    windows: tuple
    manifest: str
    report: str
    hints: str | None = None


def image_named(name='game'):
    if name == 'intro':
        # Program and C runtime, the libraries (PSG), and the video decoder (PSGSFD00, and PSGSFD02 in three parts).
        return Image(INTRO, SIZES[INTRO], ((0, 0x15ae2), (0x1cd20, 0x492e0), (0x4e9a0, 0x50372),
                                           (0x527bc, 0x529a4), (0x54618, 0x549a4), (0x56460, 0x569a4)),
                     'config/intro-units.json', 'match-intro.json')
    return Image(MAIN, SIZE, tuple(WINDOWS), 'config/units.json', 'match.json', 'config/function-hints.tsv')


def shared(items):
    """A unit without a size is one of the game's: only its place and bindings are its own.
    A unit with a size has its own object, compiled with INTRO defined."""
    game = {u['source']: u for u in json.loads((ROOT / 'config/units.json').read_text())}
    keys = ('size', 'exports', 'sha256', 'strategy', 'compiler')
    out = []
    for item in items:
        if 'size' not in item:
            base = game.get(item['source'])
            if base is None or any(k in item for k in keys):
                raise ValueError(f"{item['source']} needs a size, or a matched unit of the game to share")
            item = {**{k: base[k] for k in keys if k in base}, **item, 'shared': True}
        out.append(item)
    return out


def flags_for(item, image):
    flags = compiler.strategy_flags(item.get('strategy', 'speed'))
    return flags if image.name == MAIN or item.get('shared') else [*flags, '-define=INTRO']


def units(image=None):
    image = image or image_named()
    items = json.loads((ROOT / image.manifest).read_text())
    if not isinstance(items, list) or not items:
        raise ValueError('Expected at least one C unit')
    if image.name != MAIN:
        items = shared(items)
    end = 0
    names = set()
    for item in items:
        source = (ROOT / item['source']).resolve()
        begin, size, exports = int(item['offset'], 0), item['size'], item['exports']
        if not source.is_relative_to(ROOT / 'src') or not source.is_file() or source.suffix not in ('.c', '.s'):
            raise ValueError(f'Expected a C or assembly file under src/ for {source}')
        if item.get('strategy', 'speed') not in compiler.STRATEGIES:
            raise ValueError(f'Invalid strategy for {source}')
        if item.get('compiler', 'r13') not in compiler.RELEASES:
            raise ValueError(f'Invalid compiler for {source}')
        if source.suffix == '.s' and ('strategy' in item or 'compiler' in item or item.get('sections')):
            raise ValueError(f'Assembly unit {source} takes no strategy or data sections')
        if size == 0:
            # No code: the offset is that of the first loaded section, which keeps the list in order.
            loaded = [int(a, 0) - BASE for n, a in item.get('sections', {}).items() if n[0] != 'B']
            placed = begin == min(loaded, default=-1)
        else:
            placed = size > 0 and size % 2 == 0 and any(a <= begin and begin + size <= b for a, b in image.windows)
        if begin < end or begin % 2 or not placed:
            raise ValueError(f'Invalid, overlapping or unordered span in {source}')
        code = [off for off in exports.values() if not isinstance(off, str)]
        if (not exports or bool(code) != bool(size) or names.intersection(exports)
                or any(off % 2 or not 0 <= off < size for off in code)
                or any(not re.fullmatch('[CDB][A-Z0-9_]*\\+0x[0-9a-f]+', off) or off.split('+')[0] not in
                       item.get('sections', {}) for off in exports.values() if isinstance(off, str))
                or not re.fullmatch('[0-9a-f]{64}', item['sha256'])):
            raise ValueError(f'Invalid exports or digest for {source}')
        imports = item.get('imports', {})
        if not isinstance(imports, dict) or any(
                not re.fullmatch('_[A-Za-z_][A-Za-z0-9_]*', k) or
                not re.fullmatch('0x[0-9a-f]{8}', v) for k, v in imports.items()):
            raise ValueError(f'Invalid imports for {source}')
        names.update(exports)
        end = begin + size
    bindings(items)
    return items


def bindings(items):
    """One address per imported name and one name per address; matched exports must agree."""
    address, owner, unit = {}, {}, {}
    for index, item in enumerate(items):
        for name, off in item['exports'].items():
            unit['_' + name] = index
            if isinstance(off, str):
                section, at = off.split('+')
                address['_' + name] = int(item['sections'][section], 16) + int(at, 16)
            else:
                address['_' + name] = BASE + int(item['offset'], 0) + off
    for item in items:
        for name, value in item.get('imports', {}).items():
            value = int(value, 16)
            if address.setdefault(name, value) != value:
                raise ValueError(f'{name} is bound to two addresses')
    for name, value in address.items():
        if name not in unit and BOUND.fullmatch(name):
            continue  # Empty sections share their bounds, and a section can start at a symbol.
        first = owner.setdefault(value, name)
        # SHC can drop a tail call into the next function, so one unit may export two names there.
        if first != name and (unit.get(first) is None or unit.get(first) != unit.get(name)):
            raise ValueError(f'{owner[value]} and {name} share address {value:#x}')
    return address


def link(code, relocs, imports, sections=None):
    """Add each bound address to the addend SHC left in one section's slots.
    relocs holds (offset, name) pairs; $C names a data section."""
    sections = sections or {}
    wanted = {name for _, name in relocs if not name.startswith('$')}
    if wanted != set(imports) or any(n.startswith('$') and n[1:] not in sections for _, n in relocs):
        raise ValueError(f'Fixups {sorted({n for _, n in relocs})} need exactly these bindings')
    out = bytearray(code)
    for off, name in relocs:
        base = sections[name[1:]] if name.startswith('$') else imports[name]
        value = (longword(out, off) + int(base, 16)) & 0xffffffff
        out[off:off+4] = value.to_bytes(4, 'little')
    return bytes(out)


def spans(item, code, relocs, data, image=None):
    """File offset and final bytes of the P section and each bound data section."""
    image = image or image_named()
    bound = item.get('sections', {})
    if set(bound) != set(data):
        raise ValueError(f"{item['source']} emits sections {sorted(data)}; bind exactly those")
    own = {**bound, 'P': f"{BASE + int(item['offset'], 0):#010x}"} if code else dict(bound)
    imports = item.get('imports', {})
    wanted = {name for *_, name in relocs if not name.startswith('$')}
    if wanted != set(imports):
        raise ValueError(f"{item['source']} needs exactly the imports {sorted(wanted)}")
    def linked(section, blob):
        part = [(off, name) for where, off, name in relocs if where == section]
        return link(blob, part, {n: imports[n] for _, n in part if n in imports}, own)
    out = [(int(item['offset'], 0), linked('P', code))] if code else []
    for name, blob in sorted(data.items()):
        at = int(bound[name], 16) - BASE
        if isinstance(blob, int):
            # B is zero-initialised at run time and lies beyond the loaded image.
            if at < image.size:
                raise ValueError(f"{item['source']} places section B inside the image")
            continue
        out.append((at, linked(name, blob)))
    return out


def compare(code, expected, begin):
    if code == expected:
        return
    common = min(len(code), len(expected))
    # A data section can end on an odd byte, so compare slices instead of whole words.
    diffs = [i for i in range(0, common, 2) if code[i:min(i+2, common)] != expected[i:min(i+2, common)]]
    lines = [f'Mismatch at {begin:#x}. Compiled {len(code)} bytes, expected {len(expected)}. '
             f'The shared length has {len(diffs)} differing 16-bit words.',
             'File offset    SHC   Disc']
    lines.extend(f'{begin+i:#010x}    {code[i:min(i+2, common)][::-1].hex():>4}  '
                 f'{expected[i:min(i+2, common)][::-1].hex():>4}'
                 for i in diffs[:12])
    raise ValueError('\n'.join(lines))


def validate(item, code, names, game, relocs=(), data=None, image=None):
    data = data or {}
    image = image or image_named()
    pos = int(item['offset'], 0)
    if names != item['exports']:
        raise ValueError(f"Wrong symbol layout for {item['source']}. SHC emitted {names}")
    placed = spans(item, code, relocs, data, image)
    if game is not None:
        # The manifest records the size of P only, so a wrong P length shows in the message.
        sizes = [len(blob) for _, blob in placed]
        if code:
            sizes[0] = item['size']
        for (at, blob), size in zip(placed, sizes):
            compare(blob, game[at:at+size], at)
    whole = code + b''.join(blob for _, blob in sorted(data.items()) if not isinstance(blob, int))
    if len(code) != item['size'] or sha256(whole).hexdigest() != item['sha256']:
        raise ValueError(f"Wrong compiled size or SHA-256 for {item['source']}")
    # The P section was assembled at offset zero. A two-byte shift can change
    # the aligned PC used by MOV.L and MOVA. Conservative even for pool data.
    if pos % 4 and any(word(code, i) >> 12 == 13 or word(code, i) >> 8 == 0xc7
                       for i in range(0, len(code), 2)):
        raise ValueError('Review PC-relative pool alignment before accepting this P section.')
    if any(at % 4 for at, _ in placed[bool(code):]):
        raise ValueError('Data sections need longword alignment.')
    if not code and any(at < b and a < at + len(blob) for at, blob in placed for a, b in image.windows):
        raise ValueError(f"{item['source']} has no code, so it can't cover a code range")
    return placed


def function_progress(spans, path=ROOT / 'config/function-hints.tsv'):
    """Count hinted functions whose whole range lies inside verified C spans."""
    rows = [line.split('\t') for line in path.read_text().splitlines()[1:] if line]
    funcs = sorted((int(off, 0), int(size)) for off, size in rows)
    spans = sorted(spans)
    done = done_bytes = i = 0
    for off, size in funcs:
        while i < len(spans) and spans[i][0] + spans[i][1] <= off:
            i += 1
        # Adjacent C spans can tile one function, so walk forward until the range is covered.
        at, j = off, i
        while j < len(spans) and spans[j][0] <= at < off + size:
            at = max(at, spans[j][0] + spans[j][1])
            j += 1
        if at >= off + size:
            done += 1
            done_bytes += size
    total = sum(size for _, size in funcs)
    return dict(functions_total=len(funcs), functions_done=done,
                function_bytes_total=total, function_bytes_done=done_bytes)


def match_all(hash_only=False, names=('game', 'intro')):
    for name in names:
        if name == 'intro' and not hash_only and not (ORIG / INTRO).is_file():
            print(f'Skipped {INTRO}: it is not in orig/. Give start the CHD or GDI to import it.')
            continue
        match(hash_only, image_named(name))


def match(hash_only=False, image=None):
    image = image or image_named()
    BUILD.mkdir(exist_ok=True)
    output = BUILD / Path(image.name).name
    report = BUILD / image.report
    if not hash_only:
        output.unlink(missing_ok=True)
        report.unlink(missing_ok=True)
    game = None if hash_only else read_game(image.name) if image.name != MAIN else read_game()
    plan = units(image) if image.name != MAIN else units()
    print('Target', image.name)
    command = compiler.driver()
    print('Compiler', *command)
    for release in ('r11', 'r27'):
        if any(item.get('compiler') == release for item in plan):
            print(f'Compiler for {release} units', *compiler.driver(release))
    merged, parts, count, asm, placed = bytearray(), [], 0, 0, []
    with ThreadPoolExecutor(max_workers=os.cpu_count() or 4) as pool:
        objects = list(pool.map(
            lambda item: compiler.compile_unit(
                ROOT / item['source'], flags_for(item, image), relocs=True,
                release=item.get('compiler', 'r13')), plan))
    for item, (code, names, relocs, data) in zip(plan, objects):
        source = ROOT / item['source']
        for at, blob in validate(item, code, names, game, relocs, data, image):
            placed.append((at, blob, item['source'], sha256(source.read_bytes()).hexdigest()))
            count += len(blob)
            asm += len(blob) if source.suffix == '.s' else 0
        extra = sum(len(b) for b in data.values() if not isinstance(b, int))
        print(f"OK  {int(item['offset'], 0):#08x}  {len(code):5} bytes  {item['source']}"
              + (f'  (+{extra} data bytes)' if extra else ''))
    placed.sort()
    for (a, blob, *_), (b, *_) in zip(placed, placed[1:]):
        if a + len(blob) > b:
            raise ValueError(f'Overlapping spans at {a:#x} and {b:#x}')
    if placed and placed[-1][0] + len(placed[-1][1]) > image.size:
        raise ValueError('A span runs past the end of the image')
    if game is not None:
        for pos, blob, owner, digest in placed:
            if len(merged) < pos:
                parts.append(dict(offset=hex(len(merged)), size=pos-len(merged), owner='disc'))
                merged.extend(game[len(merged):pos])
            parts.append(dict(offset=hex(pos), size=len(blob), owner=owner, source_sha256=digest))
            merged.extend(blob)
    functions = sum(len(u['exports']) for u in plan)
    if hash_only:
        print(f'{functions} symbols, {count} bytes match recorded hashes only. No disc comparison.')
        return
    if len(merged) < image.size:
        parts.append(dict(offset=hex(len(merged)), size=image.size-len(merged), owner='disc'))
        merged.extend(game[len(merged):])
    checked(image.name, merged)
    c_units = [u for u in plan if not u['source'].endswith('.s')]
    strategies = sorted({u.get('strategy', 'speed') for u in c_units})
    releases = sorted({u.get('compiler', 'r13') for u in c_units})
    result = dict(target=image.name, sha256=sha256(merged).hexdigest(), symbols=functions,
                  compiled_bytes=count-asm, assembly_bytes=asm, disc_bytes=image.size-count, parts=parts,
                  flags={s: compiler.strategy_flags(s) for s in strategies},
                  driver_sha256={r: sha256(Path(compiler.driver(r)[-1]).read_bytes()).hexdigest()
                                 for r in releases})
    if image.hints:
        progress = function_progress([(pos, len(blob)) for pos, blob, *_ in placed], ROOT / image.hints)
        result['function_progress'] = progress
    # Write last, so an error above leaves no image without a report.
    output.write_bytes(merged)
    report.write_text(json.dumps(result, indent=2) + '\n')
    print(f'{functions} symbols, {count-asm:,} bytes from C, {asm:,} bytes from assembly, '
          f'{image.size-count:,} bytes copied from disc.')
    if image.hints:
        n, total = progress['functions_done'], progress['functions_total']
        b, btotal = progress['function_bytes_done'], progress['function_bytes_total']
        print(f'Hinted functions fully in source: {n:,} of {total:,} ({100*n/total:.2f}%), '
              f'{b:,} of {btotal:,} function bytes ({100*b/btotal:.2f}%).')
    print(f'Hybrid image verified. See build/{image.report}.')


def read_bindings(game, offset, size, code, relocs, data, fixed=None):
    """Read imports and section addresses from the disc. Start at P, if there is code, and follow
    fixups into each data section once its address is known. fixed holds given addresses."""
    start = {'P': BASE + offset} if code else {}
    imports, sections = {}, {**(fixed or {}), **start}
    blobs = dict(data, P=code)
    done, progress = set(), True
    while progress:
        progress = False
        for where, off, name in relocs:
            if (where, off) in done or where not in sections:
                continue
            at = sections[where] - BASE + off
            if (where == 'P' and off + 4 > size) or at % 4 or not 0 <= at <= len(game) - 4:
                raise ValueError(f'Fixup for {name} falls outside the range or is misaligned.')
            value = (longword(game, at) - longword(blobs[where], off)) & 0xffffffff
            table, key = (sections, name[1:]) if name.startswith('$') else (imports, name)
            if table.setdefault(key, value) != value:
                raise ValueError(f'The disc binds {name} to two addresses.')
            done.add((where, off))
            progress = True
    if set(sections) - {'P'} != set(data) or len(done) != len(relocs):
        raise ValueError('Every data section needs a fixup that places it, or --section NAME=ADDRESS.')
    if sections.pop('P', None) != start.get('P'):
        raise ValueError('The disc binds $P to two addresses.')
    return ({k: f'{v:#010x}' for k, v in imports.items()},
            {k: f'{v:#010x}' for k, v in sections.items()})


def probe(source, offset, size, strategy, release='r13', fixed=None, image=None):
    image = image or image_named()
    game = read_game(image.name)
    flags = flags_for(dict(strategy=strategy), image)
    code, names, relocs, data = compiler.compile_unit(source, flags, relocs=True, release=release)
    print(f'SHC emitted {len(code)} bytes. Exports {names}'
          + ''.join(f', section {n} {d if isinstance(d, int) else len(d)} bytes'
                    for n, d in sorted(data.items())))
    print('SHA-256', sha256(code + b''.join(d for _, d in sorted(data.items())
                                            if not isinstance(d, int))).hexdigest())
    if offset is not None:
        size = len(code) if size is None else size
        if offset % 2 or offset < 0 or size < bool(code) or size % 2 or offset + size > len(game):
            raise ValueError('Choose an even offset and a positive even size within the image.')
        imports, sections = read_bindings(game, offset, size, code, relocs, data, fixed)
        own = dict(sections, P=f'{BASE + offset:#010x}') if code else sections
        if not code and (size or offset != min(int(a, 16) - BASE for n, a in sections.items() if n[0] != 'B')):
            raise ValueError('Without code, give the offset of the first data section and no size.')
        part = [(off, name) for where, off, name in relocs if where == 'P']
        compare(link(code, part, {n: imports[n] for _, n in part if n in imports}, own),
                game[offset:offset+size], offset)
        for name, blob in sorted(data.items()):
            at = int(sections[name], 16) - BASE
            if isinstance(blob, int):
                if at < len(game) or at % 4:
                    raise ValueError('Section B must sit after the image, longword aligned.')
                continue
            if not 0 <= at <= len(game) - len(blob) or at % 4:
                raise ValueError(f'Section {name} would sit outside the image or misaligned.')
            part = [(off, n) for where, off, n in relocs if where == name]
            compare(link(blob, part, {n: imports[n] for _, n in part if n in imports}, own),
                    game[at:at+len(blob)], at)
        if imports:
            print('Imports read from the disc', json.dumps(imports, sort_keys=True))
        if sections:
            print('Sections read from the disc', json.dumps(sections, sort_keys=True))
        print(f'Exact byte match at {offset:#x}. Check boundaries and callers before promotion.')
    else:
        if size is not None:
            raise ValueError('Pass an offset before size.')
        if relocs or data:
            raise ValueError('A search needs a relocation-free unit. Supply an offset and size.')
        hits = []
        for start, end in image.windows:
            at = game.find(code, start, end)
            while at >= 0:
                if at % 2 == 0:
                    hits.append(hex(at))
                at = game.find(code, at+1, end)
        if not hits:
            raise ValueError('No exact hit. Supply an offset and size to see differences.')
        print(f'{len(hits)} possible placements (first 20 shown)', *hits[:20])
