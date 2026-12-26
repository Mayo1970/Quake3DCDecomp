"""Compile a C file with the matching flags and dump every SYSROF record as hex."""
import sys, os, shutil, subprocess, tempfile
sys.path.insert(0, '.')
from pathlib import Path
from tools import compiler
from tools.disc import BUILD
command = compiler.driver()
with tempfile.TemporaryDirectory(dir=BUILD) as tmp:
    work = Path(tmp)
    shutil.copyfile(sys.argv[1], work / 'unit.c')
    folder = Path(command[-1]).parent
    env = dict(os.environ, SHC_LIB=os.path.relpath(folder, work), SHC_TMP='.', SHC_INC='.')
    r = subprocess.run([*command, *compiler.FLAGS, 'unit.c'], cwd=work, env=env,
                       stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    print(r.stdout.decode(errors='replace'))
    data = (work / 'unit.obj').read_bytes()
    pos = 0
    while pos < len(data):
        kind, length = data[pos], data[pos + 1]
        print(f'{kind:02x} len={length:3} {data[pos+2:pos+length-1].hex(" ")}')
        pos += length
