#include "types.h"
#include "overlay4_motion_records.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;
    s32 w;
} Vec2i;

typedef struct {
    u8 pad00[0x14];
    s32 flags;
    u8 pad18[0x1C - 0x18];
    s32 x;
    s32 y;
    s32 unk24;
    s32 unk28;
    s32 velX;
    s32 velY;
} Body;

typedef struct Obj {
    u8 pad00[0x20];
    u8 unk20;
    u8 pad21[3];
    Body *body;
    u16 flags;
    u8 pad2A[0x34 - 0x2A];
    s16 unk34;
    s16 unk36;
    u8 pad38[0x65 - 0x38];
    union {
        u8 raw;
        struct {
            u8 dir : 3;
            u8 low : 5;
        } f;
    } cmd;
    u8 pad66[0x8C - 0x66];
    s32 active;
} Obj;

typedef struct {
    Obj *p[22];
} Team;

extern Team D_80085040[];
extern Body *D_80086178;
extern s16 D_80086CB2;
extern Obj *D_8008A058;
extern u16 D_8008A5B2;

extern s16 func_800B9208(void *vec);
extern void func_800B96C0(Body *body, u8 *script);
extern void func_800C0AE4(Obj *obj, s32 angle, s32 speed);
extern void func_800C0B64(Obj *obj, s32 value);
extern void func_800C0BBC(Obj *obj, s32 anim);
extern u16 func_800C0D00(Obj *obj, s32 anim);
extern s16 func_800C157C(Obj *obj);

/*
 * Shared dive reaction: keep `quarters`/4 of the body velocity, launch along
 * the command direction, set the spin and, unless an animation was already
 * started, play `anim`.
 */
#define DIVE(obj, quarters, speed, spin, anim)                       \
    {                                                                \
        (obj)->body->velX = (obj)->body->velX * (quarters) / 4;      \
        (obj)->body->velY = (obj)->body->velY * (quarters) / 4;      \
        func_800C0AE4((obj), (obj)->cmd.raw << 4, (speed));          \
        func_800C0B64((obj), (spin));                                \
        if (!handled) {                                              \
            func_800C0BBC((obj), (anim));                            \
        }                                                            \
    }

static __inline__ s32 abs_distance(s32 x)
{
    if (x < 0) {
        return -x;
    }
    return x;
}

s32 func_800E45AC(Obj *obj) {
    Vec2i v;
    s16 mode;
    s16 handled;
    s16 dir;
    s32 t;
    s32 i;
    Obj *other;
    s32 ax;
    s16 ang;
    s32 anim;

    mode = 0;
    dir = obj->cmd.f.dir;
    handled = 0;
    obj->unk34 = 16;
    obj->unk36 = 0;
    obj->active = 1;

    if (obj->unk20 == 0 && obj == D_8008A058 && obj->body->y < 0x2D00000) {
        func_800C0AE4(obj, func_800B9208(&obj->body->velX), 0xC000);
        func_800C0B64(obj, -0x1C71C);
        func_800C0BBC(obj, 38);
        obj->flags |= 0x10;
        goto done;
    }

    if (obj->flags & 8) {
        mode = 1;
        if (obj == D_8008A058) {
            if ((((s16)dir + 0x31C) & 0xFFF) < 0x638
                && (u32)(0x3200000 - obj->body->y) < 0x300000) {
                mode = 2;
            }
            if (mode == 2) {
                mode = 1;
                t = 0;
                do {
                    s32 dist;
                    for (i = 0; i < 11; i++) {
                        s32 y;
                        other = D_80085040[t].p[i];
                        if (other == obj) {
                            continue;
                        }
                        v.x = other->body->x - obj->body->x;
                        y = other->body->y - obj->body->y;
                        v.y = y;
                        if (y > 0) {
                            ax = abs_distance(v.x);
                            dist = v.y;
                            if (ax < dist) {
                                ax = dist + ax / 2;
                            } else {
                                ax = ax + v.y / 2;
                            }
                            if (ax < 0x300000) {
                                ax = func_800B9208(&v);
                                if (((ax + 0x2AA) & 0xFFF) < 0x555) {
                                    mode = 2;
                                }
                            }
                        }
                    }
                    t++;
                } while (t < 2 && mode == 1);
            }
            {
                s32 dist = D_80086178->x;
                if ((dist < 0 ? -dist : dist) > 0x380000) {
                    mode = 1;
                }
            }
        } else {
            mode = D_8008A5B2 != 6;
        }
    } else if (D_8008A5B2 == 3) {
        mode = 1;
    }

    if (mode == 1 && D_8008A5B2 == 3 && D_80086CB2 < 19) {
        v.x = D_80086178->x - obj->body->x;
        v.y = D_80086178->y - obj->body->y;
        ang = func_800B9208(&v);
        if (((ang - func_800C157C(obj)) & 0xFFF) > 0x800) {
            anim = 39;
        } else {
            anim = 40;
        }
        if (func_800C0D00(obj, anim)) {
            handled = 1;
        }
    }

    obj->flags |= 0x10;
    switch (mode) {
    case 0:
        DIVE(obj, 4, 0xE000, -0xAAAA, 0xB0006);
        break;
    case 1:
        DIVE(obj, 3, 0xE000, -0x8000, 0xB0006);
        break;
    case 2:
        DIVE(obj, 3, 0xD000, 0x71C7, 0xB003B);
        break;
    }

    if (mode != 0) {
        switch ((s16)dir) {
        case 0:
        case 4:
            func_800B96C0(obj->body, D_800748C0[mode][0]);
            break;
        case 2:
        case 6:
            func_800B96C0(obj->body, D_800748C0[mode][1]);
            break;
        case 1:
        case 3:
        case 5:
        case 7:
            func_800B96C0(obj->body, D_800748C0[mode][2]);
            break;
        }
        obj->active = 1;
    } else {
        obj->active = 0;
    }
done:
    obj->body->flags |= 0x10000;
    return 0;
}
