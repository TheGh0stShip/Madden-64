import copy
import dataclasses
import random
import struct
import importlib.util
import json
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SPEC = importlib.util.spec_from_file_location("madden_tspr", ROOT / "tools/madden_tspr.py")
TSPR = importlib.util.module_from_spec(SPEC)
sys.modules["madden_tspr"] = TSPR
SPEC.loader.exec_module(TSPR)
RECORDS = [ROOT / f"build/us/extracted_records/archive_14/record_000{i}.tspr" for i in (1, 2)]


@unittest.skipUnless(all(p.exists() for p in RECORDS), "extracted records missing")
class TsprTest(unittest.TestCase):
    def test_json_round_trip_exact(self):
        for path in RECORDS:
            data = path.read_bytes()
            semantic = json.loads(json.dumps(TSPR.to_json(TSPR.decode(data))))
            self.assertEqual(TSPR.encode(TSPR.from_json(semantic)), data, path.name)

    def test_mutation_changes_output(self):
        data = RECORDS[0].read_bytes()
        semantic = TSPR.to_json(TSPR.decode(data))
        row = semantic["frames"][0]["rows_ci4"][0]
        semantic["frames"][0]["rows_ci4"][0] = ("1" if row[0] != "1" else "2") + row[1:]
        self.assertNotEqual(TSPR.encode(TSPR.from_json(semantic)), data)
        semantic = TSPR.to_json(TSPR.decode(data))
        semantic["frames"][0]["origin_x"] += 1
        self.assertNotEqual(TSPR.encode(TSPR.from_json(semantic)), data)

    def _reencode_stable(self, semantic):
        out = TSPR.encode(TSPR.from_json(semantic))
        again = TSPR.to_json(TSPR.decode(out))
        self.assertEqual(again, semantic)
        self.assertEqual(TSPR.encode(TSPR.from_json(again)), out)
        return out

    def test_semantic_mutations_reencode_consistently(self):
        rng = random.Random(0x75707231)
        for path in RECORDS:
            base = TSPR.to_json(TSPR.decode(path.read_bytes()))
            for _ in range(40):
                semantic = copy.deepcopy(base)
                choice = rng.randrange(6)
                frames = semantic["frames"]
                if choice == 0:  # resize a frame: offsets, size field must follow
                    frame = rng.choice(frames)
                    frame["width"] = rng.choice((4, 8, 16, 64))
                    frame["height"] = rng.randrange(1, 40)
                    frame["rows_ci4"] = ["".join(rng.choice("0123456789ABCDEF")
                                                 for _ in range(frame["width"]))
                                         for _ in range(frame["height"])]
                elif choice == 1:  # drop the last frame and its references
                    if len(frames) > 1:
                        frames.pop()
                        for pose in semantic["frame_direction_map"]:
                            for m in pose:
                                if m["frame"] >= len(frames):
                                    m["frame"] = 0
                elif choice == 2:  # toggle mirror flag / change mapping length
                    entry = rng.choice(rng.choice(semantic["frame_direction_map"]))
                    entry["mirror"] = not entry["mirror"]
                    semantic["frame_direction_map"].append([{"frame": 0, "mirror": False}] * 8)
                elif choice == 3:  # change channel script length (alignment)
                    channel = rng.choice(semantic["anims"])
                    channel["anim_script"].insert(0, rng.choice(
                        [{"frame": 0}, {"duration": 3}, "flag"]))
                elif choice == 4:  # duplicate a frame
                    frames.append(copy.deepcopy(rng.choice(frames)))
                else:
                    frame = rng.choice(frames)
                    frame["unk6"] = rng.randrange(-0x8000, 0x8000)
                    frame["origin_y"] = rng.randrange(-0x8000, 0x8000)
                out = self._reencode_stable(semantic)
                size_field = struct.unpack_from(">I", out, 8)[0]
                self.assertEqual(size_field, max(f["width"] * f["height"] // 2
                                                 for f in semantic["frames"]))

    def test_byte_fuzz_never_crashes(self):
        rng = random.Random(1)
        for path in RECORDS:
            data = path.read_bytes()
            for _ in range(300):
                mutated = bytearray(data)
                for _ in range(rng.randrange(1, 4)):
                    mutated[rng.randrange(len(mutated))] = rng.randrange(256)
                if rng.random() < 0.2:
                    mutated = mutated[:rng.randrange(len(mutated))]
                try:
                    sprite = TSPR.decode(bytes(mutated))
                except (ValueError, struct.error):
                    continue
                self.assertEqual(TSPR.encode(sprite), bytes(mutated))

    def test_rejects_inconsistent_derived_fields(self):
        data = RECORDS[0].read_bytes()
        bad = bytearray(data)
        bad[11] ^= 1  # size field
        with self.assertRaises(ValueError):
            TSPR.decode(bytes(bad))
        group = struct.unpack_from(">I", data, 0x1C)[0]
        bad = bytearray(data)
        bad[group + 7] ^= 1  # frame count copy
        with self.assertRaises(ValueError):
            TSPR.decode(bytes(bad))
        records = struct.unpack_from(">I", data, 0x18)[0]
        bad = bytearray(data)
        bad[records + 4 + 16 + 11] ^= 2  # frame 1 bitmap offset
        with self.assertRaises(ValueError):
            TSPR.decode(bytes(bad))

    def test_anim_script_opcodes(self):
        semantic = TSPR.to_json(TSPR.decode(RECORDS[1].read_bytes()))
        self.assertEqual(semantic["anims"][1]["anim_script"][-1], "end_loop")
        self.assertEqual(semantic["anims"][0]["anim_script"], [{"frame": 0}, "end_hold"])
        semantic["anims"][0]["anim_script"] = [{"bogus": 1}]
        with self.assertRaises(ValueError):
            TSPR.from_json(semantic)

    def test_rejects_bad_json(self):
        semantic = TSPR.to_json(TSPR.decode(RECORDS[0].read_bytes()))
        semantic["frames"][0]["width"] = 6
        with self.assertRaises(ValueError):
            TSPR.from_json(semantic)
        semantic = TSPR.to_json(TSPR.decode(RECORDS[0].read_bytes()))
        semantic["frame_direction_map"][0][0]["frame"] = 999
        with self.assertRaises(ValueError):
            TSPR.from_json(semantic)

    def test_rejects_bad_magic(self):
        data = bytearray(RECORDS[0].read_bytes())
        data[0:4] = b"XXXX"
        with self.assertRaises(ValueError):
            TSPR.decode(bytes(data))

    def test_authored_fields_are_source_not_residue(self):
        for path in RECORDS:
            data = path.read_bytes()
            self.assertEqual(TSPR.unread_residue_bytes(data), 0)
            for field in ("unk6", "group_flag", "mirror"):
                semantic = TSPR.to_json(TSPR.decode(data))
                if field == "unk6":
                    semantic["frames"][0]["unk6"] ^= 1
                elif field == "group_flag":
                    semantic["group_flag"] ^= 2
                else:
                    entry = semantic["frame_direction_map"][0][0]
                    entry["mirror"] = not entry["mirror"]
                out = TSPR.encode(TSPR.from_json(semantic))
                self.assertNotEqual(out, data, field)
                self.assertEqual(TSPR.to_json(TSPR.decode(out)), semantic, field)

    def test_size_field_is_derived(self):
        data = bytearray(RECORDS[0].read_bytes())
        struct.pack_into(">I", data, 8, struct.unpack_from(">I", data, 8)[0] + 2)
        with self.assertRaises(ValueError):
            TSPR.decode(bytes(data))


OVERLAY1 = ROOT / "build/us/extracted_records/archive_00/record_0001.overlay.bin"
OVERLAY1_VRAM = 0x80090004


@unittest.skipUnless(OVERLAY1.exists(), "overlay1 record missing")
class TsprConstructorEvidenceTest(unittest.TestCase):
    """Lane 25: pin the sprite-state constructor func_800998D0 evidence words."""

    def word(self, vram):
        return struct.unpack_from(">I", OVERLAY1.read_bytes(), vram - OVERLAY1_VRAM)[0]

    def test_palette_and_buffer_stores(self):
        # state+0x64 = desc+0x14
        self.assertEqual(self.word(0x80099A94), 0x8E620014)  # lw v0,0x14(s3)
        self.assertEqual(self.word(0x80099A98), 0xAE220064)  # sw v0,0x64(s1)
        # buffer: state+0x4C/0x50/0x54 from allocator 0x800969D8
        self.assertEqual(self.word(0x80099A3C), 0x0C025A76)  # jal 0x800969D8
        self.assertEqual(self.word(0x80099A50), 0xAE22004C)
        self.assertEqual(self.word(0x80099A60), 0xAE220050)
        self.assertEqual(self.word(0x80099A64), 0xAE230054)
        # size from desc+0x0A * desc+0x0C
        self.assertEqual(self.word(0x80099A20), 0x9670000A)
        self.assertEqual(self.word(0x80099A24), 0x9662000C)
        self.assertEqual(self.word(0x800998D0), 0x27BDFFD8)  # addiu sp,sp,-0x28
        # header -> state: +0x0C->0x18, +0x14->0x1C, +0x18(+4)->0x20
        self.assertEqual(self.word(0x800999F8), 0x8C62000C)
        self.assertEqual(self.word(0x80099A00), 0x8C620014)
        self.assertEqual(self.word(0x80099A08), 0x8C620018)

    def test_from_json_rejects_non_int(self):
        if not RECORDS[0].exists():
            self.skipTest("records missing")
        semantic = TSPR.to_json(TSPR.decode(RECORDS[0].read_bytes()))
        for bad in (1.0, True, "7"):
            s2 = copy.deepcopy(semantic)
            s2["frames"][0]["unk6"] = bad
            with self.assertRaises(ValueError):
                TSPR.from_json(s2)

    def test_constructor_never_reads_header_size_field(self):
        data = OVERLAY1.read_bytes()
        for vram in range(0x800999F4, 0x80099C00, 4):
            w = struct.unpack_from(">I", data, vram - OVERLAY1_VRAM)[0]
            # lw/lhu/lh rt, 8($v1): $v1 holds the TSpr header pointer in this block
            op, base, imm = w >> 26, (w >> 21) & 31, w & 0xFFFF
            self.assertFalse(op in (0x23, 0x25, 0x21) and base == 3 and imm == 8, hex(vram))


if __name__ == "__main__":
    unittest.main()
