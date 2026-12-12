#include "types.h"
#include "../../../include/fixmul.h"
/* original-inline-asm: FIXMUL expands to inline asm in fixmul.h. */

extern s32 func_8002E828(s16 angle);
extern s32 func_8002E848(s16 angle);

void func_800BD998(s16 angle, s32 *out, s32 length)
{
    out[0] = FIXMUL8(length, func_8002E848(angle));
    out[1] = FIXMUL8(length, func_8002E828(angle));
}
