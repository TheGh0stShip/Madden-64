#include "types.h"
#include "fixmul.h"

typedef struct { u8 pad[0x1C]; s32 unk1C; s32 unk20; } Sub;
typedef struct Obj {
    u8 pad0[8];
    u8 unk8;
    u8 pad9[0xE - 9];
    u8 unkE;
    u8 padF[0x13 - 0xF];
    u8 unk13;
    u8 unk14;
    u8 pad15[0x18 - 0x15];
    u8 unk18;
    u8 pad19[0x21 - 0x19];
    u8 unk21;
    u8 pad22[0x24 - 0x22];
    Sub *unk24;
    u8 pad28[0x3C - 0x28];
    u16 unk3C;
    u8 pad3E[0x40 - 0x3E];
    struct Obj *unk40;
    u8 pad44[0x4A - 0x44];
    s16 unk4A;
    u8 pad4C[0x64 - 0x4C];
    u8 unk64;
} Obj;
typedef struct { s32 x; s32 y; s32 z; s32 w; } Vec4i;

extern s32 func_8002E99C(s32);
extern s32 func_80031A1C(s32);
extern s16 func_800B9208(Vec4i *);
extern s32 D_80080C10;

s32 func_800CDAD8(Obj *arg0) {
    Vec4i v;
    Obj *opp;
    s16 ang;
    s32 skill;
    u8 stat;
    s32 speed;
    u8 own;
    s16 a;
    s16 b;
    s16 d;

    opp = arg0->unk40;
    v.x = opp->unk24->unk1C - arg0->unk24->unk1C;
    v.y = opp->unk24->unk20 - arg0->unk24->unk20;
    if (func_8002E99C(FIXMUL8(v.x >> 4, v.x >> 4) + FIXMUL8(v.y >> 4, v.y >> 4)) * 16 > 0x15FFFF) {
        return 0;
    }
    ang = opp->unk3C;
    v.x = arg0->unk24->unk1C - opp->unk24->unk1C;
    v.y = arg0->unk24->unk20 - opp->unk24->unk20;
    ang = func_800B9208(&v) - ang;
    if (ang < 0) {
        ang = -ang;
    }
    ang &= 0xFFF;
    if (ang >= 0x377) {
        return 0;
    }
    skill = opp->unkE;
    speed = opp->unk18;
    own = arg0->unkE;
    if (D_80080C10 & 0x40) {
        stat = arg0->unk13;
    } else {
        stat = arg0->unk14;
    }
    a = (arg0->unk8 >> 1) + (own + stat);
    b = (opp->unk8 >> 1) + (skill + speed);
    a += func_80031A1C(200);
    b += func_80031A1C(200);
    if (ang >= 0x239) {
        b -= b / 8;
        if ((u16)func_80031A1C(100) < 50) {
            return 0;
        }
    }
    if ((opp->unk21 & 0xC0) == 0x40) {
        b += 50;
    }
    if (opp->unk64 == 0x30 && opp->unk4A >= 0x1F) {
        b += 80;
        b += skill / 8;
    }
    d = a - b;
    if (D_80080C10 & 0x140) {
        if ((s16)(d + 30) > 0x4F) {
            return 3;
        }
        return 2;
    }
    if (d > 0x4F) {
        return 3;
    }
    return 2;
}
