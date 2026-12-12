import importlib.util
import json
import sys
import unittest
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
SPEC = importlib.util.spec_from_file_location(
    "madden_texture", ROOT / "tools/madden_texture.py"
)
TEXTURE = importlib.util.module_from_spec(SPEC)
sys.modules[SPEC.name] = TEXTURE
SPEC.loader.exec_module(TEXTURE)
EXPANDED_RECORDS = ROOT / "build/us/extracted_records"
SEMANTIC_ASSETS = ROOT / "build/us/decompiled_assets"


class MaddenTextureTests(unittest.TestCase):
    def test_synthetic_ci4_round_trip(self):
        source = TEXTURE.Texture(
            4, 2, 4, tuple(range(8)), tuple(range(16))
        )
        encoded = TEXTURE.encode(source)
        self.assertEqual(TEXTURE.decode(encoded), source)
        self.assertEqual(TEXTURE.from_json(TEXTURE.to_json(source)), source)

    def test_invalid_index_is_rejected(self):
        source = TEXTURE.Texture(2, 1, 4, (0, 16), tuple(range(16)))
        with self.assertRaisesRegex(ValueError, "outside the palette"):
            TEXTURE.encode(source)


@unittest.skipUnless((EXPANDED_RECORDS / "manifest.json").is_file()
                     and (SEMANTIC_ASSETS / "manifest.json").is_file(),
                     "requires extracted and semantic records")
class RetailTextureTests(unittest.TestCase):
    def test_all_516_textures_round_trip_through_semantic_model(self):
        manifest = json.loads((EXPANDED_RECORDS / "manifest.json").read_text())
        entries = [entry for entry in manifest["entries"]
                   if entry["kind"] == "texture"]
        self.assertEqual(len(entries), 516)
        formats = {4: 0, 8: 0}
        for entry in entries:
            original = (EXPANDED_RECORDS / entry["path"]).read_bytes()
            texture = TEXTURE.decode(original)
            formats[texture.ci_bits] += 1
            self.assertEqual(TEXTURE.encode(texture), original)
            self.assertEqual(
                TEXTURE.encode(TEXTURE.from_json(TEXTURE.to_json(texture))),
                original,
            )
        self.assertEqual(formats, {4: 165, 8: 351})

    def test_semantic_asset_manifest_covers_every_texture(self):
        manifest = json.loads((SEMANTIC_ASSETS / "manifest.json").read_text())
        self.assertEqual(manifest["format"], "madden64-semantic-assets/v1")
        # Round 6: the semantic manifest covers all 1,345 non-program asset records.
        self.assertEqual(manifest["records"], 1345)
        self.assertEqual(manifest["expanded_bytes"], 13681675)
        self.assertEqual(manifest["kinds"]["texture"], 516)
        self.assertEqual(manifest["kinds"]["jpeg_image"], 43)
        self.assertEqual(manifest["kinds"]["tmot_animation"], 67)
        texture_entries = [entry for entry in manifest["entries"]
                           if entry["kind"] == "texture"]
        self.assertEqual(len(texture_entries), 516)
        for entry in texture_entries:
            source = json.loads((SEMANTIC_ASSETS / entry["path"]).read_text())
            rebuilt = TEXTURE.encode(TEXTURE.from_json(source))
            self.assertEqual(len(rebuilt), entry["expanded_size"])



class TextureAccountTests(unittest.TestCase):
    def test_account_and_derived_mutation_rejected(self):
        tex = TEXTURE.Texture(4, 2, 4, tuple(range(8)), tuple(range(16)))
        data = TEXTURE.encode(tex)
        self.assertEqual(TEXTURE.account(data),
                         {"semantic": len(data) - 18, "derived": 18, "residue": 0})
        desc = 16 + 4
        for off in list(range(12)) + list(range(desc, desc + 6)):
            bad = bytearray(data)
            bad[off] ^= 0x01
            with self.assertRaises(ValueError, msg=off):
                TEXTURE.account(bytes(bad))

if __name__ == "__main__":
    unittest.main()
