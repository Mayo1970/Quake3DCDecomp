"""List call targets as function starts, then report pool-free leaves."""
import struct, sys, json
sys.path.insert(0, '.')
from tools.analysis import WINDOWS, word, longword, pool, BASE
game = open('orig/QUAKE3/Q3_USA.BIN', 'rb').read()
lo, hi = WINDOWS[0]
starts = {}
for pos in range(lo, hi, 2):
    op = word(game, pos)
    if op >> 12 == 13:
        slot = pool(pos, op)
        if slot + 4 <= len(game):
            v = longword(game, slot) - BASE
            if lo <= v < hi and v % 2 == 0:
                # Only count if a jsr follows within a few instructions using that reg.
                n = (op >> 8) & 15
                for k in range(1, 12):
                    q = pos + 2 * k
                    if q < hi and word(game, q) == (0x400b | (n << 8)):
                        starts.setdefault(v, set()).add(pos)
                        break
    if op >> 12 == 11:
        d = op & 0xfff
        d = d - 0x1000 if d & 0x800 else d
        starts.setdefault(pos + 4 + 2 * d, set()).add(pos)
ss = sorted(starts)
known = {int(u['offset'], 0) for u in json.load(open('config/units.json'))}
out = []
for i, s in enumerate(ss[:-1]):
    e = ss[i + 1]
    if e - s > 400:
        continue
    # end = last rts + delay slot before e
    end = None
    bad = False
    for p in range(s, e, 2):
        op = word(game, p)
        if op == 0x000b:
            end = p + 4
            break
        top = op >> 12
        if top in (13, 9, 11) or op >> 8 == 0xc7 or (top == 4 and (op & 0xff) in (0x0b, 0x2b)) \
                or (top == 0 and (op & 0xff) in (0x03, 0x23)) or op >> 8 in (0xc0, 0xc1, 0xc2, 0xc4, 0xc5, 0xc6):
            bad = True
            break
        if top == 0xf:
            bad = True  # floating point; keep aside
            break
    if bad or end is None:
        continue
    # rest until e must be padding (nop or zeros) -> leaf owns whole span
    tail = game[end:e]
    if all(word(game, p) in (0x0009, 0) for p in range(end, e, 2)):
        out.append((s, end - s, len(starts[s])))
for s, n, c in out:
    print(f'{s:#08x} {n:4} callers={c}{" DONE" if s in known else ""}')
print(len(ss), 'starts', len(out), 'leaves')
