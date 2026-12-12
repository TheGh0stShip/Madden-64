import importlib.util
import json
import sys
import unittest
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
SPEC = importlib.util.spec_from_file_location(
    "madden_jpeg", ROOT / "tools/madden_jpeg.py"
)
JPEG = importlib.util.module_from_spec(SPEC)
sys.modules[SPEC.name] = JPEG
SPEC.loader.exec_module(JPEG)
EXPANDED_RECORDS = ROOT / "build/us/extracted_records"
SEMANTIC_ASSETS = ROOT / "build/us/decompiled_assets"


class MaddenJpegTests(unittest.TestCase):
    def test_truncated_jpeg_is_rejected(self):
        with self.assertRaises(ValueError):
            JPEG.inspect(bytes.fromhex(
                "FFD8 FFC0000B 080001000101011100 FFDA0008 0101000000"
            ))


@unittest.skipUnless((EXPANDED_RECORDS / "manifest.json").is_file()
                     and (SEMANTIC_ASSETS / "manifest.json").is_file(),
                     "requires extracted and semantic records")
class RetailJpegTests(unittest.TestCase):
    def test_all_43_jpegs_are_complete_standard_sources(self):
        manifest = json.loads((EXPANDED_RECORDS / "manifest.json").read_text())
        entries = [entry for entry in manifest["entries"]
                   if entry["kind"] == "jpeg_image"]
        self.assertEqual(len(entries), 43)
        for entry in entries:
            original = (EXPANDED_RECORDS / entry["path"]).read_bytes()
            semantic = (SEMANTIC_ASSETS / entry["path"]).read_bytes()
            info = JPEG.inspect(semantic)
            self.assertEqual(semantic, original)
            self.assertEqual(info.frame_marker, "0xFFC0")
            self.assertEqual(info.precision, 8)
            self.assertEqual(info.components, 3)


if __name__ == "__main__":
    unittest.main()
