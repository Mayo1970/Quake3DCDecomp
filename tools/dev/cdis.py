"""Compile a C file with the matching flags and write its P section to build/out.bin."""
import sys
sys.path.insert(0, '.')
from pathlib import Path
from tools import compiler
flags = list(compiler.FLAGS)
code, names, relocs, data = compiler.compile_unit(Path(sys.argv[1]), flags, relocs=True)
Path('build/out.bin').write_bytes(code)
print(len(code), names, relocs, {k: v if isinstance(v, int) else len(v) for k, v in data.items()})
