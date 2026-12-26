"""Run port/tests/abi.c, linked with the units' own printf code, in the SH-4 interpreter.
In the q3-gccport container: python3 port/tests/test_abi.py"""
import json
import subprocess
import sys
from pathlib import Path

sys.dont_write_bytecode = True
HERE = Path(__file__).resolve().parent
sys.path[:0] = [str(HERE.parent / 'tools'), str(HERE)]
import build  # noqa: E402
from machine import Machine, sh4  # noqa: E402

OUT, STACK, BUFFER = build.WORK / 'abi', 0x8cfff000, 0x8ce00000
BIN = build.PREFIX / 'bin'


def needed(names):
    """The units that define names, and those that they import from."""
    exports = {n: u for u in build.units() for n in u.get('exports', {})}
    found, queue = {}, [exports[n] for n in names]
    while queue:
        unit = queue.pop()
        if unit['source'] not in found:
            found[unit['source']] = unit
            queue += [exports[n[1:]] for n in unit.get('imports', {}) if n[1:] in exports]
    # GCC does not call SHC's division helpers.
    return sorted(s for s in found if not s.endswith('.s'))


def run(*command):
    subprocess.run([str(c) for c in command], check=True)


def link():
    OUT.mkdir(parents=True, exist_ok=True)
    objects = []
    for source in needed(['sprintf', 'vsprintf', 'sscanf']):
        _, code, messages = build.compile_unit(source)
        if code:
            sys.exit(messages)
        objects.append(build.WORK / Path(source).with_suffix('.o'))
    flags = {'tests/abi.c': [*build.CFLAGS, *build.MATHFLAGS, '-include', 'port_math.h'],
             'runtime.c': build.CFLAGS, 'divide.s': build.TARGET}
    for name in flags:
        objects.append(OUT / (Path(name).stem + '.o'))
        run(BIN / 'sh-elf-gcc', *flags[name], '-c', '-o', objects[-1], HERE.parent / name)
    elf = OUT / 'abi.elf'
    run(BIN / 'sh-elf-gcc', *build.TARGET, '-nostdlib', '-Wl,-Ttext=0x8c010000,-e,0x8c010000',
        '-Wl,--wrap=__sdivsi3_i4i,--wrap=__udivsi3_i4i', '-o', elf, *objects, '-lgcc')
    return elf


def main():
    image = sh4.Image.linked(BIN / 'sh-elf-objdump', link())
    failures = 0

    def call(name, words=0):
        machine = Machine(image)
        machine.r[15] = STACK
        for at in range(0, 0x100, 4):
            machine.store(BUFFER + at, 0, 4)
        # .bss is zero on the console
        for symbol in ('errno', 'zero'):
            machine.store(image.symbols[symbol], 0, 4)
        kept = list(range(0x100, 0x107))
        machine.r[8:15] = kept
        result = machine.call(image.symbols[name], BUFFER)
        if machine.r[8:15] != kept or machine.r[15] != STACK:
            raise SystemExit(f'{name}: a saved register changed')
        result = result - (1 << 32) if result >> 31 else result
        if words:
            values = machine.words(BUFFER, words)
            return result, [v - (1 << 32) if v >> 31 else v for v in values]
        text = bytes(machine.load(BUFFER + i, 1) for i in range(0x100))
        return result, text.split(b'\0')[0].decode('latin-1')

    def check(name, got, want):
        nonlocal failures
        failures += got != want
        print('ok  ' if got == want else 'FAIL', name, repr(got), '' if got == want else f'expected {want!r}')

    def printed(name, want):
        check(name, call(name), (len(want), want))

    # The original game code gives these strings; %5.2f of -2.25 has one space more than C asks for.
    printed('print_ints', '1 -2 3 4 5 6 beef')
    printed('print_mixed', 'abc 7 1.500000 z  -2.25|8   |0009')
    printed('print_floats', '0.100000 100000 1.234568e+04 0.333 3')
    printed('print_passed_on', 'x=0.500000,42')
    result, values = call('scan', 5)
    check('scan', (result, values[:3], values[3].to_bytes(4, 'little')), (4, [12, -7, 2500], b'word'))
    check('structs', call('structs', 3)[1], [2, 12, 23])
    check('divide_by_zero', call('divide_by_zero')[0], 0)
    check('divide_unsigned_by_zero', call('divide_unsigned_by_zero')[0], 0)
    result, values = call('maths', 5)
    check('maths', [abs(v - w) <= 1 for v, w in zip(values, (500, 866, 3000, 500, 333))], [True] * 5)
    check('lock', call('lock')[0], 10)
    check('sizes', call('sizes')[0], 484)
    return 1 if failures else 0


if __name__ == '__main__':
    sys.exit(main())
