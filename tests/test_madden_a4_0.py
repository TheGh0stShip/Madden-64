"""Lane 15 (round 6): archive 4 record 0 = headerless CI4 80x33 + RGBA5551 TLUT.

Dimensions are consumer-proven, not fitted: overlay1 func_8009E2F8.c loads the
TLUT at texture+0x528 and calls func_8000979C(texture, 2 /*CI*/, 0x50, 0x21, ...).
"""
import importlib.util
import re
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SPEC = importlib.util.spec_from_file_location("madden_gfxaux_c", ROOT / "tools/madden_gfxaux_c.py")
G = importlib.util.module_from_spec(SPEC)
sys.modules[SPEC.name] = G
SPEC.loader.exec_module(G)
REC = ROOT / "build/us/extracted_records/archive_04/record_0000.graphics.bin"
CONSUMER = ROOT / "src/overlays/overlay1/func_8009E2F8.c"


class ConsumerProof(unittest.TestCase):
    def test_consumer_dims(self):
        src = CONSUMER.read_text()
        self.assertRegex(src, r"func_80009310\(0,\s*set->texture \+ 0x528\)")
        m = re.search(r"func_8000979C\(set->texture,\s*(\w+),\s*(\w+),\s*(\w+),", src)
        self.assertIsNotNone(m)
        fmt, w, h = (int(x, 0) for x in m.groups())
        self.assertEqual((fmt, w, h), (2, G.CI4_WIDTH, G.CI4_HEIGHT))
        self.assertEqual((w, h), (80, 33))
        self.assertEqual(w * h // 2, 0x528)  # pixels end exactly where TLUT begins


class Synthetic(unittest.TestCase):
    def doc(self):
        return {"format": G.JSON_FORMAT, "subtype": "ci4_raw_with_tlut", "width": 80, "height": 33,
                "rows": ["%x" % (i % 16) * 80 for i in range(33)],
                "palette": [[i, i, i, i & 1] for i in range(16)]}

    def test_roundtrip(self):
        b = G.encode(self.doc())
        self.assertEqual(len(b), 0x528 + 32)
        self.assertEqual(G.encode(G.decode(b)), b)

    def test_rejects_other_dims(self):
        d = self.doc()
        d["width"], d["rows"] = 66, [r[:66] for r in d["rows"]]
        with self.assertRaises(ValueError):
            G.encode(d)
        d = self.doc()
        d["height"], d["rows"] = 32, d["rows"][:32]
        with self.assertRaises(ValueError):
            G.encode(d)


@unittest.skipUnless(REC.exists(), "extracted records not present")
class RealRecord(unittest.TestCase):
    def test_record(self):
        b = REC.read_bytes()
        self.assertEqual(len(b), 1352)
        d = G.decode(b)
        self.assertEqual((d["subtype"], d["width"], d["height"]), ("ci4_raw_with_tlut", 80, 33))
        self.assertEqual(len(d["rows"]), 33)
        self.assertEqual(G.encode(d), b)
        flat = repr(d).lower()
        for marker in ("fitted", "guess", "unverified", "residue"):
            self.assertNotIn(marker, flat)


if __name__ == "__main__":
    unittest.main()
