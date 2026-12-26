"""Assemble hand-written SH-4 routines with GNU as and read the ELF object
into the same (code, exports, relocs, data) shape that compiler.linkable returns."""
from __future__ import annotations

import os
from pathlib import Path
import re
import shutil
import struct
import subprocess
import tempfile

from .disc import BUILD

FLAGS = ['--isa=sh4', '--little']
CANDIDATES = ('sh4-linux-gnu-as', 'sh-elf-as', 'sh4-elf-as', 'sh4-linux-as')
# Other data directives and macros could smuggle copied instructions; pools use .long only.
ALLOWED = {'text', 'global', 'globl', 'align', 'p2align', 'long'}
COMMENT = re.compile(r'/\*.*?\*/|![^\n]*', re.DOTALL)
DIRECTIVE = re.compile(r'\s*(?:(?:"[^"]*"|[\w.$]+)\s*:\s*)*\.([\w.$]+)(?![\w.$]|\s*:)')
# GNU as has no mnemonic for the SH-4 debug break; units write `brk`.
BRK = re.compile(r'^((?:[\w.$]+:)?[ \t]*)brk([ \t]*(?:!.*)?)$', re.IGNORECASE | re.MULTILINE)
R_SH_DIR32 = 1


def assembler():
    """SH_AS explicitly selects the assembler."""
    if 'SH_AS' in os.environ:
        found = shutil.which(os.environ['SH_AS'])
    else:
        found = next((p for p in map(shutil.which, CANDIDATES) if p), None)
    if not found:
        raise ValueError('No SH-4 GNU assembler found. Set SH_AS or run through ./q3d.sh.')
    return found


# A 16-bit pool entry is one labeled .short that a mov.w in the unit loads.
SHORT = re.compile(r'^\s*([\w.$]+):\s*\.short\s+[^,;!\n]+?\s*(?:!.*)?$', re.IGNORECASE)


def check_source(text, source):
    text = COMMENT.sub(lambda m: ' ' + '\n' * m[0].count('\n'), text)
    loaded = set(re.findall(r'\bmov\.w\s+([\w.$]+)\s*,\s*r\d+\b', text, re.IGNORECASE))
    for line, row in enumerate(text.split('\n'), 1):
        short = SHORT.match(row)
        if short and short.group(1) in loaded:
            continue
        # GNU as for SH also separates statements with a semicolon.
        for hit in filter(None, map(DIRECTIVE.match, row.split(';'))):
            if hit.group(1).lower() not in ALLOWED:
                raise ValueError(f'{source}:{line}: .{hit.group(1)} is not allowed. Write instructions '
                                 'as mnemonics, pool constants as .long, and mov.w constants as a '
                                 'labeled .short that a mov.w loads.')


def assemble_unit(source, relocs=False):
    source = Path(source)
    text = source.read_text()
    check_source(text, source)
    BUILD.mkdir(exist_ok=True)
    with tempfile.TemporaryDirectory(dir=BUILD) as tmp:
        obj, work = Path(tmp) / 'unit.o', Path(tmp) / 'unit.s'
        work.write_text(BRK.sub(r'\1.short 0x003b\2', text))
        result = subprocess.run([assembler(), *FLAGS, '-o', str(obj), str(work)],
                                stdout=subprocess.PIPE, stderr=subprocess.STDOUT, timeout=45)
        if result.returncode or not obj.exists():
            raise ValueError(f'Assembler failed for {source} (exit {result.returncode})\n' +
                             result.stdout.decode('utf-8', errors='replace')[-2400:])
        code, exports, fixups, data = elf_unit(obj.read_bytes())
    if not relocs:
        if fixups or data:
            raise ValueError('Relocations need relocs=True.')
        return code, exports
    return code, exports, fixups, data


def elf_unit(elf):
    """One .text section becomes P. Global labels are exports, undefined names imports."""
    if elf[:6] != b'\x7fELF\x01\x01' or struct.unpack_from('<HH', elf, 16) != (1, 42):
        raise ValueError('Expected a little-endian ELF32 SH relocatable object')
    shoff, = struct.unpack_from('<I', elf, 32)
    shentsize, shnum, shstrndx = struct.unpack_from('<HHH', elf, 46)
    heads = [struct.unpack_from('<IIIIIIIIII', elf, shoff + i * shentsize) for i in range(shnum)]
    strtab = heads[shstrndx]

    def string(table, at):
        start = table[4] + at
        return elf[start:elf.index(b'\0', start)].decode('ascii')

    names = [string(strtab, h[0]) for h in heads]
    text = names.index('.text') if '.text' in names else None
    for i, (head, name) in enumerate(zip(heads, names)):
        alloc = head[2] & 2
        if alloc and i != text and head[5]:
            raise ValueError(f'Section {name} is not supported. Keep code and pools in .text.')
    if text is None or not heads[text][5] or heads[text][5] % 2:
        raise ValueError('Missing or odd-sized .text section')
    code = bytearray(elf[heads[text][4]:heads[text][4] + heads[text][5]])

    symtab = next(i for i, h in enumerate(heads) if h[1] == 2)
    sym_head, sym_strs = heads[symtab], heads[heads[symtab][6]]
    symbols = []
    for at in range(sym_head[4], sym_head[4] + sym_head[5], 16):
        name, value, _, info, _, shndx = struct.unpack_from('<IIIBBH', elf, at)
        symbols.append((string(sym_strs, name), value, info >> 4, info & 15, shndx))

    exports = {}
    for name, value, bind, kind, shndx in symbols:
        if bind == 0 or shndx == 0:
            continue
        if shndx != text or not name.startswith('_') or value % 2 or value >= len(code):
            raise ValueError(f'Export {name} must be an even, underscore-named .text label')
        exports[name[1:]] = value
    if not exports:
        raise ValueError('Missing code export in .text')

    fixups = []
    for i, head in enumerate(heads):
        if head[1] == 9:
            raise ValueError('REL relocations are not supported')
        if head[1] != 4:
            continue
        if head[7] != text:
            raise ValueError(f'Relocations for {names[head[7]]} are not supported')
        for at in range(head[4], head[4] + head[5], 12):
            off, info, addend = struct.unpack_from('<IIi', elf, at)
            name, value, bind, kind, shndx = symbols[info >> 8]
            if info & 255 != R_SH_DIR32 or off % 4 or off + 4 > len(code):
                raise ValueError(f'Only aligned 32-bit absolute words can be relocated (at {off:#x}). '
                                 'Reach outside symbols through a .long pool entry.')
            # GNU as keeps the section offset in place; a named local label adds its value.
            extra = addend + (value if kind != 3 and shndx else 0)
            word, = struct.unpack_from('<I', code, off)
            struct.pack_into('<I', code, off, (word + extra) & 0xffffffff)
            if shndx == 0:
                if not re.fullmatch('_[A-Za-z_][A-Za-z0-9_]*', name):
                    raise ValueError(f'Import {name} needs an underscore C name')
                fixups.append(('P', off, name))
            elif shndx == text:
                fixups.append(('P', off, '$P'))
            else:
                raise ValueError(f'Fixup at {off:#x} names an unsupported section')
    fixups.sort(key=lambda r: r[1])
    return bytes(code), exports, fixups, {}
