import importlib.util
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
SPEC = importlib.util.spec_from_file_location(
    "madden_tail_archive", ROOT / "tools/madden_tail_archive.py")
TAIL = importlib.util.module_from_spec(SPEC)
sys.modules[SPEC.name] = TAIL
SPEC.loader.exec_module(TAIL)
ROM = ROOT / "Madden Football 64 (USA).z64"


@unittest.skipUnless(ROM.is_file(), "requires verified retail ROM")
class MaddenTailArchiveTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.stored = ROM.read_bytes()[0xBFE9D6:0xBFEDBC]

    def test_all_four_records_round_trip_semantically(self):
        source = TAIL.decode(self.stored)
        self.assertEqual(TAIL.encode(source), self.stored)
        self.assertEqual([record["kind"] for record in source["records"]],
                         ["zero_fill", "zero_fill", "rgba5551", "i4"])
        self.assertEqual(len(source["records"][2]["pixels"]), 24)
        self.assertEqual(len(source["records"][3]["texels"]), 64)

    def test_semantic_validation_rejects_invalid_i4_texel(self):
        source = TAIL.decode(self.stored)
        source["records"][3]["texels"][0][0] = 16
        with self.assertRaisesRegex(ValueError, "nibble"):
            TAIL.encode(source)

    def test_expanded_asset_accounting_is_source_derived(self):
        source = TAIL.decode(self.stored)
        self.assertEqual(TAIL.account(source), {
            "records": 4, "bytes": 2848, "semantic": 2816,
            "derived": 32, "residue": 0,
        })
