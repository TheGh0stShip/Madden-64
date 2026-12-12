#!/usr/bin/env python3
"""Decode and encode Madden Football 64 TNMF model containers.

Layout (big endian, see docs/asset_lanes/T1.md):

  0x00 'TNMF'
  0x04 u16 flags            bits: textured=1, bounds_trailer=2,
                            external_texture_seg2=4, palette_copy_seg3=8
  0x06 u16 version = 2      (checked by resource_tnmf_resolve)
  0x08 u32 display_list     (== header size: 0x18 or 0x20)
  0x0C u32 vertices         (also RSP segment 1 base; G_VTX addresses are 0x01xxxxxx)
  0x10 u32 texture          (0 if none; segment-1 G_SETTIMG targets texture/palette)
  0x14 u32 tail             (0 if none; 0x1C-byte trailer, flags bit 1:
                             u32 count=1, s32 cx,cy,cz,half_x,z_neg,z_pos
                             = authored vertex bounds, typed source)
  -- 0x20-byte header only --
  0x18 u32 palette          (texture-0x200 when texture; file end when no
                             texture and no tail; constant 0x10020000 for
                             untextured bounds-trailer models -- never read
                             at runtime, see docs/asset_lanes/TN5.md)
  0x1C u32 tool_tag         stale converter residue: a little-endian Win32
                            user-mode heap pointer (all 257 values, 4-aligned,
                            0x0111_xxxx..0x0D01_xxxx).  Never read at runtime:
                            relocate_block.c (func_8000E518) relocates only
                            0x08..0x14.  See converter_residue().

Texel blocks are rows of CI4/CI8 indices (T4's DL walk; texture.py).
Display-list JSON uses tnmf_research/gbi.py v2 symbolic commands (T12/T14).
Vertex count = furthest segment-1 G_VTX load extent; the rest is vertex_trailer.

Sections are laid out display_list | vertices | palette | texture | tail.
For 0x18-byte headers the palette is implicitly texture-0x200.
"""

from __future__ import annotations

import argparse
import json
import struct
from dataclasses import dataclass, field
from pathlib import Path

import importlib.util as _ilu
import sys as _sys

_TEX_PATH = Path(__file__).resolve().parent / "tnmf_research" / "texture.py"
_spec = _ilu.spec_from_file_location("tnmf_research_texture", _TEX_PATH)
TEXTURE = _ilu.module_from_spec(_spec)
_sys.modules.setdefault(_spec.name, TEXTURE)
_spec.loader.exec_module(TEXTURE)

# Symbolic GBI (lane T12, read-only): render-mode macros, G_CC names, tile names.
_GBI_PATH = Path(__file__).resolve().parent / "tnmf_research" / "gbi.py"
_gspec = _ilu.spec_from_file_location("tnmf_research_gbi", _GBI_PATH)
GBI_SYM = _ilu.module_from_spec(_gspec)
_sys.modules.setdefault(_gspec.name, GBI_SYM)
_gspec.loader.exec_module(GBI_SYM)


JSON_FORMAT = "madden64-tnmf-model/v3"

# Header u16 @0x04 flag bits (docs/asset_lanes/T10.md; object_resource_process.c,
# object_geometry_upload.c).
FLAG_BITS = (("textured", 0x1), ("bounds_trailer", 0x2),
             ("external_texture_seg2", 0x4), ("palette_copy_seg3", 0x8))
MAGIC = b"TNMF"
VERSION = 2
PALETTE_SIZE = 0x200
TAIL_SIZE = 0x1C
UNTEXTURED_TAIL_WORD18 = 0x10020000


# ---------------------------------------------------------------- GBI (F3DEX)
# op -> (name, [(field, word, shift, bits)]).  Every decoded command is
# re-encoded and compared; anything not reproduced exactly stays raw.
GBI = {
    0x01: ("G_MTX", [("p", 0, 16, 8), ("len", 0, 0, 16), ("addr", 1, 0, 32)]),
    0x03: ("G_MOVEMEM", [("index", 0, 16, 8), ("len", 0, 0, 16), ("addr", 1, 0, 32)]),
    0x04: ("G_VTX", [("v0x2", 0, 16, 8), ("n", 0, 10, 6), ("len_m1", 0, 0, 10),
                      ("addr", 1, 0, 32)]),
    0x06: ("G_DL", [("push", 0, 16, 8), ("addr", 1, 0, 32)]),
    0xB1: ("G_TRI2", [("a0", 0, 16, 8), ("a1", 0, 8, 8), ("a2", 0, 0, 8),
                       ("b0", 1, 16, 8), ("b1", 1, 8, 8), ("b2", 1, 0, 8)]),
    0xB6: ("G_CLEARGEOMETRYMODE", [("mode", 1, 0, 32)]),
    0xB7: ("G_SETGEOMETRYMODE", [("mode", 1, 0, 32)]),
    0xB8: ("G_ENDDL", []),
    0xB9: ("G_SETOTHERMODE_L", [("shift", 0, 8, 8), ("len", 0, 0, 8), ("data", 1, 0, 32)]),
    0xBA: ("G_SETOTHERMODE_H", [("shift", 0, 8, 8), ("len", 0, 0, 8), ("data", 1, 0, 32)]),
    0xBB: ("G_TEXTURE", [("level", 0, 11, 3), ("tile", 0, 8, 3), ("on", 0, 0, 8),
                          ("s", 1, 16, 16), ("t", 1, 0, 16)]),
    # G_TRI1 "flag" (w1[31:24]) is F3DEX padding, always 0 (TN2); name kept for JSON v2 compat.
    0xBF: ("G_TRI1", [("flag", 1, 24, 8), ("v0", 1, 16, 8), ("v1", 1, 8, 8), ("v2", 1, 0, 8)]),
    0xE6: ("G_RDPLOADSYNC", []),
    0xE7: ("G_RDPPIPESYNC", []),
    0xE8: ("G_RDPTILESYNC", []),
    0xF0: ("G_LOADTLUT", [("tile", 1, 24, 3), ("count", 1, 14, 10)]),
    0xF2: ("G_SETTILESIZE", [("uls", 0, 12, 12), ("ult", 0, 0, 12), ("tile", 1, 24, 3),
                              ("lrs", 1, 12, 12), ("lrt", 1, 0, 12)]),
    0xF3: ("G_LOADBLOCK", [("uls", 0, 12, 12), ("ult", 0, 0, 12), ("tile", 1, 24, 3),
                            ("texels_m1", 1, 12, 12), ("dxt", 1, 0, 12)]),
    0xF5: ("G_SETTILE", [("fmt", 0, 21, 3), ("siz", 0, 19, 2), ("line", 0, 9, 9),
                          ("tmem", 0, 0, 9), ("tile", 1, 24, 3), ("palette", 1, 20, 4),
                          ("cmt", 1, 18, 2), ("maskt", 1, 14, 4), ("shiftt", 1, 10, 4),
                          ("cms", 1, 8, 2), ("masks", 1, 4, 4), ("shifts", 1, 0, 4)]),
    0xF8: ("G_SETFOGCOLOR", [("rgba", 1, 0, 32)]),
    0xFA: ("G_SETPRIMCOLOR", [("minlevel", 0, 8, 8), ("lodfrac", 0, 0, 8), ("rgba", 1, 0, 32)]),
    0xFB: ("G_SETENVCOLOR", [("rgba", 1, 0, 32)]),
    0xFC: ("G_SETCOMBINE", [("mux0", 0, 0, 24), ("mux1", 1, 0, 32)]),
    0xFD: ("G_SETTIMG", [("fmt", 0, 21, 3), ("siz", 0, 19, 2), ("width_m1", 0, 0, 12),
                          ("segment", 1, 24, 8), ("offset", 1, 0, 24)]),
}
GBI_BY_NAME = {name: (op, fields) for op, (name, fields) in GBI.items()}


def _gbi_pack(op: int, fields, values: dict) -> tuple[int, int]:
    words = [op << 24, 0]
    for name, word, shift, bits in fields:
        value = values[name]
        if not 0 <= value < (1 << bits):
            raise ValueError(f"GBI field {name} out of range")
        words[word] |= value << shift
    return words[0], words[1]


def decode_command(w0: int, w1: int) -> dict:
    op = w0 >> 24
    if op in GBI:
        name, fields = GBI[op]
        values = {n: (w0, w1)[w] >> s & ((1 << b) - 1) for n, w, s, b in fields}
        if _gbi_pack(op, fields, values) == (w0, w1):
            return {"op": name, **values}
    return {"op": "raw", "w0": w0, "w1": w1}


def encode_command(cmd: dict) -> tuple[int, int]:
    if cmd["op"] == "raw":
        raise ValueError("untyped raw GBI command is not accepted as source")
    op, fields = GBI_BY_NAME[cmd["op"]]
    return _gbi_pack(op, fields, cmd)


# ---------------------------------------------------------------- model
@dataclass(frozen=True)
class Vertex:
    x: int
    y: int
    z: int
    flag: int
    s: int
    t: int
    rgba: tuple[int, int, int, int]


@dataclass
class TexelBlock:
    """In-record texel block as rows of pixel values (CI4/CI8 palette indices).

    Metadata comes from the DL's G_SETTIMG/G_LOADBLOCK/G_SETTILE/G_SETTILESIZE
    (tools/tnmf_research/texture.py, lane T4).  `bits` fixes the packing;
    `rows` hold one int per pixel."""
    format: str                 # tile format name + bits, e.g. "RGBA4" (TLUT => CI)
    bits: int                   # 4, 8, 16, 32
    width: int                  # pixels per row
    rows: list                  # list[list[int]]
    palette_bank: int | None = None   # G_SETTILE palette (CI4 16-colour bank)
    indexed: bool = False             # TLUT mode on -> values are palette indices
    tile_inherited: bool = False      # no SETTILE after the load; reuses previous tile

    @property
    def height(self) -> int:
        return len(self.rows)

    def pixels(self) -> list:
        return [v for row in self.rows for v in row]

    def to_bytes(self) -> bytes:
        vals = self.pixels()
        if any(not 0 <= v < (1 << self.bits) for v in vals) or len(vals) * self.bits % 8:
            raise ValueError("texel block values/size invalid")
        return TEXTURE._pack(vals, self.bits)

    def __len__(self) -> int:
        return len(self.pixels()) * self.bits // 8


def _texel_block(raw: bytes, meta: dict | None) -> TexelBlock:
    if meta is None or meta.get("size") != len(raw) or meta["kind"] == "tlut":
        # No DL description: refuse rather than silently emit raw samples
        # (never reached by the 262 retail models; lane TN1).
        raise ValueError("texel block has no display-list description")
    doc = TEXTURE.decode_block(raw, dict(meta, offset=0))
    bits = TEXTURE.SIZ_BITS[meta.get("tile_siz", meta["siz"])]
    indexed = bool(doc["indexed"])
    # Tile fmt is always RGBA (0) with TLUT mode RGBA16 => effectively colour-indexed.
    fmt = f"CI{bits}" if indexed else doc["format"]
    return TexelBlock(fmt, bits, doc["width"], doc["rows"],
                      doc.get("palette_bank"), indexed,
                      bool(meta.get("tile_inherited", False)))


@dataclass
class Model:
    flags: int
    header_size: int
    display_list: list          # list[dict] decoded GBI commands
    vertices: list              # list[Vertex]
    palette: list               # list[int] RGBA5551 words (empty if none)
    texture: list               # list[list[int]] texel blocks split at G_SETTIMG targets
    has_texture: bool           # texture offset non-zero
    tail: list | None           # list[int] s32 words (flags bit 1) or None
    palette_word: int | None = None  # 0x18 word when not derivable
    tag: int | None = None           # 0x1C word (0x20 header only), "tool_tag"
    vertex_extra: bytes = field(default=b"")  # archive_08/0067: 0x24 unreferenced bytes
    palette_extra: bytes = field(default=b"")  # archive_08/0068: 0x24 bytes after 256 colours

    def layout(self) -> dict:
        dl = self.header_size
        vtx = dl + 8 * len(self.display_list)
        pal = vtx + 16 * len(self.vertices) + len(self.vertex_extra)
        tex = pal + 2 * len(self.palette) + len(self.palette_extra)
        blocks = []
        cursor = tex
        for block in self.texture:
            blocks.append(cursor)
            cursor += len(block)
        end_tex = cursor
        tail = end_tex if self.tail is not None else 0
        end = end_tex + (4 * len(self.tail) if self.tail is not None else 0)
        return {"display_list": dl, "vertices": vtx, "palette": pal,
                "texture": tex if self.has_texture else 0, "tail": tail, "end": end,
                "texture_blocks": blocks}


def decode(data: bytes) -> Model:
    if len(data) < 0x18 or data[:4] != MAGIC:
        raise ValueError("not a TNMF record")
    flags, version, dl_off, vtx_off, tex_off, tail_off = struct.unpack_from(">HHIIII", data, 4)
    if version != VERSION or dl_off not in (0x18, 0x20):
        raise ValueError("unsupported TNMF version/header size")
    n = len(data)
    palette_word = tag = None
    if dl_off == 0x20:
        word18, tag = struct.unpack_from(">II", data, 0x18)
    tail = None
    end = n
    if tail_off:
        if n - tail_off != TAIL_SIZE:
            raise ValueError("TNMF tail is not 0x1C bytes at file end")
        tail = list(struct.unpack_from(">7i", data, tail_off))
        end = tail_off
    if tex_off:
        pal_off = tex_off - PALETTE_SIZE
        if dl_off == 0x20:
            pal_off = word18
        tex_end = end
    else:
        pal_off = tex_off = tex_end = end
    if dl_off == 0x20:
        derived = _derived_word18(bool(struct.unpack_from(">I", data, 0x10)[0]), pal_off, tail, n)
        if derived != word18:
            palette_word = word18
    if not dl_off <= vtx_off <= pal_off <= tex_off <= tex_end <= n:
        raise ValueError("TNMF sections out of order")
    if (vtx_off - dl_off) % 8:
        raise ValueError("TNMF display list not 8-byte aligned")
    dl = [decode_command(*struct.unpack_from(">II", data, o)) for o in range(dl_off, vtx_off, 8)]
    if any(c["op"] == "raw" for c in dl):
        raise ValueError("display list contains a command with no typed GBI form")
    vcount = (pal_off - vtx_off) // 16
    # Ground truth for the vertex count is the furthest G_VTX load extent
    # (segment 1).  Bytes past it are an unreferenced vertex trailer
    # (retail: archive_08/0067 only -- 1 vertex + 0x24 bytes, see T14.md).
    loads = [((c["addr"] & 0xFFFFFF), c["n"]) for c in dl
             if c["op"] == "G_VTX" and c["addr"] >> 24 == 1]
    if loads and all(off % 16 == 0 for off, _ in loads):
        extent = max(off // 16 + n for off, n in loads)
        if extent <= vcount:
            vcount = extent
    vertices = []
    for i in range(vcount):
        x, y, z, fl, s, t, r, g, b, a = struct.unpack_from(">hhhHhh4B", data, vtx_off + 16 * i)
        vertices.append(Vertex(x, y, z, fl, s, t, (r, g, b, a)))
    vertex_extra = data[vtx_off + 16 * vcount:pal_off]
    if (tex_off - pal_off) % 2:
        raise ValueError("odd palette size")
    palette = list(struct.unpack_from(f">{(tex_off - pal_off) // 2}H", data, pal_off))
    palette_extra = b""
    if len(palette) > 256 and (len(palette) - 256) % 2 == 0:
        palette_extra = data[pal_off + PALETTE_SIZE:tex_off]
        palette = palette[:256]
    starts = {tex_off}
    for cmd in dl:
        if cmd["op"] == "G_SETTIMG" and cmd["segment"] == 1:
            target = vtx_off + cmd["offset"]
            if tex_off <= target < tex_end:
                starts.add(target)
    starts = sorted(starts) + [tex_end]
    metas = {b["offset"]: b for b in TEXTURE.find_blocks(data)}
    texture = [_texel_block(data[a:b], metas.get(a))
               for a, b in zip(starts, starts[1:]) if b > a]
    block_index = {a: i for i, a in enumerate(starts[:-1])}
    for cmd in dl:
        _symbolize(cmd, vtx_off, vcount, pal_off if palette else None, block_index)
    has_texture = bool(struct.unpack_from(">I", data, 0x10)[0])
    model = Model(flags, dl_off, dl, vertices, palette, texture, has_texture, tail,
                  palette_word, tag, vertex_extra, palette_extra)
    return model


def _symbolize(cmd, vtx_off, vcount, pal_abs, block_index):
    """Replace in-record segment-1 addresses with section references."""
    if cmd["op"] == "G_VTX" and cmd["addr"] >> 24 == 1:
        off = cmd["addr"] & 0xFFFFFF
        if off % 16 == 0 and off // 16 < vcount:
            del cmd["addr"]
            cmd["vertex"] = off // 16
    elif cmd["op"] == "G_SETTIMG" and cmd["segment"] == 1:
        target = vtx_off + cmd["offset"]
        if target in block_index:
            del cmd["segment"], cmd["offset"]
            cmd["texture_block"] = block_index[target]
        elif target == pal_abs:
            del cmd["segment"], cmd["offset"]
            cmd["tlut"] = True


def _resolve(cmd, lay, nverts=None, has_palette=True):
    """Section reference -> segment-1 address.  References are bounds-checked
    (lane TN4 BUG-3/BUG-4) so a bad edit fails here instead of re-decoding
    as a raw address."""
    cmd = dict(cmd)
    if "vertex" in cmd:
        v = cmd.pop("vertex")
        if nverts is not None and not (0 <= v and v + cmd.get("n", 1) <= nverts):
            raise ValueError(f"G_VTX vertex ref {v}+{cmd.get('n')} outside {nverts} vertices")
        cmd["addr"] = 0x01000000 | 16 * v
    elif "texture_block" in cmd:
        b = cmd.pop("texture_block")
        if not 0 <= b < len(lay["texture_blocks"]):
            raise ValueError(f"texture_block ref {b} outside {len(lay['texture_blocks'])} blocks")
        cmd["segment"] = 1
        cmd["offset"] = lay["texture_blocks"][b] - lay["vertices"]
    elif cmd["op"] == "G_SETTIMG" and cmd.pop("tlut", False):
        if not has_palette:
            raise ValueError("tlut ref without palette")
        cmd["segment"] = 1
        cmd["offset"] = lay["palette"] - lay["vertices"]
    return cmd


def _derived_word18(has_texture: bool, pal_off: int, tail, end: int) -> int | None:
    if has_texture:
        return pal_off
    if tail is None:
        return end
    # Untextured models with a bounds trailer: all 112 retail cases store the
    # constant 0x10020000 (lane TN1 audit), so it is derived, not stored.
    return UNTEXTURED_TAIL_WORD18


def encode(model: Model) -> bytes:
    lay = model.layout()
    if lay["display_list"] != model.header_size:
        raise ValueError("bad header size")
    out = bytearray(MAGIC)
    out += struct.pack(">HHIIII", model.flags, VERSION, lay["display_list"], lay["vertices"],
                       lay["texture"], lay["tail"])
    if model.header_size == 0x20:
        word18 = model.palette_word
        if word18 is None:
            word18 = _derived_word18(model.has_texture, lay["palette"], model.tail, lay["end"])
        out += struct.pack(">II", word18, model.tag)
    elif model.has_texture and len(model.palette) * 2 != PALETTE_SIZE:
        raise ValueError("0x18-header models need a 0x200-byte palette")
    loads = [(c["vertex"], c["n"]) for c in model.display_list if "vertex" in c]
    if loads and model.vertices and max(v + n for v, n in loads) < len(model.vertices):
        # decode derives the vertex count from the furthest G_VTX extent, so
        # trailing unloaded vertices cannot round-trip (lane TN4 BUG-1).
        raise ValueError(f"vertex {len(model.vertices) - 1} not loaded by any G_VTX")
    nverts = len(model.vertices)
    for cmd in model.display_list:
        out += struct.pack(">II", *encode_command(_resolve(cmd, lay, nverts, bool(model.palette))))
    for v in model.vertices:
        out += struct.pack(">hhhHhh4B", v.x, v.y, v.z, v.flag, v.s, v.t, *v.rgba)
    out += model.vertex_extra
    out += struct.pack(f">{len(model.palette)}H", *model.palette)
    out += model.palette_extra
    for block in model.texture:
        out += block.to_bytes()
    if model.tail is not None:
        out += struct.pack(">7i", *model.tail)
    if model.texture:
        # Texel geometry lives only in the DL load commands (lane TN4 BUG-2):
        # every block must still be described by a matching DL load.
        metas = {b["offset"]: b for b in TEXTURE.find_blocks(bytes(out))}
        for start, block in zip(lay["texture_blocks"], model.texture):
            meta = metas.get(start)
            if meta is None or meta.get("size") != len(block.to_bytes()):
                raise ValueError(f"texture block at 0x{start:X} does not match its DL load")
            # palette_bank/indexed/tile_inherited/format/bits/width are derived
            # from the DL tile state (G_SETTILE palette, TEXTLUT mode, ...); the
            # texel bytes do not store them, so a mismatching edit is rejected
            # rather than silently dropped (lane V3 finding 4, R15r4).
            derived = _texel_block(block.to_bytes(), meta)
            for name in ("palette_bank", "indexed", "tile_inherited", "format", "bits", "width"):
                if getattr(block, name) != getattr(derived, name):
                    raise ValueError(
                        f"texture block at 0x{start:X} {name}={getattr(block, name)!r} "
                        f"disagrees with display list ({getattr(derived, name)!r}); "
                        "edit the G_SETTILE/G_SETOTHERMODE commands instead")
    return bytes(out)


# In-record references kept by the internal model (see _symbolize).
_REF_KEYS = ("vertex", "texture_block", "tlut")
_TRI_OPS = ("G_TRI1", "G_TRI2")
# Bounds trailer consumers (lane 5, re-checked against src/code): the +0x14
# pointer is only relocated (relocate_block.c:13-15 via resource_tnmf_resolve);
# flag bit 0x2 is never tested (object_resource_process.c tests 1/4/8,
# object_geometry_upload.c tests 4/8).  It is converter metadata with no
# runtime reader, and flag bit 0x2 == (tail present) in 262/262 records, so
# the bit is derived from bounds_trailer and only stored when inconsistent.
# The entry values are authored AABB-style bounds of the record's vertices
# (round 6 lane 4, bounds_consistency()): typed source, not residue.
# T9 field names for one bounds_trailer entry.
BOUNDS_FIELDS = ("cx", "cy", "cz", "half_x", "z_neg", "z_pos")


def _cmd_to_json(cmd: dict) -> dict:
    """Internal command -> gbi.py v2 symbolic dict, keeping in-record refs."""
    refs = {k: cmd[k] for k in _REF_KEYS if k in cmd}
    raw = {k: v for k, v in cmd.items() if k not in _REF_KEYS}
    if refs and cmd["op"] == "G_VTX":
        raw["addr"] = 0
    elif refs:
        raw.update(segment=0, offset=0)
    sym = GBI_SYM.decode_command(struct.pack(">II", *encode_command(raw)))
    # G_TRI1/G_TRI2 w1[31:24] "flag" is F3DEX padding (gSP1Triangle /
    # gSP2Triangles never set it; 0 in 18541/18541 retail tris, lane 5).  It
    # is derived (0) by the encoder and only stored when nonzero.
    if sym["op"] in _TRI_OPS and sym.get("flag") == 0:
        del sym["flag"]
    # G_VTX w0[9:0] is sizeof(Vtx)*n-1 by F3DEX gSPVertex definition (2420/2420
    # retail loads); derived by the encoder and only stored when nonstandard.
    if sym["op"] == "G_VTX" and sym.get("size") == 16 * sym["n"] - 1:
        del sym["size"]
    if refs:
        if sym.get("addr") != "seg00+0x000000":
            raise ValueError("unexpected reference command shape")
        del sym["addr"]
        sym.update(refs)
    return sym


def _cmd_from_json(sym: dict) -> dict:
    if sym.get("op") in _TRI_OPS:
        sym = {"flag": 0, **sym}
    elif sym.get("op") == "G_VTX" and "size" not in sym:
        sym = {**sym, "size": 16 * sym["n"] - 1}
    refs = {k: sym[k] for k in _REF_KEYS if k in sym}
    body = {k: v for k, v in sym.items() if k not in _REF_KEYS}
    if refs:
        body["addr"] = 0
    cmd = decode_command(*struct.unpack(">II", GBI_SYM.encode_command(body)))
    if cmd["op"] == "raw":
        raise ValueError(f"command not representable: {sym}")
    if refs:
        cmd.pop("addr", None)
        cmd.pop("segment", None)
        cmd.pop("offset", None)
        cmd.update(refs)
    return cmd


def _u32s(raw: bytes) -> list:
    if len(raw) % 4:
        raise ValueError("trailer not a whole number of u32 words")
    return list(struct.unpack(f">{len(raw) // 4}I", raw))


# Converter-residue classification (lane 4).  The PC-side converter was a
# 32-bit Win32/MFC tool: header 0x1C and the two 0x24-byte orphan trailers
# hold uninitialised little-endian words from its address space.  Evidence:
#   * consumer: func_8000E518 relocates header 0x08..0x14 only; no G_VTX
#     extent reaches the vertex trailer; no G_LOADTLUT reaches past
#     palette+0x200 (tails.py split()).
#   * producer: LE decode yields 0x0012xxxx (Win32 main-thread stack),
#     0x5F40_0000..0x5F4F_FFFF (MFC42.DLL preferred image base) and
#     0x01xx/0x05xx heap addresses; no big-endian N64 interpretation.
# These words receive zero semantic credit and are kept verbatim for exact
# round-trip; the annotation below is informational and ignored by from_json.
MFC42_IMAGE = (0x5F400000, 0x5F500000)


def classify_win32_word(le: int) -> str:
    if le == 0:
        return "zero"
    if MFC42_IMAGE[0] <= le < MFC42_IMAGE[1]:
        return "mfc42_image"
    if 0x00100000 <= le < 0x00200000 and le % 4 == 0:
        return "win32_stack"
    if 0x00200000 <= le < 0x10000000 and le % 4 == 0:
        return "win32_heap"
    return "scalar"


def bounds_trailer_residue_bytes(model: Model) -> int:
    """Residue bytes in the bounds trailer: always 0 (round 6, lane 4).

    Round 5 counted the 6 x s32 entry words (2,688 bytes over 112 records) as
    converter residue.  That claim is withdrawn: the values are authored
    bounding metadata of the record's own geometry, i.e. typed SOURCE under
    the round-6 policy (authored fields are source even when unread).  Evidence
    (bounds_consistency(); asserted in tests/test_madden_tnmf.py):
      * count word == 1 in 112/112 records, and len == 1 + 6*count;
      * cx, cy, cz == AABB centre of the decoded vertices within +-1 in
        112/112 (82-89 exact under truncation; the rest differ by the
        rounding of pre-quantisation float geometry);
      * half_x == x half-extent within +-1 in 112/112;
      * z_neg + z_pos == z extent within +-1 in 112/112, and mirrored model
        pairs (e.g. archive_03 records 9/15, 12/18) negate cz and swap
        z_neg/z_pos;
      * every word is a small signed coordinate (|v| <= 3609); none resembles
        a Win32 pointer, stack address or tool tag (contrast tool_tag).
    No word is never-initialised or stale memory, so nothing is isolated."""
    return 0


BOUNDS_TOLERANCE = 1


def bounds_consistency(model: Model) -> dict | None:
    """Compare each bounds entry against the decoded vertex AABB."""
    if model.tail is None or not model.vertices:
        return None
    count, rest = model.tail[0], model.tail[1:]
    lo = [min(getattr(v, a) for v in model.vertices) for a in "xyz"]
    hi = [max(getattr(v, a) for v in model.vertices) for a in "xyz"]
    entries = []
    for i in range(0, len(rest) - len(rest) % 6, 6):
        cx, cy, cz, hx, zn, zp = rest[i:i + 6]
        d = {
            "cx": cx - (lo[0] + hi[0]) / 2, "cy": cy - (lo[1] + hi[1]) / 2,
            "cz": cz - (lo[2] + hi[2]) / 2, "half_x": hx - (hi[0] - lo[0]) / 2,
            "z_span": zn + zp - (hi[2] - lo[2]),
        }
        entries.append({"delta": d, "consistent": all(
            abs(x) <= BOUNDS_TOLERANCE for x in d.values())})
    return {"count": count, "entries": entries,
            "pointer_like": any(abs(w) >= 0x8000 for w in rest)}


def converter_residue(model: Model) -> dict:
    out = {"semantic_credit": 0, "byte_order": "little", "residue_bytes": 0}
    if model.tag is not None:
        le = int.from_bytes(model.tag.to_bytes(4, "big"), "little")
        out["tool_tag"] = {"le": le, "class": classify_win32_word(le)}
        out["residue_bytes"] += 4
    for key, raw in (("vertex_trailer", model.vertex_extra),
                     ("palette_trailer", model.palette_extra)):
        if raw:
            words = struct.unpack(f"<{len(raw) // 4}I", raw)
            out[key] = [{"le": w, "class": classify_win32_word(w)} for w in words]
            out["residue_bytes"] += len(raw)
    return out


def to_json(model: Model) -> dict:
    if model.flags & ~0xF:
        raise ValueError("unknown TNMF flag bits")
    tail = None
    if model.tail is not None:
        count, rest = model.tail[0], model.tail[1:]
        if count * 6 == len(rest):
            tail = {"bounds": [dict(zip(BOUNDS_FIELDS, rest[i:i + 6]))
                               for i in range(0, len(rest), 6)]}
        else:
            tail = {"count": count, "words": rest}
    return {
        "format": JSON_FORMAT,
        "flags": {name: bool(model.flags & bit) for name, bit in FLAG_BITS
                  if name != "bounds_trailer"
                  or bool(model.flags & bit) != (model.tail is not None)},
        "header_size": model.header_size,
        "has_texture": model.has_texture,
        "palette_word": model.palette_word,
        "tool_tag": model.tag,
        "display_list": [_cmd_to_json(c) for c in model.display_list],
        "vertices": [[v.x, v.y, v.z, v.flag, v.s, v.t, list(v.rgba)] for v in model.vertices],
        "vertex_trailer_u32": _u32s(model.vertex_extra),
        "palette_rgba5551": [[p >> 11, p >> 6 & 31, p >> 1 & 31, p & 1] for p in model.palette],
        "palette_trailer_u32": _u32s(model.palette_extra),
        "texture_blocks": [{
            "format": t.format, "bits": t.bits, "width": t.width, "height": t.height,
            "palette_bank": t.palette_bank, "indexed": t.indexed,
            "tile_inherited": t.tile_inherited, "rows": t.rows} for t in model.texture],
        "bounds_trailer": tail,
    } | ({"converter_residue": residue}
         if (residue := converter_residue(model))["residue_bytes"] else {})


def from_json(doc: dict) -> Model:
    if doc.get("format") != JSON_FORMAT:
        raise ValueError("unsupported TNMF JSON format")
    fl = dict(doc["flags"])
    fl.setdefault("bounds_trailer", doc["bounds_trailer"] is not None)
    flags = sum(bit for name, bit in FLAG_BITS if fl[name])
    blocks = []
    for b in doc["texture_blocks"]:
        if len(b["rows"]) != b["height"] or any(len(r) != b["width"] for r in b["rows"]):
            raise ValueError("texture block rows disagree with width/height")
        blocks.append(TexelBlock(b["format"], b["bits"], b["width"], [list(r) for r in b["rows"]],
                                 b["palette_bank"], b["indexed"], b["tile_inherited"]))
    t = doc["bounds_trailer"]
    if t is None:
        tail = None
    elif "bounds" in t:
        tail = [len(t["bounds"])] + [e[k] for e in t["bounds"] for k in BOUNDS_FIELDS]
    else:
        tail = [t["count"]] + list(t["words"])
    pack = lambda words: struct.pack(f">{len(words)}I", *words)
    return Model(
        flags, doc["header_size"], [_cmd_from_json(c) for c in doc["display_list"]],
        [Vertex(x, y, z, f, s, t, tuple(c)) for x, y, z, f, s, t, c in doc["vertices"]],
        [r << 11 | g << 6 | b << 1 | a for r, g, b, a in doc["palette_rgba5551"]],
        blocks, doc["has_texture"], tail,
        doc["palette_word"], doc["tool_tag"], pack(doc["vertex_trailer_u32"]),
        pack(doc["palette_trailer_u32"]),
    )



def residue_bytes(data: bytes) -> int:
    """Registry hook: converter residue (zero semantic credit).

    converter_residue(): tool_tag and vertex/palette trailers (Win32/MFC42 stale words,
    unread by relocate_block.c func_8000E518 and every display list).
    bounds_trailer_residue_bytes(): 0 since round 6 -- the bounds entries are
    authored geometry bounds (typed source), see bounds_consistency().
    """
    model = decode(data)
    return converter_residue(model)["residue_bytes"] + bounds_trailer_residue_bytes(model)

def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("mode", choices=("decode", "encode"))
    parser.add_argument("input", type=Path)
    parser.add_argument("output", type=Path)
    args = parser.parse_args()
    if args.mode == "decode":
        args.output.write_text(json.dumps(to_json(decode(args.input.read_bytes()))) + "\n")
    else:
        args.output.write_bytes(encode(from_json(json.loads(args.input.read_text()))))
    return 0


def derived_positions(data: bytes) -> list[int]:
    """Header bytes encode() regenerates from the model: magic, version, the display-list,
    vertex and tail offsets, the texture offset when non-zero (its non-zero-ness is the
    semantic has_texture flag, so a zero word stays semantic).  Word 0x18 is NOT counted:
    a value differing from the derived palette word is carried as palette_word, so a
    mutation is preserved, not rejected/regenerated.  flags, tool_tag (residue), section contents and
    DL segment-1 addresses (they carry authored vertex/block choices) are not derived."""
    model = decode(data)
    out = list(range(0, 4)) + list(range(6, 0x10)) + list(range(0x14, 0x18))
    if model.has_texture:
        out += range(0x10, 0x14)
    return sorted(out)


def account(data: bytes) -> dict:
    """Byte accounting (lane 29): residue = residue_bytes() (registered hook, unchanged)."""
    if encode(decode(data)) != data:
        raise ValueError("TNMF record does not round-trip")
    residue = residue_bytes(data)
    derived = len(derived_positions(data))
    return {"semantic": len(data) - derived - residue, "derived": derived, "residue": residue}


if __name__ == "__main__":
    raise SystemExit(main())
