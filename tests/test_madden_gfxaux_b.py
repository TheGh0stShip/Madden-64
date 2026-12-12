import collections
import importlib.util
import json
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SPEC = importlib.util.spec_from_file_location("madden_gfxaux_b", ROOT / "tools/madden_gfxaux_b.py")
GFX = importlib.util.module_from_spec(SPEC)
sys.modules[SPEC.name] = GFX
SPEC.loader.exec_module(GFX)
EXPANDED_RECORDS = ROOT / "build/us/extracted_records"

EXPECTED_COUNTS = {
    "uniform_palette": 78,   # 77 x 896 (records 76..152) + record 219 (768)
    "ci8_texture": 16,       # records 65..72, 209..216
    "palette_tail": 5,       # records 73, 74, 75, 217, 218
    "bitmap_font": 2,        # records 63, 64
    "ci4_texture": 1,        # record 4
}


class SyntheticTests(unittest.TestCase):
    def test_color_bits(self):
        for v in (0, 1, 0xFFFF, 0x8421, 0x07C1):
            self.assertEqual(GFX.color_encode(GFX.color_decode(v)), v)

    def test_font_round_trip(self):
        data = bytes([3, 1, 0xE0, 0xA0, 0xE0, 0x40, 0x40, 0x40])
        rec = GFX.decode(data)
        self.assertEqual(rec.subtype, "bitmap_font")
        self.assertEqual(GFX.encode(GFX.from_json(json.loads(json.dumps(GFX.to_json(rec))))), data)


@unittest.skipUnless((EXPANDED_RECORDS / "manifest.json").is_file(), "requires extracted records")
class RetailArchive3Tests(unittest.TestCase):
    def test_every_record_round_trips(self):
        manifest = json.loads((EXPANDED_RECORDS / "manifest.json").read_text())
        entries = [e for e in manifest["entries"]
                   if e["kind"] == "graphics_auxiliary" and e["archive"] == 3]
        self.assertEqual(len(entries), 102)
        counts = collections.Counter()
        for entry in entries:
            data = (EXPANDED_RECORDS / entry["path"]).read_bytes()
            rec = GFX.decode(data)
            counts[rec.subtype] += 1
            text = json.dumps(GFX.to_json(rec))
            self.assertNotIn("base64", text)
            self.assertEqual(GFX.encode(GFX.from_json(json.loads(text))), data,
                             f"record {entry['index']}")
        self.assertEqual(dict(counts), EXPECTED_COUNTS)



class GfxAuxBAccountTests(unittest.TestCase):
    def test_account_all_semantic(self):
        data = bytes(range(128))
        self.assertEqual(GFX.account(data), {"semantic": 128, "derived": 0, "residue": 0})

if __name__ == "__main__":
    unittest.main()
