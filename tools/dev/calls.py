"""Functions whose pool lies inside them; allows calls and globals but no string literals or BSR."""
import sys, json
sys.path.insert(0, '.')
from tools.analysis import WINDOWS, word, longword, pool, BASE
import csv
strs = {int(r["offset"], 16) for r in csv.DictReader(open("build/strings.tsv"), delimiter="\t")}
game = open('orig/QUAKE3/Q3_USA.BIN', 'rb').read()
lo, hi = WINDOWS[0]
starts = set()
for pos in range(lo, hi, 2):
    op = word(game, pos)
    if op >> 12 == 13:
        slot = pool(pos, op)
        if slot + 4 <= len(game):
            v = longword(game, slot) - BASE
            n = (op >> 8) & 15
            if lo <= v < hi and v % 2 == 0 and any(
                    word(game, pos + 2 * k) == (0x400b | (n << 8)) for k in range(1, 12)):
                starts.add(v)
    if op >> 12 == 11:
        d = op & 0xfff
        d = d - 0x1000 if d & 0x800 else d
        starts.add(pos + 4 + 2 * d)
ss = sorted(starts)
done = [(int(u['offset'], 0), int(u['offset'], 0) + u['size']) for u in json.load(open('config/units.json'))]
for i, s in enumerate(ss[:-1]):
    e = ss[i + 1]
    if e - s > 600 or any(a <= s < b for a, b in done):
        continue
    end, bad, pools, fp = None, False, set(), False
    p = s
    while p < e:
        if p in pools:
            p += 2
            continue
        op = word(game, p)
        top = op >> 12
        if op == 0x000b:
            end = p + 4
            break
        if top == 13:
            slot = pool(p, op)
            v = longword(game, slot)
            if not (s < slot < e) or (BASE <= v < BASE + len(game) and (v - BASE) in strs):
                bad = True; break
            pools.update((slot, slot + 2))
        elif top == 9:
            slot = p + 4 + (op & 255) * 2
            if not (s < slot < e):
                bad = True; break
            pools.add(slot)
        elif top == 11 or op >> 8 == 0xc7 or (top == 4 and (op & 0xff) == 0x2b) \
                or (top == 0 and (op & 0xff) in (0x03, 0x23)) or op >> 8 in (0xc0, 0xc1, 0xc2, 0xc4, 0xc5, 0xc6):
            bad = True; break
        if top == 15:
            fp = True
        p += 2
    if bad or end is None:
        continue
    # Remaining bytes must be padding or pool slots referenced above.
    rest = [q for q in range(end, e, 2) if q not in pools and word(game, q) not in (0x0009, 0)]
    if rest:
        continue
    tail = max([end] + [q + 2 for q in pools])
    print(f'{s:#08x} {tail - s:4} {"fp" if fp else ""} {"pool" if pools else ""}')
