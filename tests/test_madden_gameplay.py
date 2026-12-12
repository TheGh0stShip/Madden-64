import hashlib
import importlib.util
import json
import struct
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SPEC = importlib.util.spec_from_file_location("madden_gameplay", ROOT / "tools/madden_gameplay.py")
GP = importlib.util.module_from_spec(SPEC)
sys.modules[SPEC.name] = GP
SPEC.loader.exec_module(GP)
EXPANDED_RECORDS = ROOT / "build/us/extracted_records"


class SyntheticFontTests(unittest.TestCase):
    def test_round_trip(self):
        glyphs = (((0, 1, 2, 3), (4, 5, 6, 7)), ((8, 9, 10, 11), (12, 13, 14, 15)))
        font = GP.Font(2, 1, 2, 4, 1, tuple(range(96)), (0, 480),
                       tuple(tuple((i, 31 - i, i & 7) if i else (0, 0, 0) for i in range(16))
                             for _ in range(16)),
                       (0, 0), glyphs)
        self.assertEqual(GP.decode(GP.encode(font)), font)
        self.assertEqual(GP.from_json(json.loads(json.dumps(GP.to_json(font)))), font)

    def _font(self):
        glyphs = (((0, 1, 2, 3), (4, 5, 6, 7)), ((8, 9, 10, 11), (12, 13, 14, 15)))
        return GP.Font(2, 1, 2, 4, 1, tuple(range(96)), (0, 480),
                       tuple(tuple((i, 31 - i, i & 7) if i else (0, 0, 0) for i in range(16))
                             for _ in range(16)),
                       (0, 0), glyphs)

    def test_field_offsets_match_loader(self):
        # Offsets the loader (render_state_consume.c) walks: palette at src+10 words
        # after the advance table, palette block size jumps to the image block,
        # pixels after a fixed 12-byte image header.
        data = GP.encode(self._font())
        self.assertEqual(struct.unpack_from("<6H", data, 0), (0xA501, 2, 1, 2, 4, 1))
        self.assertEqual(struct.unpack_from("<H", data, 0x0C + 2 * 5)[0], 5)
        self.assertEqual(struct.unpack_from("<2I", data, 0xCC), (16, 8))
        psize = struct.unpack_from("<I", data, 0xD4)[0]
        self.assertEqual(0xD4 + psize, 0x2E0)
        self.assertEqual(0x0CC + 10 * 2, GP.PALETTE_OFFSET)
        self.assertEqual(struct.unpack_from("<4H", data, 0xD8), (0, 480, 256, 1))
        # colour 1 of palette 0 = (1,30,1), STP 0 (not black)
        self.assertEqual(struct.unpack_from("<H", data, 0xE2)[0], 1 | 30 << 5 | 1 << 10)

    def test_stp_bit_derived(self):
        pal = tuple(tuple((0, 0, 0) if i in (0, 3) else (5, 5, 5) for i in range(16)) for _ in range(16))
        font = GP.Font(2, 1, 2, 4, 1, tuple(range(96)), (0, 480), pal, (0, 0), self._font().glyphs)
        data = GP.encode(font)
        self.assertEqual(struct.unpack_from("<H", data, 0xE0)[0], 0)        # index 0: transparent
        self.assertEqual(struct.unpack_from("<H", data, 0xE6)[0], 0x8000)   # opaque black
        self.assertEqual(GP.decode(data), font)
        for off, val in ((0xE0, 0x8000), (0xE6, 0), (0xE2, 0x8000 | 5 * 0x421)):
            bad = bytearray(data); struct.pack_into("<H", bad, off, val)
            with self.assertRaises(GP.FontError):
                GP.decode(bytes(bad))
        # pixels: row 0 = glyph0 bytes then glyph1 bytes, low nibble left
        self.assertEqual(data[0x2EC:0x2F0], bytes([0x10, 0x32, 0x98, 0xBA]))
        self.assertEqual(len(data), 0x2EC + 4 * 2)

    def test_rejects_corruption(self):
        data = bytearray(GP.encode(self._font()))
        for off, val in ((0, 0xA502), (0xCC, 0x11), (0xD0, 9), (0xD4, 0x20E), (0xDC, 255),
                         (0xDE, 2), (0x2E8, 3), (0x2EA, 3)):
            bad = bytearray(data)
            struct.pack_into("<H", bad, off, val)
            with self.assertRaises(GP.FontError):
                GP.decode(bytes(bad))
        with self.assertRaises(GP.FontError):
            GP.decode(bytes(data) + b"\0")
        doc = GP.to_json(self._font())
        doc["format"] = "madden64-font/v3"
        with self.assertRaises(GP.FontError):
            GP.from_json(doc)

    def test_tim_flags_and_zero_residue(self):
        self.assertEqual(GP.tim_flags(0, True), 8)
        self.assertEqual(GP.parse_tim_flags(8), (0, True))
        self.assertEqual(GP.parse_tim_flags(1), (1, False))
        with self.assertRaises(GP.FontError):
            GP.parse_tim_flags(0x18)
        data = GP.encode(self._font())
        self.assertEqual(GP.converter_residue_bytes(data), 0)
        for flags in (0, 1, 9, 0x108):  # no CLUT / 8bpp / reserved bits
            bad = bytearray(data)
            struct.pack_into("<I", bad, 0xD0, flags)
            with self.assertRaises(GP.FontError):
                GP.decode(bytes(bad))
        # VRAM placement is authored source: mutating it round-trips.
        font = GP.from_json({**GP.to_json(self._font()), "clut_vram": {"x": 320, "y": 7},
                             "image_vram": {"x": 640, "y": 256}})
        out = GP.encode(font)
        self.assertEqual(struct.unpack_from("<2H", out, 0xD8), (320, 7))
        self.assertEqual(struct.unpack_from("<2H", out, 0x2E4), (640, 256))
        self.assertEqual(GP.decode(out), font)

    def test_json_names_have_no_unk(self):
        doc = GP.to_json(self._font())
        self.assertFalse([k for k in doc if "unk" in k or k.startswith("field_")])


@unittest.skipUnless((EXPANDED_RECORDS / "manifest.json").is_file(), "requires extracted records")
class RetailFontTests(unittest.TestCase):
    def test_both_records_round_trip(self):
        manifest = json.loads((EXPANDED_RECORDS / "manifest.json").read_text())
        entries = [e for e in manifest["entries"] if e["kind"] == "gameplay_table"]
        self.assertEqual(len(entries), 2)
        for entry in entries:
            data = (EXPANDED_RECORDS / entry["path"]).read_bytes()
            self.assertEqual(hashlib.sha256(data).hexdigest(), entry["expanded_sha256"])
            font = GP.decode(data)
            self.assertEqual(GP.encode(font), data)
            doc = json.loads(json.dumps(GP.to_json(font)))
            self.assertEqual(GP.encode(GP.from_json(doc)), data)
            self.assertEqual(GP.converter_residue_bytes(data), 0)
            self.assertEqual(sorted(doc["glyphs"])[0], "!")
            self.assertEqual(len(doc["glyphs"]["!"]), font.glyph_height)
            # Consumer invariants (render_state_consume.c / resource_stream_decode.c).
            self.assertEqual(len(data), 0x2EC + font.stride * font.glyph_height)
            self.assertEqual(font.proportional, 1)
            # Fields the runtime never reads: pin retail values so a change is noticed.
            self.assertEqual((font.copied_0a, font.clut_vram, font.image_vram),
                             (1, (0, 480), (0, 0)))
            self.assertIn((font.glyph_count, font.cell_width, font.glyph_height),
                          ((68, 8, 16), (90, 24, 24)))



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
        if "madden_gameplay" == "madden_roster":
            return GP.from_json(GP.to_json(data))
        if "madden_gameplay" == "madden_jpeg":
            GP.inspect(data)
            return data
        return GP.encode(GP.decode(data))

    def test_account_and_derived_mutation(self):
        sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
        import semantic_formats
        seen = 0
        for path, data in _lane29_records("madden_gameplay"):
            seen += 1
            acc = GP.account(data)
            self.assertEqual(sum(acc.values()), len(data), path)
            self.assertTrue(all(v >= 0 for v in acc.values()), path)
            item = next(e for e in json.loads((_ACCT_ROOT / "manifest.json").read_text())["entries"]
                        if e["path"] == path) if seen == 1 else None
            if item is not None:
                codec = semantic_formats.codec_for(item["kind"], item["archive"], item["index"])
                self.assertEqual(acc["residue"], codec.residue_bytes(data), path)
            positions = GP.derived_positions(data)
            if "madden_gameplay" != "madden_replay":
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
