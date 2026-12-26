"""Run build/port/q3.elf in the SH-4 interpreter from its entry point to main, as GINXFER.BIN starts it, and compare
its hardware accesses with those of the original file.
In the q3-gccport container: python3 port/tests/test_start.py"""
import subprocess
import sys
from pathlib import Path

sys.dont_write_bytecode = True
HERE = Path(__file__).resolve().parent
sys.path[:0] = [str(HERE.parent / 'tools'), str(HERE)]
import build  # noqa: E402
import test_crash  # noqa: E402
from machine import sh4  # noqa: E402

P2 = 0x20000000
# Only the end of the zeroed storage is cleared in the test, or it takes minutes. The start is checked as a value.
CLEARED = 0x4000


class Reached(Exception):
    """main is the next instruction."""


class Start(test_crash.Console):
    """RAM is one array here, full of 0xa5 past the file, so that a word that nothing cleared shows."""

    def __init__(self, image, program, main):
        super().__init__(image)
        self.ram = bytearray(b'\xa5' * 0x1000000)
        self.ram[0x10000:0x10000 + len(program)] = program
        self.main, self.hardware = main, []

    def load(self, address, size, claims=True):
        if address >> 24 & 0x1f == 0x0c:
            at = address & 0xffffff
            return int.from_bytes(self.ram[at:at + size], 'little')
        self.hardware.append(f'load {address:#x}')
        return 0

    def store(self, address, value, size):
        if address >> 24 & 0x1f == 0x0c:
            at = address & 0xffffff
            self.ram[at:at + size] = (value & ((1 << 8 * size) - 1)).to_bytes(size, 'little')
        else:
            self.hardware.append(f'store {address:#x} = {value:#x}')

    def step(self, pc):
        # The program starts in P2, which shows the same memory.
        pc &= ~P2
        if pc == self.main:
            raise Reached
        return super().step(pc)


def start(image, program, main, table, end):
    """Run to main. table is the address of the word that holds the start of the zeroed storage."""
    machine = Start(image, program, main)
    machine.control.update(sr=0x700000f0, vbr=0x8c00f400)
    machine.r[15] = 0x8c00f400
    machine.store(table, end - CLEARED, 4)
    # The library table that the launcher leaves behind: ov.c reads its address and size.
    for at in range(0x8c00fc00, 0x8c010000, 4):
        machine.store(at, 0, 4)
    machine.store(0x8c00fff0, 0x8c00fc00, 4)
    machine.store(0x8c00fff4, 16, 4)
    try:
        machine.call(0xac010000)
    except Reached:
        return machine
    raise SystemExit('FAIL the startup code returned')


def main():
    objdump = build.PREFIX / 'bin/sh-elf-objdump'
    elf = build.WORK / 'start.elf'
    subprocess.run([str(build.PREFIX / 'bin/sh-elf-strip'), '-g', '-o', str(elf), str(build.OUT / 'q3.elf')], check=True)
    image = sh4.Image.linked(objdump, elf)
    program = (build.OUT / 'Q3_USA.BIN').read_bytes()
    table, first, end = (image.symbols[n] for n in ('_B_BGN', '_START_B', '_END_BSG32'))
    machine = start(image, program, image.symbols['main'], table, end)

    path = build.ROOT / 'orig/QUAKE3/Q3_USA.BIN'
    exports = {n: u['exports'][n] for u in build.units() for n in u['exports']}
    unit = next(u for u in build.units() if '_B_BGN' in u['exports'])
    section, _, offset = exports['_B_BGN'].partition('+')
    old_table = int(unit['sections'][section], 16) + int(offset or '0', 16)
    old = start(sh4.Image.binary(objdump, path, 0x8c010000), path.read_bytes(), 0x8c0559d6, old_table, 0x8c54b460)

    problems = []
    at = table - 0x8c010000
    if int.from_bytes(program[at:at + 4], 'little') != first:
        problems.append('_B_BGN is not the start of .bss')
    dirty = [a for a in range(end - CLEARED, end) if machine.ram[a & 0xffffff]]
    if dirty or not machine.ram[(end - CLEARED - 1) & 0xffffff] == machine.ram[end & 0xffffff] == 0xa5:
        problems.append(f'the clear loop is wrong: {len(dirty)} bytes are not 0')
    changed = [a for a in range(len(program)) if machine.ram[0x10000 + a] != program[a] and not at <= a < at + 4]
    if changed:
        problems.append(f'{len(changed)} bytes of the file changed, first at {0x8c010000 + changed[0]:#x}')
    if machine.hardware != old.hardware:
        problems.append(f'other hardware accesses: {machine.hardware} instead of {old.hardware}')
    for what, new, was in (('SP', machine.r[15], old.r[15]), ('SR', machine.control['sr'], old.control['sr']),
                           ('FPSCR', machine.fpscr, old.fpscr)):
        if new != was:
            print(f'       {what} at main: {new:#x}, original {was:#x}')
    print('FAIL' if problems else 'ok  ', 'start', '; '.join(problems))
    return bool(problems)


if __name__ == '__main__':
    sys.exit(main())
