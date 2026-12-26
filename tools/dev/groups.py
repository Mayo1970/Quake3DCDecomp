"""Split the code window into pool-terminated groups: candidate 4-aligned units."""
import sys, csv, json
sys.path.insert(0, '.')
from tools.analysis import WINDOWS, word, longword, pool, BASE
game = open('orig/QUAKE3/Q3_USA.BIN', 'rb').read()
strs = {int(r['offset'], 16) for r in csv.DictReader(open('build/strings.tsv'), delimiter='\t')}
lo, hi = WINDOWS[0]
slots = {}
for pos in range(lo, hi, 2):
    op = word(game, pos)
    if op >> 12 == 13:
        s = pool(pos, op)
        slots.setdefault(s, []).append(pos)
        slots.setdefault(s + 2, []).append(pos)
    elif op >> 12 == 9:
        s = pos + 4 + (op & 255) * 2
        slots.setdefault(s, []).append(pos)
done = [(int(u['offset'], 0), int(u['offset'], 0) + u['size']) for u in json.load(open('config/units.json'))]
# pool runs: consecutive slot words (allow 2-byte zero pad before)
runs, p = [], lo
keys = sorted(k for k in slots if lo <= k < hi)
cur = None
for k in keys:
    if cur and k <= cur[1] + 2:
        cur[1] = max(cur[1], k + 2)
    else:
        if cur:
            runs.append(cur)
        cur = [k, k + 2]
runs.append(cur)
prev = lo
for a, b in runs:
    start = prev
    while start < a and word(game, start) in (0, 9):
        start += 2
    size = b - start
    users = [u for s in range(a, b, 2) for u in slots.get(s, [])]
    if users and min(users) >= start and size > 0:
        vals = [longword(game, s) for s in range(a, b, 2) if (s - a) % 4 == 0 and s + 4 <= b]
        nstr = sum(1 for v in vals if BASE <= v < BASE + len(game) and v - BASE in strs)
        fp = any(word(game, q) >> 12 == 15 for q in range(start, a, 2))
        nfun = sum(1 for q in range(start, a, 2) if word(game, q) == 0x000b)
        out = 0
        for q in range(start, a, 2):
            op = word(game, q)
            if op >> 12 == 11:
                d = op & 0xfff
                d = d - 0x1000 if d & 0x800 else d
                if not start <= q + 4 + 2 * d < b:
                    out += 1
        if start % 4 == 0 and not any(x < b and start < y for x, y in done):
            print(f'{start:#08x} {size:5} rts={nfun:2} strings={nstr} bsr_out={out} {"fp" if fp else ""}')
    prev = b
