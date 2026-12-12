import copy
import json
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import madden_ui_script as U  # noqa: E402

A4 = ROOT / "build/us/extracted_records/archive_04"

EXCEPTIONS = {
    43: {0: [[2, 1], [3, 1]], 8: [[2, 10]]},
    44: {0: [[2, 1], [3, 1]], 33: [[2, 0], [3, 2]], 34: [[1, 4], [2, 0]],
         35: [[2, 0], [3, 1]], 36: [[1, 1], [2, 0]]},
}


def _script(ops_bytes=b"\x0f\x01\x00\x02\x00\x03", n=1, hdr=None):
    return bytes(hdr or [2, 0, n, 0]) + ops_bytes + b"\xff"


class SyntheticTests(unittest.TestCase):
    def bank(self, *segs):
        doc = {"format": U.JSON_FORMAT, "segments": list(segs)}
        return U.encode(doc)

    def test_derived_header_not_stored(self):
        s = U.decode_script(_script())
        self.assertNotIn("header_authored", s)
        self.assertEqual(U.encode_script(s), _script())

    def test_authored_header_round_trips_as_source(self):
        raw = _script(hdr=[2, 4, 0, 0])
        s = U.decode_script(raw)
        self.assertEqual(s["header_authored"], [[1, 4], [2, 0]])
        self.assertEqual(U.encode_script(s), raw)

    def test_header_authored_validation(self):
        s = U.decode_script(_script())
        for bad in ([], [[2, 1]], [[3, 1], [1, 1]], [[4, 1]], [[1, 256]]):
            o = dict(s, header_authored=bad)
            with self.assertRaises(ValueError):
                U.encode_script(o)

    def test_zero_fill_is_structure_not_residue(self):
        data = self.bank({"ops": []}, {"zero_fill": 16})
        self.assertEqual(U.decode(data)["segments"][1], {"descriptor": 8, "zero_fill": 16})
        self.assertEqual(U.unread_residue_bytes(data), 0)
        for bad in (-1, "16", 1.5, True):
            with self.assertRaises(ValueError):
                self.bank({"zero_fill": bad})

    def test_descriptor_is_derived(self):
        with self.assertRaises(ValueError):
            self.bank({"descriptor": 16, "ops": []})


@unittest.skipUnless((A4 / "record_0043.graphics.bin").is_file(), "requires extracted records")
class RetailTests(unittest.TestCase):
    def test_round_trip_and_classification(self):
        for idx in (43, 44):
            data = (A4 / f"record_00{idx}.graphics.bin").read_bytes()
            doc = U.decode(data)
            self.assertEqual(U.encode(json.loads(json.dumps(doc))), data)
            got = {s["descriptor"] // 8: s["header_authored"]
                   for s in doc["segments"] if "header_authored" in s}
            self.assertEqual(got, EXCEPTIONS[idx])
            self.assertEqual(U.unread_residue_bytes(data), 0)
            self.assertNotIn("unread", json.dumps(doc))
            zeros = [s["descriptor"] // 8 for s in doc["segments"] if "zero_fill" in s]
            self.assertEqual(zeros, [39, 40, 41, 42] if idx == 43 else [])

    def test_authored_header_mutation_is_exact(self):
        data = (A4 / "record_0044.graphics.bin").read_bytes()
        doc = U.decode(data)
        m = copy.deepcopy(doc)
        m["segments"][34]["header_authored"] = [[1, 7], [2, 0]]
        out = U.encode(m)
        self.assertEqual(len(out), len(data))
        diff = [i for i in range(len(data)) if out[i] != data[i]]
        self.assertEqual(len(diff), 1)
        self.assertEqual(U.decode(out), m)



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
        if "madden_ui_script" == "madden_roster":
            return U.from_json(U.to_json(data))
        if "madden_ui_script" == "madden_jpeg":
            U.inspect(data)
            return data
        return U.encode(U.decode(data))

    def test_account_and_derived_mutation(self):
        sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
        import semantic_formats
        seen = 0
        for path, data in _lane29_records("madden_ui_script"):
            seen += 1
            acc = U.account(data)
            self.assertEqual(sum(acc.values()), len(data), path)
            self.assertTrue(all(v >= 0 for v in acc.values()), path)
            item = next(e for e in json.loads((_ACCT_ROOT / "manifest.json").read_text())["entries"]
                        if e["path"] == path) if seen == 1 else None
            if item is not None:
                codec = semantic_formats.codec_for(item["kind"], item["archive"], item["index"])
                self.assertEqual(acc["residue"], codec.residue_bytes(data), path)
            positions = U.derived_positions(data)
            if "madden_ui_script" != "madden_replay":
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
