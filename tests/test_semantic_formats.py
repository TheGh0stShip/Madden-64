import json
import sys
import unittest
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import semantic_formats  # noqa: E402

EXPANDED_RECORDS = ROOT / "build/us/extracted_records"
OPAQUE_KEY_MARKERS = ("hex", "raw", "base64", "blob", "opaque_bytes")


def opaque_keys(value, path=""):
    """Yield JSON paths whose key names advertise an undecoded byte payload."""
    if isinstance(value, dict):
        for key, child in value.items():
            if any(marker in str(key).lower() for marker in OPAQUE_KEY_MARKERS):
                yield f"{path}/{key}"
            yield from opaque_keys(child, f"{path}/{key}")
    elif isinstance(value, list):
        for index, child in enumerate(value[:64]):
            yield from opaque_keys(child, f"{path}[{index}]")


class SemanticFormatRegistryTests(unittest.TestCase):
    def test_codecs_do_not_overlap(self):
        claimed = set()
        for codec in semantic_formats.CODECS:
            if codec.records is not None:
                # record-scoped codecs must be excluded from every other codec
                for archive, index in codec.records:
                    owners = [c for c in semantic_formats.CODECS
                              if c.handles(codec.kind, archive, index)]
                    self.assertEqual(owners, [codec])
                continue
            archives = codec.archives if codec.archives is not None else {None}
            for archive in archives:
                key = (codec.kind, archive)
                self.assertNotIn(key, claimed)
                claimed.add(key)
                self.assertNotIn((codec.kind, None), claimed - {key})

    def test_codec_modules_expose_interface(self):
        for codec in semantic_formats.CODECS:
            module = codec.load()
            if codec.passthrough:
                names = ("inspect",)
            elif codec.dict_model:
                names = ("decode", "encode")
            elif codec.direct:
                names = ("to_json", "from_json")
            else:
                names = ("decode", "encode", "to_json", "from_json")
            for name in names:
                self.assertTrue(callable(getattr(module, name, None)),
                                f"{codec.module}.{name}")

    def test_source_paths_keep_existing_names(self):
        texture = semantic_formats.codec_for("texture", 1)
        self.assertEqual(texture.source_path("archive_01/record_0000.texture.bin").as_posix(),
                         "archive_01/record_0000.texture.json")
        tmot = semantic_formats.codec_for("tmot_animation", 14)
        self.assertEqual(tmot.source_path("archive_14/record_0000.tmot").as_posix(),
                         "archive_14/record_0000.tmot.json")

    def test_round4_records_are_registered_with_consumer_codecs(self):
        for index in (43, 44):
            self.assertEqual(semantic_formats.codec_for("graphics_auxiliary", 4, index).module,
                             "madden_ui_script")
        for index in (46, 47, 48, 54, 55, 56):
            self.assertEqual(semantic_formats.codec_for("graphics_auxiliary", 4, index).module,
                             "madden_gfxaux_c")
        self.assertEqual(semantic_formats.codec_for("graphics_auxiliary", 9, 44).module,
                         "madden_replay")

    @unittest.skipUnless((EXPANDED_RECORDS / "manifest.json").is_file(),
                         "requires extracted records")
    def test_runtime_residue_is_reported_not_credited(self):
        a4 = EXPANDED_RECORDS / "archive_04"
        a9 = EXPANDED_RECORDS / "archive_09"
        replay = semantic_formats.codec_for("graphics_auxiliary", 9, 44)
        # never-written spans + bit-exact sub-byte fields (header 0x48-0x4B are saver constants, not residue)
        self.assertEqual(replay.residue_bytes((a9 / "record_0044.graphics.bin").read_bytes()), 3702)
        for index in range(45, 50):
            path = a9 / f"record_{index:04d}.graphics.bin"
            self.assertGreater(replay.residue_bytes(path.read_bytes()), 0)
        gfx = semantic_formats.codec_for("graphics_auxiliary", 4, 46)
        # round 6 lanes 11/14: a4/46 script fields and a4/51 glyph bytes reclassified as source
        self.assertEqual(gfx.residue_bytes((a4 / "record_0046.graphics.bin").read_bytes()), 0)
        self.assertEqual(gfx.residue_bytes((a4 / "record_0051.graphics.bin").read_bytes()), 0)
        ui = semantic_formats.codec_for("graphics_auxiliary", 4, 43)
        # round 6 lane 13: non-derived script headers are authored source (header_authored)
        self.assertEqual(ui.residue_bytes((a4 / "record_0043.graphics.bin").read_bytes()), 0)
        self.assertEqual(ui.residue_bytes((a4 / "record_0044.graphics.bin").read_bytes()), 0)

    @unittest.skipUnless((EXPANDED_RECORDS / "manifest.json").is_file(),
                         "requires extracted records")
    def test_every_registered_record_round_trips(self):
        manifest = json.loads((EXPANDED_RECORDS / "manifest.json").read_text())
        counts = {}
        for item in manifest["entries"]:
            codec = semantic_formats.codec_for(item["kind"], item["archive"], item["index"])
            if codec is None:
                continue
            binary = (EXPANDED_RECORDS / item["path"]).read_bytes()
            source = codec.to_source(binary)
            self.assertEqual(codec.from_source(source), binary, item["path"])
            if not codec.passthrough:
                bad = list(opaque_keys(json.loads(source)))
                self.assertEqual(bad, [], f"{item['path']} carries opaque payload fields")
            counts[item["kind"]] = counts.get(item["kind"], 0) + 1
        self.assertGreaterEqual(counts.get("texture", 0), 516)


    @unittest.skipUnless((EXPANDED_RECORDS / "manifest.json").is_file(),
                         "requires extracted records")
    def test_round5_residue_hooks_are_exact(self):
        """Round 5: consumer-unread bytes are reported per family, never credited."""
        manifest = json.loads((EXPANDED_RECORDS / "manifest.json").read_text())
        totals, per = {}, {}
        for item in manifest["entries"]:
            if item["kind"] not in ("tnmf_model", "tspr_sprite", "gameplay_table",
                                    "roster_database"):
                continue
            codec = semantic_formats.codec_for(item["kind"], item["archive"], item["index"])
            self.assertIsNotNone(codec, item["path"])
            n = codec.residue_bytes((EXPANDED_RECORDS / item["path"]).read_bytes())
            totals[item["kind"]] = totals.get(item["kind"], 0) + n
            per[(item["archive"], item["index"])] = n
        # 257 tool_tags*4 + 2 trailers*0x24; the 112 bounds trailers are authored
        # AABB source since round 6 lane 4 (madden_tnmf.bounds_trailer_residue_bytes)
        self.assertEqual(totals["tnmf_model"], 1100)
        # round 6 lane 9: unk6/group_flag/mirror are authored typed source
        # (madden_tspr.unread_residue_bits), no stale-memory evidence
        self.assertEqual((per[(14, 1)], per[(14, 2)]), (0, 0))
        # round 6 lane 10: font clut_vram/image_vram/copied_0a are authored source
        # (madden_gameplay.converter_residue_bytes)
        self.assertEqual((per[(5, 0)], per[(5, 1)]), (0, 0))
        # round 6 lane 7: every varying roster byte is an authored typed field
        # (madden_roster.unread_residue_bytes)
        self.assertEqual((per[(13, 0)], per[(13, 1)]), (0, 0))

if __name__ == "__main__":
    unittest.main()
