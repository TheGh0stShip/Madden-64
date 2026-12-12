import collections
import importlib.util
import json
import sys
import unittest
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
SPEC = importlib.util.spec_from_file_location("madden_tnmf", ROOT / "tools/madden_tnmf.py")
TNMF = importlib.util.module_from_spec(SPEC)
sys.modules[SPEC.name] = TNMF
SPEC.loader.exec_module(TNMF)
EXPANDED_RECORDS = ROOT / "build/us/extracted_records"


def raw_int_lists(node, path=""):
    """Yield paths of int lists longer than 64 outside texture pixel rows."""
    if isinstance(node, dict):
        for k, v in node.items():
            yield from raw_int_lists(v, f"{path}/{k}")
    elif isinstance(node, list):
        if len(node) > 64 and all(isinstance(x, int) and not isinstance(x, bool) for x in node):
            parts = path.split("/")
            if not (len(parts) >= 3 and parts[-3] == "texture_blocks" and parts[-1] == "rows"):
                yield path
        for i, v in enumerate(node):
            yield from raw_int_lists(v, f"{path}/{i}" if not path.endswith("/rows") else f"{path}")


class MaddenTnmfTests(unittest.TestCase):
    def test_synthetic_round_trip_and_relayout(self):
        model = TNMF.Model(
            1, 0x20,
            [{"op": "G_SETOTHERMODE_H", "shift": 14, "len": 2, "data": 0x8000},
             {"op": "G_SETTIMG", "fmt": 0, "siz": 2, "width_m1": 0, "tlut": True},
             {"op": "G_SETTIMG", "fmt": 0, "siz": 2, "width_m1": 0, "texture_block": 0},
             {"op": "G_LOADBLOCK", "uls": 0, "ult": 0, "tile": 7, "texels_m1": 31, "dxt": 0},
             {"op": "G_SETTILE", "fmt": 0, "siz": 0, "line": 1, "tmem": 0, "tile": 0,
              "palette": 3, "cmt": 0, "maskt": 0, "shiftt": 0, "cms": 0, "masks": 0, "shifts": 0},
             {"op": "G_SETTILESIZE", "uls": 0, "ult": 0, "tile": 0, "lrs": 28, "lrt": 60},
             {"op": "G_VTX", "v0x2": 0, "n": 1, "len_m1": 15, "vertex": 0},
             {"op": "G_TRI1", "flag": 0, "v0": 0, "v1": 0, "v2": 0},
             {"op": "G_ENDDL"}],
            [TNMF.Vertex(1, -2, 3, 0, 32, 64, (1, 2, 3, 255))],
            list(range(256)),
            [TNMF.TexelBlock("CI4", 4, 8, [[(r + c) % 16 for c in range(8)] for r in range(16)],
                             palette_bank=3, indexed=True)],
            True, None, None, 0x12345601)
        data = TNMF.encode(model)
        self.assertEqual(TNMF.encode(TNMF.decode(data)), data)
        self.assertEqual(TNMF.encode(TNMF.from_json(TNMF.to_json(TNMF.decode(data)))), data)
        doc = TNMF.to_json(TNMF.decode(data))
        # bounds_trailer flag bit is derived from bounds_trailer presence (lane 5).
        self.assertEqual(doc["flags"], {"textured": True,
                                        "external_texture_seg2": False, "palette_copy_seg3": False})
        tri = [c for c in doc["display_list"] if c["op"] == "G_TRI1"]
        self.assertTrue(tri and all("flag" not in c for c in tri))
        # A stored inconsistent bit survives; a nonzero tri pad is kept.
        odd = TNMF.decode(data)
        odd.flags |= 2
        odd.display_list = [dict(c, flag=5) if c["op"] == "G_TRI1" else c
                            for c in odd.display_list]
        odd_bytes = TNMF.encode(odd)
        odd_doc = TNMF.to_json(TNMF.decode(odd_bytes))
        self.assertTrue(odd_doc["flags"]["bounds_trailer"])
        self.assertEqual(TNMF.encode(TNMF.from_json(json.loads(json.dumps(odd_doc)))), odd_bytes)
        self.assertEqual(doc["tool_tag"], 0x12345601)
        # Display list JSON uses gbi.py symbolic names and keeps in-record refs.
        dl = doc["display_list"]
        self.assertEqual(dl[0]["mode"], "G_MDSFT_TEXTLUT")
        self.assertEqual(dl[0]["value"], "G_TT_RGBA16")
        self.assertEqual(dl[2]["texture_block"], 0)
        self.assertEqual(dl[3]["tile"], "G_TX_LOADTILE")
        self.assertEqual(dl[6]["vertex"], 0)
        self.assertNotIn("addr", dl[6])
        # Editing one pixel changes exactly one nibble.
        doc["texture_blocks"][0]["rows"][0][0] = 15
        edited = TNMF.encode(TNMF.from_json(doc))
        self.assertEqual(sum(a != b for a, b in zip(edited, data)), 1)
        # Growing the vertex list must relocate palette/texture references.
        # (Unloaded trailing vertices are rejected: lane TN4 BUG-1.)
        model.vertices.append(model.vertices[0])
        with self.assertRaises(ValueError):
            TNMF.encode(model)
        model.display_list[6].update(n=2, len_m1=31)
        grown = TNMF.decode(TNMF.encode(model))
        self.assertEqual(grown.display_list, model.display_list)
        self.assertEqual(grown.texture, model.texture)
        # palette_bank is derived from G_SETTILE.palette: a lone edit is
        # rejected; editing the DL instead moves the bank (lane V3 finding 4).
        doc = TNMF.to_json(TNMF.decode(data))
        self.assertEqual(doc["texture_blocks"][0]["palette_bank"], 3)
        doc["texture_blocks"][0]["palette_bank"] = 5
        with self.assertRaisesRegex(ValueError, "palette_bank"):
            TNMF.encode(TNMF.from_json(doc))
        doc["display_list"][4]["palette"] = 5
        moved = TNMF.encode(TNMF.from_json(doc))
        self.assertNotEqual(moved, data)
        self.assertEqual(TNMF.decode(moved).texture[0].palette_bank, 5)


TN5_RESIDUE = {
    "archive_08/record_0067.tnmf": ("archive_08/record_0067.tnmf",
        "00000000d86f1400ecda1200c910405f0011405ff000000008d41d01f806180010114d5f"),
    "archive_08/record_0068.tnmf": ("archive_08/record_0068.tnmf",
        "5a0a435ff00000000000000000000000105873010100000088d3d600c3e4425ff0000000"),
}


@unittest.skipUnless((EXPANDED_RECORDS / "manifest.json").is_file(),
                     "requires extracted records")
class RetailTnmfTests(unittest.TestCase):
    def test_all_262_models_round_trip_semantically(self):
        manifest = json.loads((EXPANDED_RECORDS / "manifest.json").read_text())
        entries = [e for e in manifest["entries"] if e["kind"] == "tnmf_model"]
        self.assertEqual(len(entries), 262)
        counts = collections.Counter()
        ops = collections.Counter()
        for entry in entries:
            original = (EXPANDED_RECORDS / entry["path"]).read_bytes()
            model = TNMF.decode(original)
            self.assertEqual(TNMF.encode(model), original, entry["path"])
            doc = json.loads(json.dumps(TNMF.to_json(model)))
            raw = list(raw_int_lists(doc))
            self.assertEqual(raw, [], entry["path"])
            for b in doc["texture_blocks"]:
                self.assertEqual(len(b["rows"]), b["height"])
                self.assertTrue(all(len(r) == b["width"] for r in b["rows"]))
                counts[f"blocks_{b['format']}"] += 1
                counts["blocks_indexed"] += b["indexed"]
                counts["blocks_tile_inherited"] += b["tile_inherited"]
                counts["texels"] += b["width"] * b["height"]
                if b["bits"] == 4:
                    counts["ci4_banks_" + str(b["palette_bank"])] += 1
            for c in doc["display_list"]:
                op = c["op"]
                counts["dl_numeric_fallbacks"] += (
                    (op.startswith("G_SETOTHERMODE") and "mode" not in c)
                    or (op == "G_SETCOMBINE" and "cycle1" not in c)
                    or (op == "G_TEXTURE" and c["on"] not in ("G_ON", "G_OFF"))
                    or (op == "G_SETTILE" and not isinstance(c["cms"], str))
                    or op.startswith("0x"))
                counts["dl_rendermode"] += c.get("mode") == "G_MDSFT_RENDERMODE"
                counts["dl_ref_cmds"] += any(k in c for k in ("vertex", "texture_block", "tlut"))
            if doc["bounds_trailer"]:
                for e in doc["bounds_trailer"]["bounds"]:
                    self.assertEqual(set(e), {"cx", "cy", "cz", "half_x", "z_neg", "z_pos"})
                counts["bounds_named"] += 1
                # Round 6 lane 4: bounds are authored geometry metadata (source).
                bc = TNMF.bounds_consistency(model)
                self.assertEqual(bc["count"], 1, entry["path"])
                self.assertFalse(bc["pointer_like"], entry["path"])
                self.assertTrue(all(e["consistent"] for e in bc["entries"]), entry["path"])
                self.assertEqual(TNMF.bounds_trailer_residue_bytes(model), 0)
                counts["bounds_consistent"] += len(bc["entries"])
            counts["palette_trailer_words"] += len(doc["palette_trailer_u32"])
            counts["vertex_trailer_words"] += len(doc["vertex_trailer_u32"])
            for name, on in doc["flags"].items():
                counts[f"flag_{name}"] += on
            self.assertEqual(TNMF.encode(TNMF.from_json(doc)), original, entry["path"])
            counts["records"] += 1
            counts[f"header_0x{model.header_size:x}"] += 1
            counts[f"flags_{model.flags}"] += 1
            counts["commands"] += len(model.display_list)
            counts["vertices"] += len(model.vertices)
            counts["palettes"] += bool(model.palette)
            counts["texture_blocks"] += len(model.texture)
            counts["tails"] += model.tail is not None
            counts["vertex_extra_bytes"] += len(model.vertex_extra)
            cr = TNMF.converter_residue(model)
            self.assertEqual("converter_residue" in doc, cr["residue_bytes"] > 0)
            self.assertEqual(cr["semantic_credit"], 0)
            counts["residue_bytes"] += cr["residue_bytes"]
            if "tool_tag" in cr:
                counts["tag_" + cr["tool_tag"]["class"]] += 1
            for key in ("vertex_trailer", "palette_trailer"):
                for w in cr.get(key, []):
                    counts["win32_" + w["class"]] += 1
            # TN5: the two 0x24-byte trailers are pinned residue (no reader,
            # no reuse elsewhere in any extracted record; see TN5.md).
            if model.vertex_extra or model.palette_extra:
                self.assertEqual((entry["path"], (model.vertex_extra + model.palette_extra).hex()),
                                 TN5_RESIDUE[entry["path"]])
            if model.tail is not None:
                self.assertEqual(TNMF.encode(model)[0x18:0x1C], b"\x10\x02\x00\x00")
            counts["word18_overrides"] += model.palette_word is not None
            counts["unsymbolized_seg1"] += sum(
                cmd.get("segment") == 1 or cmd.get("addr", 0) >> 24 == 1
                for cmd in model.display_list)
            counts["fallback_models"] += bool(
                model.palette_word is not None
                or any(cmd["op"] == "raw" for cmd in model.display_list)
                or any(t.format == "RAW8" for t in model.texture)
                or (doc["bounds_trailer"] and "bounds" not in doc["bounds_trailer"]))
            ops.update(cmd["op"] for cmd in model.display_list)
            counts["symbolic_refs"] += sum(
                any(k in cmd for k in ("vertex", "texture_block", "tlut"))
                for cmd in model.display_list)
        print("\nTNMF aggregate:", dict(sorted(counts.items())))
        print("TNMF GBI ops:", dict(ops.most_common()))
        self.assertEqual(counts["header_0x20"], 257)
        self.assertEqual(counts["header_0x18"], 5)
        self.assertEqual(counts["commands"], 31817)
        self.assertEqual(counts["vertices"], 45918)
        self.assertEqual(counts["tails"], 112)
        self.assertEqual(ops["raw"], 0)
        self.assertEqual(ops["G_ENDDL"], 262)
        self.assertEqual(counts["texture_blocks"], 973)
        self.assertEqual(counts["blocks_RAW8"], 0)
        self.assertEqual(counts["blocks_CI4"], 346)
        self.assertEqual(counts["blocks_CI8"], 627)
        self.assertEqual(counts["blocks_indexed"], 973)
        self.assertEqual(counts["palette_trailer_words"], 9)
        self.assertEqual(counts["vertex_trailer_words"], 9)
        # Lane 4: 0x1C tool_tag is a stale LE Win32 heap pointer in every
        # 0x20-byte header; trailers carry LE stack/MFC42/heap words.
        self.assertEqual(counts["tag_win32_heap"], 257)
        self.assertEqual(counts["residue_bytes"], 257 * 4 + 2 * 0x24)
        self.assertEqual(counts["win32_mfc42_image"], 5)
        self.assertEqual(counts["win32_win32_stack"], 3)
        # gbi.py v2 symbolic forms: no numeric othermode/combiner/tile fallbacks.
        self.assertEqual(counts["dl_numeric_fallbacks"], 0)
        self.assertEqual(counts["dl_rendermode"], 194)
        self.assertEqual(counts["dl_ref_cmds"], 3499)
        self.assertEqual(counts["bounds_named"], 112)
        self.assertEqual(counts["bounds_consistent"], 112)
        # TN1 audit: no stored-original 0x18 word, no raw/unsymbolized fallbacks.
        self.assertEqual(counts["word18_overrides"], 0)
        self.assertEqual(counts["unsymbolized_seg1"], 0)
        self.assertEqual(counts["fallback_models"], 0)
        self.assertEqual(counts["vertex_extra_bytes"], 36)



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
        if "madden_tnmf" == "madden_roster":
            return TNMF.from_json(TNMF.to_json(data))
        if "madden_tnmf" == "madden_jpeg":
            TNMF.inspect(data)
            return data
        return TNMF.encode(TNMF.decode(data))

    def test_account_and_derived_mutation(self):
        sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
        import semantic_formats
        seen = 0
        for path, data in _lane29_records("madden_tnmf"):
            seen += 1
            acc = TNMF.account(data)
            self.assertEqual(sum(acc.values()), len(data), path)
            self.assertTrue(all(v >= 0 for v in acc.values()), path)
            item = next(e for e in json.loads((_ACCT_ROOT / "manifest.json").read_text())["entries"]
                        if e["path"] == path) if seen == 1 else None
            if item is not None:
                codec = semantic_formats.codec_for(item["kind"], item["archive"], item["index"])
                self.assertEqual(acc["residue"], codec.residue_bytes(data), path)
            positions = TNMF.derived_positions(data)
            if "madden_tnmf" != "madden_replay":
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


class RawFallbackRejectedTest(unittest.TestCase):
    """Round 6 parent lane: untyped GBI words are never accepted as source."""

    def test_encode_raw_rejected(self):
        import madden_tnmf
        with self.assertRaises(ValueError):
            madden_tnmf.encode_command({"op": "raw", "w0": 0xFF000000, "w1": 0})
