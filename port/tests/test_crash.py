"""Run the crash, fatal error and hang screens of build/port/q3.elf in the SH-4 interpreter, and write each as a PNG.
In the q3-gccport container: python3 port/tests/test_crash.py [crash|fatal|hang|blank]"""
import multiprocessing
import struct
import subprocess
import sys
import zlib
from pathlib import Path

sys.dont_write_bytecode = True
HERE = Path(__file__).resolve().parent
sys.path[:0] = [str(HERE.parent / 'tools'), str(HERE)]
import build  # noqa: E402
from machine import Machine, sh4  # noqa: E402

STACK, VIDEO, START = 0x8cffe000, 0xa5000000, 0x200000
FB_R_CTRL, VO_CONTROL, EXPEVT, TEA, TSTR = 0xa05f8044, 0xa05f80e8, 0xff000024, 0xff00000c, 0xffd80004
ROWS, COLUMNS = 19, 46
# Without debug data objdump is much faster.
ELF = build.WORK / 'crash.elf'


class Drawn(Exception):
    """The screen is complete."""


class Console(Machine):
    """The machine with control registers, and with zeros where the console has RAM and nothing was stored."""

    def __init__(self, image):
        super().__init__(image)
        self.control = dict.fromkeys(('sr', 'ssr', 'spc', 'gbr', 'vbr', 'sgr', 'dbr'), 0)
        self.control.update({f'r{i}_bank': 0xb0000000 + i for i in range(8)})
        self.passes = 0
        self.timer = None

    def load(self, address, size, claims=True):
        if 0x8c010000 <= address < 0x8d000000:
            return int.from_bytes(bytes(self.memory.get(a, self.image.byte(a) or 0)
                                        for a in range(address, address + size)), 'little')
        return super().load(address, size, claims)

    def store(self, address, value, size):
        if address == VO_CONTROL:
            self.passes += 1
            if self.passes == 2:
                raise Drawn
        super().store(address, value, size)

    def do_stc(self, source, target):
        self.r[self.number(target)] = self.control[source]

    def do_ldc(self, source, target):
        self.control[target] = self.r[self.number(source)]

    def do_stc_l(self, source, target):
        self.store(self.address(target, 4), self.control[source], 4)


def picture(machine, name):
    """The frame buffer as rows of on and off pixels. Also writes build/port/NAME.png."""
    rows = []
    for y in range(480):
        base = VIDEO + START + y * 1280
        rows.append(bytes(machine.memory.get(base + x * 2 + 1, 0x18) for x in range(640)))
    raw = b''.join(b'\0' + row for row in rows)

    def chunk(kind, data):
        return struct.pack('>I', len(data)) + kind + data + struct.pack('>I', zlib.crc32(kind + data))
    (build.OUT / f'{name}.png').write_bytes(
        b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', struct.pack('>IIBBBBB', 640, 480, 8, 0, 0, 0, 0))
        + chunk(b'IDAT', zlib.compress(raw)) + chunk(b'IEND', b''))
    return rows


def run(name):
    image = sh4.Image.linked(build.PREFIX / 'bin/sh-elf-objdump', ELF)
    names = image.symbols
    machine = Console(image)
    caller = names['Com_Init'] + 0x40
    while machine.image.instruction(caller)[0] != 'jsr':
        caller += 2
    caller += 4
    machine.r[:] = [0x1000 + i for i in range(16)]
    machine.r[15] = STACK
    machine.store(STACK + 0x10, caller, 4)
    machine.store(FB_R_CTRL, 5, 4)
    machine.store(0xa05f8050, START, 4)
    machine.store(0xa05f8054, 0, 4)
    machine.memory.update({VO_CONTROL + i: b for i, b in enumerate((0x160008).to_bytes(4, 'little'))})
    machine.store(EXPEVT, 0xe0, 4)
    machine.store(TEA, 0x12345679, 4)
    machine.store(TSTR, 0, 1)
    for register in (0xffd80000, 0xffd8001c, 0xffd00004, 0xffd80014, 0xffd80018):
        machine.store(register, 0, 4)
    machine.store(0x8cc00000, int.from_bytes(b'Lost', 'little'), 4)
    machine.call(names['port_note_error'], 0x8cc00000)
    machine.control.update(sgr=STACK, spc=0x8c0abcd0, ssr=0x40000000, sr=0x70000000, vbr=0x8c00f400)
    problems, wanted = [], []
    try:
        if name == 'crash':
            machine.call(names['port_crash_vector'])
        elif name == 'fatal':
            message = b'Hunk_Alloc failed on 1234 for "maps/q3dm1.bsp" (50%), and a text that needs two rows\0'
            for i, byte in enumerate(message):
                machine.store(0x8cc00100 + i, byte, 1)
            machine.call(names['port_fatal'], 0x8cc00100)
        else:
            frame = [0x40001, 0x1111, 0, *range(0x2000, 0x200f), 1, 2, 0x8c00f400, 3, caller, 0x8c0abcd0, 0x40000000]
            machine.put(STACK - 4 * len(frame), frame)
            for second in range(1, 40):
                machine.r[15] = STACK - 0x400
                machine.store(TSTR, 0, 1)
                if name == 'hang':
                    machine.store(names['s_vblankCount'], second * 60, 4)
                machine.call(names['watch'], 0)
                if not machine.load(TSTR, 1) & 2:
                    problems.append('the timer did not start again')
                if VIDEO + START + 68 * 1280 + 89 in machine.memory:
                    break
            # The first call sees the first counts, so it starts the clock.
            if second not in ((31, 30) if name == 'hang' else (11, 10)):
                problems.append(f'drawn after {second} calls')
    except Drawn:
        pass
    at = names['screen']
    lines = [bytes(machine.load(at + y * COLUMNS + x, 1) for x in range(COLUMNS)).decode().rstrip() for y in range(ROWS)]
    text = '\n'.join(lines)
    everywhere = ['QUAKE III ARENA GCC PORT', f'{caller:08X}', 'Lost']
    wanted += {'crash': ['CRASH', '00E0  ADDRESS ERROR ON READ', 'PC 8C0ABCD0', f'SP {STACK:08X}', '12345679', 'B0000003',
                         'PR FFFFFFFE', '00001008', '+010'],
               'fatal': ['FATAL ERROR', 'Hunk_Alloc failed on 1234', 'two rows'],
               'hang': ['NO NEW PICTURE FOR 30', 'PC 8C0ABCD0', 'B0000007', '00002008'],
               'blank': ['NO VERTICAL BLANK FOR 10', 'PC 8C0ABCD0']}[name]
    if name == 'fatal':
        everywhere.pop(1)
    problems += [f'no {word!r}' for word in everywhere + wanted if word not in text]
    rows = picture(machine, name)
    if name in ('crash', 'fatal') and machine.load(FB_R_CTRL, 4) & 1 == 0:
        problems.append('the display is off')
    # Q, the first character of the title, is 075571: its top row is three dots of three pixels.
    first = rows[68][44 + 12:44 + 24]
    if first != b'\xff' * 9 + b'\0' * 3:
        problems.append(f'wrong pixels: {first.hex()}')
    return name, problems, text


def vector():
    """The copied vector must end before the handler table at VBR + 0x1c8."""
    image = sh4.Image.linked(build.PREFIX / 'bin/sh-elf-objdump', ELF)
    size = image.symbols['port_crash_vector_last'] + 4 - image.symbols['port_crash_vector']
    return 'vector', [] if 0 < size <= 0xc8 else [f'{size} bytes'], f'{size} bytes of 200'


if __name__ == '__main__':
    subprocess.run([str(build.PREFIX / 'bin/sh-elf-strip'), '-g', '-o', str(ELF), str(build.OUT / 'q3.elf')], check=True)
    tests = sys.argv[1:] or ['crash', 'fatal', 'hang', 'blank']
    with multiprocessing.Pool(len(tests)) as pool:
        results = [vector(), *pool.map(run, tests)]
    for title, found, shown in results:
        print('FAIL' if found else 'ok  ', title, '; '.join(found))
        if found or len(sys.argv) > 1:
            print(shown)
    sys.exit(any(found for _, found, _ in results))
