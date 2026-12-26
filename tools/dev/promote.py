"""Usage: SRC OFFSET SIZE SHA EXPORTS [IMPORTS [SECTIONS]] as JSON. Insert a unit into config/units.json and tools/handoff.py in offset order."""
import json, sys, re
from pathlib import Path
src, off, size, sha = sys.argv[1], sys.argv[2], int(sys.argv[3], 0), sys.argv[4]
exports = json.loads(sys.argv[5])
imports = json.loads(sys.argv[6]) if len(sys.argv) > 6 else {}
sections = json.loads(sys.argv[7]) if len(sys.argv) > 7 else {}
p = Path('config/units.json')
units = json.loads(p.read_text())
units = [u for u in units if u['source'] != src]
item = dict(source=src, offset=hex(int(off, 0)), size=size, exports=exports, sha256=sha)
if imports:
    item['imports'] = imports
if sections:
    item['sections'] = sections
units.append(item)
units.sort(key=lambda u: int(u['offset'], 0))
p.write_text(json.dumps(units, indent=2) + '\n')
h = Path('tools/handoff.py')
t = h.read_text()
if f"'{src}'" not in t:
    t = t.replace("\n]\n", f"\n    '{src}',\n]\n", 1)
    h.write_text(t)
