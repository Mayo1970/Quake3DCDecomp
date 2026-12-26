"""Give each address one name after a promotion: real names replace fn_/g_ placeholders
in config/units.json and in the sources that use them. Reports clashes of two real names."""
import collections
import json
import re
import sys
sys.path.insert(0, '.')
from pathlib import Path
from tools.analysis import BASE

path = Path('config/units.json')
units = json.loads(path.read_text())
names, exported = collections.defaultdict(set), collections.defaultdict(set)
for i, u in enumerate(units):
    for n, off in u['exports'].items():
        at = int(u['sections'][off.split('+')[0]], 16) + int(off.split('+')[1], 16) if isinstance(off, str) else BASE + int(u['offset'], 0) + off
        names[at].add(n)
        exported[at].add(n)
    for n, at in u.get('imports', {}).items():
        names[int(at, 16)].add(n[1:])
rename, clash = {}, 0
for at, found in sorted(names.items()):
    if len(found) < 2 or found == exported[at]:
        continue
    weak = {n for n in found if re.fullmatch(r'(fn|g|lbl|dat)_[0-9a-f]{8}', n, re.I)}
    best = sorted((exported[at] & found) - weak) or sorted(found - weak) or sorted(exported[at]) or sorted(found)
    if len(found - weak) > 1:
        print('CLASH', hex(at), sorted(found), '->', best[0])
        clash += 1
        if '--force' not in sys.argv:
            continue
    rename.update({n: best[0] for n in found - {best[0]} - (exported[at] if len(exported[at]) > 1 else set())})
for u in units:
    used = {n for n in [*u['exports'], *(k[1:] for k in u.get('imports', {}))] if n in rename}
    if not used:
        continue
    src = Path(u['source'])
    text = src.read_bytes().decode()
    for n in used:
        if re.search(rf'\b{rename[n]}\b', text):
            print('CHECK', src, 'already uses', rename[n], 'for', n)
        text = re.sub(rf'\b{n}\b', rename[n], text)
    src.write_bytes(text.encode())
    u['exports'] = {rename.get(n, n): v for n, v in u['exports'].items()}
    if 'imports' in u:
        u['imports'] = dict(sorted(('_' + rename.get(k[1:], k[1:]), v) for k, v in u['imports'].items()))
path.write_text(json.dumps(units, indent=2) + '\n')
print(len(rename), 'renamed,', clash, 'clashes')
