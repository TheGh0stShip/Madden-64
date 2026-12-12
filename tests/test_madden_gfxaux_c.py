import collections
import importlib.util
import json
import re
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SPEC = importlib.util.spec_from_file_location("madden_gfxaux_c", ROOT / "tools/madden_gfxaux_c.py")
G = importlib.util.module_from_spec(SPEC)
sys.modules[SPEC.name] = G
SPEC.loader.exec_module(G)
RECORDS = ROOT / "build/us/extracted_records"

EXPECTED = {"motion_script": 11, "flc_animation": 13, "ci_image": 12, "tlut": 12, "offset_size_table": 2,
            "rel_offset_table_u16": 2, "tlut_bank": 2,
            "counted_offset_table_u32": 1, "offset_table_u32": 1, "play_name_table": 1,
            "formation_diagrams": 1, "lz_glyph_bank": 2, "path_script_le": 3,
            "ci4_raw_with_tlut": 1}


class SyntheticTests(unittest.TestCase):
    def test_ci4_and_tlut(self):
        img = G.encode({"format": G.JSON_FORMAT, "subtype": "ci_image", "index_bits": 4,
                        "width": 4, "height": 2, "rows": ["0123", "4567"]})
        self.assertEqual(G.decode(img)["subtype"], "ci_image")
        pal = G.encode({"format": G.JSON_FORMAT, "subtype": "tlut", "index_bits": 1,
                        "colors": [[0, 0, 0, 0], [31, 31, 31, 1]]})
        self.assertEqual(pal, bytes.fromhex("000a000200010000ffff"))
        self.assertEqual(G.decode(pal)["colors"][1], [31, 31, 31, 1])

    def test_motion_script(self):
        doc = {"format": G.JSON_FORMAT, "subtype": "motion_script", "version": 1,
               "frame_count": 4, "first_count": 0, "second_count": 1,
               "entries": [{"initial": [0] * 6 + [0x10000] * 3,
                            "channels": [0] + [None] * 11}],
               "streams": [{"interpreter": "delta_q12",
                            "ops": [["+", 3], ["-", 2], ["hold", 1], ["+w", 5, 1], ["loop"]]}]}
        data = G.encode(doc)
        self.assertEqual(data[0x5C:], bytes.fromhex("000370021001800500012000"))
        self.assertEqual(G.decode(data)["streams"], doc["streams"])

    def test_motion_control_tokens(self):
        words = [0x2000, 0x2005, 0x4003, 0x3001, 0xDDDD]
        toks = G._motion_tokens(words)
        self.assertEqual(toks, [["loop"], ["loop", 5], ["goto", 3], ["nop", 3, 1], ["stop", 13, 0xDDD]])
        self.assertEqual(G._motion_words(toks), words)

    def test_motion_grammar_per_channel_group(self):
        # func_80040C04 (channels 3-5): 0x0 sets an absolute value and 0x8/0x9 are
        # single-word no-ops; func_80040A44 (0-2): 0x4 stalls instead of jumping.
        words = [0x0005, 0x8001, 0x0002, 0x4003]
        self.assertEqual(G._motion_tokens(words, "absolute"),
                         [["set", 5], ["nop", 8, 1], ["set", 2], ["nop", 4, 3]])
        self.assertEqual(G._motion_tokens(words, "delta_q12"),
                         [["+", 5], ["+w", 1, 2], ["stop", 4, 3]])
        for g in G.MOTION_INTERPRETERS:
            self.assertEqual(G._motion_words(G._motion_tokens(words, g)), words)

    def test_situation_table_and_sprite(self):
        doc = {"situations": [{"keyed": [{"key": 3, "weights": [9], "play_ids": [-2]}],
                               "default": {"weights": [1, 2], "play_ids": [5, 6]}}]}
        raw = G._situation_table_enc(doc)
        self.assertEqual(raw, bytes.fromhex("0100000004000000" "0103" "0009" "020102" "00050006" "0109fffe"))
        self.assertEqual(G._situation_table_dec(raw), doc)
        spr = {"x": -1, "y": -5, "width": 2, "rows": ["09", "30"]}
        self.assertEqual(G._sprite_enc(spr), bytes.fromhex("fffb020200090300"))
        self.assertEqual(G._sprite_dec(G._sprite_enc(spr)), spr)

    def test_lz_round_trip(self):
        raw = bytes(range(10)) * 5 + b"xyz"
        self.assertEqual(G.lz_decode(G.lz_encode(raw)), (raw, len(G.lz_encode(raw))))

    def test_flc_chunks(self):
        run = G._flc_byterun_enc({"lines": [{"legacy_count": 0, "packets": [["rep", 2, 7], ["lit", "0102"]]}]})
        self.assertEqual(G._flc_byterun(run, 4, 1)[0]["lines"][0]["packets"], [["rep", 2, 7], ["lit", "0102"]])
        delta = bytes.fromhex("0100feff0100020101aa")
        d, q = G._flc_delta(delta)
        self.assertEqual(q, len(delta))
        self.assertEqual(d["lines"][0]["pre"], [["skip_lines", 2]])
        self.assertEqual(G._flc_delta_enc(d), delta)


@unittest.skipUnless((RECORDS / "manifest.json").is_file(), "requires extracted records")
class RetailTests(unittest.TestCase):
    def test_all_64_records_round_trip(self):
        entries = [e for e in json.loads((RECORDS / "manifest.json").read_text())["entries"]
                   if e["kind"] == "graphics_auxiliary" and e["archive"] in (4, 8)]
        self.assertEqual(len(entries), 64)
        counts = collections.Counter()
        for e in entries:
            data = (RECORDS / e["path"]).read_bytes()
            doc = G.decode(data)
            counts[doc["subtype"]] += 1
            self.assertEqual(G.encode(G.from_json(G.to_json(doc))), data, e["path"])
        self.assertEqual(dict(counts), EXPECTED)

    def test_no_hex_or_raw_keys(self):
        def walk(o, path):
            if isinstance(o, dict):
                for k, v in o.items():
                    self.assertNotIn(k, ("hex", "raw"), path)
                    walk(v, path)
            elif isinstance(o, list):
                self.assertFalse(o and o[0] == "raw", path)
                for v in o:
                    walk(v, path)
        for e in json.loads((RECORDS / "manifest.json").read_text())["entries"]:
            if e["kind"] == "graphics_auxiliary" and e["archive"] in (4, 8):
                doc = G.decode((RECORDS / e["path"]).read_bytes())
                self.assertNotEqual(doc["subtype"], "opaque")
                walk(G.from_json(G.to_json(doc)), e["path"])

    def test_no_long_hex_strings_outside_pixels(self):
        # Pixel data (``rows`` and FLC literal ``packets``) may stay hex-nibble strings;
        # anything else longer than 64 hex chars is an undecoded payload.
        hexre = re.compile(r"^[0-9a-fA-F]+$")
        pixel_keys = {"rows", "packets"}
        bad = []

        def walk(o, path, pixel):
            if isinstance(o, dict):
                for k, v in o.items():
                    walk(v, path + "." + k, pixel or k in pixel_keys)
            elif isinstance(o, list):
                for v in o:
                    walk(v, path + "[]", pixel)
            elif isinstance(o, str) and len(o) > 64 and hexre.match(o) and not pixel:
                bad.append(path)
        for e in json.loads((RECORDS / "manifest.json").read_text())["entries"]:
            if e["kind"] == "graphics_auxiliary" and e["archive"] in (4, 8):
                doc = G.from_json(G.to_json(G.decode((RECORDS / e["path"]).read_bytes())))
                walk(doc, e["path"], False)
        self.assertEqual(bad, [])

    def test_a4_segment_kinds(self):
        a4 = RECORDS / "archive_04"
        d45 = G.decode((a4 / "record_0045.graphics.bin").read_bytes())
        self.assertEqual([s["kind"] for s in d45["segments"]],
                         ["team_key_table"] * 2 + ["situation_play_lists"] * 2 + ["ai_bytecode"] * 10)
        self.assertEqual(len(d45["segments"][0]["team_keys"]), 126)
        self.assertEqual([len(s["situations"]) for s in d45["segments"][2:4]], [10, 37])
        d43 = G.decode((a4 / "record_0043.graphics.bin").read_bytes())
        self.assertEqual(sum("ui" in s for s in d43["segments"]), 218)
        d46 = G.decode((a4 / "record_0046.graphics.bin").read_bytes())
        self.assertEqual(len(d46["segments"]), 185)
        self.assertEqual(d46["op_boundaries"], "consumer_D_80072C1C")
        self.assertTrue(all(len(s["players"]) == 11 for s in d46["segments"]))
        d47 = G.decode((a4 / "record_0047.graphics.bin").read_bytes())
        d48 = G.decode((a4 / "record_0048.graphics.bin").read_bytes())
        self.assertEqual(len(d47["plays"]), len(d46["segments"]))
        self.assertTrue(all(p["formation_index"] < len(d48["formations"]) for p in d47["plays"]))
        d51 = G.decode((a4 / "record_0051.graphics.bin").read_bytes())
        self.assertEqual(d51["unreachable_glyph"]["byte_range"], [7322, 7379])
        self.assertEqual(d51["unreachable_glyph"]["classification"], "unreachable_authored_glyph")
        self.assertEqual(d51["unreachable_glyph"]["semantic_credit"], 0)
        r51 = G.glyph_bank_residue((a4 / "record_0051.graphics.bin").read_bytes())
        self.assertEqual(r51["residue_ranges"], [])
        self.assertEqual(r51["unreachable_authored_ranges"], [[7322, 7379]])
        self.assertEqual(r51["unreachable_authored_bytes"], 57)
        self.assertEqual(r51["glyph_count"], 207)
        self.assertEqual(r51["orphan_bitmap"], {"stride": 3, "rows": 19, "has_header": False,
                                                "referenced": False})
        tail = G._tail_enc(d51["unreachable_glyph"])
        self.assertEqual(tail[:9], bytes.fromhex("200000700000f80000"))  # arrow head
        self.assertTrue(all(g["rows"][0].startswith("..#.") for g in
                            (d51["glyphs"][i] for i in (194, 198, 206))))
        self.assertEqual(G.unread_residue_bytes((a4 / "record_0051.graphics.bin").read_bytes()), 0)
        r52 = G.glyph_bank_residue((a4 / "record_0052.graphics.bin").read_bytes())
        self.assertEqual((r52["residue_bytes"], r52["residue_ranges"]), (0, []))

    def test_flc_nonstandard_bytes_lane34(self):
        a8 = RECORDS / "archive_08"
        want = {119: ([[5343, 5344]], [0x80]), 121: ([[4577, 4578]], [0x36]),
                129: ([[4585, 4586]], [0x51])}
        for i in (119, 120, 121, 124, 125, 126, 127, 128, 129, 130, 131, 132, 133):
            data = (a8 / ("record_%04d.graphics.bin" % i)).read_bytes()
            d = json.loads(json.dumps(G.decode(data)))
            self.assertEqual(G.encode(d), data)
            self.assertNotIn('"pad"', json.dumps(d))
            r = G.flc_residue(d)
            rng, vals = want.get(i, ([], []))
            self.assertEqual(r["residue_ranges"], rng)
            self.assertEqual([data[a] for a, _ in rng], vals)
            self.assertEqual(G.unread_residue_bytes(data), len(vals))
            short = [s for c in d["chunks"] for s in c.get("chunks", []) if "size_field_short_by" in s]
            self.assertEqual(len(short), {126: 76, 130: 1}.get(i, 0))
            self.assertTrue(all(s["size_field_short_by"] == 2 and s["type"] == "fli_copy"
                                and len(set(map(len, s["rows"]))) == 1 for s in short))

    def test_motion_stream_interpreters(self):
        seen = collections.Counter()
        for r in list(range(110, 119)) + [122, 123]:
            d = G.decode((RECORDS / ("archive_08/record_%04d.graphics.bin" % r)).read_bytes())
            for e in d["entries"]:
                self.assertEqual(e["channels"][9:], [None] * 3)
                for ch, s in enumerate(e["channels"][:9]):
                    if s is not None:
                        self.assertEqual(d["streams"][s]["interpreter"], G.MOTION_INTERPRETERS[ch // 3])
            for s in d["streams"]:
                seen[s["interpreter"]] += 1
                if s["interpreter"] == "absolute":
                    self.assertFalse(any(t[0] in ("+", "-", "+w", "-w") for t in s["ops"]))
        self.assertEqual(set(seen), set(G.MOTION_INTERPRETERS))

    def test_flc_prefix_structured(self):
        doc = G.decode((RECORDS / "archive_08/record_0119.graphics.bin").read_bytes())
        pre = [c for c in doc["chunks"] if c["type"] == "prefix"]
        self.assertEqual(len(pre), 1)
        slots = [k for k in pre[0]["children"] if "path_slots" in k][0]["path_slots"]
        self.assertTrue(any(s["path"].upper().endswith(".FLC") for s in slots))


class EncoderHardeningTests(unittest.TestCase):
    """V2/V3 findings: malformed JSON must be rejected, not silently re-packed."""

    def test_motion_operand_range(self):
        for tok in (["+", 4096], ["-", -1], ["hold", 0x1000], ["goto", 5000],
                    ["+w", 1, 0x10000], ["nop", 16, 0], ["stop", 3, 0x1000]):
            with self.assertRaises(ValueError):
                G._motion_words([tok])
        self.assertEqual(G._motion_words([["+", 0xFFF]]), [0xFFF])

    def test_tlut_and_ci_shape(self):
        with self.assertRaises(ValueError):
            G._e_tlut({"index_bits": 4, "colors": [[0, 0, 0, 0]] * 15})
        with self.assertRaises(ValueError):
            G._e_ci_image({"index_bits": 5, "width": 2, "height": 1, "rows": ["00"]})
        with self.assertRaises(ValueError):
            G._p5551([32, 0, 0, 0])

    def test_formation_ranges(self):
        pl = {"x": 0, "y": 0, "flags": 0, "marker": 0}
        G.encode_formations({"formations": [{"players": [pl] * 11, "marker_high_bits": 0}]})
        for bad in ({"y": 64}, {"flags": 4}, {"marker": 4}, {"x": 256}):
            with self.assertRaises(ValueError):
                G.encode_formations({"formations": [{"players": [dict(pl, **bad)] * 11,
                                                     "marker_high_bits": 0}]})
        with self.assertRaises(ValueError):
            G.encode_formations({"formations": [{"players": [pl] * 10, "marker_high_bits": 0}]})

    def test_flc_unknown_names_and_rows(self):
        with self.assertRaises(ValueError):
            G._flc_byterun_enc({"lines": [{"legacy_count": 0, "packets": [["repX", 1, 2]]}]})
        with self.assertRaises(ValueError):
            G._flc_delta_enc({"lines": [{"pre": [["last_byteX", 0, 0]], "packets": []}]})
        with self.assertRaises(ValueError):
            G._flc_chunk_enc({"type": "fli_copy", "rows": ["0000", "00", "0000"], "pad": ""})
        with self.assertRaises(ValueError):
            G._flc_chunk_enc({"type": "fps_copy", "rows": ["00" * 15]})

    def test_offset_size_table_tail_rejected(self):
        tbl = bytes.fromhex("0000000800000002") + b"ab"
        self.assertEqual(G._e_offset_size_table(G._d_offset_size_table(tbl)), tbl)
        self.assertIsNone(G._d_offset_size_table(tbl + b"z"))
        with self.assertRaises(ValueError):
            G._e_offset_size_table({"segments": [b"ab"], "tail": [1]})

    def test_ci4_raw_size_pinned(self):
        with self.assertRaises(ValueError):
            G.decode_ci4_raw(bytes(40 * 34 + 32))

    def test_glyph_row_length(self):
        with self.assertRaises(ValueError):
            G.encode_glyph_bank({"glyphs": [{"x": 0, "y": 0, "width": 8, "rows": ["#" * 9]}],
                                 "unreachable_glyph": {"orphan_bitmap_rows": []}})


if __name__ == "__main__":
    unittest.main()


class PlayHeaderLane11(unittest.TestCase):
    def setUp(self):
        p = RECORDS / "archive_04" / "record_0046.graphics.bin"
        if not p.exists():
            self.skipTest("no extracted records")
        self.raw = p.read_bytes()
        self.d = G.decode(self.raw)

    def test_typed_headers_round_trip(self):
        segs = self.d["segments"]
        self.assertTrue(all("header" not in s for s in segs))
        self.assertEqual(sum("reads" in s for s in segs), 73)
        self.assertEqual(sum("key_player" in s for s in segs), 39)
        self.assertEqual(G.encode(self.d), self.raw)
        self.assertEqual(G.unread_residue_bytes(self.raw), 0)

    def test_header_mutation(self):
        import copy
        d = copy.deepcopy(self.d)
        s = next(s for s in d["segments"] if "reads" in s)
        s["reads"][0]["weight"] ^= 1
        self.assertNotEqual(G.encode(d), self.raw)
        self.assertEqual(G.decode(G.encode(d)), d)
        s["reads"][0]["weight"] = 16
        self.assertRaises(ValueError, G.encode, d)
        d = copy.deepcopy(self.d)
        next(s for s in d["segments"] if "key_player" not in s and "reads" not in s)["key_player"] = 1
        self.assertRaises(ValueError, G.encode, d)

    def test_op25_named(self):
        import copy
        d = copy.deepcopy(self.d)
        seg = d["segments"][0]
        self.assertTrue(seg["variable_length"])
        seg["players"][0].insert(0, {"op": "kick_trigger", "unread_operand": 7})
        self.assertEqual(G.decode(G.encode(d)), d)
        seg["players"][0][0] = {"op": 0x25, "args": [7]}
        self.assertRaises(ValueError, G.encode, d)
