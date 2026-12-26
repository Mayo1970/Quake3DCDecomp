"""Offline checks. All test sectors, object records and code bytes are synthetic."""
import contextlib
import hashlib
import io
import json
from pathlib import Path
import struct
import tempfile
import unittest
from unittest.mock import patch

from tools import analysis, assembler, compiler, disc, handoff, matching, sdk


def rec(kind, payload=b''):
    body = bytes([kind, len(payload) + 3]) + payload
    return body + bytes([255 - (sum(body) & 255)])


def obj(code, extra=b''):
    section = bytes(5) + len(code).to_bytes(4, 'big') + bytes(7) + b'\x01P'
    export = bytes(7) + b'\x02_f'
    data = b'\x80' + bytes(4) + bytes([len(code)]) + code
    return (rec(0x88, section) + rec(0x94, export) + rec(0x9a, bytes(4)) +
            rec(0x9c, data) + extra + rec(0xff))


class InputTests(unittest.TestCase):
    def test_track_sizes_and_offsets(self):
        with tempfile.TemporaryDirectory() as tmp:
            track = Path(tmp) / 'game data.bin'
            a, b = b'a' * 2048, b'b' * 2048
            track.write_bytes(b'head' + bytes(16) + a + bytes(288) + bytes(16) + b + bytes(288))
            volume = {437360: (track, 2352, 4)}
            self.assertEqual(disc.extent(volume, 437360, 2055), a + b[:7])
            with self.assertRaisesRegex(ValueError, 'Truncated'):
                disc.extent(volume, 437362, 2048)
            track.write_bytes(a + b)
            self.assertEqual(disc.extent({45000: (track, 2048, 0)}, 45001, 3), b'bbb')
            with self.assertRaisesRegex(ValueError, 'Bad extent'):
                disc.extent(volume, 300000, 1)

    def test_gdi_paths_and_track_numbers(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / 'test.gdi'
            rows = ['20'] + [f'{i} 0 0 2352 track.raw 0' for i in range(1, 21)]
            for i, lba in ((3, 45000), (20, 437360)):
                (path.parent / f'track {i}.bin').touch()
                rows[i] = f'{i} {lba} 4 2048 "track {i}.bin" 0'
            path.write_text('\n'.join(rows))
            self.assertEqual(set(disc.tracks(path)), {45000, 437360})
            rows[20] = '20 437360 4 2352 ../outside.bin 0'
            path.write_text('\n'.join(rows))
            with self.assertRaisesRegex(ValueError, 'Unsupported'):
                disc.tracks(path)

    def test_bad_disc_and_truncated_directory(self):
        with patch.object(disc, 'extent', return_value=bytes(256)):
            with self.assertRaisesRegex(ValueError, 'MK-51061'):
                disc.inventory({})
        with self.assertRaisesRegex(ValueError, 'directory record'):
            disc.record(b'\x40' + bytes(33))

    def test_no_partial_install_or_replacement(self):
        with tempfile.TemporaryDirectory() as tmp, patch.object(disc, 'ORIG', Path(tmp)):
            digest = hashlib.sha256(b'ok').hexdigest()
            with patch.object(disc, 'HASHES', {'a': digest, 'b': digest}):
                with self.assertRaises(ValueError):
                    disc.install({'a': b'ok', 'b': b'bad'})
                self.assertFalse((Path(tmp) / 'a').exists())
                (Path(tmp) / 'b').write_bytes(b'keep me')
                with self.assertRaises(ValueError):
                    disc.install({'a': b'ok', 'b': b'ok'})
                self.assertEqual((Path(tmp) / 'b').read_bytes(), b'keep me')
                self.assertFalse((Path(tmp) / 'a').exists())


class RecoveryTests(unittest.TestCase):
    def test_manifest_and_queue(self):
        plan = matching.units()
        self.assertGreaterEqual(sum(len(u['exports']) for u in plan), 6)
        names = set()
        for task in json.loads((disc.ROOT / 'config/queue.json').read_text()):
            self.assertNotIn(task['name'], names)
            names.add(task['name'])
            self.assertTrue(analysis.code_offset(int(task['offset'], 0)))

    def test_reject_overlap(self):
        plan = matching.units()
        with patch.object(matching.json, 'loads', return_value=[plan[0], plan[0]]):
            with self.assertRaisesRegex(ValueError, 'overlapping'):
                matching.units()

    def test_reject_changed_code_even_with_rewritten_hash(self):
        original, changed = b'abcd', b'abce'
        unit = dict(source='test.c', offset='0x0', size=4, exports={'f': 0},
                    sha256=hashlib.sha256(changed).hexdigest())
        with self.assertRaisesRegex(ValueError, 'Mismatch'):
            matching.validate(unit, changed, {'f': 0}, original)
        with self.assertRaisesRegex(ValueError, 'Compiled 2 bytes, expected 4'):
            matching.validate(unit, original[:2], {'f': 0}, original)

    def test_mismatch_in_odd_length_data_is_reported(self):
        with self.assertRaisesRegex(ValueError, 'has 1 differing') as caught:
            matching.compare(b'abcde', b'abcdX', 0)
        self.assertIn('65    58', str(caught.exception))

    def test_cache_key_covers_loader_and_stages(self):
        with tempfile.TemporaryDirectory() as tmp:
            files = [Path(tmp) / n for n in ('wibo', 'shc/shc.exe', 'shc/shcgen.exe', 'unit.c')]
            files[1].parent.mkdir()
            seen = set()
            for changed in [None, *files]:
                for path in files:
                    path.write_bytes(b'new' if path == changed else b'old')
                compiler.toolchain_digest.cache_clear()
                seen.add(compiler.cache_key(files[3], ['-speed'], [str(files[0]), str(files[1])]))
        compiler.toolchain_digest.cache_clear()
        self.assertEqual(len(seen), 5)

    def test_inline_asm_needs_an_approved_path(self):
        self.assertTrue(all(path.is_file() for path in compiler.INLINE_ASM))
        with tempfile.TemporaryDirectory() as tmp, \
                patch.object(compiler, 'driver', return_value=[__file__]):
            path = Path(tmp) / 'syCache.c'
            path.write_text('#pragma inline_asm(f)\n')
            with self.assertRaisesRegex(ValueError, 'inline_asm is not allowed'):
                compiler.compile_unit(path)

    def test_handoff_carries_the_tools_and_hints(self):
        found = [path for pattern in ('tools/*.py', 'tools/dev/*.py', 'config/*', '*.sh')
                 for path in disc.ROOT.glob(pattern)]
        needed = {path.relative_to(disc.ROOT).as_posix() for path in found}
        self.assertLessEqual(needed | {'Dockerfile'}, set(handoff.FILES))

    def test_reject_symbol_drift_and_pool_misalignment(self):
        code = bytes.fromhex('01 d0')
        unit = dict(source='test.c', offset='0x2', size=2, exports={'f': 0},
                    sha256=hashlib.sha256(code).hexdigest())
        with self.assertRaisesRegex(ValueError, 'symbol layout'):
            matching.validate(unit, code, {'g': 0}, None)
        with self.assertRaisesRegex(ValueError, 'alignment'):
            matching.validate(unit, code, {'f': 0}, None)

    def test_function_progress_needs_full_coverage(self):
        with tempfile.TemporaryDirectory() as tmp:
            hints = Path(tmp) / 'hints.tsv'
            hints.write_text('offset\tsize\n0x10\t8\n0x20\t4\n0x30\t4\n')
            got = matching.function_progress([(0x10, 4), (0x14, 4), (0x30, 2)], hints)
        self.assertEqual(got, dict(functions_total=3, functions_done=1,
                                   function_bytes_total=16, function_bytes_done=8))

    def test_hybrid_accounting_and_failure_cleanup(self):
        game = b'1234567890'
        unit = dict(source='q3.py', offset='0x4', size=2, exports={'f': 0},
                    sha256=hashlib.sha256(game[4:6]).hexdigest())
        with tempfile.TemporaryDirectory() as tmp, contextlib.ExitStack() as stack:
            path = Path(tmp)
            for key, value in [('BUILD', path), ('SIZE', len(game))]:
                stack.enter_context(patch.object(matching, key, value))
            stack.enter_context(contextlib.redirect_stdout(io.StringIO()))
            stack.enter_context(patch.object(matching, 'read_game', return_value=game))
            stack.enter_context(patch.object(matching, 'units', return_value=[unit]))
            stack.enter_context(patch.dict(disc.HASHES, {disc.MAIN: hashlib.sha256(game).hexdigest()}))
            stack.enter_context(patch.object(compiler, 'driver', return_value=[__file__]))
            emit = stack.enter_context(patch.object(compiler, 'compile_unit'))
            emit.return_value = game[4:6], {'f': 0}, [], {}
            matching.match()
            self.assertEqual((path / 'Q3_USA.BIN').read_bytes(), game)
            report = json.loads((path / 'match.json').read_text())
            self.assertEqual([p['size'] for p in report['parts']], [4, 2, 4])
            self.assertEqual((report['compiled_bytes'], report['disc_bytes']), (2, 8))
            self.assertIn('-speed', emit.call_args[0][1])
            unit['strategy'] = 'size'
            matching.match()
            self.assertIn('-size', emit.call_args[0][1])
            self.assertNotIn('-speed', emit.call_args[0][1])
            del unit['strategy']
            emit.return_value = b'xx', {'f': 0}, [], {}
            with self.assertRaisesRegex(ValueError, 'Mismatch'):
                matching.match()
            self.assertFalse((path / 'match.json').exists())
            self.assertFalse((path / 'Q3_USA.BIN').exists())
            emit.return_value = game[4:6], {'f': 0}, [], {}
            with patch.object(matching, 'function_progress', side_effect=FileNotFoundError), \
                    self.assertRaises(FileNotFoundError):
                matching.match()
            self.assertFalse((path / 'Q3_USA.BIN').exists())

    def test_runtime_strategies_use_fixed_flags(self):
        self.assertEqual(compiler.strategy_flags('runtime'),
                         ['-cpu=sh4', '-endian=little', '-fpu=single', '-round=nearest'])
        self.assertEqual(compiler.strategy_flags('runtime64'), ['-cpu=sh4', '-endian=little'])
        flags = compiler.strategy_flags('runtime')
        flags.append('-x')
        self.assertNotIn('-x', compiler.strategy_flags('runtime'))
        self.assertNotIn('-speed', compiler.strategy_flags('plain'))
        self.assertEqual(compiler.strategy_flags('debug'), [*compiler.strategy_flags('size'), '-debug'])
        with self.assertRaisesRegex(ValueError, 'Unknown strategy'):
            compiler.strategy_flags('fast')

    def test_compiler_release_is_checked(self):
        plan = matching.units()
        with patch.object(matching.json, 'loads', return_value=[dict(plan[0], compiler='r12')]):
            with self.assertRaisesRegex(ValueError, 'Invalid compiler'):
                matching.units()
        with self.assertRaisesRegex(ValueError, 'Unknown compiler release'):
            compiler.driver('r12')
        with tempfile.TemporaryDirectory() as tmp, patch.object(compiler, 'R11', Path(tmp)):
            with self.assertRaisesRegex(ValueError, 'R11 is missing'):
                compiler.driver('r11')

    def test_fixed_section_address_places_unreferenced_data(self):
        base, table = analysis.BASE, struct.pack('<I', 0)
        game = bytes(16) + b'abcd' + struct.pack('<I', 0x8c0a0000)
        relocs = [('D', 0, '_h')]
        with self.assertRaisesRegex(ValueError, '--section'):
            matching.read_bindings(game, 16, 4, b'abcd', relocs, {'D': table})
        self.assertEqual(matching.read_bindings(game, 16, 4, b'abcd', relocs, {'D': table}, {'D': base + 20}),
                         ({'_h': '0x8c0a0000'}, {'D': f'{base + 20:#010x}'}))

    def test_sysrof_requires_intact_relocation_free_section(self):
        code = b'abcd'
        good = obj(code)
        self.assertEqual(compiler.program(good), (code, {'f': 0}))
        for bad in (good[:-1], good+b'!', good.replace(b'abcd', b'axcd'),
                    obj(code, rec(0xa0)), obj(code, rec(0x8c))):
            with self.subTest(bad=bad), self.assertRaises(ValueError):
                compiler.program(bad)

    def test_import_fixups_keep_addend_and_need_bindings(self):
        code = b'ab' + bytes(2) + struct.pack('<I', 12)
        names = rec(0x8c, b'\xc0\x02_h')
        fix = rec(0xa0, b'\x34' + (4).to_bytes(4, 'big') + compiler.RELOC + b'\x02\x00\x00\xff')
        made = obj(code, names + fix)
        self.assertEqual(compiler.linkable(made), (code, {'f': 0}, [('P', 4, '_h')], {}))
        with self.assertRaises(ValueError):
            compiler.program(made)
        linked = matching.link(code, [(4, '_h')], {'_h': '0x8c010000'})
        self.assertEqual(linked[4:], struct.pack('<I', 0x8c01000c))
        with self.assertRaisesRegex(ValueError, 'bindings'):
            matching.link(code, [(4, '_h')], {})
        split = rec(0x0c, b'\xc0\x02') + rec(0x8c, b'_h')
        self.assertEqual(compiler.linkable(obj(code, split + fix))[2], [('P', 4, '_h')])
        with self.assertRaises(ValueError):
            compiler.linkable(obj(code, rec(0x0c, b'\xc0\x02_h') + fix))
        odd = rec(0xa0, b'\x34' + (2).to_bytes(4, 'big') + compiler.RELOC + b'\x02\x00\x00\xff')
        with self.assertRaises(ValueError):
            compiler.linkable(obj(code, names + odd))
        two = [dict(offset='0x10', exports={'f': 0}, imports={'_g': '0x8c000000'}),
               dict(offset='0x20', exports={'g': 0}, imports={})]
        with self.assertRaisesRegex(ValueError, 'two addresses'):
            matching.bindings(two)

    def test_data_section_fixups_and_exports_link_in_order(self):
        def fix(off, kind, index):
            return b'\x34' + off.to_bytes(4, 'big') + compiler.RELOC + bytes([kind, 0, index, 255])
        code, table = b'ab' + bytes(6), bytes(4) + struct.pack('<I', 2)
        made = (rec(0x88, bytes(5) + (8).to_bytes(4, 'big') + bytes(7) + b'\x01P') +
                rec(0x88, bytes(5) + (8).to_bytes(4, 'big') + bytes(7) + b'\x01D') +
                rec(0x8c, b'\xc0\x02_h') +
                rec(0x94, bytes(7) + b'\x02_f' + b'\x00\x01\x20' + (4).to_bytes(4, 'big') + b'\x02_t') +
                rec(0x9a, bytes(4)) + rec(0x9c, b'\x80' + bytes(4) + b'\x08' + code) +
                rec(0xa0, fix(4, 0, 1)) + rec(0x9a, (1).to_bytes(4, 'big')) +
                rec(0x9c, b'\x80' + bytes(4) + b'\x08' + table) +
                rec(0xa0, fix(0, 2, 0) + fix(4, 0, 0)) + rec(0xff))
        relocs = [('P', 4, '$D'), ('D', 0, '_h'), ('D', 4, '$P')]
        self.assertEqual(compiler.linkable(made), (code, {'f': 0, 't': 'D+0x4'}, relocs, {'D': table}))
        base = analysis.BASE
        game = (bytes(16) + b'ab' + bytes(2) + struct.pack('<I', base + 32) + bytes(8) +
                struct.pack('<II', 0x8c0a0000, base + 18))
        self.assertEqual(matching.read_bindings(game, 16, 8, code, relocs, {'D': table}),
                         ({'_h': '0x8c0a0000'}, {'D': f'{base + 32:#010x}'}))
        item = dict(source='x.c', offset='0x10', imports={'_h': '0x8c0a0000'},
                    sections={'D': f'{base + 32:#010x}'}, exports={'f': 0, 't': 'D+0x4'})
        self.assertEqual(matching.spans(item, code, relocs, {'D': table}),
                         [(16, game[16:24]), (32, game[32:40])])
        self.assertEqual(matching.bindings([item])['_t'], base + 36)
        bad = game[:36] + struct.pack('<I', base + 20)
        with self.assertRaisesRegex(ValueError, 'two addresses'):
            matching.read_bindings(bad, 16, 8, code, relocs, {'D': table})

    def test_unit_without_code_needs_placed_data_outside_code_ranges(self):
        at = analysis.WINDOWS[0][1] + 6
        ram, text = f'{analysis.BASE + at:#010x}', b'data'
        made = (rec(0x88, bytes(5) + (4).to_bytes(4, 'big') + bytes(7) + b'\x01C') +
                rec(0x94, b'\x00\x00\x20' + bytes(4) + b'\x02_t') + rec(0x9a, bytes(4)) +
                rec(0x9c, b'\x80' + bytes(4) + b'\x04' + text) + rec(0xff))
        self.assertEqual(compiler.linkable(made), (b'', {'t': 'C+0x0'}, [], {'C': text}))
        with self.assertRaisesRegex(ValueError, 'Unsupported'):
            compiler.program(made)
        unit = dict(source='src/sdk/runtime/consts.c', offset=hex(at), size=0, exports={'t': 'C+0x0'},
                    sections={'C': ram}, sha256=hashlib.sha256(text).hexdigest())
        def check(**changes):
            with patch.object(matching.json, 'loads', return_value=[dict(unit, **changes)]):
                return matching.units()
        self.assertEqual(check(), [unit])
        for changes in (dict(offset=hex(at + 4)), dict(sections={}, exports={}), dict(size=-2),
                        dict(sections={'B': ram}, exports={'t': 'B+0x0'})):
            with self.assertRaisesRegex(ValueError, 'Invalid, overlapping'):
                check(**changes)
        for exports in ({}, {'t': 0}):
            with self.assertRaisesRegex(ValueError, 'Invalid exports'):
                check(exports=exports)
        game = bytes(at) + text
        self.assertEqual(matching.validate(unit, b'', {'t': 'C+0x0'}, game, [], {'C': text}), [(at, text)])
        self.assertEqual(matching.read_bindings(game, at, 0, b'', [], {'C': text}, {'C': analysis.BASE + at}),
                         ({}, {'C': ram}))
        with self.assertRaisesRegex(ValueError, 'Mismatch'):
            matching.validate(unit, b'', {'t': 'C+0x0'}, bytes(at + 4), [], {'C': text})
        with self.assertRaisesRegex(ValueError, 'Wrong compiled size'):
            matching.validate(dict(unit, size=4), b'', {'t': 'C+0x0'}, None, [], {'C': text})
        low = dict(unit, offset='0x10', sections={'C': f'{analysis.BASE + 16:#010x}'})
        with self.assertRaisesRegex(ValueError, 'code range'):
            matching.validate(low, b'', {'t': 'C+0x0'}, None, [], {'C': text})

    def test_named_data_sections_keep_their_names(self):
        def made(name):
            return (rec(0x88, bytes(5) + (2).to_bytes(4, 'big') + bytes(7) + b'\x01P') +
                    rec(0x88, bytes(5) + (4).to_bytes(4, 'big') + bytes(7) + bytes([len(name)]) + name) +
                    rec(0x94, bytes(7) + b'\x02_f' + b'\x00\x01\x20' + bytes(4) + b'\x02_t') +
                    rec(0x9a, bytes(4)) + rec(0x9c, b'\x80' + bytes(4) + b'\x02ab') +
                    rec(0x9a, (1).to_bytes(4, 'big')) + rec(0x9c, b'\x80' + bytes(4) + b'\x04data') + rec(0xff))
        self.assertEqual(compiler.linkable(made(b'DSG_INIT_')),
                         (b'ab', {'f': 0, 't': 'DSG_INIT_+0x0'}, [], {'DSG_INIT_': b'data'}))
        for name in (b'P', b'PSG', b'XSG', b'D$A'):
            with self.assertRaisesRegex(ValueError, 'Unsupported'):
                compiler.linkable(made(name))
        ram = f'{analysis.BASE + 32:#010x}'
        item = dict(source='x.c', offset='0x10', sections={'DSG_INIT_': ram}, exports={'f': 0, 't': 'DSG_INIT_+0x2'})
        self.assertEqual(matching.bindings([item])['_t'], analysis.BASE + 34)

    def test_only_section_bounds_share_an_address(self):
        ram = f'{analysis.BASE + 16:#010x}'
        def check(name):
            return matching.bindings([dict(source='x.c', offset='0x10', exports={'f': 0}, imports={name: ram})])
        self.assertEqual(check('__END_R32')['__END_R32'], analysis.BASE + 16)
        for name in ('_other', '__START_'):
            with self.assertRaisesRegex(ValueError, 'share address'):
                check(name)

    def test_sdk_hint_masks_only_relocations_and_requires_unique_hit(self):
        a = bytes(range(32)) + b'abcd' + bytes(range(40))
        b = a[:32] + bytes(4) + a[36:]
        self.assertEqual(sdk.locate(b'xx'+a, b, [32]), 2)
        self.assertIsNone(sdk.locate(a+a, b, [32]))
        self.assertIsNone(sdk.locate(a, b, []))
        self.assertIsNone(sdk.locate(a[:-1]+b'X', b, [32]))

    def test_sh4_delayed_branch_and_aligned_literal(self):
        self.assertEqual(analysis.decode(struct.pack('<H', 0x8ffe), 0), 'bf/s 0x0')
        self.assertEqual(analysis.pool(2, 0xd301), 8)
        self.assertEqual(analysis.decode(struct.pack('<H', 0x647e), 0), 'exts.b r7,r4')


class AssemblyTests(unittest.TestCase):
    SOURCE = ('\t.text\n\t.global _f\n_f:\n\tmov.l .L1,r1\n\tmov.l .L2,r2\n\tjmp @r1\n\tnop\n'
              '.Lin:\n\trts\n\tnop\n\t.align 2\n.L1:\t.long _h\n.L2:\t.long .Lin+2\n')

    def test_raw_data_directives_are_refused(self):
        assembler.check_source(self.SOURCE, 'x.s')
        assembler.check_source(self.SOURCE + '\tmov.w .Lw,r3\n.Lw:\t.short 0xba\n', 'x.s')
        for bad in ('\t.word 0x0009\n', 'x:\t.byte 1\n', '\t.incbin "a"\n', '\t.short 9\n',
                    '.Lw:\t.short 9\n', '\tmov.w .Lw,r3\n.Lw:\t.short 9, 9\n',
                    '\tnop; .byte 9\n', '\t.4byte 9\n', '\t.uaword 9\n', '\t.macro m\n',
                    '/* x */ .int 9\n', '1: 2: .quad 9\n',
                    '! mov.w .Lw,r3\n.Lw:\t.short 9\n', '/* mov.w .Lw,r3 */\n.Lw:\t.short 9\n'):
            with self.subTest(bad=bad), self.assertRaisesRegex(ValueError, 'not allowed'):
                assembler.check_source(self.SOURCE + bad, 'x.s')

    def test_assembly_unit_takes_no_strategy(self):
        unit = dict(source='src/x.s', offset='0x0', size=4, exports={'f': 0}, strategy='size',
                    sha256='0' * 64)
        with tempfile.TemporaryDirectory(dir=disc.ROOT / 'src') as tmp, \
                patch.object(matching.json, 'loads') as loads:
            path = Path(tmp) / 'x.s'
            path.write_text(self.SOURCE)
            unit['source'] = str(path.relative_to(disc.ROOT))
            loads.return_value = [unit]
            with self.assertRaisesRegex(ValueError, 'no strategy'):
                matching.units()

    def test_assembled_pool_words_become_fixups(self):
        try:
            assembler.assembler()
        except ValueError:
            self.skipTest('no SH-4 GNU assembler')
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / 'x.s'
            path.write_text(self.SOURCE)
            code, exports, relocs, data = compiler.compile_unit(path, relocs=True)
        self.assertEqual((exports, data), ({'f': 0}, {}))
        self.assertEqual(relocs, [('P', 12, '_h'), ('P', 16, '$P')])
        self.assertEqual(struct.unpack_from('<II', code, 12), (0, 0xa))
        linked = matching.link(code, [(12, '_h'), (16, '$P')], {'_h': '0x8c0a0000'},
                               {'P': '0x8c010000'})
        self.assertEqual(struct.unpack_from('<II', linked, 12), (0x8c0a0000, 0x8c01000a))


if __name__ == '__main__':
    unittest.main()
