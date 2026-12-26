"""Link the GCC objects into build/port/q3.elf and Q3_USA.BIN. build.py calls this."""
import hashlib
import re
import subprocess

import build

BASE = 0x8c010000
# The end of the original's zeroed storage.
END = 0x8c54b460
ORIGINAL = 'QUAKE3/Q3_USA.BIN'


def run(*command, **options):
    done = subprocess.run([str(c) for c in command], capture_output=True, text=True, **options)
    if done.returncode:
        (build.OUT / 'link.log').write_text(done.stderr)
        raise SystemExit(f'{command[0]} failed, see build/port/link.log:\n{done.stderr[:4000]}')
    return done.stderr


def names(units):
    """The original address of each exported data object, and of each zeroed object that no unit exports."""
    script = (build.ROOT / 'port/q3.ld').read_text()
    defined, data, zeroed, wanted = set(re.findall(r'^(_\w+) = ', script, re.M)), [], [], {}
    for unit in units:
        target = unit['source'].rsplit('.', 1)[0] + '.o'
        defined |= {'_' + name for name in unit['exports']}
        for name, place in unit['exports'].items():
            section, _, offset = str(place).partition('+')
            if section in ('C', 'D', 'B'):
                address = int(unit['sections'][section], 16) + int(offset or '0', 16)
                (zeroed if section == 'B' else data).append((address, target, name))
        wanted.update((name, int(address, 16)) for name, address in unit.get('imports', {}).items())
    size = (build.ROOT / 'orig' / ORIGINAL).stat().st_size
    missing = sorted((address, name) for name, address in wanted.items()
                     if name not in defined and address >= BASE + size and not name.startswith(('__START_', '__END_')))
    return sorted(data), sorted(zeroed), missing


def generate(units, work):
    """Write the linker's order files, and the missing storage with its original order, gaps and alignment."""
    data, zeroed, missing = names(units)

    def place(address, target, name, sections=('.bss',)):
        # The original address modulo 32, so that objects that touch still touch: some units read them as one array.
        found = ' '.join(f'{section}.{name}' for section in sections)
        return f'. += ({address % 32} - .) & 31; {target}({found})\n'

    (work / 'order_data.ld').write_text(''.join(place(*item, ('.rodata', '.data', '.bss')) for item in data))
    lines, order, items = [], [], [(a, 1, (t, n)) for a, t, n in zeroed] + [(a, 0, n) for a, n in missing]
    items.sort()
    for index, (address, exported, item) in enumerate(items):
        if exported:
            order.append(place(address, *item))
            continue
        after = items[index + 1][0] if index + 1 < len(items) else END
        if not index or items[index - 1][1]:
            lines.append(f'.section .bss.{item}, "aw", @nobits\n')
            order.append(place(address, 'port/storage.o', item))
        lines.append(f'.global {item}\n{item}: .space {after - address}\n')
    (work / 'order_bss.ld').write_text(''.join(order))
    (work / 'order_empty.ld').write_text(''.join(
        f'__{end}_PSGSFD{n:02}_LCF = .;\n' for n in range(16) for end in ('START', 'END')))
    return ''.join(lines)


def check_inner(elf, units):
    """Stop if a name with generated storage lies inside an object that a unit defines: it must be an alias."""
    listing = subprocess.run([str(build.PREFIX / 'bin/sh-elf-nm'), '-S', str(elf)], capture_output=True, text=True).stdout
    sizes = {name: int(size, 16) for size, name in re.findall(r'^\w+ (\w+) [A-Z] (\S+)$', listing, re.M)}
    data, zeroed, missing = names(units)
    inner = [f'{name} = _{owner} + {place - address};' for address, _, owner in data + zeroed
             for place, name in missing if address < place < address + sizes.get('_' + owner, 0)]
    if inner:
        raise SystemExit('add to port/q3.ld:\n' + '\n'.join(inner))


def link(units):
    work, out = build.WORK, build.OUT
    original = build.ROOT / 'orig' / ORIGINAL
    pins = dict(reversed(line.split()) for line in (build.ROOT / 'config/SHA256SUMS').read_text().splitlines() if line)
    if hashlib.sha256(original.read_bytes()).hexdigest() != pins[ORIGINAL]:
        raise SystemExit(f'orig/{ORIGINAL} is not the file that config/SHA256SUMS names')
    (work / 'port').mkdir(parents=True, exist_ok=True)
    storage = generate(units, work)
    assembler = [build.PREFIX / 'bin/sh-elf-as', *build.ASFLAGS, '-o']
    run(*assembler, work / 'port/storage.o', '-', input=storage)
    for name in ('globals', 'divide', 'crash'):
        run(*assembler, work / f'port/{name}_s.o', build.ROOT / f'port/{name}.s', cwd=build.ROOT)
    for name in ('runtime', 'crash'):
        run(build.PREFIX / 'bin/sh-elf-gcc', *build.CFLAGS, '-c', '-o', work / f'port/{name}.o',
            build.ROOT / f'port/{name}.c')
    run(build.PREFIX / 'bin/sh-elf-gcc', *build.CFLAGS, *build.MATHFLAGS, '-c', '-o', work / 'port/dc_math.o',
        build.ROOT / 'port/math/dc/dc_math.c')
    run(*assembler, work / 'port/sh4zam_s.o', build.ROOT / 'port/sh4zam/source/sh4/shz_xmtrx_sh4.s')
    objects = [unit['source'].rsplit('.', 1)[0] + '.o' for unit in units]
    objects += [f'port/{name}.o' for name in ('runtime', 'crash', 'dc_math', 'sh4zam_s', 'globals_s', 'divide_s',
                                              'crash_s', 'storage')]
    (work / 'objects.txt').write_text('\n'.join(objects))
    elf = out / 'q3.elf'
    warnings = run(build.PREFIX / 'bin/sh-elf-gcc', *build.TARGET, '-nostdlib', '-T', build.ROOT / 'port/q3.ld',
                   '-Wl,--wrap=__sdivsi3_i4i,--wrap=__udivsi3_i4i', '-Wl,--wrap=kmEndScene,--wrap=syBtExit',
                   '-Wl,--orphan-handling=error,--no-warn-rwx-segments',
                   f'-Wl,-Map={out / "q3.map"}', '-o', elf, '@objects.txt', '-lgcc', cwd=work)
    if warnings:
        print(warnings)
    check_inner(elf, units)
    run(build.PREFIX / 'bin/sh-elf-objcopy', '-O', 'binary', elf, out / 'Q3_USA.BIN')
    size = (out / 'Q3_USA.BIN').stat().st_size
    end = re.search(r'^\s+(0x[0-9a-f]+)\s+__END_BSG32 = ', (out / 'q3.map').read_text(), re.M)
    print(f'linked build/port/Q3_USA.BIN: {size:,} bytes, storage ends at {end[1] if end else "?"}')
    return 0
