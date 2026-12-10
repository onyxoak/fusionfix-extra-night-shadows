"""Use real current-upstream and qualified private material fixtures."""
from pathlib import Path
import sys
import unittest
from AppendPrivate391 import append, parse, record

UPSTREAM = Path(sys.argv.pop(1))
DONOR = Path(sys.argv.pop(1))


class TemporalPreservation(unittest.TestCase):
    def test_all_materials_preserve_upstream_programs_and_bindings(self):
        files = list(DONOR.glob('*.fxc'))
        self.assertEqual(len(files), 27)
        for donor in files:
            with self.subTest(material=donor.name):
                original = (UPSTREAM / donor.name).read_bytes()
                output, receipt = append(original, donor.read_bytes())
                before, after = parse(original), parse(output)
                for stage in ('vertex', 'pixel'):
                    self.assertEqual([record(original, f) for f in before[stage]],
                        [record(output, f) for f in after[stage][:len(before[stage])]])
                self.assertFalse(receipt['runtime_verified'])
                self.assertFalse(receipt['projection_binding_verified'])

    def test_duplicate_append_refused(self):
        a = (UPSTREAM / 'gta_default.fxc').read_bytes()
        b = (DONOR / 'gta_default.fxc').read_bytes()
        output, _ = append(a, b)
        with self.assertRaisesRegex(ValueError, 'already contains'):
            append(output, b)

    def test_missing_binding_declaration_refused(self):
        a = (UPSTREAM / 'gta_default.fxc').read_bytes()
        b = (DONOR / 'gta_default.fxc').read_bytes()
        self.assertIn(b'gWorld\0', b)
        with self.assertRaisesRegex(ValueError, 'binding declaration mismatch'):
            append(a, b.replace(b'gWorld\0', b'qWorld\0'))

    def test_truncated_upstream_refused(self):
        a = (UPSTREAM / 'gta_default.fxc').read_bytes()
        b = (DONOR / 'gta_default.fxc').read_bytes()
        for size in (0, 4, 20, len(a) // 2):
            with self.subTest(size=size), self.assertRaises(ValueError):
                append(a[:size], b)


if __name__ == '__main__':
    unittest.main()
