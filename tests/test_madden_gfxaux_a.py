import importlib.util
import json
import struct
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SPEC = importlib.util.spec_from_file_location("madden_gfxaux_a", ROOT / "tools/madden_gfxaux_a.py")
GFX = importlib.util.module_from_spec(SPEC)
sys.modules[SPEC.name] = GFX
SPEC.loader.exec_module(GFX)
RECORDS = ROOT / "build/us/extracted_records"


class SyntheticTests(unittest.TestCase):
    def test_palette(self):
        data = struct.pack(">256H", *range(0, 512, 2))
        d = GFX.decode(data)
        self.assertEqual(d["subtype"], "palette_rgba5551")
        self.assertEqual(GFX.encode(d), data)

    def test_flc_header_derived(self):
        frame = {"type": GFX.FRAME_TYPE, "chunks": []}
        hdr = {"width": 4, "height": 2, "depth": 8, "flags": 3, "speed": 71, "created": 0,
               "creator": 0, "updated": 0, "updater": 0, "aspect_x": 1, "aspect_y": 1,
               "ring_frame": True}
        data = GFX.encode_flic({"header": hdr, "chunks": [frame, frame]})
        self.assertEqual(struct.unpack_from("<H", data, 6)[0], 1)  # ring frame excluded
        self.assertEqual(struct.unpack_from("<II", data, 0x50), (0x80, 0x90))
        self.assertEqual(GFX.decode_flic(data)["header"], hdr)
        odd = bytearray(data)
        odd[0x60] = 5  # non-zero reserved byte survives as an explicit deviation
        d = GFX.decode_flic(bytes(odd))
        self.assertEqual(d["header"]["nonstandard"]["reserved2_u32"][2], 5)
        self.assertEqual(GFX.encode_flic(d), bytes(odd))


class FallbackHardeningLane28(unittest.TestCase):
    def test_unclassifiable_raises(self):
        with self.assertRaises(ValueError):
            GFX.classify(b"\x01\x02\x03")
        with self.assertRaises(ValueError):
            GFX.decode(b"\x01\x02\x03")

    def test_non_default_keyed_pad_counted(self):
        self.assertIsNone(GFX._ks_pad(b"\xaa" * 4))
        self.assertEqual(GFX._ks_pad(b"\xaa\xaa\x00\xaa"), [0xAA, 0xAA, 0, 0xAA])
        self.assertEqual(GFX._ks_unpad(None, 4), b"\xaa" * 4)
        with self.assertRaises(ValueError):
            GFX._ks_unpad([0, 0, 0], 4)
        d = {"object_frames": [{"pad": [0] * 16}, {}], "object_bytes": [{"pad": [1] * 4}]}
        self.assertEqual(GFX.keyed_pad_residue_bytes(d), 20)


@unittest.skipUnless((RECORDS / "manifest.json").is_file(), "extracted records not built")
class RetailTests(unittest.TestCase):
    def test_every_record_round_trips(self):
        counts, total = {}, 0
        for entry, data in GFX.iter_family(RECORDS):
            total += 1
            doc = json.loads(json.dumps(GFX.decode(data)))
            self.assertEqual(GFX.encode(doc), data, (entry["archive"], entry["index"]))
            self.assertNotEqual(doc["subtype"], "raw")
            self.assertNotIn("_hex", json.dumps(doc))
            counts[doc["subtype"]] = counts.get(doc["subtype"], 0) + 1
        print("G1 subtype counts:", counts, file=sys.stderr)
        self.assertEqual(total, 48)
        self.assertEqual(counts, {"palette_rgba5551": 23, "flic": 17,
                                  "keyed_stream": 6, "tile_table": 2})

    def test_keyed_stream_sections(self):
        n = 0
        for entry, data in GFX.iter_family(RECORDS):
            doc = GFX.decode(data)
            if doc["subtype"] != "keyed_stream":
                continue
            n += 1
            self.assertNotIn("body_u32", doc)
            frames = doc["header"]["frame_count"]
            for key in ("frame_state", "object_frames", "object_bytes", "frame_bytes"):
                self.assertEqual(len(doc[key]), frames)
            ev = doc["events"]
            self.assertEqual(len(ev), doc["header"]["event_count"])
            pr = doc["header"]["play_range"]
            self.assertEqual(ev[0]["start_frame"], pr >> 16)
            self.assertEqual(ev[-1]["start_frame"], pr & 0xFFFF)
            for a, b in zip(ev, ev[1:]):
                self.assertEqual(a["start_frame"] + a["frame_count"], b["start_frame"])
        self.assertEqual(n, 6)

    def test_tile_table_trailer_is_named_palette(self):
        n = 0
        for e, data in GFX.iter_family(RECORDS):
            if GFX.classify(data) != "tile_table":
                continue
            n += 1
            doc = GFX.decode(data)
            self.assertNotIn("trailer", doc)
            self.assertEqual(len(doc["palette"]["colors_rgba5551"]), 256)
            im = doc["image"]
            self.assertEqual(len(im["cells"]) * im["columns"] * im["rows"] + 8 + 518 + 6 + 2 * len(doc["header_copy"]), len(data))
            self.assertEqual(doc["palette"]["tile_type"], 8)
            self.assertEqual(GFX.encode(json.loads(json.dumps(doc))), data)
        self.assertEqual(n, 2)

    def test_tile_table_fields_match_resource_file_load(self):
        """Field names follow resource_file_load (0x80017030); old param_a/param_b were the s32 byte count."""
        docs = {}
        for e, data in GFX.iter_family(RECORDS):
            if GFX.classify(data) == "tile_table":
                docs[len(data)] = GFX.decode(data)
        a26, a72 = docs[4374], docs[3314]
        self.assertEqual((a26["width"], a26["height"], a26["header_copy"]), (2, 1, [0xFFFF]))
        self.assertEqual((a26["image"]["columns"], a26["image"]["rows"], len(a26["image"]["cells"])), (8, 240, 2))
        self.assertEqual((a72["width"], a72["height"], a72["header_copy"][0]), (37, 2, 36))
        self.assertEqual((a72["image"]["columns"], a72["image"]["rows"], len(a72["image"]["cells"])), (8, 8, 40))
        for k in ("param_a", "param_b", "zero", "tiles"):
            self.assertNotIn(k, a26["image"])


if __name__ == "__main__":
    unittest.main()
