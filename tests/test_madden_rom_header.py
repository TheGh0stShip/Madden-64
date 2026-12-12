import importlib.util
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SPEC = importlib.util.spec_from_file_location(
    "madden_rom_header", ROOT / "tools/madden_rom_header.py")
HEADER = importlib.util.module_from_spec(SPEC)
sys.modules[SPEC.name] = HEADER
SPEC.loader.exec_module(HEADER)
ROM = ROOT / "Madden Football 64 (USA).z64"


@unittest.skipUnless(ROM.is_file(), "requires verified retail ROM")
class MaddenRomHeaderTests(unittest.TestCase):
    def test_header_round_trips_as_semantic_fields(self):
        original = ROM.read_bytes()[:64]
        source = HEADER.decode(original)
        self.assertEqual(HEADER.encode(source), original)
        self.assertEqual(source["title"], "MADDEN 64")
        self.assertEqual(source["entry_point"], "0x80200400")
        self.assertEqual(source["media_format"], "N")
        self.assertEqual(source["game_code"], "8ME")

    def test_invalid_title_is_rejected(self):
        source = HEADER.decode(ROM.read_bytes()[:64])
        source["title"] = "X" * 21
        with self.assertRaisesRegex(ValueError, "title"):
            HEADER.encode(source)
