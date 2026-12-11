#include "types.h"
#include "fixmul.h"
/* original inline asm: FIXMUL8 (include/fixmul.h) at +0x118 and +0x140. */

typedef struct Body {
    u8 pad00[0x1C];
    s32 x;
    s32 y;
    u8 pad24[8];
    s32 vx;
    s32 vy;
} Body;

typedef struct Actor {
    u8 pad00[0xA];
    u8 drag;
    u8 pad0B[0x19];
    Body *body;
    u16 flags;
    u8 pad2A[0x62];
    s32 goal_x;
    s32 goal_y;
    u8 pad94[4];
    s32 radius;
    union {
        s32 word;
        struct {
            s16 hi;
            s16 lo;
        } half;
    } angle;
} Actor;

extern s16 func_800C157C(Actor *);
extern void func_800C0018(Actor *, s32, s32);

s32 func_800D00E4(Actor *actor)
{
    s32 diff;
    s32 factor;
    s32 dx;
    s32 dy;
    s32 distance;

    if (!(actor->flags & 1)) {
        if (actor->angle.word < 0x800 && actor->body->x > 0x1700000) {
            actor->body->vx /= 2;
            return 1;
        }
        if (actor->angle.word > 0x800 && actor->body->x < -0x1700000) {
            actor->body->vx /= 2;
            return 1;
        }
        if (((actor->angle.word + 0x400) & 0xFFF) < 0x800 && actor->body->y > 0x3A00000) {
            actor->body->vy /= 2;
            return 1;
        }
        diff = (func_800C157C(actor) - actor->angle.word) & 0xFFF;
        if (diff > 0x800) {
            diff = 0xFFF - diff;
        }
        if (diff >= 0xAB) {
            factor = (actor->drag << 3) | 0x800;
            actor->body->vx -= FIXMUL8(actor->body->vx, factor);
            actor->body->vy -= FIXMUL8(actor->body->vy, factor);
        }
        func_800C0018(actor, actor->angle.half.lo, 0);
        dx = actor->body->x - actor->goal_x;
        if (dx < 0) {
            dx = -dx;
        }
        dy = actor->body->y - actor->goal_y;
        if (dy < 0) {
            dy = -dy;
        }
        if (dx < dy) {
            distance = dy + dx / 2;
        } else {
            distance = dx + dy / 2;
        }
        if (actor->radius < distance) {
            return 1;
        }
    }
    return 0;
}
