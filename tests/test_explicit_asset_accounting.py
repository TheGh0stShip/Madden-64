"""Corpus gates for the records that formerly used fallback accounting."""

from __future__ import annotations

import json
import sys
import unittest
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
TOOLS = ROOT / "tools"
sys.path.insert(0, str(TOOLS))

import asset_semantic_coverage as COVERAGE  # noqa: E402
import semantic_formats as FORMATS  # noqa: E402

EXPANDED = ROOT / "build/us/extracted_records"
FORMER_FALLBACKS = {
    "madden_gfxaux_a": 25,
    "madden_gfxaux_c": 62,
    "madden_tspr": 2,
}


@unittest.skipUnless((EXPANDED / "manifest.json").is_file(),
                     "retail records not extracted")
class ExplicitAssetAccountingTests(unittest.TestCase):
    def test_all_former_fallback_records_use_explicit_hooks(self):
        manifest = json.loads((EXPANDED / "manifest.json").read_text())
        counts = Counter()
        residue = 0
        for item in manifest["entries"]:
            codec = FORMATS.codec_for(item["kind"], item["archive"], item["index"])
            if codec is None or codec.module not in FORMER_FALLBACKS:
                continue
            module = codec.load()
            self.assertTrue(callable(getattr(module, "account", None)))
            binary = (EXPANDED / item["path"]).read_bytes()
            row = module.account(binary)
            self.assertEqual(set(row), {"semantic", "derived", "residue"})
            self.assertTrue(all(type(value) is int and value >= 0
                                for value in row.values()))
            self.assertEqual(sum(row.values()), len(binary))
            counts[codec.module] += 1
            residue += row["residue"]
        self.assertEqual(counts, FORMER_FALLBACKS)
        self.assertEqual(residue, 3)

    def test_whole_asset_corpus_has_no_accounting_fallback(self):
        total = COVERAGE.totals(COVERAGE.coverage(EXPANDED))
        self.assertEqual(total, {
            "records": 1349, "bytes": 13684523, "hook_records": 1349,
            "semantic": 13519868, "derived": 159845, "residue": 4810,
            "unclaimed": 0,
        })

    def test_tspr_exact_derived_counts(self):
        manifest = json.loads((EXPANDED / "manifest.json").read_text())
        expected = {(14, 1): 188, (14, 2): 268}
        got = {}
        for item in manifest["entries"]:
            key = item["archive"], item["index"]
            if key not in expected:
                continue
            codec = FORMATS.codec_for(item["kind"], *key)
            binary = (EXPANDED / item["path"]).read_bytes()
            got[key] = codec.load().account(binary)["derived"]
        self.assertEqual(got, expected)


if __name__ == "__main__":
    unittest.main()
