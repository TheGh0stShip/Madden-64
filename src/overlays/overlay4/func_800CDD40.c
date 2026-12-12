#include "types.h"
#include "../../../include/fixmul.h"
/* original-inline-asm: FIXMUL expands to inline asm in fixmul.h. */

typedef struct Body {
    u8 pad0[0x1C];
    s32 x;
    s32 y;
} Body;

typedef struct Actor {
    u8 pad0[0x24];
    Body *body;
    u8 pad28[0x18];
    struct Actor *target;
} Actor;

extern s32 func_8002E99C(s32 value);
extern s16 func_800C157C(Actor *actor);
extern s16 func_800B9208(s32 *delta);

s32 func_800CDD40(Actor *actor)
{
    s32 delta[3];
    Actor *target;
    s16 heading;

    target = actor->target;
    delta[0] = target->body->x - actor->body->x;
    delta[1] = target->body->y - actor->body->y;
    if (func_8002E99C(FIXMUL8(delta[0] >> 4, delta[0] >> 4) + FIXMUL8(delta[1] >> 4, delta[1] >> 4)) << 4 <= 0x1BFFFF) {
        heading = func_800C157C(target);
        delta[0] = actor->body->x - target->body->x;
        delta[1] = actor->body->y - target->body->y;
        heading = func_800B9208(delta) - heading;
        if (heading < 0) {
            heading = -heading;
        }
        if ((heading & 0xFFF) < 0x377) {
            return 1;
        }
    }
    return 0;
}
