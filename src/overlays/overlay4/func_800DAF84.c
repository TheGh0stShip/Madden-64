#include "types.h"
#include "fixmul.h"
/* original-inline-asm: FIXMUL8 expands to the retail inline-asm macro in fixmul.h. */

typedef struct { u8 a, b, c, d; } Msg;
typedef struct { s32 x; s32 y; s32 z; s32 w; } Vec4i;
typedef struct { s32 x; s32 y; } Pos2;
typedef struct {
    u8 pad[0x14]; u32 unk14; u8 pad18[0x1C - 0x18]; s32 unk1C; s32 unk20; s32 unk24;
    u8 pad28[0x2C - 0x28]; s32 unk2C; s32 unk30;
} Sub;
typedef struct Obj {
    u8 pad0[0x15]; u8 unk15; u8 unk16; u8 pad17[0x24 - 0x17]; Sub *unk24; u8 pad28[0x30 - 0x28];
    s16 unk30; u8 pad32[0x8C - 0x32]; s32 unk8C; s32 unk90; s32 unk94; s32 unk98;
} Obj;

extern s32 func_8000C8EC(s32);
extern s32 func_8002E7A0(s32, s32);
extern u16 func_80031A1C(u16);
extern void func_80034D30(s32, s32, s32);
extern void func_8003CF78(s32, s32);
extern void func_8003D464(s32);
extern s32 func_80093F0C(void);
extern void func_800A365C(s32);
extern void func_800B8F9C(u16);
extern void func_800B9274(s16, Vec4i *, s32);
extern void func_800BE784(void);
extern void func_800C0018(Obj *, s32, s32);
extern u16 func_800C0BBC(Obj *, s32);
extern void func_800C5F80(void);
extern void func_800C6330(s32);
extern void func_800C6920(void);
extern void func_800C70C4(Vec4i *, s32);
extern void func_800E1A84(Obj *, Msg *);
extern void func_800E1C98(void);
extern u16 D_80064A4C;
extern u16 D_80064A4E;
extern s8 D_800724A8;
extern u32 D_80080C10;
extern Pos2 D_80084F30;
extern Sub *D_80086178;
extern u16 D_80086CB2;
extern s32 D_80086CFC;
extern struct { u8 unk0; s16 unk2; s16 unk4; u8 pad6[0xC - 0x6]; Obj *unkC; } D_80087AB0;
extern s16 D_800894FC;
extern Obj *D_8008A058;

s32 func_800DAF84(Obj *arg0) {
    Vec4i v;
    Msg m;
    Vec4i w;
    s32 y;
    s32 x;
    s32 r;
    u16 ang;
    Sub *cam;

    if (D_800894FC != 0) {
        func_800E1C98();
        return 1;
    }
    if (arg0->unk30 != 0) {
        return 1;
    }
    if (arg0->unk90 == 0) {
        y = arg0->unk8C - arg0->unk24->unk20;
        if (y >= 0) {
            if (arg0->unk98 >= 0) {
                y >>= 16;
                y -= 12;
                if (y < 0) {
                    y = -(y * 4);
                }
                y = -y + 0x30;
                arg0->unk98 = y;
            }
            func_800C0018(arg0, 0x200, 0);
            return 0;
        }
        if (func_80093F0C()) {
            func_80034D30(0x1101, 2, 0);
        }
        if ((u16)(func_800C0BBC(arg0, 0x20300) - 2) < 2) {
            func_800C0BBC(arg0, 0x35);
            arg0->unk24->unk14 |= 0x40000;
        }
        arg0->unk24->unk2C = 0;
        arg0->unk24->unk30 = 0;
        arg0->unk90 = -0xF;
    } else if (arg0->unk24->unk14 & 0x20000) {
    if (arg0->unk24->unk14 & 0x40000) {
    if (D_8008A058 == 0) {
        return 1;
    }
    if (D_8008A058->unk24->unk2C | D_8008A058->unk24->unk30) {
        return 1;
    }
    D_80080C10 &= ~0x80;
    func_800A365C(5);
    func_8003CF78(0x16, 0xA);
    func_800C6330(7);
    D_80086178->unk1C += -0x80000;
    if (D_80080C10 & 0x2000) {
        y = ((arg0->unk98 & 0x7FFF) * 13) << 16;
        y = FIXMUL8(y, arg0->unk15 << 8);
        y += (0x140 - func_80031A1C(0x30)) << 16;
        x = (0xFF - arg0->unk16) / 2;
        x *= y >> 20;
        x /= 48;
        x = func_80031A1C(x) - x / 2;
        x += arg0->unk94;
        v.y = y;
        v.x = x << 16;
        func_800BE784();
    } else {
        r = func_80031A1C(0x80) + 0x140;
        y = (arg0->unk15 * 2 + r) << 16;
        x = (0xFF - arg0->unk16) / 8;
        x += 0x10;
        x *= y >> 19;
        x /= 24;
        if (func_80031A1C(0x13B) > arg0->unk16) {
            x += x * 2;
        }
        x = func_80031A1C(x) - x / 2;
        cam = D_80086178;
        v.y = 0x4100000 - cam->unk20;
        v.x = y - v.y;
        r = func_8002E7A0(v.x, v.y);
        ang = D_80064A4C;
        x <<= 16;
        v.x = FIXMUL8(cam->unk1C, r);
        v.x = x - v.x - D_80086178->unk1C;
        if (func_8000C8EC(D_80086CFC)) {
            ang += 0x7FF;
        }
        r = FIXMUL8(D_80064A4E << 8, 0x3500000 - D_80084F30.y) / 8;
        func_800B9274(ang, &w, r);
        v.x -= w.x;
        v.y = y;
    }
    D_80086178->unk24 = 0x100000;
    func_800C70C4(&v, (v.y >> 22) + 8);
    func_800B8F9C(D_80086CB2);
    func_800C6920();
    D_80087AB0.unk0 = 0xF;
    D_80087AB0.unk2 = D_80086178->unk1C >> 16;
    D_80087AB0.unk4 = D_80086178->unk20 >> 16;
    D_80087AB0.unkC = arg0;
    func_800C5F80();
    if (D_800724A8) {
        func_8003D464(0x98);
    }
    m.a = 0x26;
    m.b = 1;
    m.c = 0x14;
    func_800E1A84(arg0, &m);
    return 1;
    }
    }
    return 0;
}
