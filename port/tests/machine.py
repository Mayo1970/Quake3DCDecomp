"""The SH-4 interpreter with TAS.B and the double-precision instructions, which the game's float printing uses."""
import math
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent / 'sh4'))
import sh4  # noqa: E402

PR = 0x80000
ARITHMETIC = {'fadd', 'fsub', 'fmul', 'fdiv', 'fcmp/eq', 'fcmp/gt', 'fneg', 'fabs', 'float', 'ftrc', 'fsqrt'}


class Machine(sh4.Machine):
    def do_tas_b(self, operand):
        address = self.r[self.number(operand)]
        byte = self.load(address, 1)
        self.t = int(byte == 0)
        self.store(address, byte | 0x80, 1)

    def double(self, register):
        n = self.number(register)
        return struct.unpack('>d', struct.pack('>II', self.front[n], self.front[n + 1]))[0]

    def set_double(self, register, value):
        n = self.number(register)
        self.front[n], self.front[n + 1] = struct.unpack('>II', struct.pack('>d', value))

    def do_fcnvsd(self, _, target):
        self.set_double(target, struct.unpack('>f', struct.pack('>I', self.fpul))[0])

    def do_fcnvds(self, source, _):
        self.fpul = struct.unpack('>I', struct.pack('>f', self.double(source)))[0]

    def step(self, pc):
        """With FPSCR.PR set, the arithmetic is on doubles; objdump still prints FRn. Python rounds to nearest."""
        name, operands = self.image.instruction(pc)
        if not self.mode & PR or name not in ARITHMETIC:
            return super().step(pc)
        if name in ('fadd', 'fsub', 'fmul', 'fdiv'):
            a, b = self.double(operands[1]), self.double(operands[0])
            self.set_double(operands[1], a + b if name == 'fadd' else a - b if name == 'fsub' else
                            a * b if name == 'fmul' else a / b)
        elif name in ('fcmp/eq', 'fcmp/gt'):
            a, b = self.double(operands[1]), self.double(operands[0])
            self.t = int(a == b if name == 'fcmp/eq' else a > b)
        elif name in ('fneg', 'fabs'):
            value = self.double(operands[0])
            self.set_double(operands[0], -value if name == 'fneg' else abs(value))
        elif name == 'float':
            self.set_double(operands[1], float(self.fpul - (1 << 32) if self.fpul >> 31 else self.fpul))
        elif name == 'ftrc':
            self.fpul = math.trunc(self.double(operands[0])) & 0xffffffff
        else:
            raise sh4.Unmodeled(f'{pc:#x}: {name} on doubles')
        return None
