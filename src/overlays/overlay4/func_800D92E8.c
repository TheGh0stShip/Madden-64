#include "types.h"
#include "fixmul.h"
/* original-inline-asm: FIXMUL8 expands to the retail inline-asm macro in fixmul.h. */

typedef struct { u8 a, b, c, d; } Msg;
typedef struct { u8 a, b, c, d; s32 unk4; s32 unk8; } MsgL;
typedef struct { s32 x; s32 y; s32 z; s32 w; } Vec4i;
typedef struct { s32 x; s32 y; } Pos2;
typedef struct { u8 pad[0x1C]; s32 unk1C; s32 unk20; u8 pad24[0x2C - 0x24]; s32 unk2C; s32 unk30; } Sub;
typedef struct Obj {
    u8 pad0[0xA]; u8 unkA; u8 padB[0xE - 0xB]; u8 unkE; u8 padF[0x1E - 0xF]; u8 unk1E; u8 pad1F;
    u8 unk20; u8 pad21[3]; Sub *unk24; u16 unk28; u8 pad2A[0x64 - 0x2A]; u8 unk64; u8 unk65;
    u8 pad66[0x8C - 0x66]; s32 unk8C; s32 unk90; s32 unk94; s32 unk98; struct Obj *unk9C;
    s32 unkA0; s32 unkA4;
} Obj;
typedef struct { Obj *p[22]; } Team;

extern u16 func_80031A1C(u16);
extern s16 func_800B9208(Vec4i *);
extern void func_800C0018(Obj *, s32, s32);
extern void func_800C058C(Obj *, s16, s16, s32);
extern s16 func_800C157C(Obj *);
extern s32 func_800D5EDC(Obj *);
extern s32 func_800D7874(u8, Obj *);
extern void func_800DB1A4(Obj *);
extern void func_800E1A84(Obj *, Msg *);
extern void func_800E1C98(void);
extern s16 (*D_80069E28[])(Obj *, u16);
extern u32 D_80080C10;
extern Pos2 D_80084F30;
extern Team D_80085040[];
extern s8 D_800884A4[];
extern s8 D_800886E8;
extern Obj *D_80088714;
extern s16 D_80088AE4;
extern s16 D_800894FC;
extern Obj *D_8008A058;
extern u16 D_8008A5B2;
#include "frame_delta.h"

s32 func_800D92E8(Obj *arg0) {
    Msg m;
    Vec4i v;
    MsgL m2;
    s16 k;
    s32 best;
    s32 r;
    s32 d;
    s32 f;
    Obj *o;
    u8 c;

    if (arg0->unk28 & 1) {
        return 0;
    }
    if (D_800894FC != 0) {
        func_800E1C98();
        return 1;
    }
    arg0->unk8C += D_8008A5B4;
    arg0->unkA0 -= D_8008A5B4;
    if (arg0->unkA0 < 0) {
        arg0->unkA0 = (0xFF - arg0->unkE) >> 5;
        arg0->unkA0 += func_80031A1C((0xFF - arg0->unkE) >> 4);
        if (D_8008A5B2 == 5 && arg0->unk1E == D_80088AE4 && arg0 != D_8008A058) {
            m.a = 0x11;
            func_800E1A84(arg0, &m);
            return 1;
        }
        k = func_800D5EDC(arg0);
        if ((arg0->unk9C == 0 || arg0->unk20 == 0x13) && D_8008A5B2 == 3) {
            k = 5;
        }
        if (k >= 3) {
            if (k != 5) {
                if ((func_80031A1C(0x40) < 0xF || (D_80080C10 & 8)) && k != 3) {
                    m.a = 0x12;
                    func_800E1A84(arg0, &m);
                    return 1;
                }
            } else if (arg0->unk9C == D_80088714 || (arg0->unkE >> 5) + 4 >= func_80031A1C(0x8C)) {
                m.a = 0xC;
                func_800E1A84(arg0, &m);
                return 1;
            }
        }
        if (arg0->unk9C == 0) {
            if (arg0->unk24->unk1C > 0) {
                v.x = D_80084F30.x + 0x400000;
            } else {
                v.x = D_80084F30.x - 0x400000;
            }
            v.y = D_80084F30.y + 0x1400000;
            v.x -= arg0->unk24->unk1C;
            v.y -= arg0->unk24->unk20;
            if (v.y < 0) {
                v.y = 0x200000;
            }
            if (arg0->unk24->unk20 > 0x3A00000) {
                v.y = 0;
            }
            arg0->unk98 = func_800B9208(&v);
            o = D_80085040[D_80088AE4].p[D_800886E8];
            if (arg0->unk24->unk20 - 0x500000 < o->unk24->unk20) {
                arg0->unkA4 = 0x10000;
            } else {
                arg0->unkA4 = 0x9999;
            }
            arg0->unk90 = 1;
            if (D_80084F30.y + 0x700000 < o->unk24->unk20) {
                r = func_800D7874(D_800884A4[0], arg0);
                best = -1;
                if (r >= 0) {
                    arg0->unk9C = D_80085040[D_80088AE4].p[D_800884A4[0]];
                    best = r;
                }
                r = func_800D7874(D_800884A4[1], arg0);
                if (best < r) {
                    arg0->unk9C = D_80085040[D_80088AE4].p[D_800884A4[1]];
                    best = r;
                }
                if (best < func_800D7874(D_800884A4[4], arg0)) {
                    arg0->unk9C = D_80085040[D_80088AE4].p[D_800884A4[4]];
                }
            }
        } else if (arg0->unk8C < 0x2D && (D_80080C10 & 0x40) && (u8)(arg0->unk65 - 3) < 2) {
            c = (D_80085040 + D_80088AE4)->p[D_800884A4[arg0->unk65 - 1]]->unk64;
            if (c == 0x10 || c == 0x1B || c == 0x11) {
                switch (arg0->unk20) {
                case 0xD:
                case 0x10:
                    m2.a = 0x12;
                    func_800E1A84(arg0, &m2);
                    return 1;
                case 0xE:
                case 0xF:
                    m2.a = 0x2C;
                    m2.b = 2;
                    m2.c = 0xD;
                    m2.d = 4;
                    func_800E1A84(arg0, &m2);
                    return 1;
                case 0x13:
                case 0x14:
                    arg0->unk90 = 1;
                    arg0->unk9C = 0;
                    arg0->unk94 = 5;
                    break;
                }
            }
        }
        if (arg0->unk90 == 1) {
            arg0->unk90 = D_80069E28[arg0->unk94](arg0, arg0->unk8C);
            if (arg0->unk90 == 0) {
                arg0->unkA0 = 0;
            }
        } else {
            arg0->unkA4 = 0x10000;
            func_800DB1A4(arg0);
        }
    }
    if (arg0->unk98 < 0) {
        return 0;
    }
    if (arg0->unkA4 == 0x10000) {
        d = (func_800C157C(arg0) - arg0->unk98) & 0xFFF;
        if (d > 0x800) {
            d = 0xFFF - d;
        }
        if (d >= 0x1C8) {
            f = (arg0->unkA << 3) | 0x800;
            arg0->unk24->unk2C -= FIXMUL8(arg0->unk24->unk2C, f);
            arg0->unk24->unk30 -= FIXMUL8(arg0->unk24->unk30, f);
        }
        func_800C0018(arg0, (s16)arg0->unk98, 0);
        return 0;
    }
    func_800C058C(arg0, arg0->unk98, 0x7FF, arg0->unkA4);
    return 0;
}
