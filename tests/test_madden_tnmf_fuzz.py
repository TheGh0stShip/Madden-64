"""Lane TN4: resize/reference robustness of the TNMF encoder.

Each test edits decoded JSON (vertices, display list, texture blocks, palette,
trailers), encodes, and checks that (a) every header offset/pointer is the
derived layout value, (b) every segment-1 reference lands on its section, and
(c) re-decoding yields exactly the edited JSON.  See docs/asset_lanes/TN4.md.
"""
import copy
import importlib.util
import json
import struct
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SPEC = importlib.util.spec_from_file_location("madden_tnmf_tn4", ROOT / "tools/madden_tnmf.py")
TNMF = importlib.util.module_from_spec(SPEC)
sys.modules[SPEC.name] = TNMF
SPEC.loader.exec_module(TNMF)
RECORDS = ROOT / "build/us/extracted_records"


def retail_docs():
    manifest = json.loads((RECORDS / "manifest.json").read_text())
    for e in manifest["entries"]:
        if e["kind"] == "tnmf_model":
            data = (RECORDS / e["path"]).read_bytes()
            yield e["path"], json.loads(json.dumps(TNMF.to_json(TNMF.decode(data))))


def check_layout(tc, doc, data, label):
    """Header words and segment-1 pointers must equal the derived layout."""
    model = TNMF.from_json(doc)
    lay = model.layout()
    flags, _ver, dl, vtx, tex, tail = struct.unpack_from(">HHIIII", data, 4)
    tc.assertEqual(len(data), lay["end"], label)
    tc.assertEqual((dl, vtx, tex, tail),
                   (lay["display_list"], lay["vertices"], lay["texture"], lay["tail"]), label)
    if doc["header_size"] == 0x20 and doc["palette_word"] is None and doc["has_texture"]:
        tc.assertEqual(struct.unpack_from(">I", data, 0x18)[0], lay["palette"], label)
    for i, cmd in enumerate(doc["display_list"]):
        w0, w1 = struct.unpack_from(">II", data, dl + 8 * i)
        if "vertex" in cmd:
            tc.assertEqual(w1, 0x01000000 | 16 * cmd["vertex"], label)
        elif "texture_block" in cmd:
            tc.assertEqual(w1, 0x01000000 | (lay["texture_blocks"][cmd["texture_block"]] - vtx), label)
        elif cmd.get("tlut"):
            tc.assertEqual(w1, 0x01000000 | (lay["palette"] - vtx), label)


def roundtrip(tc, doc, label):
    data = TNMF.encode(TNMF.from_json(doc))
    check_layout(tc, doc, data, label)
    again = json.loads(json.dumps(TNMF.to_json(TNMF.decode(data))))
    tc.assertEqual(again, doc, label)
    return data


def end_index(doc):
    return next(i for i, c in enumerate(doc["display_list"]) if c["op"] == "G_ENDDL")


def first_vtx(doc):
    return next((c for c in doc["display_list"] if "vertex" in c), None)


def add_referenced_vertex(doc):
    """Append a vertex and a G_VTX that loads it (so it is not a 'trailer')."""
    doc["vertices"].append([7, -7, 9, 0, 16, 32, [10, 20, 30, 255]])
    proto = copy.deepcopy(first_vtx(doc))
    proto.update(vertex=len(doc["vertices"]) - 1, n=1, v0=0)
    proto.pop("size", None)
    # Normalise through the codec so derived fields (size) are re-filled.
    proto = TNMF._cmd_to_json(TNMF._cmd_from_json(proto))
    doc["display_list"].insert(end_index(doc), proto)


@unittest.skipUnless((RECORDS / "manifest.json").is_file(), "requires extracted records")
class RetailEditTests(unittest.TestCase):
    def test_lengthen_display_list(self):
        """Inserting commands shifts vertices/palette/texture; refs must follow."""
        for path, doc in retail_docs():
            doc["display_list"][end_index(doc):end_index(doc)] = [
                {"op": "G_RDPPIPESYNC"}, {"op": "G_RDPPIPESYNC"}, {"op": "G_RDPLOADSYNC"}]
            roundtrip(self, doc, path)

    def test_shorten_display_list(self):
        for path, doc in retail_docs():
            dl = doc["display_list"]
            idx = next((i for i, c in enumerate(dl) if c["op"] in
                        ("G_RDPPIPESYNC", "G_RDPLOADSYNC", "G_RDPTILESYNC")), None)
            if idx is None:
                continue
            del dl[idx]
            roundtrip(self, doc, path)

    def test_add_referenced_vertex(self):
        for path, doc in retail_docs():
            if first_vtx(doc) is None or doc["vertex_trailer_u32"]:
                continue
            add_referenced_vertex(doc)
            roundtrip(self, doc, path)

    def test_remove_last_vertex_and_its_references(self):
        for path, doc in retail_docs():
            if len(doc["vertices"]) < 2 or doc["vertex_trailer_u32"]:
                continue
            last = len(doc["vertices"]) - 1
            loads = [c for c in doc["display_list"] if "vertex" in c]
            # Only shrink models whose final load can simply drop one vertex.
            if not loads or any(c["vertex"] + c["n"] - 1 > last for c in loads):
                continue
            tops = [c for c in loads if c["vertex"] + c["n"] - 1 == last]
            if any(c["n"] < 2 for c in tops):
                continue
            doc["vertices"].pop()
            for c in tops:
                c["n"] -= 1
                c.pop("size", None)
            doc["display_list"] = [TNMF._cmd_to_json(TNMF._cmd_from_json(c))
                                   for c in doc["display_list"]]
            roundtrip(self, doc, path)

    def test_reorder_texture_blocks(self):
        """Reverse block order and remap texture_block refs."""
        for path, doc in retail_docs():
            n = len(doc["texture_blocks"])
            if n < 2:
                continue
            doc["texture_blocks"].reverse()
            for c in doc["display_list"]:
                if "texture_block" in c:
                    c["texture_block"] = n - 1 - c["texture_block"]
            roundtrip(self, doc, path)

    def test_edit_trailer_bounds(self):
        for path, doc in retail_docs():
            if doc["bounds_trailer"] and "bounds" in doc["bounds_trailer"]:
                doc["bounds_trailer"]["bounds"][0]["cx"] += 5
                roundtrip(self, doc, path)
                # Authored bounds are stored source: an edit round-trips and is
                # reported by bounds_consistency() as off-geometry (round 6).
                bc = TNMF.bounds_consistency(TNMF.from_json(doc))
                self.assertFalse(bc["entries"][0]["consistent"], path)

    def test_add_unreferenced_vertex(self):
        """BUG-1 (TN4.md), fixed by TN5: encode rejects a vertex no G_VTX loads."""
        for path, doc in retail_docs():
            if first_vtx(doc) is None or doc["vertex_trailer_u32"]:
                continue
            doc["vertices"].append([1, 2, 3, 0, 0, 0, [1, 2, 3, 4]])
            with self.assertRaises(ValueError, msg=path):
                TNMF.encode(TNMF.from_json(doc))


def tex_doc():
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
    return json.loads(json.dumps(TNMF.to_json(TNMF.decode(TNMF.encode(model)))))


class SyntheticEditTests(unittest.TestCase):
    def test_baseline(self):
        roundtrip(self, tex_doc(), "baseline")

    def test_texture_resize_with_consistent_dl(self):
        """Double block height and patch LOADBLOCK/SETTILESIZE to match."""
        doc = tex_doc()
        blk = doc["texture_blocks"][0]
        blk["rows"] += [[(r * 3 + c) % 16 for c in range(8)] for r in range(16)]
        blk["height"] = 32
        for c in doc["display_list"]:
            if c["op"] == "G_LOADBLOCK":
                c["texels_m1"] = 63  # 128 bytes as 16b texels
            if c["op"] == "G_SETTILESIZE":
                c["lrt"] = 31 * 4
        roundtrip(self, doc, "resize")

    def test_texture_resize_without_dl_update(self):
        """BUG-2 (TN4.md), fixed by TN5: encode rejects a block inconsistent
        with its display-list load size."""
        doc = tex_doc()
        blk = doc["texture_blocks"][0]
        blk["rows"] += [[0] * 8 for _ in range(16)]
        blk["height"] = 32
        with self.assertRaises(ValueError):
            TNMF.encode(TNMF.from_json(doc))

    def test_add_second_texture_block(self):
        doc = tex_doc()
        dl = doc["display_list"]
        doc["texture_blocks"].append(copy.deepcopy(doc["texture_blocks"][0]))
        load = [copy.deepcopy(c) for c in dl[2:6]]
        load[0]["texture_block"] = 1
        dl[6:6] = load
        roundtrip(self, doc, "second-block")

    def test_drop_palette_keeps_tlut_ref(self):
        """BUG-3 (TN4.md): a `tlut` ref with an empty palette encodes silently
        (points at the texture start) instead of raising."""
        doc = tex_doc()
        doc["palette_rgba5551"] = []
        with self.assertRaises(ValueError):
            TNMF.encode(TNMF.from_json(doc))

    def test_bad_vertex_ref_rejected_or_roundtrips(self):
        """BUG-4 (TN4.md): a G_VTX `vertex` ref past the vertex table encodes
        silently and re-decodes as a raw `addr` (reference lost)."""
        doc = tex_doc()
        next(c for c in doc["display_list"] if "vertex" in c)["vertex"] = 5
        try:
            data = TNMF.encode(TNMF.from_json(doc))
        except ValueError:
            return
        again = TNMF.to_json(TNMF.decode(data))
        self.assertEqual(again, doc)


if __name__ == "__main__":
    unittest.main()
