/*
 * Overlay 4 callback: catalogue func_800CF470, linked 0x800CDBD0, size 0x938.
 * Referenced by the linked pointer at 0x80072838; single object argument.
 * Every extern below is pinned from retail JAL targets and lui/lo pairs,
 * at linked addresses (see syms.txt and NOTES.md in this lane).
 */
#include "types.h"

typedef struct Body {
    u8 pad00[0x1C];
    s32 x;      /* 0x1C */
    s32 y;      /* 0x20 */
    u8 pad24[0x2C - 0x24];
    s32 unk2C;  /* 0x2C */
    s32 unk30;  /* 0x30 */
} Body;

typedef struct Obj {
    u8 pad00[0x0C];
    s16 unk0C;  /* 0x0C */
    u8 unk0E;   /* 0x0E */
    u8 pad0F[0x1E - 0x0F];
    u8 team;    /* 0x1E */
    u8 pad1F[0x24 - 0x1F];
    Body *body; /* 0x24 */
    u16 flags;  /* 0x28 */
    u8 pad2A[0x30 - 0x2A];
    s16 unk30;  /* 0x30 */
    u8 pad32[0x8C - 0x32];
    s32 maxY;   /* 0x8C */
    u8 pad90[0x98 - 0x90];
    s32 timer98; /* 0x98 */
    s32 dir;    /* 0x9C */
    s32 timerA0; /* 0xA0 */
} Obj;

typedef struct Lanes {
    u16 mask;
    s16 v[8];
} Lanes;

typedef struct TeamRec {
    s32 id;
    u8 pad[0x214C - 4];
} TeamRec;

typedef struct PlayState {
    u8 pad[0x15C];
    s32 unk15C;
    s32 unk160;
    s32 unk164;
} PlayState;

extern s8 D_80069660[5][8];
extern s8 D_80069688[5][8];
extern s8 D_800696B0[5][8];
extern s32 D_80080C10;
extern TeamRec D_80082DBC[];
extern s32 D_80084F30;
extern Obj *D_80085040[2][22];
extern Lanes D_80085110;
extern s8 D_800876D0;
extern s32 D_8008793C;
extern s8 D_80087A82;
extern s16 D_80087AF0;
extern s32 D_80087B60;
extern s16 D_80088AE4;
extern s16 D_80089320;
extern s16 D_800894FC;
extern PlayState *D_800895DC;
extern Obj *D_8008A058;
#include "frame_delta.h"

void func_800C0018(Obj *obj, s16 dir, s32 arg2);
u32 func_800C157C(Obj *obj);
s16 func_800C1608(Obj *obj);
void func_800C9090(Obj *obj);
void func_800C93D8(Obj *obj);
void func_800C9418(Obj *obj);
void func_800C945C(Obj *obj);
s32 func_800C94C8(Obj *obj);
void func_800C9724(Obj *obj, s32 arg1);
void func_800E1BCC(Obj *obj, s8 *msg);
void func_800E1C98(Obj *obj);

s32 func_800CF470(Obj *obj) {
    s8 msg[2];
    s16 i;
    s16 lane;
    s16 best;
    u16 mode;
    s8 *tbl;
    s32 d;
    s32 x;
    s32 y;
    s16 dir;
    s16 sum;
    s16 h;
    s16 s;
    s32 id;
    s32 flags;

    if (obj->unk30 != 0) {
        D_80087B60 = 0xC0022;
    }
    if (D_800894FC != 0) {
        func_800E1C98(obj);
        return 1;
    }
    if (obj->flags & 1) {
        return 0;
    }
    if (D_80087AF0 >= 0 && obj == D_8008A058) {
        if (obj->body->y <= (s32)0xFCD00000) {
            best = 0;
            for (i = 0; i < 11; i++) {
                if (D_80085040[obj->team ^ 1][i]->body->y < (s32)0xFEC00000) {
                    best = 1;
                }
            }
            if (best == 1) {
                D_80087AF0 = 50;
                obj->body->unk30 = 0;
                return 1;
            }
        }
        D_80087AF0 = 60;
    }
    obj->timerA0 -= D_8008A5B4;
    if (obj->timerA0 >= 0) {
        goto done;
    }
    obj->timerA0 = ((255 - obj->unk0E) >> 5) - 4;
    if (obj->body->y > 0x3200000) {
        return 1;
    }
    func_800C9090(obj);

    mode = (D_80080C10 & 8) ? 3 : 0;
    if (obj->body->x < (s32)0xFEB00000) {
        mode = 2;
    } else if (obj->body->x > 0x1500000) {
        mode = 1;
    }
    {
        s32 cur = obj->body->y;
        if (obj->maxY < cur) {
            obj->maxY = cur;
        }
    }
    if (obj->body->y < obj->maxY - 0x100000) {
        mode = 4;
    }
    tbl = D_80069660[mode];
    if (obj->unk0C < 129) {
        tbl = D_80069688[mode];
    }
    if (D_80080C10 & 0x20) {
        tbl = D_800696B0[mode];
    }
    if (!(D_80080C10 & 8)) {
        if ((D_80080C10 & 0x88) == 0x80) {
            s32 line = (D_800876D0 - 5) * 0x1C0000 + 0x1C0000;
            d = D_80084F30 + line;
            d -= obj->body->x;
            if ((d < 0 ? -d : d) > 0x100000) {
                if (d > 0) {
                    D_80085110.v[0] -= 2;
                    D_80085110.v[7] -= 2;
                } else {
                    D_80085110.v[0] -= 2;
                    D_80085110.v[1] -= 2;
                }
            }
        }
    }

    if (D_80089320 == -1 && obj->body->y < (s32)0xFE700000) {
        id = D_80082DBC[D_80088AE4].id;
        if (id == D_800895DC->unk160 || id == D_800895DC->unk164) {
            if (D_80087A82 == 1) {
                if (obj->body->x > (s32)0xFF300000) {
                    D_80085110.v[0] -= 2;
                    D_80085110.v[1] -= 2;
                }
            } else {
                if (obj->body->x < 0xD00000) {
                    D_80085110.v[0] -= 2;
                    D_80085110.v[7] -= 2;
                }
            }
        } else if (id == D_800895DC->unk15C) {
            x = obj->body->x;
            if ((x < 0 ? -x : x) > 0x200000) {
                if (x < 0) {
                    D_80085110.v[0] -= 3;
                    D_80085110.v[7] -= 2;
                } else {
                    D_80085110.v[0] -= 3;
                    D_80085110.v[1] -= 2;
                }
            }
        }
    }

    best = -60;
    lane = 0;
    for (i = 7; i >= 0; i--) {
        s = tbl[i] + D_80085110.v[i];
        if (s >= best) {
            best = s;
            lane = i;
        }
    }
    lane <<= 9;
    dir = lane;
    if (dir == 0 && (mode == 0 || mode == 3)) {
        s32 left = D_80085110.v[1] + D_80085110.v[2];
        s32 right = D_80085110.v[7] + D_80085110.v[6];
        if (right < left) {
            dir = 0xFA;
        } else if (left != right) {
            dir = 0xF05;
        }
    }
    {
        s32 px = obj->body->x;
        if (px < (s32)0xFE900000) {
            dir = (px < (s32)0xFE800000) ? 0xFA : 0;
        }
        if (px > 0x1700000) {
            dir = (px > 0x1800000) ? 0xF05 : 0;
        }
    }
    obj->dir = dir;

    obj->timer98 -= D_8008A5B4;
    if (obj->timer98 >= 0) {
        goto done;
    }
    if ((D_80085110.mask >> ((func_800C157C(obj) >> 9) & 7)) & 1) {
        func_800C945C(obj);
        return 0;
    }
    if (obj->unk30 >= 16) {
        s16 face = func_800C1608(obj);
        if (D_80085110.v[face] != 0
            && ((u32)(obj->body->unk2C + 0x10000) > 0x20000 || obj->body->unk30 > 0x10000)) {
            s16 t = (face + 2) & 7;
            if (D_80085110.v[t] < -5) {
            turn:
                func_800C93D8(obj);
                return 0;
            }
            if (D_80085110.v[(t - 4) & 7] < -5) {
                goto turn;
            }
        }
    }
    sum = D_80085110.v[0] + D_80085110.v[1] + D_80085110.v[2] + D_80085110.v[3]
        + D_80085110.v[4] + D_80085110.v[5] + D_80085110.v[6] + D_80085110.v[7];
    if (sum != 0) {
        if (((func_800C1608(obj) + 1) & 7) < 3 && obj->body->unk30 > 0x10000) {
            flags = D_80080C10;
            if (!(flags & 0x20)) {
                y = obj->body->y;
                if ((y > 0x3000000) & (sum < -16)) {
                charge:
                    func_800C9418(obj);
                    return 0;
                }
                if ((u32)(y - D_8008793C + 0x2FFFFF) <= 0x2FFFFE && !(flags & 0x21)
                    && (D_80085110.v[7] < -25 || D_80085110.v[0] < -25 || D_80085110.v[1] < -25)) {
                    goto charge;
                }
            }
        }
        h = func_800C1608(obj);
        if (((h + 1) & 7) < 3) {
            s32 ax = obj->body->x;
            if (ax < 0) {
                ax = -ax;
            }
            if (ax < 0x1600000) {
                lane = 6;
                do {
                    if (D_80085110.v[lane] < -3) {
                        s32 rel = (h - lane) & 7;
                        if (rel == 2 || rel == 6) {
                            func_800C9724(obj, 0);
                            return 0;
                        }
                        msg[1] = obj->dir >> 4;
                        msg[0] = 24;
                        func_800E1BCC(obj, msg);
                        return 0;
                    }
                    lane = (lane + 1) & 7;
                } while (lane != 3);
            }
        }
    }
    if (func_800C94C8(obj) != 0) {
        return 0;
    }
done:
    func_800C0018(obj, obj->dir, 0);
    return 0;
}
