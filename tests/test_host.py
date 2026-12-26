"""Optional C89 checks on a host with cc. No game or console tools required."""
import os
from pathlib import Path
import shutil
import json
import re
import subprocess
import tempfile
import unittest

from tools.disc import ROOT


# Runtime routines that the host C library already defines.
LIBC = {'strcat', 'strncat', 'strlen', 'strncpy', 'strcpy', 'strcmp', 'strncmp', 'memcpy',
        'memmove', 'memset', 'sprintf', 'strchr', 'strrchr', 'strstr', 'qsort', 'abs', 'atoi', 'atof', 'sscanf', 'sin', 'cos', 'ceil', 'vsprintf'}

# Units that would replace the host C library's heap, float math or formatted I/O, or declare main.
HOST_SKIP = {'src/sdk/shinobi/syMalloc.c', 'src/sdk/shinobi/syStart.c',
             'src/sdk/runtime/sin.c', 'src/sdk/runtime/cos.c', 'src/sdk/runtime/ceil.c',
             'src/sdk/runtime/sprintf.c', 'src/sdk/runtime/sscanf.c', 'src/sdk/runtime/vsprintf.c',
             'src/sdk/runtime/atoi.c', 'src/sdk/runtime/atof.c',
             'src/sdk/runtime/fn_8c0c61f4.c', 'src/dc/dc_main.c'}


# The macros replace SHC intrinsics of <machine.h>.
FLAGS = ['-std=c89', '-pedantic', '-Wall', '-Wextra', '-Werror', '-Wno-type-limits', '-Wno-unknown-pragmas',
         '-Wno-return-type', '-Wno-unused-label',
         '-D_builtin_strcmp=__builtin_strcmp', '-D_builtin_strcpy=__builtin_strcpy',
         '-D_builtin_sqrtf=__builtin_sqrtf', '-D_builtin_fabsf=__builtin_fabsf',
         '-D_builtin_get_imask()=0', '-D_builtin_set_imask(m)=((void)(m))',
         '-D_builtin_get_cr()=0', '-D_builtin_set_cr(m)=((void)(m))',
         '-D_builtin_get_vbr()=((void *)0)',
         # TAS.B sets T when the byte was 0, then sets bit 7 whatever it held.
         '-D_builtin_tas(p)=(*(p) ? (*(p) |= (char)-128, 0) : (*(p) = (char)-128, 1))',
         # New warnings in GCC 14 and 15; the third flag lets older Clang accept the first two.
         '-Wno-return-mismatch', '-Wno-unterminated-string-initialization',
         '-Wno-unknown-warning-option',
         # SDK units keep volatile hardware reads and string probes.
         '-Wno-unused-but-set-variable', '-Wno-unused-value']


def sources(name):
    """The C sources of one manifest."""
    units = json.loads((ROOT / f'config/{name}.json').read_text())
    return {u['source'] for u in units if u['source'].endswith('.c')}


class HostTests(unittest.TestCase):
    @unittest.skipUnless(shutil.which('cc'), 'optional host C compiler unavailable')
    def test_character_and_comparison_behavior(self):
        with tempfile.TemporaryDirectory() as tmp:
            exe = Path(tmp) / ('test.exe' if os.name == 'nt' else 'test')
            # Bound game symbols get inert host storage unless semantics.c supplies one.
            tests = (ROOT / 'tests/semantics.c').read_text()
            units = json.loads((ROOT / 'config/units.json').read_text())
            names = sorted({n[1:] for u in units for n in u.get('imports', {})}
                           - {n for u in units if not u['source'].endswith('.s')
                              and u['source'] not in HOST_SKIP for n in u['exports']}
                           - set(re.findall(r'\w+', tests)) - LIBC - {'main'})
            stub = Path(tmp) / 'standins.c'
            stub.write_text(''.join(f'char {n}[64];\n' for n in names) or 'typedef int empty;\n')
            subprocess.run(['cc', *FLAGS, 'tests/semantics.c', *sorted(sources('units') - HOST_SKIP),
                            str(stub), '-o', str(exe), '-lm'], check=True, cwd=ROOT)
            subprocess.run([exe], check=True)

    @unittest.skipUnless(shutil.which('cc'), 'optional host C compiler unavailable')
    def test_intro_sources_follow_c89(self):
        # INTRO.BIN repeats names of the game, so its sources get no link. mwsfd.c keeps an original memset bug
        # and sfh_main.c has char bit fields.
        only = sorted(sources('intro-units') - sources('units'))
        subprocess.run(['cc', *FLAGS, '-Wno-main', '-Wno-memset-transposed-args', '-Wno-pedantic', '-fno-builtin-vsprintf',
                        '-fsyntax-only', *only], check=True, cwd=ROOT)
