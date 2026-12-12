"""Lane G9: segment-content codecs for archive-4 graphics_auxiliary #43/#44 (UI display scripts)
and #45/#46 (playbook tables / play scripts).

UI script grammar is taken directly from the resident interpreters:
  src/code/ui_resource_render.c   (draw pass, opcode switch on c & 0x1F)
  src/code/ui_layout_render.c     (counting pass, same byte consumption)
  src/code/ui_text_block_render.c (text op, c & 0x80)
  src/code/stream_word24_read.c   (RGB24 color reads; func_8001C444 mask 0x40, C494/C4E4/C534 mask 0x20)
  src/code/stream_short_offset_read.c (s16 LE coordinate reads, func_8001C670 = x, func_8001CA44 = y)
  src/code/layout_coordinates_build.c (bit 0x10: 4 explicit corners, else 2-point rect)

CLI: python3 tools/gfxaux_research/a4_segments.py verify <archive_04 dir>
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

# primitive kind (c & 0x1F) -> number of RGB colors (before skip masks)
_NCOL = {}
for _k in (0, 5, 16, 21):
    _NCOL[_k] = 1
for _k in (1, 2, 3, 4, 6, 7, 8, 9, 17, 18, 19, 20, 22, 23, 24, 25):
    _NCOL[_k] = 2
for _k in (10, 11, 12, 13, 26, 27, 28, 29):
    _NCOL[_k] = 4
SHADE = {0: "flat", 5: "flat_dim", 1: "grad_v", 2: "grad_h", 3: "grad_c3", 4: "grad_v_rev",
         6: "grad_v_opaque", 9: "grad_v_opaque", 7: "grad_h_opaque", 8: "grad_h_opaque",
         13: "corners4", 10: "corners4_dim", 11: "corners4_v", 12: "corners4_mix"}
TEXT_SRC = {0: "inline", 4: "global_table", 8: "resource_table"}
ALIGN = {0: "left", 1: "center", 2: "right", 3: "left3"}


def _s16(d, p):
    return struct.unpack_from("<h", d, p)[0]


def ui_decode(seg: bytes) -> dict:
    hdr = list(seg[:4])
    p, ops = 4, []
    while seg[p] != 0xFF:
        c = seg[p]
        p += 1
        if c & 0x80:
            op = {"op": "text", "align": (c >> 5) & 3, "src": TEXT_SRC[c & 0xC], "font": c & 3}
            if c & 0x10:
                op["color"] = seg[p]
                p += 1
            op["x"], op["y"] = _s16(seg, p), _s16(seg, p + 2)
            p += 4
            if c & 0xC == 0:
                n = seg[p]
                op["text"] = seg[p + 1:p + 1 + n].decode("latin-1")
                p += 1 + n
            elif c & 0xC in (4, 8):
                op["index"] = seg[p]
                p += 1
            else:
                raise ValueError("text src 0xC never terminates in interpreter")
            ops.append(op)
            continue
        k = c & 0x1F
        if k in (15, 30):
            op = {"op": "model" if k == 15 else "model_slot", "flags": c & 0x60}
            op["x"], op["y"] = _s16(seg, p), _s16(seg, p + 2)
            op["model"] = seg[p + 4]
            p += 5
            if k == 30:  # func_8001C670 -> height field, func_8001CA44 -> width field
                op["h"], op["w"] = _s16(seg, p), _s16(seg, p + 2)
                p += 4
            ops.append(op)
            continue
        if k not in _NCOL:
            raise ValueError(f"unknown prim kind {k} at {p-1}")
        op = {"op": "quad" if c & 0x10 else "rect", "shade": k & 0xF, "flags": c & 0x60}
        cols = []
        for i in range(_NCOL[k]):
            if (i == 0 and c & 0x40) or (i > 0 and c & 0x20):
                continue
            cols.append(seg[p:p + 3].hex())
            p += 3
        op["colors"] = cols
        npt = 4 if c & 0x10 else 2
        op["points"] = [[_s16(seg, p + 4 * j), _s16(seg, p + 4 * j + 2)] for j in range(npt)]
        p += 4 * npt
        ops.append(op)
    return {"header": hdr, "ops": ops, "trailer": seg[p + 1:].hex()}


def ui_encode(obj: dict) -> bytes:
    out = bytearray(obj["header"])
    inv_src = {v: k for k, v in TEXT_SRC.items()}
    for op in obj["ops"]:
        t = op["op"]
        if t == "text":
            c = 0x80 | op["align"] << 5 | inv_src[op["src"]] | op["font"] | (0x10 if "color" in op else 0)
            out.append(c)
            if "color" in op:
                out.append(op["color"])
            out += struct.pack("<hh", op["x"], op["y"])
            if op["src"] == "inline":
                b = op["text"].encode("latin-1")
                out.append(len(b))
                out += b
            else:
                out.append(op["index"])
        elif t in ("model", "model_slot"):
            out.append((15 if t == "model" else 30) | op["flags"])
            out += struct.pack("<hhB", op["x"], op["y"], op["model"])
            if t == "model_slot":
                out += struct.pack("<hh", op["h"], op["w"])
        else:
            c = op["shade"] | (0x10 if t == "quad" else 0) | op["flags"]
            out.append(c)
            for col in op["colors"]:
                out += bytes.fromhex(col)
            for x, y in op["points"]:
                out += struct.pack("<hh", x, y)
    out.append(0xFF)
    out += bytes.fromhex(obj["trailer"])
    return bytes(out)


def ui_counts(obj: dict) -> list[int]:
    """Mirror ui_layout_render's counters n0..n4,total (n0 2-color grad, n1 opaque/4-color, n2 flat, n3 models, n4 text)."""
    n = [0] * 6
    for op in obj["ops"]:
        n[5] += 1
        if op["op"] == "text":
            n[4] += 1
        elif op["op"].startswith("model"):
            n[3] += 1
        else:
            s = op["shade"]
            n[2 if s in (0, 5) else 0 if s in (1, 2, 3, 4) else 1] += 1
    return n


def split_offset_size(d: bytes):
    n = struct.unpack_from(">I", d, 0)[0] // 8
    return [struct.unpack_from(">II", d, 8 * i) for i in range(n)]


# ------------------------------------------------ #45 playbook AI (overlay4 func_800DF0C4 VM)
# operand (overlay4 0x800DDC20, takes u8**): b&0x80 -> variable D_800885A8[b&0x7F] (1 byte);
#   else 2-byte BE immediate, 14-bit value, bit 0x4000 sign-extends.
def _opnd(d, p):
    b = d[p]
    if b & 0x80:
        return {"var": b & 0x7F}, p + 1
    v = (b << 8 | d[p + 1]) & 0x7FFF
    return {"imm": v - 0x8000 if v & 0x4000 else v}, p + 2


def _opnd_enc(o) -> bytes:
    if "var" in o:
        return bytes([0x80 | o["var"]])
    v = o["imm"] & 0x7FFF
    return bytes([v >> 8, v & 0xFF])


def ai_decode(seg: bytes) -> list:
    p, ops = 0, []
    while p < len(seg):
        op = seg[p]
        hi, n = op & 0xF0, op & 0xF
        p += 1
        if hi == 0x00:
            ops.append({"op": "end", "n": n})
        elif hi == 0x10:
            skip = seg[p] << 8 | seg[p + 1]
            p += 2
            conds = []
            for _ in range(n):
                a, p = _opnd(seg, p)
                cmp = seg[p]
                b, p = _opnd(seg, p + 1)
                conds.append([a, cmp, b])
            ops.append({"op": "if_all", "skip": skip, "conds": conds})
        elif hi == 0x20:
            a, p = _opnd(seg, p)
            o1, o2 = seg[p] << 8 | seg[p + 1], seg[p + 2] << 8 | seg[p + 3]
            p += 4
            ops.append({"op": "switch", "ncases": n, "value": a, "end": o1, "default": o2})
        elif hi == 0x30:
            ops.append({"op": "result", "value": n})
        elif hi == 0x40:
            ops.append({"op": "return_u8", "n": n, "value": seg[p]})
            p += 1
        elif hi == 0x50:
            ops.append({"op": "return_u16", "n": n, "value": seg[p] | seg[p + 1] << 8})
            p += 2
        elif hi == 0x60:
            a, p = _opnd(seg, p)
            ops.append({"op": "case", "n": n, "value": a, "next": seg[p] << 8 | seg[p + 1]})
            p += 2
        else:
            raise ValueError(f"ai op {op:#x} unhandled at {p-1}")
    return ops


def ai_encode(ops: list) -> bytes:
    out = bytearray()
    for o in ops:
        t = o["op"]
        if t == "end":
            out.append(o["n"])
        elif t == "if_all":
            out.append(0x10 | len(o["conds"]))
            out += struct.pack(">H", o["skip"])
            for a, cmp, b in o["conds"]:
                out += _opnd_enc(a) + bytes([cmp]) + _opnd_enc(b)
        elif t == "switch":
            out.append(0x20 | o["ncases"])
            out += _opnd_enc(o["value"]) + struct.pack(">HH", o["end"], o["default"])
        elif t == "result":
            out.append(0x30 | o["value"])
        elif t == "return_u8":
            out += bytes([0x40 | o["n"], o["value"]])
        elif t == "return_u16":
            out += bytes([0x50 | o["n"]]) + struct.pack("<H", o["value"])
        elif t == "case":
            out.append(0x60 | o["n"])
            out += _opnd_enc(o["value"]) + struct.pack(">H", o["next"])
    return bytes(out)


def ai_tables_decode(seg2: bytes) -> dict:
    """#45 segs 2/3 (func_800DF5B0): LE u32 count, count LE u32 offsets to entries;
    entry: 4 bytes, u8 nkeys, nkeys key bytes, nkeys BE u16 offsets (relative to key-list end), then
    default list; each list = u8 n, n bytes, n BE s16 play ids."""
    return {"count": struct.unpack_from("<I", seg2, 0)[0]}


# ------------------------------------------------ #46 play scripts (round4 Q46a/Q46b)
# Interpreters: src/code/audio_voice_update.c:64-113 (ops -> overlay4 func_800E1B00),
# src/code/audio_voice_process.c, overlay4 func_800E3658.c (misnamed "audio_*"; they
# walk D_80082DBC[team].unk_00 = D_800895DC[id+1] stored by func_8009709C/func_800967DC).
# Header 6 bytes; hdr[0] bit7 = variable-length ops, hdr[0]&0x1F = formation/play kind
# (func_800960B0.c:97, func_80092E60.c:153).  Body: one op list per player; op byte
# c: opcode c&0x7F followed by D_80072C1C[c&0x7F] operand bytes (fixed mode: 3);
# c&0x80 terminates the player's list.  Operand meanings (func_800E1B00) untraced.
PLAY_OPERAND_COUNT = (
    0, 1, 3, 3, 3, 1, 0, 0, 0, 0, 3, 2, 0, 0, 1, 0, 3, 0, 0, 0, 3, 0, 2, 0, 1, 3, 0, 3, 0, 1,
    1, 1, 0, 0, 0, 1, 3, 1, 2, 0, 2, 0, 1, 3, 3, 3, 1, 3, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0)  # u8 D_80072C1C[60], src/data/resident/data.c (resident image +0x7281C)


# High-confidence handler names (round4 R1): executor at 0x800E47C4 dispatches via
# D_80072780 (data.c:3362) start/update handlers; operands are lbu at actor+0x65..0x67.
# dir7: byte<<5 = 12-bit angle (mirrored 128-x by audio_record_remap.c);
# dist: byte<<18 world units.  Ops 02/03/14/18/1D/1E/1F/23/25/26/2B/2D/2E/32 stay numeric with raw operand bytes
# whose widths (but not meanings) are consumer-proven.
PLAY_NAMED_OPS = {
    0x01: ("wait", ("ticks_div4",)),                               # 0x800E2484
    0x04: ("play_anim", ("anim_hi", "anim_lo", "face_dir7")),      # 0x800E2A70 (FF = keep)
    0x0A: ("move_polar", ("dist", "dir7", None)),                  # 0x800CE508
    0x10: ("move_polar_alt", ("dist", "dir7", None)),              # 0x800D0158
    0x16: ("move_polar_abs", ("dist", "dir7")),                    # 0x800D72AC (not mirrored)
    # Lane 11: further start handlers from D_80072780 (+0x18A0 = overlay4 source file).
    0x05: ("turn_dir", ("dir8",)),              # 0x800E2D0C: +0x65<<4 angle, bits7-5 = octant
    0x0B: ("handoff_to", ("player_idx", "chance")),  # 0x800CEA34: D_80085040[team][a]; skip if b<=rand
    0x0E: ("face_teammate", ("player_idx",)),   # 0x800CF674: faces D_80085040[team].players[a]
    0x19: ("man_cover", ("target_slot", "arg1", "param")),  # 0x800D77E4: D_800884A3[a]; +0x94 = c
    0x1B: ("zone_drop", ("zone0", "zone1", "zone2")),  # 0x800D03DC: mirrored 7-x by remap
    0x24: ("move_polar_mode", ("dist", "dir7", "mode")),  # 0x800D8538
    0x28: ("stance_select", ("variant", "flag")),  # 0x800D306C: a -> anim 0x1A/0x2A; b==0 flag
    0x2A: ("special_state", ("state",)),        # 0x800D33F4: switch on a in {0,1,3}
    0x2C: ("route_receiver", ("receiver", "route", "arg2")),  # 0x800DA3D0 (helper 0x800DC9F4)
    0x2F: ("zone_drop_alt", ("zone0", "zone1", "zone2")),  # 0x800D01E0: 0x1B + D_80087B60=0x2E0003
    # Lane 27 (source files = handler + 0x18A0; linked overlay4.bin base 0x800C5F48 for raw).
    0x02: ("move_to", ("y_hi", "y_lo", "x_s8")),  # 0x800E24FC: y=(a<<8|b)<<16 clamp +-0x3B00000; x=s8(c)<<18
    0x03: ("move_to_alt", ("y_hi", "y_lo", "x_s8")),  # 0x800E2734: same start as 0x02, update 0x800E2824
    0x14: ("spin", ("step_octants", "turns", "interval")),  # 0x800D196C: +0x9C=b; upd 0x800D1A18 +0x94+=a&7, reload c
    0x18: ("hold_facing", ("angle",)),          # 0x800D1C68: upd 0x800D1CD4 func_800C0018(a*0x10)
    0x1D: ("orbit", ("radius", "angle", "arg2")),  # 0x800CE804: +0x98=(a<<18)+0x100000, +0x9C=b<<5; c unread
    0x1E: ("delay_mode", ("mode",)),            # 0x800D8B18: a==0xB -> +0x8C=rand(30) else 4
    0x1F: ("face_angle", ("angle",)),           # 0x800D8E1C: upd 0x800D8E90 func_800C0018(a<<4)
    0x23: ("kick_cover", ("side",)),            # 0x800D9D58: upd 0x800D9DD0 a==0 centre, a==0xFF x=-x
    0x26: ("bias_hold", ("bias_index", "hold")),  # 0x800D2BF4: +0x94=10-D_80069FB8[a]; +0x8C=b
    0x2B: ("lane_block", ("arg0", "lateral_span", "arg2")),  # 0x800DA180: upd->0x800DC72C D_80069DB8[b+13] x-span
    0x2D: ("pick_block", ("arg0", "preferred", "side")),  # 0x800DA624: upd->0x800DCDA4 D_80085040[off][b]; c==0 right of ball
    0x2E: ("timed_hold", ("duration_div4", "arg1", "arg2")),  # 0x800DAC50: upd 0x800DAC70 a*4 < +0x8C
    0x32: ("cut_side", ("side",)),              # 0x800D3618: a==0 auto pick 1/2 via D_80085112; 1->anim 9, 2->anim 10
}
_PLAY_NAME_ID = {v[0]: k for k, v in PLAY_NAMED_OPS.items()}


def _play_op_dec(op: int, args: list) -> dict:
    if op in PLAY_NAMED_OPS:
        name, fields = PLAY_NAMED_OPS[op]
        if len(args) == len(fields) and all(a == 0 for f, a in zip(fields, args) if f is None):
            return {"op": name, **{f: a for f, a in zip(fields, args) if f}}
    return {"op": op, "args": args}


def _play_op_enc(o: dict) -> tuple[int, list]:
    if isinstance(o["op"], str):
        op = _PLAY_NAME_ID[o["op"]]
        return op, [0 if f is None else o[f] for f in PLAY_NAMED_OPS[op][1]]
    if o["op"] in PLAY_NAMED_OPS and len(o["args"]) == len(PLAY_NAMED_OPS[o["op"]][1]) and all(
            a == 0 for f, a in zip(PLAY_NAMED_OPS[o["op"]][1], o["args"]) if f is None):
        raise ValueError(f"op {o['op']:#x} must use its named form")
    return o["op"], list(o["args"])


# Header bytes 1-5 (lane 12 audit): no consumer reads them -- every walker starts at
# script+6 (audio_voice_update.c:91, audio_voice_process.c:19, func_800E3658.c:23) and
# the other readers only test hdr[0] (&0x1F kind, &0x60 mode: func_800960B0.c:97,
# func_80092E60.c:153, func_800E0178.c:79).  Observed shape (data only, unnamed):
# mode 1 (73 scripts): 5 x (hi nibble w, lo nibble player-list index), lo = permutation
# of 1..5 in 72/73; w == 0 mostly for players whose list ends in op 17 (not exact: 3
# exceptions), so w is not derivable.  Mode 2 (39): byte1 = player index 1..9 (hi 0),
# bytes 2-5 zero.  Modes 0/3 (73): all zero.  Nothing is a count/offset/size of the
# body, so the 5 bytes stay stored verbatim (unread residue).  Body counts, list
# terminators (c&0x80) and segment offsets are already derived by the encoders.
PLAY_PLAYERS = 11  # callers loop i < D_8008B672/2 players; every retail script has 11


def play_decode(seg: bytes) -> dict:
    var = bool(seg[0] & 0x80)
    p, players = 6, []
    while p < len(seg):
        ops = []
        while True:
            c = seg[p]
            if var and (c & 0x7F) >= len(PLAY_OPERAND_COUNT):
                raise ValueError(f"play op {c & 0x7F:#x} outside D_80072C1C")
            n = PLAY_OPERAND_COUNT[c & 0x7F] if var else 3
            if p + 1 + n > len(seg):
                raise ValueError(f"play op overrun at {p}")
            ops.append(_play_op_dec(c & 0x7F, list(seg[p + 1:p + 1 + n])))
            p += 1 + n
            if c & 0x80:
                break
        players.append(ops)
    if len(seg) < 6 or len(players) != PLAY_PLAYERS:
        raise ValueError("play script must hold 11 player lists")
    return {"kind": seg[0] & 0x1F, "variable_length": var, "header_flags": (seg[0] >> 5) & 3,
            "header": list(seg[1:6]), "players": players}


def play_encode(o: dict) -> bytes:
    if len(o["players"]) != PLAY_PLAYERS or len(o["header"]) != 5:
        raise ValueError("play script needs 5 header bytes and 11 player lists")
    if not (0 <= o["kind"] < 32 and 0 <= o["header_flags"] < 4):
        raise ValueError("header kind/flags out of range")
    out = bytearray([(0x80 if o["variable_length"] else 0) | (o["header_flags"] << 5) | o["kind"]]
                    + o["header"])
    for ops in o["players"]:
        if not ops:
            raise ValueError("empty player list")
        for i, raw in enumerate(ops):
            code, args = _play_op_enc(raw)
            if not 0 <= code < len(PLAY_OPERAND_COUNT):
                raise ValueError(f"play op {code} outside D_80072C1C")
            n = PLAY_OPERAND_COUNT[code] if o["variable_length"] else 3
            if len(args) != n or any(not 0 <= a < 256 for a in args):
                raise ValueError(f"op {code:#x} takes {n} operand bytes")
            out.append(code | (0x80 if i == len(ops) - 1 else 0))
            out += bytes(args)
    return bytes(out)


def segment_decode(seg: bytes) -> dict:
    if seg and not any(seg):
        return {"zero": len(seg)}
    return {"ui": ui_decode(seg)}


def segment_encode(o: dict) -> bytes:
    return bytes(o["zero"]) if "zero" in o else ui_encode(o["ui"])


def main(argv):
    root = Path(argv[2])
    for idx in (43, 44):
        d = (root / f"record_00{idx}.graphics.bin").read_bytes()
        ok = tot = 0
        trailers = 0
        for o, s in split_offset_size(d):
            seg = d[o:o + s]
            tot += 1
            obj = segment_decode(seg)
            trailers += bool(obj.get("ui", {}).get("trailer"))
            ok += segment_encode(obj) == seg
        print(f"#{idx}: {ok}/{tot} byte-exact, {trailers} with trailing bytes")

    d = (root / "record_0045.graphics.bin").read_bytes()
    offs = list(struct.unpack_from(">14I", d, 0)) + [len(d)]
    ok = 0
    for i in range(4, 14):
        seg = d[offs[i]:offs[i + 1]]
        ok += ai_encode(ai_decode(seg)) == seg
    print(f"#45 bytecode segs 4-13: {ok}/10 byte-exact")
    d = (root / "record_0046.graphics.bin").read_bytes()
    n = struct.unpack_from(">I", d, 0)[0]
    offs = list(struct.unpack_from(f">{n}I", d, 4)) + [len(d)]
    ok = sum(play_encode(play_decode(d[offs[i]:offs[i + 1]])) == d[offs[i]:offs[i + 1]] for i in range(n))
    print(f"#46: {ok}/{n} byte-exact")


if __name__ == "__main__":
    main(sys.argv)
