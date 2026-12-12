#include "types.h"
#include "../../../include/fixmul.h"
/* original-inline-asm: FIXMUL expands to inline asm in fixmul.h. */

typedef struct CameraTarget {
    u8 pad0[0x1C];
    s32 x;
    s32 y;
    s32 z;
} CameraTarget;

typedef struct CameraOwner {
    u8 pad0[0x206];
    u16 flags;
} CameraOwner;

typedef struct Camera {
    u8 pad0[0xC];
    CameraTarget *target;
    u8 pad10[4];
    CameraOwner *owner;
    s32 distance;
    s32 pos[3];
    u8 pad28[4];
    s32 offset[3];
    u8 pad38[0xC];
    s32 distanceGoal;
    u8 pad48[8];
    s16 distanceSpeed;
    u8 pad52[6];
    s16 distanceLimit;
    u8 pad5A[2];
    s16 angle[3];
    u8 pad62[2];
    s16 angleSpeed[3];
    u8 pad6A[2];
    s16 angleGoal[3];
    u8 pad72[2];
    s16 angleStep[3];
    u8 pad7A[2];
    s16 angleLimit[3];
    u8 pad82[2];
    u16 status;
    u8 pad86[0x12];
    s32 distanceRate;
    s32 follow;
} Camera;

extern void func_800A5D6C(s32 *value, s32 *goal, s32 rate, s16 speed, s16 limit);
extern void func_800A5C78(s16 *value, s16 *goal, s16 speed, s16 step, s16 limit);
extern s32 func_8002E848(s32 angle);
extern s32 func_8002E828(s32 angle);

void func_800AA6F4(Camera *camera)
{
    s32 center[3];
    s32 pitchSin;
    s32 pitchCos;
    s32 yawSin;
    s32 yawCos;
    s32 reach;

    func_800A5D6C(&camera->distance, &camera->distanceGoal, camera->distanceRate, camera->distanceSpeed,
                  camera->distanceLimit);
    func_800A5C78(&camera->angle[0], &camera->angleGoal[0], camera->angleSpeed[0], camera->angleStep[0],
                  camera->angleLimit[0]);
    func_800A5C78(&camera->angle[1], &camera->angleGoal[1], camera->angleSpeed[1], camera->angleStep[1],
                  camera->angleLimit[1]);
    func_800A5C78(&camera->angle[2], &camera->angleGoal[2], camera->angleSpeed[2], camera->angleStep[2],
                  camera->angleLimit[2]);
    if (camera->follow != 0) {
        center[0] = camera->target->x + camera->offset[0];
        center[1] = camera->target->y + camera->offset[0];
        center[2] = camera->target->z + camera->offset[0];
    } else {
        center[0] = camera->offset[0];
        center[1] = camera->offset[1];
        center[2] = camera->offset[2];
    }
    pitchSin = func_8002E848(camera->angle[0]);
    pitchCos = func_8002E828(camera->angle[0]);
    yawSin = func_8002E848(camera->angle[2]);
    yawCos = func_8002E828(camera->angle[2]);
    if (camera->owner->flags & 0x100) {
        reach = FIXMUL(pitchSin, camera->distance);
    } else {
        reach = FIXMUL(-pitchSin, camera->distance);
    }
    camera->pos[0] = FIXMUL(reach, yawSin) + center[0];
    camera->pos[1] = FIXMUL(reach, yawCos) + center[1];
    camera->pos[2] = FIXMUL(-camera->distance, pitchCos) + center[2];
    camera->status &= ~0x28;
}
