"""Integration checks for linked reference identity and the VC8 register-convention control."""
from pathlib import Path
import shutil
import struct
import tempfile
import unittest
from unittest.mock import patch

import ltcgcheck as ltcg


JPEG = ltcg.daodb.REPO / 'third_party/src/libjpeg-6b/jpeg-6b'


@unittest.skipUnless(JPEG.is_dir() and ltcg.daodb.EXE.is_file(), 'requires project libjpeg-6b sources and game')
class RegisterConventionTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        parent = ltcg.daodb.check_work(ltcg.daodb.REPO / 'build/out/tmp')
        parent.mkdir(parents=True, exist_ok=True)
        work = tempfile.TemporaryDirectory(prefix='ltcg-test-', dir=parent)
        cls.addClassCleanup(work.cleanup)
        cls.folder = Path(work.name)
        includes = cls.folder / 'include'
        includes.mkdir()
        shutil.copyfile(JPEG / 'jconfig.vc', includes / 'jconfig.h')
        flags = '// FLAGS: /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR /TC /Ithird_party/src/libjpeg-6b/jpeg-6b'
        cls.source = flags + '\n' + (JPEG / 'jcmarker.c').read_text()
        for name, address in [('emit_byte', '009FC250'), ('emit_marker', '009FC290'), ('write_file_trailer', '009FCA30')]:
            definition = cls.source.index('\n' + name + ' (')
            declaration = cls.source.rindex('\n', 0, definition)
            cls.source = cls.source[:declaration] + '\n// FUNCTION: 0x' + address + cls.source[declaration:]
        cls.idx = ltcg.source_index()
        cls.pe = ltcg.Pe(ltcg.daodb.EXE)

    def run_source(self, source):
        path = self.folder / 'candidate.cpp'
        path.write_text(source)
        report = ltcg.check(path, self.idx, self.pe)
        self.assertNotIn('error', report, report.get('error'))
        return report

    def test_registers_and_opaque_boundary(self):
        baseline = self.run_source(self.source)
        self.assertTrue(all(r['match'] for r in baseline['results']))
        self.assertEqual([53, 28, 16], [r['size'] for r in baseline['results']])
        self.assertEqual(2, baseline['results'][1]['references'])
        self.assertTrue(baseline['stubs'])
        # Vary every native stub byte, keeping symbol identities and addresses fixed.
        make_object = ltcg.opaque_object
        def alternate(path, names):
            make_object(path, names)
            data = bytearray(path.read_bytes())
            length, offset = struct.unpack_from('<II', data, 20 + 16)
            data[offset:offset + length] = bytes(length)
            path.write_bytes(data)
        with patch.object(ltcg, 'opaque_object', alternate):
            self.assertEqual(baseline, self.run_source(self.source))

    def test_wrong_linked_callee(self):
        # Same source, same IL and same machine code. Bind emit_byte to a different real entry.
        report = self.run_source(self.source.replace('FUNCTION: 0x009FC250', 'FUNCTION: 0x009FC2B0'))
        marker = next(r for r in report['results'] if r['address'] == '0x009FC290')
        self.assertFalse(marker['match'])
        self.assertEqual(0, marker['byte_diffs'])
        self.assertEqual(2, len(marker['errors']))
        for problem in marker['errors']:
            self.assertIn('resolves to 0x009fc2b0, the original has 0x009fc250', problem)

    def test_three_translation_units(self):
        # Keep IJG's callers, but give the two helpers external linkage so their register
        # convention can only be inferred across translation units during the link.
        start_byte = self.source.index('// FUNCTION: 0x009FC250')
        start_marker = self.source.index('// FUNCTION: 0x009FC290')
        end_marker = self.source.index('LOCAL(void)\nemit_2bytes')
        prefix = self.source[:start_byte]
        byte_decl = 'void emit_byte(j_compress_ptr, int);\n'
        marker_decl = 'void emit_marker(j_compress_ptr, JPEG_MARKER);\n'
        byte = self.folder / 'byte.cpp'
        marker = self.folder / 'marker.cpp'
        callers = self.folder / 'callers.cpp'
        byte.write_text(prefix + self.source[start_byte:start_marker].replace('LOCAL(void)', 'void'))
        marker.write_text(prefix + byte_decl + self.source[start_marker:end_marker].replace('LOCAL(void)', 'void'))
        callers.write_text(prefix + byte_decl + marker_decl + self.source[end_marker:])
        index = dict(self.idx)
        index.update({0x009FC250: [byte], 0x009FC290: [marker], 0x009FCA30: [callers]})
        report = ltcg.check(marker, index, self.pe)
        self.assertNotIn('error', report, report.get('error'))
        r, = report['results']
        self.assertTrue(r['match'])
        self.assertFalse(r['root'])
        self.assertEqual((28, 2), (r['size'], r['references']))
        flags = prefix.splitlines()[0].removeprefix('// FLAGS: ').split()
        code, output, obj, _ = ltcg.dc.compile_unit(marker, flags + ['/I' + str(self.folder / 'include')], self.folder)
        self.assertEqual(0, code, output)
        native = ltcg.Coff(obj)
        self.assertEqual(32, len(native.sections[native.defined('_emit_marker')['section']]['data']))


if __name__ == '__main__':
    unittest.main()
