#include "types.h"

typedef struct Info { u8 pad0[6]; s16 unk6; } Info;
typedef struct Body {
    u8 pad0[0x1C];
    s32 x;
    s32 y;
    u8 pad24[0x48 - 0x24];
    Info *unk48;
} Body;
typedef struct Obj {
    u8 pad0[0x1E];
    u8 unk1E;
    u8 pad1F[0x24 - 0x1F];
    Body *body;
    u8 pad28[0x4A - 0x28];
    s16 unk4A;
} Obj;

extern Obj *D_80085040[][22];
typedef struct Sectors { u16 total; u16 weight[8]; } Sectors;
extern Sectors D_80085110;
extern u16 D_8008B672;
extern s16 func_800B92FC(s32 *vec);

void func_800C9090(Obj *self)
{
    s32 vec[3];
    s32 i;
    s32 team;
    s32 base;
    u16 myTeam;
    Body *me;
    Obj *o;
    u16 *weight;
    s16 dxr, dyr;
    s16 dx, dy;
    s32 ax, ay;
    s16 dist, dir;
    s16 d;

    myTeam = self->unk1E ^ 1;
    for (i = 0; (u16)i < 8; i++) {
        D_80085110.weight[(u16)i] = 0;
    }
    if (self->body->x < 0) {
        D_80085110.weight[1]--;
    } else {
        D_80085110.weight[7]--;
    }
    D_80085110.total = 0;
    me = self->body;
    base = 10;
    team = 0;
    weight = D_80085110.weight;
    for (; team < 2; team++) {
        for (i = 0; (u16)i < (D_8008B672 >> 1); i++) {
            o = D_80085040[team][(u16)i];
            dxr = (o->body->x >> 16) - (me->x >> 16);
            dx = dxr >> 4;
            dyr = (o->body->y >> 16) - (me->y >> 16);
            dy = dyr >> 4;
            if (dx < -7 || dx > 7) {
                dx = 100;
            }
            if (dy < -7 || dy > 10) {
                dy = 100;
            }
            ax = dx;
            /* Preserve the original GCC 2.7 narrow-sign temporary. */
            if (dx & 0x8000) {
                if (ax < 0) {
                    ax = -ax;
                }
            } else {
                if (ax < 0) {
                    ax = -ax;
                }
            }
            ay = dy;
            /* A second narrow-sign temporary accounts for one reload slot. */
            if (dy & 0x8000) {
                if (ay < 0) {
                    ay = -ay;
                }
            } else {
                if (ay < 0) {
                    ay = -ay;
                }
            }
            if (ax < ay) {
                dist = ay + ax / 2;
            } else {
                dist = ax + ay / 2;
            }
            vec[0] = dxr << 16;
            vec[1] = dyr << 16;
            dir = func_800B92FC(vec);
            if (team == myTeam) {
                if (dyr > 0) {
                    if (dist >= 5 && o->unk4A < 8) {
                        dist <<= 1;
                    }
                } else {
                    dist <<= 2;
                }
                d = dist - base;
            } else {
                if (dist >= 3) {
                    dist = base + 1;
                } else if (o->unk4A < 8) {
                    dist -= 2;
                    dist += base;
                }
                if (o == self) {
                    dist = base + 1;
                }
                d = dist - base;
            }
            /*
             * Both paths are equivalent to d < 0.  GCC cross-jumps them
             * after accounting for the third original reload temporary.
             */
            if (((d & 0x8000) && d < 0) || (!(d & 0x8000) && d < 0)) {
                if (o->body->unk48->unk6 >= 9) {
                    weight[dir] += d;
                    d += 2;
                    if (d < 0) {
                        weight[(dir + 1) & 7] += d;
                        weight[(dir - 1) & 7] += d;
                    }
                } else if (d < -7) {
                    D_80085110.total |= 1 << dir;
                }
            }
        }
    }
}
