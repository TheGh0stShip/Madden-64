#!/usr/bin/env python3
"""Exact F3DEX (GBI1 / Fast3DEX v1) display-list decoder/encoder for TNMF models.

Every 8-byte command is decoded into an opcode name plus named bitfields that
together cover all 64 bits.  Reserved bits are emitted only when nonzero (as
``pad_w0`` / ``pad_w1``) so ``encode_command(decode_command(b)) == b`` for any
input, and unknown opcodes fall back to ``{"op": "0xNN", "w0": .., "w1": ..}``.

Segmented addresses are rendered symbolically as ``"seg01+0x0001f0"``.
In TNMF records the runtime binds (src/code/object_resource_process.c:65-97):
  segment 1 -> record + u32@0x0C (vertex block), segment 2 / 3 -> per-object
  textures, segment 4 -> per-object data; the list itself is called via G_DL on
  record + u32@0x08.

CLI: gbi.py RECORD [--json] | gbi.py --verify-all [MANIFEST]
"""

from __future__ import annotations

import argparse
import collections
import json
import struct
import sys
from pathlib import Path

JSON_FORMAT = "madden64-tnmf-gbi/v2"

# Field spec: (name, bit_lo_in_64bit_word, width, kind)
# kind: "u" plain unsigned, "x2" stored doubled (vertex index *2),
#       "addr" 32-bit segmented address, "m1" stored as value-1,
#       "geom" geometry-mode flag set, "hex" rendered as hex string.
# Audit (lane TN2, docs/asset_lanes/TN2.md): every opcode/bit position below was
# checked against PR/gbi.h for F3DEX GBI1 (the game links gspF3DEX_fifo 1.21,
# src/rsp/f3dex.s).  Caveats: G_TRI1/G_TRI2 "flag" is the Fast3D-era byte
# (w1 bits 31..24); F3DEX's gSP1Triangle/gSP2Triangles never write it (the flag
# only rotates vertex order) so it is architecturally padding -- always 0 in all
# 262 records; kept under this name for JSON v2 compatibility.  G_VTX "size" is
# sizeof(Vtx)*n-1 (always n*16-1 in data).  G_TEXTURE's bowtie byte (w0 23..16)
# is covered by pad_w0 (always 0).
SPECS: dict[int, tuple[str, list[tuple[str, int, int, str]]]] = {
    0x01: ("G_MTX", [("params", 48, 8, "u"), ("length", 32, 16, "u"), ("addr", 0, 32, "addr")]),
    0x03: ("G_MOVEMEM", [("index", 48, 8, "u"), ("length", 32, 16, "u"), ("addr", 0, 32, "addr")]),
    0x04: ("G_VTX", [("v0", 48, 8, "x2"), ("n", 42, 6, "u"), ("size", 32, 10, "u"), ("addr", 0, 32, "addr")]),
    0x06: ("G_DL", [("branch", 48, 8, "u"), ("addr", 0, 32, "addr")]),
    0xB1: ("G_TRI2", [("a", 48, 8, "x2"), ("b", 40, 8, "x2"), ("c", 32, 8, "x2"),
                      ("flag", 24, 8, "u"), ("d", 16, 8, "x2"), ("e", 8, 8, "x2"), ("f", 0, 8, "x2")]),
    0xB6: ("G_CLEARGEOMETRYMODE", [("mode", 0, 32, "geom")]),
    0xB7: ("G_SETGEOMETRYMODE", [("mode", 0, 32, "geom")]),
    0xB8: ("G_ENDDL", []),
    0xB9: ("G_SETOTHERMODE_L", [("shift", 40, 8, "u"), ("length", 32, 8, "u"), ("data", 0, 32, "hex")]),
    0xBA: ("G_SETOTHERMODE_H", [("shift", 40, 8, "u"), ("length", 32, 8, "u"), ("data", 0, 32, "hex")]),
    0xBB: ("G_TEXTURE", [("level", 43, 3, "u"), ("tile", 40, 3, "u"), ("on", 32, 8, "u"),
                         ("s", 16, 16, "hex"), ("t", 0, 16, "hex")]),
    0xBC: ("G_MOVEWORD", [("offset", 40, 16, "u"), ("index", 32, 8, "u"), ("data", 0, 32, "hex")]),
    0xBD: ("G_POPMTX", [("data", 0, 32, "u")]),
    0xBE: ("G_CULLDL", [("v0", 32, 16, "x2"), ("vn", 0, 16, "x2")]),
    0xBF: ("G_TRI1", [("flag", 24, 8, "u"), ("a", 16, 8, "x2"), ("b", 8, 8, "x2"), ("c", 0, 8, "x2")]),
    0xE6: ("G_RDPLOADSYNC", []),
    0xE7: ("G_RDPPIPESYNC", []),
    0xE8: ("G_RDPTILESYNC", []),
    0xE9: ("G_RDPFULLSYNC", []),
    0xF0: ("G_LOADTLUT", [("uls", 44, 12, "u"), ("ult", 32, 12, "u"), ("tile", 24, 3, "u"),
                          ("lrs", 12, 12, "u"), ("lrt", 0, 12, "u")]),
    0xF2: ("G_SETTILESIZE", [("uls", 44, 12, "u"), ("ult", 32, 12, "u"), ("tile", 24, 3, "u"),
                             ("lrs", 12, 12, "u"), ("lrt", 0, 12, "u")]),
    0xF3: ("G_LOADBLOCK", [("uls", 44, 12, "u"), ("ult", 32, 12, "u"), ("tile", 24, 3, "u"),
                           ("texels_m1", 12, 12, "u"), ("dxt", 0, 12, "u")]),
    0xF4: ("G_LOADTILE", [("uls", 44, 12, "u"), ("ult", 32, 12, "u"), ("tile", 24, 3, "u"),
                          ("lrs", 12, 12, "u"), ("lrt", 0, 12, "u")]),
    0xF5: ("G_SETTILE", [("fmt", 53, 3, "fmt"), ("siz", 51, 2, "siz"), ("line", 41, 9, "u"), ("tmem", 32, 9, "u"),
                         ("tile", 24, 3, "u"), ("palette", 20, 4, "u"), ("cmt", 18, 2, "u"), ("maskt", 14, 4, "u"),
                         ("shiftt", 10, 4, "u"), ("cms", 8, 2, "u"), ("masks", 4, 4, "u"), ("shifts", 0, 4, "u")]),
    0xF7: ("G_SETFILLCOLOR", [("color", 0, 32, "hex")]),
    0xF8: ("G_SETFOGCOLOR", [("r", 24, 8, "u"), ("g", 16, 8, "u"), ("b", 8, 8, "u"), ("a", 0, 8, "u")]),
    0xF9: ("G_SETBLENDCOLOR", [("r", 24, 8, "u"), ("g", 16, 8, "u"), ("b", 8, 8, "u"), ("a", 0, 8, "u")]),
    0xFA: ("G_SETPRIMCOLOR", [("minlevel", 40, 8, "u"), ("lodfrac", 32, 8, "u"),
                              ("r", 24, 8, "u"), ("g", 16, 8, "u"), ("b", 8, 8, "u"), ("a", 0, 8, "u")]),
    0xFB: ("G_SETENVCOLOR", [("r", 24, 8, "u"), ("g", 16, 8, "u"), ("b", 8, 8, "u"), ("a", 0, 8, "u")]),
    0xFC: ("G_SETCOMBINE", [("a0", 52, 4, "u"), ("c0", 47, 5, "u"), ("Aa0", 44, 3, "u"), ("Ac0", 41, 3, "u"),
                            ("a1", 37, 4, "u"), ("c1", 32, 5, "u"),
                            ("b0", 28, 4, "u"), ("b1", 24, 4, "u"), ("Aa1", 21, 3, "u"), ("Ac1", 18, 3, "u"),
                            ("d0", 15, 3, "u"), ("Ab0", 12, 3, "u"), ("Ad0", 9, 3, "u"),
                            ("d1", 6, 3, "u"), ("Ab1", 3, 3, "u"), ("Ad1", 0, 3, "u")]),
    0xFD: ("G_SETTIMG", [("fmt", 53, 3, "fmt"), ("siz", 51, 2, "siz"), ("width_m1", 32, 12, "u"),
                         ("addr", 0, 32, "addr")]),
}
NAME_TO_OP = {name: op for op, (name, _) in SPECS.items()}

FMTS = ["RGBA", "YUV", "CI", "IA", "I", "fmt5", "fmt6", "fmt7"]
SIZS = ["4b", "8b", "16b", "32b"]
# GBI1 geometry-mode bits (gbi.h, F3DEX)
GEOM = [("G_ZBUFFER", 0x1), ("G_TEXTURE_ENABLE", 0x2), ("G_SHADE", 0x4),
        ("G_SHADING_SMOOTH", 0x200), ("G_CULL_FRONT", 0x1000), ("G_CULL_BACK", 0x2000),
        ("G_FOG", 0x10000), ("G_LIGHTING", 0x20000), ("G_TEXTURE_GEN", 0x40000),
        ("G_TEXTURE_GEN_LINEAR", 0x80000), ("G_LOD", 0x100000), ("G_CLIPPING", 0x800000)]
GEOM_MASK = sum(b for _, b in GEOM)


# ---------------------------------------------------------------------------
# Symbolic layer (lane T12).  Values from libultra PR/gbi.h; the RM table was
# generated by evaluating every RM_*(clk) macro for clk=1 and clk=2.
RENDERMODES: dict[str, int] = {
    "G_RM_AA_ZB_OPA_SURF": 0x00442078,
    "G_RM_AA_ZB_OPA_SURF2": 0x00112078,
    "G_RM_RA_ZB_OPA_SURF": 0x00442038,
    "G_RM_RA_ZB_OPA_SURF2": 0x00112038,
    "G_RM_AA_ZB_XLU_SURF": 0x004049d8,
    "G_RM_AA_ZB_XLU_SURF2": 0x001049d8,
    "G_RM_AA_ZB_OPA_DECAL": 0x00442d58,
    "G_RM_AA_ZB_OPA_DECAL2": 0x00112d58,
    "G_RM_RA_ZB_OPA_DECAL": 0x00442d18,
    "G_RM_RA_ZB_OPA_DECAL2": 0x00112d18,
    "G_RM_AA_ZB_XLU_DECAL": 0x00404dd8,
    "G_RM_AA_ZB_XLU_DECAL2": 0x00104dd8,
    "G_RM_AA_ZB_OPA_INTER": 0x00442478,
    "G_RM_AA_ZB_OPA_INTER2": 0x00112478,
    "G_RM_RA_ZB_OPA_INTER": 0x00442438,
    "G_RM_RA_ZB_OPA_INTER2": 0x00112438,
    "G_RM_AA_ZB_XLU_INTER": 0x004045d8,
    "G_RM_AA_ZB_XLU_INTER2": 0x001045d8,
    "G_RM_AA_ZB_XLU_LINE": 0x00407858,
    "G_RM_AA_ZB_XLU_LINE2": 0x00107858,
    "G_RM_AA_ZB_DEC_LINE": 0x00407f58,
    "G_RM_AA_ZB_DEC_LINE2": 0x00107f58,
    "G_RM_AA_ZB_TEX_EDGE": 0x00443078,
    "G_RM_AA_ZB_TEX_EDGE2": 0x00113078,
    "G_RM_AA_ZB_TEX_INTER": 0x00443478,
    "G_RM_AA_ZB_TEX_INTER2": 0x00113478,
    "G_RM_AA_ZB_SUB_SURF": 0x00442278,
    "G_RM_AA_ZB_SUB_SURF2": 0x00112278,
    "G_RM_AA_ZB_PCL_SURF": 0x0040007b,
    "G_RM_AA_ZB_PCL_SURF2": 0x0010007b,
    "G_RM_AA_ZB_OPA_TERR": 0x00402078,
    "G_RM_AA_ZB_OPA_TERR2": 0x00102078,
    "G_RM_AA_ZB_TEX_TERR": 0x00403078,
    "G_RM_AA_ZB_TEX_TERR2": 0x00103078,
    "G_RM_AA_ZB_SUB_TERR": 0x00402278,
    "G_RM_AA_ZB_SUB_TERR2": 0x00102278,
    "G_RM_AA_OPA_SURF": 0x00442048,
    "G_RM_AA_OPA_SURF2": 0x00112048,
    "G_RM_RA_OPA_SURF": 0x00442008,
    "G_RM_RA_OPA_SURF2": 0x00112008,
    "G_RM_AA_XLU_SURF": 0x004041c8,
    "G_RM_AA_XLU_SURF2": 0x001041c8,
    "G_RM_AA_XLU_LINE": 0x00407048,
    "G_RM_AA_XLU_LINE2": 0x00107048,
    "G_RM_AA_DEC_LINE": 0x00407248,
    "G_RM_AA_DEC_LINE2": 0x00107248,
    "G_RM_AA_TEX_EDGE": 0x00443048,
    "G_RM_AA_TEX_EDGE2": 0x00113048,
    "G_RM_AA_SUB_SURF": 0x00442248,
    "G_RM_AA_SUB_SURF2": 0x00112248,
    "G_RM_AA_PCL_SURF": 0x0040004b,
    "G_RM_AA_PCL_SURF2": 0x0010004b,
    "G_RM_AA_OPA_TERR": 0x00402048,
    "G_RM_AA_OPA_TERR2": 0x00102048,
    "G_RM_AA_TEX_TERR": 0x00403048,
    "G_RM_AA_TEX_TERR2": 0x00103048,
    "G_RM_AA_SUB_TERR": 0x00402248,
    "G_RM_AA_SUB_TERR2": 0x00102248,
    "G_RM_ZB_OPA_SURF": 0x00442230,
    "G_RM_ZB_OPA_SURF2": 0x00112230,
    "G_RM_ZB_XLU_SURF": 0x00404a50,
    "G_RM_ZB_XLU_SURF2": 0x00104a50,
    "G_RM_ZB_OPA_DECAL": 0x00442e10,
    "G_RM_ZB_OPA_DECAL2": 0x00112e10,
    "G_RM_ZB_XLU_DECAL": 0x00404e50,
    "G_RM_ZB_XLU_DECAL2": 0x00104e50,
    "G_RM_ZB_CLD_SURF": 0x00404b50,
    "G_RM_ZB_CLD_SURF2": 0x00104b50,
    "G_RM_ZB_OVL_SURF": 0x00404f50,
    "G_RM_ZB_OVL_SURF2": 0x00104f50,
    "G_RM_ZB_PCL_SURF": 0x0c080233,
    "G_RM_ZB_PCL_SURF2": 0x03020233,
    "G_RM_OPA_SURF": 0x0c084000,
    "G_RM_OPA_SURF2": 0x03024000,
    "G_RM_XLU_SURF": 0x00404240,
    "G_RM_XLU_SURF2": 0x00104240,
    "G_RM_TEX_EDGE": 0x0c087008,
    "G_RM_TEX_EDGE2": 0x03027008,
    "G_RM_CLD_SURF": 0x00404340,
    "G_RM_CLD_SURF2": 0x00104340,
    "G_RM_PCL_SURF": 0x0c084203,
    "G_RM_PCL_SURF2": 0x03024203,
    "G_RM_ADD": 0x04484340,
    "G_RM_ADD2": 0x01124340,
    "G_RM_NOOP": 0x00000000,
    "G_RM_NOOP2": 0x00000000,
    "G_RM_VISCVG": 0x0c844040,
    "G_RM_VISCVG2": 0x03214040,
    "G_RM_OPA_CI": 0x0c080000,
    "G_RM_OPA_CI2": 0x03020000,
}
RM1 = {k: v for k, v in RENDERMODES.items() if not k.endswith("2")}
RM2 = {k: v for k, v in RENDERMODES.items() if k.endswith("2")}

# (shift, length) -> (G_MDSFT name, {value name: data})   (GBI1: data already shifted)
OTHERMODE_L = {
    0: ("G_MDSFT_ALPHACOMPARE", 2, {"G_AC_NONE": 0, "G_AC_THRESHOLD": 1, "G_AC_DITHER": 3}),
    2: ("G_MDSFT_ZSRCSEL", 1, {"G_ZS_PIXEL": 0, "G_ZS_PRIM": 4}),
    3: ("G_MDSFT_RENDERMODE", 29, {}),
}
OTHERMODE_H = {
    4: ("G_MDSFT_ALPHADITHER", 2, {"G_AD_PATTERN": 0, "G_AD_NOTPATTERN": 0x10, "G_AD_NOISE": 0x20, "G_AD_DISABLE": 0x30}),
    6: ("G_MDSFT_RGBDITHER", 2, {"G_CD_MAGICSQ": 0, "G_CD_BAYER": 0x40, "G_CD_NOISE": 0x80, "G_CD_DISABLE": 0xC0}),
    8: ("G_MDSFT_COMBKEY", 1, {"G_CK_NONE": 0, "G_CK_KEY": 0x100}),
    9: ("G_MDSFT_TEXTCONV", 3, {"G_TC_CONV": 0, "G_TC_FILTCONV": 0xA00, "G_TC_FILT": 0xC00}),
    12: ("G_MDSFT_TEXTFILT", 2, {"G_TF_POINT": 0, "G_TF_AVERAGE": 0x3000, "G_TF_BILERP": 0x2000}),
    14: ("G_MDSFT_TEXTLUT", 2, {"G_TT_NONE": 0, "G_TT_RGBA16": 0x8000, "G_TT_IA16": 0xC000}),
    16: ("G_MDSFT_TEXTLOD", 1, {"G_TL_TILE": 0, "G_TL_LOD": 0x10000}),
    17: ("G_MDSFT_TEXTDETAIL", 2, {"G_TD_CLAMP": 0, "G_TD_SHARPEN": 0x20000, "G_TD_DETAIL": 0x40000}),
    19: ("G_MDSFT_TEXTPERSP", 1, {"G_TP_NONE": 0, "G_TP_PERSP": 0x80000}),
    20: ("G_MDSFT_CYCLETYPE", 2, {"G_CYC_1CYCLE": 0, "G_CYC_2CYCLE": 0x100000,
                                  "G_CYC_COPY": 0x200000, "G_CYC_FILL": 0x300000}),
    22: ("G_MDSFT_COLORDITHER", 1, {"G_CD_DISABLE": 0, "G_CD_ENABLE": 0x400000}),
    23: ("G_MDSFT_PIPELINE", 1, {"G_PM_NPRIMITIVE": 0, "G_PM_1PRIMITIVE": 0x800000}),
}

# Colour-combiner mux names per slot (G_CCMUX_* / G_ACMUX_*).  "0" is encoded
# canonically as G_CCMUX_0 (31) truncated to the slot width, as gbi.h does.
_CC_BASE = ["COMBINED", "TEXEL0", "TEXEL1", "PRIMITIVE", "SHADE", "ENVIRONMENT"]
CC_A = _CC_BASE + ["1", "NOISE"]
CC_B = _CC_BASE + ["CENTER", "K4"]
CC_C = _CC_BASE + ["SCALE", "COMBINED_ALPHA", "TEXEL0_ALPHA", "TEXEL1_ALPHA", "PRIMITIVE_ALPHA",
                   "SHADE_ALPHA", "ENV_ALPHA", "LOD_FRACTION", "PRIM_LOD_FRAC", "K5"]
CC_D = _CC_BASE + ["1"]
AC_ABD = _CC_BASE + ["1"]
AC_C = ["LOD_FRACTION"] + _CC_BASE[1:] + ["PRIM_LOD_FRAC"]
# slot order follows gDPSetCombineLERP(a0,b0,c0,d0, Aa0,Ab0,Ac0,Ad0, a1,b1,c1,d1, Aa1,Ab1,Ac1,Ad1)
CC_SLOTS = [("a", CC_A, 4), ("b", CC_B, 4), ("c", CC_C, 5), ("d", CC_D, 3),
            ("Aa", AC_ABD, 3), ("Ab", AC_ABD, 3), ("Ac", AC_C, 3), ("Ad", AC_ABD, 3)]
CC_MACROS = {
    "G_CC_PRIMITIVE": "0,0,0,PRIMITIVE,0,0,0,PRIMITIVE",
    "G_CC_SHADE": "0,0,0,SHADE,0,0,0,SHADE",
    "G_CC_MODULATEI": "TEXEL0,0,SHADE,0,0,0,0,SHADE",
    "G_CC_MODULATEIA": "TEXEL0,0,SHADE,0,TEXEL0,0,SHADE,0",
    "G_CC_MODULATEIDECALA": "TEXEL0,0,SHADE,0,0,0,0,TEXEL0",
    "G_CC_MODULATEI_PRIM": "TEXEL0,0,PRIMITIVE,0,0,0,0,PRIMITIVE",
    "G_CC_MODULATEIA_PRIM": "TEXEL0,0,PRIMITIVE,0,TEXEL0,0,PRIMITIVE,0",
    "G_CC_MODULATEIDECALA_PRIM": "TEXEL0,0,PRIMITIVE,0,0,0,0,TEXEL0",
    "G_CC_DECALRGB": "0,0,0,TEXEL0,0,0,0,SHADE",
    "G_CC_DECALRGBA": "0,0,0,TEXEL0,0,0,0,TEXEL0",
    "G_CC_BLENDI": "ENVIRONMENT,SHADE,TEXEL0,SHADE,0,0,0,SHADE",
    "G_CC_BLENDIA": "ENVIRONMENT,SHADE,TEXEL0,SHADE,TEXEL0,0,SHADE,0",
    "G_CC_BLENDIDECALA": "ENVIRONMENT,SHADE,TEXEL0,SHADE,0,0,0,TEXEL0",
    "G_CC_BLENDRGBA": "TEXEL0,SHADE,TEXEL0_ALPHA,SHADE,0,0,0,SHADE",
    "G_CC_BLENDRGBDECALA": "TEXEL0,SHADE,TEXEL0_ALPHA,SHADE,0,0,0,TEXEL0",
    "G_CC_ADDRGB": "1,0,TEXEL0,SHADE,0,0,0,SHADE",
    "G_CC_ADDRGBDECALA": "1,0,TEXEL0,SHADE,0,0,0,TEXEL0",
    "G_CC_REFLECTRGB": "ENVIRONMENT,0,TEXEL0,SHADE,0,0,0,SHADE",
    "G_CC_REFLECTRGBDECALA": "ENVIRONMENT,0,TEXEL0,SHADE,0,0,0,TEXEL0",
    "G_CC_HILITERGB": "PRIMITIVE,SHADE,TEXEL0,SHADE,0,0,0,SHADE",
    "G_CC_HILITERGBA": "PRIMITIVE,SHADE,TEXEL0,SHADE,PRIMITIVE,SHADE,TEXEL0,SHADE",
    "G_CC_HILITERGBDECALA": "PRIMITIVE,SHADE,TEXEL0,SHADE,0,0,0,TEXEL0",
    "G_CC_SHADEDECALA": "0,0,0,SHADE,0,0,0,TEXEL0",
    "G_CC_BLENDPE": "PRIMITIVE,ENVIRONMENT,TEXEL0,ENVIRONMENT,TEXEL0,0,SHADE,0",
    "G_CC_BLENDPEDECALA": "PRIMITIVE,ENVIRONMENT,TEXEL0,ENVIRONMENT,0,0,0,TEXEL0",
    "G_CC_TEMPLERP": "TEXEL1,TEXEL0,PRIM_LOD_FRAC,TEXEL0,TEXEL1,TEXEL0,PRIM_LOD_FRAC,TEXEL0",
    "G_CC_TRILERP": "TEXEL1,TEXEL0,LOD_FRACTION,TEXEL0,TEXEL1,TEXEL0,LOD_FRACTION,TEXEL0",
    "G_CC_INTERFERENCE": "TEXEL0,0,TEXEL1,0,TEXEL0,0,TEXEL1,0",
    "G_CC_1CYUV2RGB": "TEXEL0,K4,K5,TEXEL0,0,0,0,SHADE",
    "G_CC_YUV2RGB": "TEXEL1,K4,K5,TEXEL1,0,0,0,0",
    "G_CC_PASS2": "0,0,0,COMBINED,0,0,0,COMBINED",
    "G_CC_MODULATEI2": "COMBINED,0,SHADE,0,0,0,0,SHADE",
    "G_CC_MODULATEIA2": "COMBINED,0,SHADE,0,COMBINED,0,SHADE,0",
    "G_CC_MODULATEI_PRIM2": "COMBINED,0,PRIMITIVE,0,0,0,0,PRIMITIVE",
    "G_CC_MODULATEIA_PRIM2": "COMBINED,0,PRIMITIVE,0,COMBINED,0,PRIMITIVE,0",
    "G_CC_DECALRGB2": "0,0,0,COMBINED,0,0,0,SHADE",
    "G_CC_DECALRGBA2": "COMBINED,SHADE,COMBINED_ALPHA,SHADE,0,0,0,SHADE",
    "G_CC_BLENDI2": "ENVIRONMENT,SHADE,COMBINED,SHADE,0,0,0,SHADE",
    "G_CC_BLENDIA2": "ENVIRONMENT,SHADE,COMBINED,SHADE,COMBINED,0,SHADE,0",
    "G_CC_CHROMA_KEY2": "TEXEL0,CENTER,SCALE,0,0,0,0,0",
    "G_CC_HILITERGB2": "ENVIRONMENT,COMBINED,TEXEL0,COMBINED,0,0,0,SHADE",
    "G_CC_HILITERGBA2": "ENVIRONMENT,COMBINED,TEXEL0,COMBINED,ENVIRONMENT,COMBINED,TEXEL0,COMBINED",
    "G_CC_HILITERGBDECALA2": "ENVIRONMENT,COMBINED,TEXEL0,COMBINED,0,0,0,TEXEL0",
    "G_CC_HILITERGBPASSA2": "ENVIRONMENT,COMBINED,TEXEL0,COMBINED,0,0,0,COMBINED",
}
CC_BY_TUPLE = {}
for _k, _v in CC_MACROS.items():
    CC_BY_TUPLE.setdefault(tuple(_v.split(",")), _k)
TX_CM = {0: "G_TX_WRAP", 1: "G_TX_MIRROR", 2: "G_TX_CLAMP", 3: "G_TX_MIRROR|G_TX_CLAMP"}
TX_TILE = {0: "G_TX_RENDERTILE", 7: "G_TX_LOADTILE"}


def _mux_name(table, width, v):
    zero = 31 & ((1 << width) - 1)
    if v == zero:
        return "0"
    if v < len(table) and table[v] != "0":
        return table[v]
    return v  # non-canonical encoding: kept as raw int


def _mux_code(table, width, v):
    if isinstance(v, int):
        return v
    if v == "0":
        return 31 & ((1 << width) - 1)
    return table.index(v)


def _cycle_names(raw: dict, n: int) -> list:
    return [_mux_name(t, w, raw[f"{s}{n}"]) for s, t, w in CC_SLOTS]


def symbolize(cmd: dict) -> dict:
    """Replace numeric fields with gbi.h names where a name exists (exactly reversible)."""
    op = cmd["op"]
    out = dict(cmd)
    if op == "G_SETCOMBINE":
        for n in (0, 1):
            names = _cycle_names(cmd, n)
            for s, _t, _w in CC_SLOTS:
                del out[f"{s}{n}"]
            macro = CC_BY_TUPLE.get(tuple(names)) if all(isinstance(x, str) for x in names) else None
            out[f"cycle{n + 1}"] = macro if macro else names
    elif op in ("G_SETOTHERMODE_L", "G_SETOTHERMODE_H"):
        table = OTHERMODE_L if op == "G_SETOTHERMODE_L" else OTHERMODE_H
        shift, length, data = cmd["shift"], cmd["length"], int(cmd["data"], 16)
        ent = table.get(shift)
        if ent and ent[1] == length:
            mdname, _ln, vals = ent
            val = None
            if mdname == "G_MDSFT_RENDERMODE":
                val = _rm_names(data)
            else:
                val = next((k for k, v in vals.items() if v == data), None)
            if val is not None:
                for k in ("shift", "length", "data"):
                    del out[k]
                out["mode"] = mdname
                out["value"] = val
    elif op == "G_SETTILE":
        for k in ("cmt", "cms"):
            out[k] = TX_CM[cmd[k]]
        if cmd["tile"] in TX_TILE:
            out["tile"] = TX_TILE[cmd["tile"]]
    elif op == "G_TEXTURE":
        out["on"] = {0: "G_OFF", 1: "G_ON"}.get(cmd["on"], cmd["on"])
        if cmd["tile"] in TX_TILE:
            out["tile"] = TX_TILE[cmd["tile"]]
        out["s"] = int(cmd["s"], 16)
        out["t"] = int(cmd["t"], 16)
    elif op in ("G_SETTILESIZE", "G_LOADBLOCK", "G_LOADTLUT", "G_LOADTILE"):
        if cmd["tile"] in TX_TILE:
            out["tile"] = TX_TILE[cmd["tile"]]
    return out


def _rm_names(data: int):
    for n1, v1 in RM1.items():
        if v1 & ~data:
            continue
        for n2, v2 in RM2.items():
            if v1 | v2 == data:
                return [n1, n2]
    return None


def desymbolize(cmd: dict) -> dict:
    op = cmd["op"]
    out = dict(cmd)
    inv_tile = {v: k for k, v in TX_TILE.items()}
    if op == "G_SETCOMBINE" and "cycle1" in cmd:
        for n in (0, 1):
            c = out.pop(f"cycle{n + 1}")
            names = CC_MACROS[c].split(",") if isinstance(c, str) else c
            for (s, t, w), v in zip(CC_SLOTS, names):
                out[f"{s}{n}"] = _mux_code(t, w, v)
    elif op in ("G_SETOTHERMODE_L", "G_SETOTHERMODE_H") and "mode" in cmd:
        table = OTHERMODE_L if op == "G_SETOTHERMODE_L" else OTHERMODE_H
        shift = next(k for k, e in table.items() if e[0] == cmd["mode"])
        _md, length, vals = table[shift]
        v = cmd["value"]
        data = (RENDERMODES[v[0]] | RENDERMODES[v[1]]) if isinstance(v, list) else vals[v]
        for k in ("mode", "value"):
            out.pop(k)
        out.update(shift=shift, length=length, data=data)
    if isinstance(out.get("tile"), str):
        out["tile"] = inv_tile[out["tile"]]
    if op == "G_SETTILE":
        inv = {v: k for k, v in TX_CM.items()}
        for k in ("cmt", "cms"):
            if isinstance(out[k], str):
                out[k] = inv[out[k]]
    if op == "G_TEXTURE" and isinstance(out.get("on"), str):
        out["on"] = {"G_OFF": 0, "G_ON": 1}[out["on"]]
    return out


def _addr_str(v: int) -> str:
    return f"seg{v >> 24:02x}+0x{v & 0xFFFFFF:06x}"


def _addr_parse(s) -> int:
    if isinstance(s, int):
        return s
    seg, off = s.split("+")
    return (int(seg[3:], 16) << 24) | int(off, 16)


def _covered_mask(fields) -> int:
    m = 0
    for _, lo, w, _k in fields:
        m |= ((1 << w) - 1) << lo
    return m


def decode_command(raw: bytes, symbolic: bool = True) -> dict:
    out = decode_command_raw(raw)
    if symbolic and not out["op"].startswith("0x"):
        sym = symbolize(out)
        if encode_command_raw(desymbolize(sym)) == raw:
            return sym
    return out


def decode_command_raw(raw: bytes) -> dict:
    word = int.from_bytes(raw, "big")
    op = raw[0]
    if op not in SPECS:
        return {"op": f"0x{op:02X}", "w0": f"{word >> 32:08x}", "w1": f"{word & 0xFFFFFFFF:08x}"}
    name, fields = SPECS[op]
    out: dict = {"op": name}
    for fname, lo, w, kind in fields:
        v = (word >> lo) & ((1 << w) - 1)
        if kind == "x2":
            if v & 1:  # odd: keep literal doubled value, still exact
                out[fname + "_raw"] = v
                continue
            v //= 2
        elif kind == "addr":
            v = _addr_str(v)
        elif kind == "hex":
            v = f"0x{v:0{(w + 3) // 4}x}"
        elif kind == "fmt":
            v = FMTS[v]
        elif kind == "siz":
            v = SIZS[v]
        elif kind == "geom":
            flags = [n for n, b in GEOM if v & b]
            if v & ~GEOM_MASK:
                flags.append(f"0x{v & ~GEOM_MASK:x}")
            v = flags
        out[fname] = v
    pad = word & ~(_covered_mask(fields) | (0xFF << 56)) & ((1 << 64) - 1)
    if pad >> 32:
        out["pad_w0"] = f"0x{pad >> 32:08x}"
    if pad & 0xFFFFFFFF:
        out["pad_w1"] = f"0x{pad & 0xFFFFFFFF:08x}"
    return out


def encode_command(cmd: dict) -> bytes:
    if cmd["op"].startswith("0x"):
        return encode_command_raw(cmd)
    return encode_command_raw(desymbolize(cmd))


def encode_command_raw(cmd: dict) -> bytes:
    opname = cmd["op"]
    if opname.startswith("0x"):
        return struct.pack(">II", int(cmd["w0"], 16), int(cmd["w1"], 16))
    op = NAME_TO_OP[opname]
    _, fields = SPECS[op]
    word = op << 56
    for fname, lo, w, kind in fields:
        if kind == "x2" and fname + "_raw" in cmd:
            v = cmd[fname + "_raw"]
        else:
            v = cmd.get(fname, 0)
            if kind == "x2":
                v *= 2
            elif kind == "addr":
                v = _addr_parse(v)
            elif kind == "hex":
                v = int(v, 16) if isinstance(v, str) else v
            elif kind == "fmt":
                v = FMTS.index(v) if isinstance(v, str) else v
            elif kind == "siz":
                v = SIZS.index(v) if isinstance(v, str) else v
            elif kind == "geom":
                acc = 0
                for f in v:
                    acc |= dict(GEOM)[f] if f in dict(GEOM) else int(f, 16)
                v = acc
        if not 0 <= v < (1 << w):
            raise ValueError(f"{opname}.{fname}={v} does not fit {w} bits")
        word |= v << lo
    word |= int(cmd.get("pad_w0", "0"), 16) << 32
    word |= int(cmd.get("pad_w1", "0"), 16)
    return word.to_bytes(8, "big")


def decode_list(data: bytes) -> list[dict]:
    if len(data) % 8:
        raise ValueError("display list length must be a multiple of 8")
    return [decode_command(data[i:i + 8]) for i in range(0, len(data), 8)]


def encode_list(cmds: list[dict]) -> bytes:
    return b"".join(encode_command(c) for c in cmds)


def dl_region(record: bytes) -> tuple[int, int]:
    """TNMF display list lives in [u32@0x08, u32@0x0C) (see relocate_block.c)."""
    start, end = struct.unpack_from(">II", record, 8)
    return start, end


def decode_record(record: bytes) -> dict:
    start, end = dl_region(record)
    return {"format": JSON_FORMAT, "dl_offset": start, "commands": decode_list(record[start:end])}


def _manifest_records(manifest: Path):
    m = json.loads(manifest.read_text())
    root = manifest.parent
    for e in m["entries"]:
        if e["kind"] == "tnmf_model":
            yield e["path"], (root / e["path"]).read_bytes()


def verify_all(manifest: Path) -> int:
    ok = total = 0
    stats = collections.Counter()
    unknown = padded = odd = rawleft = 0
    sym = collections.Counter()
    for path, rec in _manifest_records(manifest):
        total += 1
        s, e = dl_region(rec)
        cmds = decode_list(rec[s:e])
        js = json.loads(json.dumps(cmds))
        good = encode_list(js) == rec[s:e] and cmds[-1]["op"] == "G_ENDDL" \
            and sum(c["op"] == "G_ENDDL" for c in cmds) == 1
        ok += good
        if not good:
            print("FAIL", path)
        for c in cmds:
            stats[c["op"]] += 1
            unknown += c["op"].startswith("0x")
            padded += "pad_w0" in c or "pad_w1" in c
            odd += any(k.endswith("_raw") for k in c)
            if c["op"] in ("G_SETOTHERMODE_L", "G_SETOTHERMODE_H"):
                key = (c["op"], c.get("mode"), json.dumps(c.get("value", c.get("data"))))
                sym[key] += 1
                rawleft += "mode" not in c
            elif c["op"] == "G_SETCOMBINE":
                key = (c["op"], json.dumps(c["cycle1"]), json.dumps(c["cycle2"]))
                sym[key] += 1
                rawleft += sum(isinstance(x, int) for cy in (c["cycle1"], c["cycle2"])
                               if isinstance(cy, list) for x in cy)
            elif c["op"] in ("G_SETTILE", "G_TEXTURE"):
                sym[(c["op"], "tile", str(c["tile"]))] += 1
                if c["op"] == "G_TEXTURE":
                    sym[(c["op"], c["on"], f"s={c['s']:#x} t={c['t']:#x} level={c['level']}")] += 1
                else:
                    sym[(c["op"], "cms/cmt", f"{c['cms']}/{c['cmt']}")] += 1
    print(f"{ok}/{total} display lists byte-exact (single trailing G_ENDDL)")
    print(f"commands={sum(stats.values())} unknown={unknown} nonzero_pad={padded} odd_index={odd}")
    for k, v in stats.most_common():
        print(f"  {k:22s} {v}")
    print(f"symbolic values (raw numeric fallbacks remaining: {rawleft}):")
    for k, v in sorted(sym.items()):
        print(f"  {v:5d}  {' '.join(str(x) for x in k)}")
    return 0 if ok == total else 1


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("record", nargs="?")
    ap.add_argument("--verify-all", nargs="?", const="build/us/extracted_records/manifest.json")
    a = ap.parse_args(argv)
    if a.verify_all:
        return verify_all(Path(a.verify_all))
    if not a.record:
        ap.error("record or --verify-all required")
    json.dump(decode_record(Path(a.record).read_bytes()), sys.stdout, indent=1)
    print()
    return 0


if __name__ == "__main__":
    sys.exit(main())
