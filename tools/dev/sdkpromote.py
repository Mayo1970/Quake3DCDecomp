"""Usage: SRC [STRATEGY] [OFFSET|-] [RELEASE] [NAME=ADDRESS...]. Probe SRC where it matches (found by tools/dev/find.py logic
when OFFSET is left out or -) and promote it with that strategy when the probe reports an exact match."""
import contextlib
import io
import json
import re
import subprocess
import sys
sys.path.insert(0, '.')
from pathlib import Path
from tools import compiler, matching

src = sys.argv[1]
strategy = sys.argv[2] if len(sys.argv) > 2 else 'size'
release = sys.argv[4] if len(sys.argv) > 4 else 'r13'
if src.endswith('.s'):
    strategy, release = 'speed', 'r13'  # The manifest refuses these keys on assembly units.
code, names, relocs, data = compiler.compile_unit(Path(src), compiler.strategy_flags(strategy), relocs=True,
                                                  release=release)
if len(sys.argv) > 3 and sys.argv[3] != '-':
    offset = int(sys.argv[3], 0)
else:
    found = subprocess.run([sys.executable, 'tools/dev/find.py', src, strategy, release],
                           capture_output=True, text=True, check=True).stdout
    whole = re.search(r'^WHOLE (\S+)$', found, re.M)
    if not whole:
        sys.exit(found + 'No whole match.')
    offset = int(whole.group(1), 16)
out = io.StringIO()
with contextlib.redirect_stdout(out):
    matching.probe(Path(src), offset, len(code), strategy, release,
                   {n: int(a, 16) for n, a in (s.split('=') for s in sys.argv[5:])})
text = out.getvalue()
print(text, end='')
if 'Exact byte match' not in text:
    sys.exit('Not promoted.')
sha = re.search(r'SHA-256 (\w+)', text).group(1)
imports = re.search(r'Imports read from the disc (\{.*\})', text)
sections = re.search(r'Sections read from the disc (\{.*\})', text)
exports = {n: v for n, v in names.items()}
args = [sys.executable, 'tools/dev/promote.py', src, hex(offset), str(len(code)), sha, json.dumps(exports),
        imports.group(1) if imports else '{}', sections.group(1) if sections else '{}']
subprocess.run(args, check=True)
if strategy != 'speed' or release != 'r13':
    p = Path('config/units.json')
    units = json.loads(p.read_text())
    for u in units:
        if u['source'] == src:
            if strategy != 'speed':
                u['strategy'] = strategy
            if release != 'r13':
                u['compiler'] = release
    p.write_text(json.dumps(units, indent=2) + '\n')
print('Promoted', src, hex(offset), len(code))
