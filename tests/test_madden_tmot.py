import importlib.util
import json
import sys
import unittest
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
SPEC = importlib.util.spec_from_file_location(
    "madden_tmot", ROOT / "tools/madden_tmot.py"
)
TMOT = importlib.util.module_from_spec(SPEC)
sys.modules[SPEC.name] = TMOT
SPEC.loader.exec_module(TMOT)
EXPANDED_RECORDS = ROOT / "build/us/extracted_records"
SEMANTIC_ASSETS = ROOT / "build/us/decompiled_assets"


class MaddenTmotTests(unittest.TestCase):
    def test_synthetic_round_trip(self):
        animation = TMOT.Animation(
            (TMOT.Channel(0x1234, (0x0200, 1, 2, 0xBF00)),),
            (tuple((index, -index, index * 2, 0) for index in range(14)),),
        )
        self.assertEqual(TMOT.decode(TMOT.encode(animation)), animation)
        self.assertEqual(TMOT.from_json(TMOT.to_json(animation)), animation)


@unittest.skipUnless((EXPANDED_RECORDS / "manifest.json").is_file()
                     and (SEMANTIC_ASSETS / "manifest.json").is_file(),
                     "requires extracted and semantic records")
class RetailTmotTests(unittest.TestCase):
    def test_all_67_animations_round_trip_semantically(self):
        manifest = json.loads((EXPANDED_RECORDS / "manifest.json").read_text())
        entries = [entry for entry in manifest["entries"]
                   if entry["kind"] == "tmot_animation"]
        self.assertEqual(len(entries), 67)
        channels = frames = 0
        vector_counts = set()
        for entry in entries:
            original = (EXPANDED_RECORDS / entry["path"]).read_bytes()
            animation = TMOT.decode(original)
            channels += len(animation.channels)
            frames += len(animation.frames)
            vector_counts.update(len(frame) for frame in animation.frames)
            self.assertEqual(TMOT.encode(animation), original)
            self.assertEqual(
                TMOT.encode(TMOT.from_json(TMOT.to_json(animation))), original
            )
        self.assertEqual(channels, 208)
        self.assertEqual(frames, 4292)
        self.assertEqual(vector_counts, {14, 15})


if __name__ == "__main__":
    unittest.main()
