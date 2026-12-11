#include "types.h"
#include "fixmul.h"
/* original inline asm: FIXMUL8 from fixmul.h only. */

typedef struct Body {
    u8 pad00[0x1C];
    s32 x;
    s32 y;
    s32 z;
    u8 pad28[4];
    s32 vx;
    s32 vy;
} Body;

typedef struct Actor Actor;
struct Actor {
    u8 pad00[0xC];
    s16 attribute;
    u8 pad0E[0x16];
    Body *body;
    u8 pad28[0x18];
    Actor *target;
    u8 pad44[0x5C];
    s32 result;
};

typedef struct Vec4i {
    s32 x;
    s32 y;
    s32 z;
    s32 w;
} Vec4i;

extern s32 D_80080C10;
extern s16 D_80089320;

extern s32 func_8002E7A0(s32, s32);
extern s32 func_8002E828(s32);
extern s32 func_8002E848(s32);
extern s32 func_8002E890(s32, s32);
extern s32 func_8002E99C(s32);
extern s16 func_800B9208(Vec4i *);

void func_800D6314(Actor *actor)
{
    Vec4i delta;
    Vec4i velocity;
    s32 numerator;
    s32 second;
    s32 distance;
    s32 angle;
    s32 target_speed;
    s32 denominator;
    s32 difference;
    s32 speed;
    s32 speed_flag;
    s32 total;
    Actor *target;

    target = actor->target;
    delta.x = (actor->body->x - target->body->x) >> 4;
    delta.y = (actor->body->y - target->body->y) >> 4;
    distance = func_8002E99C(FIXMUL8(delta.x, delta.x) + FIXMUL8(delta.y, delta.y));
    speed = ((actor->attribute << 7) + 0x1A8F5) >> 4;
    if (D_80089320 == -1) {
        speed = FIXMUL8(speed, 0x11000);
    }
    if (D_80080C10 & 0x40) {
        speed = FIXMUL8(speed, 0x14000);
    }
    velocity.x = target->body->vx >> 4;
    velocity.y = target->body->vy >> 4;
    {
        s32 first;

        target_speed = func_8002E99C(FIXMUL8(velocity.x, velocity.x) + FIXMUL8(velocity.y, velocity.y));
        first = FIXMUL8(distance, speed);
        total = speed + target_speed;
        first = func_8002E7A0(first, total);
        second = func_8002E7A0(FIXMUL8(distance, target_speed), total);
        angle = func_800B9208(&delta);
        if (second < 0) {
            target_speed = -target_speed;
        }
        difference = func_800B9208(&velocity);
        difference -= angle;
        if (second < 0) {
            target_speed = -target_speed;
        }
        if (((difference + 0x3FF) & 0xFFF) >= 0x800) {
            difference = (0x7FF - difference) & 0xFFF;
        }
        numerator = FIXMUL8(func_8002E848(difference), second);
        denominator = func_8002E828(difference);
        if ((denominator >> 8) == 0) {
            denominator = 0x100;
        }
        difference = func_8002E890(first, func_8002E7A0(numerator, denominator));
        angle = (angle - 0x7FF) & 0xFFF;
        actor->result = (angle - difference) & 0xFFF;
    }
}
