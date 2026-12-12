import ast
import json
import sys
import unittest
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import madden_record_layout  # noqa: E402


def literal_assignment(name):
    tree = ast.parse((ROOT / "tools/pack_all_records.py").read_text())
    for node in tree.body:
        if isinstance(node, ast.Assign) and any(
            isinstance(target, ast.Name) and target.id == name
            for target in node.targets
        ):
            return ast.literal_eval(node.value)
    raise AssertionError(f"pack_all_records.py does not declare {name}")


def program_records():
    return literal_assignment("PROGRAM_RECORDS")


class FullPackSourceCoverageTests(unittest.TestCase):
    def test_every_non_asset_payload_has_a_source_owner(self):
        self.assertEqual(program_records(), {
            (0, 0): "resident",
            (0, 1): "overlay1",
            (0, 2): "overlay2",
            (0, 3): "metadata",
            (0, 4): "overlay4",
            (0, 5): "overlay5",
        })
        self.assertEqual(literal_assignment("EMPTY_RECORDS"), {(8, 0), (14, 26)})

    def test_packer_uses_reconstructed_compressor_not_extracted_recipes(self):
        source = (ROOT / "tools/pack_all_records.py").read_text()
        self.assertIn("stored = madden_lzta.encode(expanded)", source)
        self.assertIn("tail = madden_tail_archive.encode(tail_source)", source)
        self.assertNotIn("lzta.repack", source)
        self.assertNotIn("(assets / recipe_path).read_bytes()", source)
        program_packer = (ROOT / "tools/pack_rom.py").read_text()
        self.assertIn("stored = madden_lzta.encode(payload)", program_packer)
        self.assertNotIn("lzta.repack", program_packer)
        self.assertNotIn(".lzta-recipe\").read_bytes()", program_packer)

    def test_v5_pack_manifest_contains_verification_inputs_not_layout(self):
        path = ROOT / "build/us/full-pack-inputs/manifest.json"
        if not path.is_file():
            self.skipTest("requires generated full-pack inputs")
        manifest = json.loads(path.read_text())
        self.assertEqual(manifest["format"], "madden64-full-pack-inputs/v5")
        for removed in ("records", "archives", "tail_start", "tail_size",
                        "boot_start", "boot_size", "tail_recipes"):
            self.assertNotIn(removed, manifest)

    @unittest.skipUnless(
        (ROOT / "build/us/full-pack-inputs/manifest.json").is_file()
        and (ROOT / "build/us/decompiled_assets/manifest.json").is_file(),
        "requires extracted and semantic records",
    )
    def test_no_nonempty_record_falls_back_to_an_extracted_payload(self):
        physical = madden_record_layout.load_layout().records
        semantic = json.loads(
            (ROOT / "build/us/decompiled_assets/manifest.json").read_text()
        )["entries"]
        owned = set(program_records())
        owned.update((item["archive"], item["index"]) for item in semantic)
        unowned = [
            (item.archive, item.index, item.kind, item.expanded_size)
            for item in physical
            if (item.archive, item.index) not in owned
            and item.expanded_size != 0
        ]
        self.assertEqual(unowned, [])


if __name__ == "__main__":
    unittest.main()
