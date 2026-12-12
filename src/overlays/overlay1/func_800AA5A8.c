#include "types.h"
#include "../../../include/fixmul.h"
/* original-inline-asm: FIXMUL expands to inline asm in fixmul.h. */

extern s32 func_8002E848(s32 angle);
extern s32 func_8002E828(s32 angle);

void func_800AA5A8(s32 *output, s32 *origin, s32 distance, u16 pitch, u16 yaw, u8 flip)
{
    s32 pitchSin = func_8002E848(pitch);
    s32 pitchCos = func_8002E828(pitch);
    s32 yawSin = func_8002E848(yaw);
    s32 yawCos = func_8002E828(yaw);
    s32 reach;

    if (flip) {
        reach = FIXMUL(pitchSin, distance);
    } else {
        reach = FIXMUL(-pitchSin, distance);
    }
    output[0] = FIXMUL(reach, yawSin) + origin[0];
    output[1] = FIXMUL(reach, yawCos) + origin[1];
    output[2] = FIXMUL(-distance, pitchCos) + origin[2];
}
