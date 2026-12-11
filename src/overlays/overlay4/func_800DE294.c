#include "types.h"
#include "fixmul.h"
/* original inline asm: FIXMUL8 (include/fixmul.h) at +0x1E4. */

typedef struct Body {
    u8 pad00[0x1C];
    s32 x;
    s32 y;
    u8 pad24[8];
    s32 vx;
} Body;

typedef struct Actor {
    u8 pad00[0x1F];
    u8 slot;
    u8 pad20[4];
    Body *body;
    u8 pad28[0x3D];
    u8 receiver;
    u8 route;
    u8 pad67[0x25];
    s32 timer;
    u8 pad90[4];
    s32 target;
    s32 angle;
    s32 speed;
} Actor;

extern Actor *D_80085040[2][22];
extern s16 D_80088AE4;
extern s32 D_80084F34;
extern s8 D_800886E8[];
extern s8 D_800884A3[];
extern Actor *D_8008A058;

extern s32 func_800DC6BC(s32);
extern s32 func_8002E7A0(s32, s32);
extern s16 func_800C157C(Actor *);

void func_800DE294(Actor *actor)
{
    Actor *found;
    Actor *other;
    Actor *cand;
    Body *body;
    Body *obody;
    s32 i;
    s32 ok;
    s32 y;
    s32 slot;
    s32 lo;
    s32 hi;
    s32 delta;

    found = 0;
    ok = 0;
    lo = actor->body->x - 0xC00000;
    hi = actor->body->x + 0xC00000;
    if (func_800DC6BC(actor->receiver) == 0) {
        cand = D_80085040[D_80088AE4][actor->receiver];
        y = cand->body->y;
        if (D_80084F34 < y && y < actor->body->y && lo < cand->body->x) {
            ok = cand->body->x < hi;
        }
    }
    if (ok == 0) {
        for (i = 0; i < 5; i++) {
            cand = D_80085040[D_80088AE4][D_800886E8[i]];
            y = cand->body->y;
            if (D_80084F34 < y && y < actor->body->y &&
                lo < cand->body->x && cand->body->x < hi) {
                found = cand;
                break;
            }
        }
        if (found != 0) {
            for (i = 0, slot = 1; i < 5; i++, slot++) {
                if (D_800884A3[slot] == found->slot && func_800DC6BC(slot) == 0) {
                    actor->target = slot;
                }
            }
        }
    } else {
        actor->target = actor->receiver;
    }
    if (actor->timer < 0x96) {
        actor->angle = func_8002E7A0((actor->route - 13) << 18, 0x1680000);
        actor->angle = (FIXMUL8(actor->angle, 0xFFF0000) >> 16) & 0xFFF;
        actor->speed = 0x6666;
        if (actor->target != 0) {
            other = D_80085040[D_80088AE4][D_800884A3[actor->target]];
            delta = func_800C157C(other);
            if (delta > 0x800) {
                delta = 0xFFF - delta;
            }
            if (delta < 0x2AA) {
                delta = (func_800C157C(other) - actor->angle) & 0xFFF;
                if (delta > 0x800) {
                    delta -= 0xFFF;
                }
                actor->angle = (actor->angle + delta / 8) & 0xFFF;
            } else {
                body = actor->body;
                obody = other->body;
                if (body->x < obody->x && obody->vx > 0) {
                    actor->angle = 0x2AA;
                } else if (body->x >= obody->x && obody->vx < 0) {
                    actor->angle = 0xD55;
                } else if (obody->y + 0x400000 < body->y) {
                    actor->angle = 0x800;
                }
            }
        }
    } else {
        if (D_8008A058 != 0 && D_8008A058->body->vx != 0) {
            if (D_8008A058->body->vx >= 0) {
                actor->angle = 0x3FF;
            } else {
                actor->angle = 0xBFF;
            }
        } else {
            actor->angle = -1;
        }
        actor->speed = 0x6666;
    }
    if (actor->body->y > 0x3700000) {
        actor->angle = -1;
    }
}
