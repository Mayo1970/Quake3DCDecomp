"""Usage: SRC [STRATEGY [RELEASE]]. Compile SRC and locate each function in the disc, fixup slots masked.
Prints exact hits, else the offset with the most equal words around the longest 16-byte anchor."""
import sys
sys.path.insert(0, '.')
from pathlib import Path
from tools import compiler
from tools.matching import read_game

game = read_game()
strategy = sys.argv[2] if len(sys.argv) > 2 else 'size'
release = sys.argv[3] if len(sys.argv) > 3 else 'r13'
code, names, relocs, data = compiler.compile_unit(Path(sys.argv[1]), compiler.strategy_flags(strategy),
                                                  relocs=True, release=release)
mask = bytearray(len(code))
for where, off, _ in relocs:
    if where == 'P':
        mask[off:off+4] = b'\1\1\1\1'
funcs = sorted((off, n) for n, off in names.items() if isinstance(off, int))
print(f'{len(code)} bytes, {strategy}')


def hits(lo, hi):
    """Offsets where code[lo:hi] equals the disc outside masked bytes."""
    keys = [i for i in range(lo, hi) if not mask[i]]
    if not keys:
        return []
    # Anchor on the first unmasked run, then verify the rest.
    run = keys[0]
    end = run
    while end < hi and not mask[end] and end - run < 16:
        end += 1
    out, at = [], game.find(code[run:end])
    while at >= 0:
        base = at - (run - lo)
        if base % 2 == 0 and base >= 0 and all(game[base + i - lo] == code[i] for i in keys):
            out.append(base)
        at = game.find(code[run:end], at + 1)
    return out


def best(lo, hi):
    """Disc offset with the most equal 16-bit words for code[lo:hi]."""
    top = (0, -1)
    for a in range(lo, max(lo + 1, hi - 16), 8):
        piece = code[a:a+16]
        if any(mask[a:a+16]):
            continue
        at = game.find(piece)
        while at >= 0:
            base = at - (a - lo)
            if base >= 0:
                same = sum(game[base+i-lo:base+i-lo+2] == code[i:i+2] or mask[i]
                           for i in range(lo, hi, 2))
                top = max(top, (same, base))
            at = game.find(piece, at + 1)
    return top


whole = hits(0, len(code))
if whole:
    print('WHOLE', ' '.join(hex(h) for h in whole))
for k, (lo, name) in enumerate(funcs):
    hi = funcs[k+1][0] if k + 1 < len(funcs) else len(code)
    h = hits(lo, hi)
    if h:
        print(f'{name:32} {lo:5} {hi-lo:5} exact', ' '.join(hex(x) for x in h[:5]), '...' if len(h) > 5 else '')
    else:
        same, base = best(lo, hi)
        print(f'{name:32} {lo:5} {hi-lo:5} best {same}/{(hi-lo)//2}',
              hex(base) if base >= 0 else '-')
