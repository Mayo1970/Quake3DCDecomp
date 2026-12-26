"""List MOV.L pool loads and BSR instructions that reach the given file offsets."""
import sys
sys.path.insert(0, '.')
from tools.analysis import WINDOWS, word, longword, pool, BASE
game = open('orig/QUAKE3/Q3_USA.BIN', 'rb').read()
want = {int(a, 0) for a in sys.argv[1:]}
for lo, hi in WINDOWS:
    for pos in range(lo, hi, 2):
        op = word(game, pos)
        if op >> 12 == 13:
            s = pool(pos, op)
            if s + 4 <= len(game) and longword(game, s) - BASE in want:
                print(f'{longword(game, s) - BASE:#x} mov.l at {pos:#x}')
        elif op >> 12 == 11:
            d = op & 0xfff
            d = d - 0x1000 if d & 0x800 else d
            if pos + 4 + 2 * d in want:
                print(f'{pos + 4 + 2 * d:#x} bsr at {pos:#x}')
