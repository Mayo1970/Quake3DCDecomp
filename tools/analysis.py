"""Explore the main image using file offsets. Check function boundaries separately."""
from __future__ import annotations

import csv
import json
import re
import struct

from .disc import BUILD, ROOT

BASE = 0x8c010000
# Working windows include data pools, jump tables, padding and SDK code.
WINDOWS = [(0, 0xd335a), (0x108340, 0x13da60)]


def word(data, off):
    return struct.unpack_from('<H', data, off)[0]


def longword(data, off):
    return struct.unpack_from('<I', data, off)[0]


def signed(value, bits):
    sign = 1 << (bits - 1)
    return (value ^ sign) - sign


def pool(pc, op):
    return ((pc + 4) & ~3) + (op & 255) * 4


def strings(game):
    return {m.start(): m[0].decode('ascii') for m in re.finditer(rb'[ -~]{5,}(?=\x00)', game)}


def code_offset(offset):
    return offset % 2 == 0 and any(a <= offset < b for a, b in WINDOWS)


def analyze(game):
    """Join aligned in-image pointers to literal loads and strings at exact addresses."""
    labels = strings(game)
    pointers = {i * 4: p - BASE for i, (p,) in enumerate(struct.iter_unpack('<I', game))
                if BASE <= p < BASE + len(game)}
    loads = {}
    for low, high in WINDOWS:
        for pos in range(low, high, 2):
            op = word(game, pos)
            if op >> 12 == 13:
                loads.setdefault(pool(pos, op), []).append(pos)
    refs = {}
    with (BUILD / 'pointers.tsv').open('w', newline='') as f:
        w = csv.writer(f, delimiter='\t', lineterminator='\n')
        w.writerow(['slot', 'destination', 'possible_mov_l', 'string'])
        for slot, target in pointers.items():
            refs.setdefault(target, []).append(slot)
            uses = ','.join(map(hex, loads.get(slot, [])))
            w.writerow([hex(slot), hex(target), uses, labels.get(target, '')])
    with (BUILD / 'strings.tsv').open('w', newline='') as f:
        w = csv.writer(f, delimiter='\t', lineterminator='\n')
        w.writerow(['offset', 'address', 'pointer_slots', 'text'])
        for pos, label in labels.items():
            w.writerow([hex(pos), hex(BASE + pos), ','.join(map(hex, refs.get(pos, []))), label])
    counts = dict(strings=len(labels), referenced_strings=len(labels.keys() & refs.keys()),
                  pointer_slots=len(pointers), mov_l_slots=len(pointers.keys() & loads.keys()))
    (BUILD / 'analysis.json').write_text(json.dumps(counts, indent=2) + '\n')
    print(f'{counts["referenced_strings"]:,} ASCII strings with possible pointers. '
          'See build/strings.tsv and build/pointers.tsv.')


def reference(game, repo):
    """Find shared whole strings. Don't compile, copy or execute a reference tree."""
    BUILD.mkdir(exist_ok=True)
    code = repo / 'code'
    if not (code / 'game/q_shared.c').is_file():
        raise ValueError('Pass the root of a local id-Software/Quake-III-Arena checkout.')
    index = {}
    for path in sorted(code.rglob('*.c')):
        for line_no, line in enumerate(path.read_bytes().splitlines(), 1):
            for literal in re.findall(rb'"([^"\\]{8,})"', line):
                index.setdefault(literal, set()).add((path.relative_to(repo).as_posix(), line_no))
    hits = 0
    paths = set()
    with (BUILD / 'reference.tsv').open('w', newline='') as f:
        w = csv.writer(f, delimiter='\t', lineterminator='\n')
        w.writerow(['offset', 'path', 'line', 'occurrences_in_source'])
        for pos, text in strings(game).items():
            matches = index.get(text.encode('ascii'), ())
            if matches:
                hits += 1
            for path, line in sorted(matches):
                paths.add(path)
                w.writerow([hex(pos), path, line, len(matches)])
    print(f'{hits} matching string offsets across {len(paths)} source files. '
          'See build/reference.tsv. Treat names as leads.')


def next_task(units):
    tasks = json.loads((ROOT / 'config/queue.json').read_text())
    for task in tasks:
        pos = int(task['offset'], 0)
        if not any(int(u['offset'], 0) <= pos and
                   pos + task['size'] <= int(u['offset'], 0) + u['size'] for u in units):
            print(f"Next candidate {task['name']} at {pos:#x} ({task['size']} bytes).")
            print(task['hint'])
            print(f"python3 q3.py asm {pos:#x} {task['size']}")
            return
    print('Queue cleared. Use build/pointers.tsv and config/sdk-hints.tsv for new leads.')


def decode(game, pc):
    """Common SH-4 integer instructions for the first tasks. Unknown words stay visible."""
    op = word(game, pc)
    n, m, lo, top, imm = (op >> 8) & 15, (op >> 4) & 15, op & 15, op >> 12, op & 255
    fixed = {9: 'nop', 11: 'rts', 0x4f22: 'sts.l pr,@-r15', 0x4f26: 'lds.l @r15+,pr'}
    if op in fixed:
        return fixed[op]
    if top == 4 and imm in (0x0b, 0x2b):
        return ('jsr' if imm == 11 else 'jmp') + f' @r{n}'
    if top in (7, 14):
        return ('add' if top == 7 else 'mov') + f' #{signed(imm, 8)},r{n}'
    if top == 13:
        slot = pool(pc, op)
        if slot + 4 <= len(game):
            return f'mov.l {slot:#x},r{n}  ! [{slot:#x}] = {longword(game, slot):#x}'
    if top == 9:
        slot = pc + 4 + imm * 2
        if slot + 2 <= len(game):
            return f'mov.w {slot:#x},r{n}  ! {signed(word(game, slot), 16)}'
    if top == 8 and n in (9, 11, 13, 15):
        mnemonic = {9: 'bt', 11: 'bf', 13: 'bt/s', 15: 'bf/s'}[n]
        return f'{mnemonic} {pc+4+2*signed(imm, 8):#x}'
    if top in (10, 11):
        return ('bra' if top == 10 else 'bsr') + f' {pc+4+2*signed(op & 4095, 12):#x}'
    if top == 6:
        if lo in (0, 1, 2, 4, 5, 6):
            return f"mov.{'bwl'[lo % 4]} @r{m}{'+' if lo > 3 else ''},r{n}"
        if lo == 3:
            return f'mov r{m},r{n}'
        name = 'not swap.b swap.w negc neg extu.b extu.w exts.b exts.w'.split()[lo - 7]
        return f'{name} r{m},r{n}'
    if top == 2 and lo in (0, 1, 2, 4, 5, 6):
        return f"mov.{'bwl'[lo % 4]} r{m},@{'-' if lo > 3 else ''}r{n}"
    if top == 2 and 8 <= lo <= 11:
        return ['tst', 'and', 'xor', 'or'][lo-8] + f' r{m},r{n}'
    if top == 3:
        name = {0: 'cmp/eq', 2: 'cmp/hs', 3: 'cmp/ge', 6: 'cmp/hi', 7: 'cmp/gt',
                8: 'sub', 12: 'add'}.get(lo)
        if name:
            return f'{name} r{m},r{n}'
    return f'.word {op:#06x}'


def listing(game, offset, size):
    if offset < 0 or offset % 2 or size <= 0 or size % 2 or offset + size > len(game):
        raise ValueError('Choose an even file offset and a positive even size within the image.')
    for pos in range(offset, offset + size, 2):
        print(f'{pos:06x}  {BASE+pos:08x}  {word(game, pos):04x}  {decode(game, pos)}')
