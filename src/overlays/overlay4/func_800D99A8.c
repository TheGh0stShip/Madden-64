#include "types.h"

typedef struct Vec { s32 x; s32 z; s32 pad[2]; } Vec;

typedef struct Pos {
    u8 pad0[0x1C];
    s32 x;
    s32 y;
} Pos;

typedef struct Obj {
    u8 pad0[0x24];
    Pos *pos;
    u8 pad28[0x8C - 0x28];
    s32 unk8C;
    u8 pad90[0x98 - 0x90];
    s32 unk98;
    s32 pad9C_dummy;
} Obj;

typedef struct Actor {
    u8 pad0[0x24];
    Pos *pos;
    u8 pad28[0x8C - 0x28];
    s32 unk8C;
    u8 pad90[0x98 - 0x90];
    s32 unk98;
    Obj *target;
    u8 padA0[4];
    s32 unkA4;
} Actor;

extern s32 D_80084F34;
extern s16 func_800C157C(Obj *);

s32 func_800D8108(Actor *self) {
    Obj *tgt;
    Vec v;
    s16 ang;
    s16 dir;
    s32 side;
    Obj *p;
    tgt = self->target;
    if (tgt != 0) {
        p = self->unkA4 ? tgt : self->target;
        v.x = p->pos->x - self->pos->x;
        v.z = p->pos->y - self->pos->y;
        if (v.z <= -0x280000) {
            ang = func_800C157C(tgt);
            if (tgt->pos->x < self->pos->x - 0x200000) {
                dir = 0xD00;
                side = 2;
            } else if (tgt->pos->x > self->pos->x + 0x200000) {
                dir = 0x2FF;
                side = 0;
            } else {
                side = 1;
                if (((ang + 0xAA) & 0xFFF) < 0x155) {
                    dir = -(tgt->pos->y <= self->pos->x - 0x600000);
                } else if (ang < 0x800) {
                    dir = 0x2FF;
                } else {
                    dir = 0xD00;
                }
            }
            if (self->pos->y < D_80084F34 + 0x800000) {
                if (side == 1) {
                    if (self->unk8C < 0x3D) {
                        goto set;
                    }
                    return 0;
                }
                if (side == 0) {
                    if (ang < 0x800) {
                        if (self->unk8C < 0x1F) {
                            goto set;
                        }
                        return 0;
                    }
                    dir = -1;
                    if (self->unk8C < 0x3D) {
                        goto set;
                    }
                    return 0;
                }
                if (ang > 0x800) {
                    if (self->unk8C < 0x1F) {
                        goto set;
                    }
                    return 0;
                }
                dir = -1;
                if (self->unk8C < 0x3D) {
                    goto set;
                }
                return 0;
            }
            if (((ang + 0x200) & 0xFFF) < 0x400) {
                if (side == 1) {
                    goto set;
                }
            }
            if (self->unk8C < 0x1F) {
                goto set;
            }
            return 0;
set:
            self->unk98 = dir;
            self->unkA4 = 0x6666;
            return 1;
        }
    }
    return 0;
}
