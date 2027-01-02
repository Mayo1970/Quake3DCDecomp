"""Run the game's math functions in the SH-4 interpreter and compare them with the same formulas in Python.
In the q3-gccport container: python3 port/tests/test_math.py [ELF]"""
import math
import random
import struct
import sys
from pathlib import Path

sys.dont_write_bytecode = True
HERE = Path(__file__).resolve().parent
sys.path[:0] = [str(HERE.parent / 'tools'), str(HERE)]
import build  # noqa: E402
from machine import Machine, sh4  # noqa: E402

STACK, A, B, C, D = 0x8cfff000, 0x8ce00000, 0x8ce01000, 0x8ce02000, 0x8ce03000
BANKS = 0x300000
# Offsets in trGlobals_t (src/renderer/tr_main.c) and in its orientationr_t.
VIEW, FRUSTUM, FACING, AXIS, MATRIX = 1324, 1324 + 384, 1828, 12, 60
FLIP = [0, 0, -1, 0, -1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1]


class Program(Machine):
    """Memory that nothing wrote is 0, as the zeroed storage is on the console."""

    def load(self, address, size, claims=True):
        if address % size:
            raise sh4.Unmodeled(f'{self.pc:#x}: {address:#x} is not aligned')
        found = (self.memory.get(at, self.image.byte(at)) or 0 for at in range(address, address + size))
        return int.from_bytes(bytes(found), 'little')

    def do_stc(self, source, target):
        """BoxOnPlaneSide of the original reads T from SR."""
        self.r[self.number(target)] = self.t

    def write(self, address, *values):
        self.put(address, [struct.unpack('<I', struct.pack('<f', v))[0] if isinstance(v, float) else v & 0xffffffff
                           for v in values])

    def floats(self, address, count):
        return list(struct.unpack(f'<{count}f', struct.pack(f'<{count}I', *self.words(address, count))))

    def run(self, name, *arguments):
        """Floats go to FR4 and up, the rest to R4 and up. Returns R0 and FR0."""
        self.r[15], kept = STACK, list(range(0x100, 0x107))
        self.r[8:15] = kept
        for i, value in enumerate(a for a in arguments if isinstance(a, float)):
            self.front[4 + i] = struct.unpack('<I', struct.pack('<f', value))[0]
        result = self.call(self.image.symbols[name], *[a for a in arguments if not isinstance(a, float)])
        if self.r[8:15] != kept or self.r[15] != STACK or self.fpscr & BANKS:
            raise SystemExit(f'{name}: a saved register, FPSCR.FR or FPSCR.SZ changed')
        return result, struct.unpack('<f', struct.pack('<I', self.front[0]))[0]


def vector(size=100.0, count=3):
    return [struct.unpack('<f', struct.pack('<f', random.uniform(-size, size)))[0] for _ in range(count)]


def dot(a, b):
    return sum(x * y for x, y in zip(a, b))


def cross(a, b):
    return [a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]]


def scale(v, by):
    return [x * by for x in v]


def unit(v):
    return scale(v, 1 / math.sqrt(dot(v, v)))


def axes():
    first = unit(vector())
    second = unit(cross(first, vector()))
    return [first, second, cross(first, second)]


def product(a, b):
    """a * b for matrices of 16 floats in columns."""
    return [sum(a[4 * k + row] * b[4 * column + k] for k in range(4)) for column in range(4) for row in range(4)]


def placed(axis, origin):
    return [x for i in range(3) for x in (*axis[i], 0.0)] + [*origin, 1.0]


def main():
    elf = sys.argv[1] if len(sys.argv) > 1 else build.OUT / 'q3.elf'
    image = sh4.Image.linked(build.PREFIX / 'bin/sh-elf-objdump', elf)
    symbols, worst, failed = image.symbols, {}, set()

    def check(name, got, want, limit=2e-6):
        """The error is relative to the largest number of the result."""
        size = max(1.0, *map(abs, want))
        error = max(abs(g - w) for g, w in zip(got, want)) / size
        worst[name] = max(worst.get(name, 0), error)
        if not error <= limit:
            failed.add(name)

    for seed in range(12):
        random.seed(seed)
        m = Program(image)
        a, b, n, axis, other = vector(), vector(), unit(vector()), axes(), axes()

        def out(name, count, *arguments):
            m.run(name, *arguments)
            return m.floats(C, count)

        def points():
            m.write(A, *a)
            m.write(B, *b)

        length = math.sqrt(dot(a, a))
        points()
        check('VectorLength', [m.run('VectorLength', A)[1]], [length])
        check('VectorNormalize2', [m.run('VectorNormalize2', A, C)[1], *m.floats(C, 3)], [length, *unit(a)])
        check('VectorNormalize', [m.run('VectorNormalize', A)[1], *m.floats(A, 3)], [length, *unit(a)])
        points()
        check('CrossProduct', scale(out('CrossProduct', 3, A, B, C), 1e-4), scale(cross(a, b), 1e-4))
        check('Distance', [m.run('Distance', A, B)[1]], [math.dist(a, b)])
        corner = [max(abs(x), abs(y)) for x, y in zip(a, b)]
        check('RadiusFromBounds', [m.run('RadiusFromBounds', A, B)[1]], [math.sqrt(dot(corner, corner))])
        yaw, pitch = math.degrees(math.atan2(a[1], a[0])) % 360, math.degrees(math.atan2(a[2], math.hypot(*a[:2])))
        # A fifth of the 360 / 65536 degrees that the network protocol keeps.
        check('vectoangles', scale(out('vectoangles', 3, A, C), 1 / 360), [-(pitch % 360) / 360, yaw / 360, 0], 3e-6)

        m.write(B, *n)
        along = scale(n, dot(n, a))
        check('ProjectPointOnPlane', out('ProjectPointOnPlane', 3, C, A, B), [x - y for x, y in zip(a, along)])
        turn = seed * 57.0 - 300.0
        s, c = math.sin(math.radians(turn)), math.cos(math.radians(turn))
        want = [x * c + y * s + z * (1 - c) for x, y, z in zip(a, cross(n, a), along)]
        # FSCA has 65,536 angles in a turn.
        check('RotatePointAroundVector', out('RotatePointAroundVector', 3, C, B, A, turn), want, 2e-4)
        table = m.floats(symbols['bytedirs'], 162 * 3)
        best = max(range(162), key=lambda i: dot(n, table[3 * i:3 * i + 3]))
        check('DirToByte', [m.run('DirToByte', B)[0]], [best], 0)

        m.write(A, *sum(axis, []))
        m.write(B, *sum(other, []))
        want = [dot(row, [line[k] for line in other]) for row in axis for k in range(3)]
        check('MatrixMultiply', out('MatrixMultiply', 9, A, B, C), want)

        low, high = [float(random.randrange(-90, 0)) for _ in a], [float(random.randrange(1, 90)) for _ in a]
        for normal in (n, [1.0, 0.0, 0.0], [0.0, -1.0, 0.0]):
            # The faces of the box are the exact cases.
            for at in (0.0, 45.5, high[0], low[0], -high[1], -low[1]):
                corners = [dot(normal, [box[i] for i, box in enumerate(k)]) for k in
                           ((x, y, z) for x in (low, high) for y in (low, high) for z in (low, high))]
                m.write(A, *low)
                m.write(B, *high)
                m.write(C, *normal, at, sum((x < 0) << 8 + i for i, x in enumerate(normal)))
                want = (max(corners) >= at) + 2 * (min(corners) < at)
                check('BoxOnPlaneSide', [m.run('BoxOnPlaneSide', A, B, C)[0]], [want], 0)

        # The OpenGL layer: word 0 of its state selects the matrix, and dcgl_xmtrxValid says that XMTRX is current.
        matrices, valid = symbols['dcgl_matrixStack'], symbols['dcgl_xmtrxValid']
        start = vector(2.0, 16)
        angles = [30.0 * seed, 0.0 if seed % 3 else 45.0, -20.0 * seed]
        steps = {
            'qglOrtho': ((0.0, 640.0, 480.0, 0.0, 0.0, 1.0),
                            [2 / 640, 0, 0, 0, 0, -2 / 480, 0, 0, 0, 0, -2, 0, -1, 1, -1, 1]),
            'qglTranslatef': (tuple(a), placed([[1.0, 0.0, 0.0], [0.0, 1.0, 0.0], [0.0, 0.0, 1.0]], a))}
        (sx, cx), (sy, cy), (sz, cz) = ((math.sin(math.radians(v)), math.cos(math.radians(v))) for v in angles)
        turned = product(placed([[cz, 0, -sz], [0, 1, 0], [sz, 0, cz]], [0] * 3),
                         placed([[1, 0, 0], [0, cy, sy], [0, -sy, cy]], [0] * 3))
        steps['qglRotatef'] = (tuple(angles), product(turned, placed([[cx, sx, 0], [-sx, cx, 0], [0, 0, 1]], [0] * 3)))
        for name, (arguments, matrix) in steps.items():
            m.write(matrices, *start)
            m.write(valid, 1)
            m.run(name, *arguments)
            check(name, m.floats(matrices, 16), product(start, matrix), 2e-4 if name == 'qglRotatef' else 2e-6)
            if any(arguments) and m.words(valid, 1) != [0]:
                raise SystemExit(f'{name}: XMTRX still counts as current')

        eye = placed(axis, vector(20.0))
        lens = [1.0, 0, 0, 0, 0, 1.3, 0, 0, 0, 0, -1.01, -1, 0, 0, -8.0, 0]
        m.write(matrices, *eye)
        m.write(matrices + 128, *map(float, lens))
        m.write(valid, 0)
        m.write(symbols['dcgl_viewScaleX'], 320.0)
        m.write(symbols['dcgl_viewScaleY'], -240.0)
        m.write(symbols['dcgl_viewCenterX'], 320.0)
        m.write(symbols['dcgl_viewCenterY'], 240.0)
        cloud = vector(200.0, 60)
        m.write(D, *cloud)
        m.write(symbols['dcgl_vertexPointer'], D)
        m.write(symbols['dcgl_vertexStride'], 12)
        m.run('qglLockArraysEXT', 0, 20)
        for i in range(20):
            vertex = symbols['dcgl_vertexes'] + 56 * i
            x, y, z, w = want = [dot(row, [*cloud[3 * i:3 * i + 3], 1.0]) for row in
                                 zip(*[product(lens, eye)[k:k + 4] for k in range(0, 16, 4)])]
            check('qglLockArraysEXT', scale(m.floats(vertex, 4), 0.01), scale(want, 0.01), 4e-6)
            check('qglLockArraysEXT clip', m.words(vertex + 16, 1), [int(-w > z)], 0)
            if -w <= z:
                check('qglLockArraysEXT screen', scale(m.floats(vertex + 28, 3), 0.001),
                      scale([320 * x / w + 320, -240 * y / w + 240, 1 / w], 0.001), 1e-4)

        # The renderer's front end.
        tr, origin = symbols['tr'], vector(300.0)
        planes = [(p, dot(p, a) - 40.0) for p in (unit(vector()) for _ in range(4))]
        m.write(symbols['r_nocull'], D)
        m.write(D, *[0] * 16)
        for i, (normal, at) in enumerate(planes):
            m.write(tr + FRUSTUM + 20 * i, *normal, at)
        m.write(tr + FACING, *origin, *sum(axis, []))
        m.write(A, *low, *high)
        distances = [[dot(normal, origin) - at + sum(dot(normal, axis[k]) * side for k, side in enumerate(box))
                      for box in ((x, y, z) for x in (low[0], high[0]) for y in (low[1], high[1])
                                     for z in (low[2], high[2]))] for normal, at in planes]
        want = 2 if any(max(d) <= 0 for d in distances) else 1 if any(min(d) <= 0 for d in distances) else 0
        check('R_CullLocalBox', [m.run('R_CullLocalBox', A)[0]], [want], 0)

        m.write(tr + VIEW, *origin, *sum(axis, []))
        m.run('R_RotateForViewer')
        world = product([float(x) for x in FLIP],
                        placed([[line[k] for line in axis] for k in range(3)], [-dot(line, origin) for line in axis]))
        check('R_RotateForViewer', m.floats(tr + FACING + MATRIX, 16), world)
        m.write(D + 28, *sum(other, []), 0, *b)
        m.run('R_RotateForEntity', D, tr + VIEW, C)
        check('R_RotateForEntity', m.floats(C + MATRIX, 16), product(world, placed(other, b)))
        moved = [x - y for x, y in zip(origin, b)]
        check('R_RotateForEntity eye', m.floats(C + 48, 3), [dot(moved, line) for line in other])

    # The sound driver's pitch: the octave and 1,024 steps in each. The rates of the game's sounds are exact.
    for rate in (2756, 5512, 11025, 22050, 44100, *range(4000, 88000, 6007)):
        m = Program(image)
        m.run('acCalcOctaveAndFnum', rate, A, B)
        octave, step = m.words(A, 2)[0], m.words(B, 1)[0]
        octave -= (octave >> 31) << 32
        want = math.log2(rate / 44100) if rate not in (5512, 2756) else {5512: -4, 2756: -5}[rate] + 0.9999
        check('acCalcOctaveAndFnum', [2 ** octave * (1 + step / 1024)], [2 ** want], 2e-3)

    for name, error in worst.items():
        print('FAIL' if name in failed else 'ok  ', name, f'{error:.1e}')
    return 1 if failed else 0


if __name__ == '__main__':
    sys.exit(main())
