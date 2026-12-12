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

    def test_app_com_are_source_not_residue(self):
        frame = "FFC0000B080001000101011100FFDA0008010100003F00 12 FFD9"
        jfif = "FFE00010 4A46494600 0101 00 0001 0001 0000"
        adobe = "FFEE000E 41646F6265 0064 0000 0000 01"
        other = "FFE10008 4142434400 00"
        com = "FFFE0004 6869"
        jpeg = bytes.fromhex("FFD8" + jfif + adobe + other + com + frame)
        self.assertEqual(JPEG.metadata_residue_bytes(jpeg), 0)
        meta = JPEG.metadata(jpeg)
        self.assertEqual([m["type"] for m in meta],
                         ["JFIF", "Adobe", "APP1", "COM"])
        self.assertEqual(meta[0]["version"], "1.01")
        self.assertEqual(meta[1]["transform"], 1)
        self.assertEqual(meta[2]["identifier"], "ABCD")
        self.assertEqual(meta[3]["text"], "hi")
        with self.assertRaises(ValueError):
            JPEG.metadata_residue_bytes(jpeg + b"\0")

    def test_photoshop_irb_round_trip_and_mutation(self):
        body = (b"Photoshop 3.0\0"
                + b"8BIM\x03\xed\x00\x00" + (16).to_bytes(4, "big")
                + bytes.fromhex("00480000000100010048000000010001")
                + b"8BIM\x04\x06\x00\x00" + (7).to_bytes(4, "big")
                + bytes.fromhex("00060001000101") + b"\0"
                + b"8BIM\x07\xd0\x06Path 1\x00" + (26).to_bytes(4, "big")
                + bytes(26)
                + b"8BIM\x12\x34\x00\x00" + (3).to_bytes(4, "big")
                + b"abc\0")
        blocks = JPEG.parse_photoshop(body)
        self.assertEqual([b["name"] for b in blocks],
                         ["ResolutionInfo", "JPEGQuality", "PathInfo",
                          "Unknown"])
        self.assertEqual(blocks[0]["h_res_fixed"], 72 << 16)
        self.assertEqual(blocks[1]["quality"], 6)
        self.assertEqual(blocks[2]["pascal_name"], "Path 1")
        self.assertEqual(JPEG.build_photoshop(json.loads(json.dumps(blocks))),
                         body)
        blocks[1]["quality"] = 9
        rebuilt = JPEG.build_photoshop(blocks)
        self.assertEqual(JPEG.parse_photoshop(rebuilt)[1]["quality"], 9)
        for bad in (body[:-1], body[:-1] + b"\1", body.replace(b"8BIM", b"8BIX", 1),
                    body[:30]):
            with self.assertRaises(ValueError):
                JPEG.parse_photoshop(bad)

    def test_bad_segment_length_rejected(self):
        with self.assertRaises(ValueError):
            JPEG.inspect(bytes.fromhex("FFD8 FFFE00FF 00 FFD9"))
        with self.assertRaises(ValueError):
            JPEG.inspect(bytes.fromhex("FFD8 FFFE0001 FFD9"))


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
            JPEG.metadata(semantic)
            size = JPEG.decode_check(semantic)
            if size is not None:
                self.assertEqual(size, (info.width, info.height))

    def test_metadata_residue_is_accounted(self):
        manifest = json.loads((EXPANDED_RECORDS / "manifest.json").read_text())
        total = sum(JPEG.metadata_residue_bytes((EXPANDED_RECORDS / e["path"]).read_bytes())
                    for e in manifest["entries"] if e["kind"] == "jpeg_image")
        self.assertEqual(total, 0)  # APPn/COM are standard source


@unittest.skipUnless((EXPANDED_RECORDS / "manifest.json").is_file(),
                     "requires extracted records")
class RetailPhotoshopTests(unittest.TestCase):
    def test_all_app13_parse_into_resources_exactly(self):
        manifest = json.loads((EXPANDED_RECORDS / "manifest.json").read_text())
        segments = total = 0
        for entry in manifest["entries"]:
            if entry["kind"] != "jpeg_image":
                continue
            data = (EXPANDED_RECORDS / entry["path"]).read_bytes()
            for marker, body in JPEG.segments(data):
                if marker != 0xED:
                    continue
                blocks = JPEG.parse_photoshop(body)
                self.assertEqual(JPEG.build_photoshop(
                    json.loads(json.dumps(blocks))), body)
                self.assertTrue(all(b["name"] != "Unknown" for b in blocks))
                for block in blocks:
                    if "jpeg_hex" in block:
                        JPEG.inspect(bytes.fromhex(block["jpeg_hex"]))
                segments += 1
                total += len(body) + 4
        self.assertEqual((segments, total), (6, 35378))



_ACCT_ROOT = Path(__file__).resolve().parents[1] / "build/us/extracted_records"


def _lane29_records(module_name):
    sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
    import semantic_formats
    manifest = json.loads((_ACCT_ROOT / "manifest.json").read_text())
    for item in manifest["entries"]:
        codec = semantic_formats.codec_for(item["kind"], item["archive"], item["index"])
        if codec is not None and codec.module == module_name:
            yield item["path"], (_ACCT_ROOT / item["path"]).read_bytes()


@unittest.skipUnless((_ACCT_ROOT / "manifest.json").exists(), "extracted records missing")
class Lane29AccountTest(unittest.TestCase):
    """account() sums exactly, matches the registered residue hook, and every derived
    byte is regenerated or rejected when mutated (round 6 lane 29)."""

    def _roundtrip(self, data):
        if "madden_jpeg" == "madden_roster":
            return JPEG.from_json(JPEG.to_json(data))
        if "madden_jpeg" == "madden_jpeg":
            JPEG.inspect(data)
            return data
        return JPEG.encode(JPEG.decode(data))

    def test_account_and_derived_mutation(self):
        sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
        import semantic_formats
        seen = 0
        for path, data in _lane29_records("madden_jpeg"):
            seen += 1
            acc = JPEG.account(data)
            self.assertEqual(sum(acc.values()), len(data), path)
            self.assertTrue(all(v >= 0 for v in acc.values()), path)
            item = next(e for e in json.loads((_ACCT_ROOT / "manifest.json").read_text())["entries"]
                        if e["path"] == path) if seen == 1 else None
            if item is not None:
                codec = semantic_formats.codec_for(item["kind"], item["archive"], item["index"])
                self.assertEqual(acc["residue"], codec.residue_bytes(data), path)
            positions = JPEG.derived_positions(data)
            if "madden_jpeg" != "madden_replay":
                self.assertEqual(acc["derived"], len(positions), path)
            for pos in positions[::max(1, len(positions) // 64)]:
                bad = bytearray(data)
                bad[pos] ^= 0xFF
                try:
                    out = self._roundtrip(bytes(bad))
                except (ValueError, AssertionError, KeyError, IndexError):
                    continue
                self.assertEqual(out, data, f"{path} derived byte 0x{pos:X} carried")
        self.assertGreater(seen, 0)


if __name__ == "__main__":
    unittest.main()
