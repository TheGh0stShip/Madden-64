#include "types.h"
#include "fixmul.h"
/* original-inline-asm: FIXMUL8 expands to the retail inline-asm macro in fixmul.h. */

typedef struct { s32 x; s32 y; } Vec2i;
typedef struct { s32 x; s32 y; s32 z; s32 w; } Vec4i;
typedef struct { u8 pad[0x1C]; s32 unk1C; s32 unk20; u8 pad24[0x2C - 0x24]; s32 unk2C; s32 unk30; } Sub;
typedef struct Obj {
    u8 pad0[0x20]; u8 unk20; u8 pad21[3]; Sub *unk24; u8 pad28[0x40 - 0x28]; struct Obj *unk40;
    u8 pad44[0x4A - 0x44]; s16 unk4A;
} Obj;
typedef struct {
    Obj *obj; s32 unk4; s32 unk8; u16 unkC; u8 padE[0x20 - 0xE]; s16 unk20;
} Slot;

extern s32 func_8002E99C(s32);
extern s32 func_800B9208(Vec4i *);
extern s16 func_800CC4A0(Obj *);
extern u32 D_80080C10[];
extern Vec2i D_80084F30;
extern Sub *D_80086178;
extern s8 D_800876D0;
extern s32 D_80087A70;
extern s32 D_80087A74;
extern s16 D_80089320;
extern Obj *D_8008A058;

#define ADIFF(out, in) { s32 _t = (in) & 0xFFF; out = _t; if (((0xFFF - out) & 0xFFF) < out) out = (0xFFF - _t) & 0xFFF; }

s32 func_800CE31C(Slot *a, Slot *b) {
    Vec4i v;
    Obj *saved;
    s32 ang;
    s32 am;
    s32 ac;
    s32 base;
    s32 range;
    s32 dist;
    s32 score;
    s16 lim;
    s32 t;
    s16 d;
    s32 x;
    s32 kind;

    if (!(D_80080C10[0] & 8) || D_80089320 == -1) {
        if (a->unk20 == 0 && b->unk20 == 1
            && b->obj->unk24->unk20 + 0x100000 < a->obj->unk24->unk20) {
            return 0;
        }
    }
    if (a->obj->unk4A < 10) {
        return (a->obj->unk40 == b->obj) ? 100 : 0;
    }
    saved = a->obj->unk40;
    a->obj->unk40 = b->obj;
    if (func_800CC4A0(a->obj)) {
        a->obj->unk40 = saved;
        return 0x62;
    }
    a->obj->unk40 = saved;

    if ((D_80080C10[0] & 0x88) == 0x80) {
        t = (((D_800876D0 - 5) * 5) << 17) + 0xA0000;
        v.x = D_80084F30.x + t;
        v.y = D_80084F30.y - 0x500000;
    } else if (D_8008A058 != 0) {
        if ((D_80080C10[0] & 0x48) != 0x40) {
            v.x = FIXMUL8(D_8008A058->unk24->unk2C, 0x1E0000);
            v.y = FIXMUL8(D_8008A058->unk24->unk30, 0x1E0000);
            v.x += D_8008A058->unk24->unk1C;
            v.y += D_8008A058->unk24->unk20;
        } else {
            v.x = D_8008A058->unk24->unk1C;
            v.y = D_8008A058->unk24->unk20;
        }
    } else if (D_80087A70 != 0x7FFFFFFF) {
        v.x = D_80087A70;
        v.y = D_80087A74;
    } else {
        v.x = D_80086178->unk1C;
        v.y = D_80086178->unk20;
    }

    base = (b->unkC + 0x800) & 0xFFF;
    range = b->unk8;
    v.x = a->obj->unk24->unk1C - b->obj->unk24->unk1C;
    v.y = a->obj->unk24->unk20 - b->obj->unk24->unk20;
    ang = func_800B9208(&v);

    if (D_80080C10[0] & 0x140) {
        if (!(D_80080C10[0] & 8)) {
            if ((u8)(b->obj->unk20 - 10) < 2) {
                if ((v.x < 0 ? -v.x : v.x) > 0x600000) return 0;
            } else {
                if ((v.x < 0 ? -v.x : v.x) > 0x300000) return 0;
            }
        }
        if ((D_80080C10[0] & 0x100) && D_80089320 != -1) {
            if ((v.x < 0 ? -v.x : v.x) > 0x200000) return 0;
        }
    }

    score = func_8002E99C(FIXMUL8(v.x >> 4, v.x >> 4) + FIXMUL8(v.y >> 4, v.y >> 4)) << 4;
    dist = score;
    score >>= 17;
    if (D_80089320 == -1) {
        if ((v.x < 0 ? -v.x : v.x) > 0x40000) score /= 2;
    }
    if (score > 0x58) score = 0x58;
    lim = score;
    score = 0x58 - score;

    if (D_80080C10[0] & 0x40) {
        switch (a->obj->unk20) {
        case 5:
        case 6:
        case 8:
        case 9:
            break;
        case 7:
            score /= 2;
            break;
        default:
            score /= 3;
            break;
        }
    } else if (!(D_80080C10[0] & 8)) {
        kind = a->obj->unk20;
        if (kind < 10) {
            if (kind < 5) {
                score -= 16;
            } else {
                score -= 8;
            }
        } else {
            score -= 16;
        }
    }

    if (a->obj->unk20 == 3) {
        if ((v.x < 0 ? -v.x : v.x) > 0x400000) return 0;
        lim = 0x58;
    }

    if (!(D_80080C10[0] & 0x40)) {
        ADIFF(d, ang - base);
        if (range > 0x300000) {
            lim = (lim << 14) / 1080;
            if (lim > 0x38E) lim = 0x38E;
            if (lim < d) {
            fail:
                return 0;
            }
        } else if (d >= 0x38F) {
            goto fail;
        }
    } else {
        ADIFF(d, ang - base);
        if (range > 0x300000) {
            if (d >= 0x2AB) {
                if (d >= 0x400) goto fail;
                score /= 2;
            }
        }
    }

    if (b->unk8 + b->unk8 / 8 < dist) {
        if (a->obj->unk20 != 3) goto fail;
        score /= 2;
    }

    {
        s32 y = 0x7FF - (s16)ang;
        ADIFF(d, (y < 0 ? -y : y));
    }
    if (d >= 0x58F) goto fail;
    if (d >= 0x38F) score /= 4;

    x = (s16)a->unkC - base;
    ADIFF(d, (x < 0 ? -x : x));
    if (d < 0x38E) score /= 2;
    return score;
}
