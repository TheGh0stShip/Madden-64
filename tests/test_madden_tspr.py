import importlib.util
import json
import sys
import unittest
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
SPEC = importlib.util.spec_from_file_location(
    "madden_tspr", ROOT / "tools/madden_tspr.py"
)
TSPR = importlib.util.module_from_spec(SPEC)
sys.modules[SPEC.name] = TSPR
SPEC.loader.exec_module(TSPR)
EXPANDED_RECORDS = ROOT / "build/us/extracted_records"


@unittest.skipUnless((EXPANDED_RECORDS / "manifest.json").is_file(),
                     "requires extracted records")
class RetailTsprTests(unittest.TestCase):
    def test_both_sprites_round_trip_semantically(self):
        manifest = json.loads((EXPANDED_RECORDS / "manifest.json").read_text())
        entries = [entry for entry in manifest["entries"]
                   if entry["kind"] == "tspr_sprite"]
        self.assertEqual(len(entries), 2)
        counts = []
        for entry in entries:
            original = (EXPANDED_RECORDS / entry["path"]).read_bytes()
            sprite = TSPR.decode(original)
            counts.append((len(sprite.channels), len(sprite.records_s16)))
            self.assertEqual(TSPR.encode(sprite), original)
            self.assertEqual(TSPR.encode(TSPR.from_json(TSPR.to_json(sprite))), original)
        self.assertEqual(counts, [(14, 14), (2, 35)])


if __name__ == "__main__":
    unittest.main()
