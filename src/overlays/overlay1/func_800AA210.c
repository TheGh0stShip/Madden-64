#include "types.h"
#include "../../../include/fixmul.h"
/* original-inline-asm: FIXMUL expands to inline asm in fixmul.h. */

typedef struct Target {
    u8 pad0[0x1C];
    s32 x;
    s32 y;
} Target;

typedef struct Camera {
    u8 pad0[0xC];
    Target *target;
    u8 pad10[4];
    s32 unk14;
    s32 distance;
    s32 x;
    s32 y;
    u8 pad24[0x3C];
    s16 angle;
    u8 pad62[6];
    s16 angleLimit;
    u8 pad6A[6];
    s16 angleSpeed;
    u8 pad72[0x12];
    u16 flags;
    u8 pad86[0x32];
    s32 yMin;
    s32 yMax;
} Camera;

extern s32 func_8000C8EC(s32 flags);
extern s32 func_8002E828(s32 angle);
extern s32 func_8002E848(s32 angle);

void func_800A5AEC(Camera *camera)
{
    s32 angle;

    camera->angle += camera->angleSpeed;
    if (((camera->angleLimit - camera->angle) ^ camera->angleSpeed) < 0) {
        camera->angle = camera->angleLimit;
        camera->angleSpeed = 0;
        camera->flags &= ~4;
    }
    angle = camera->angle + 0x3FF;
    if (func_8000C8EC(camera->unk14) != 0) {
        camera->x = camera->target->x - FIXMUL8(camera->distance, func_8002E828(angle));
        camera->y = camera->target->y + FIXMUL8(camera->distance, func_8002E848(angle));
    } else {
        camera->x = camera->target->x + FIXMUL8(camera->distance, func_8002E828(angle));
        camera->y = camera->target->y - FIXMUL8(camera->distance, func_8002E848(angle));
    }
    if (camera->y > camera->yMax) {
        camera->y = camera->yMax;
    }
    if (camera->y < camera->yMin) {
        camera->y = camera->yMin;
    }
}
