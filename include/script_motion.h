#ifndef MADDEN64_SCRIPT_MOTION_H
#define MADDEN64_SCRIPT_MOTION_H

#include "types.h"

typedef struct ScriptMotion {
    u32 value;
    u8 pad04[0x20];
    s32 step;
    u8 pad28[0x20];
    u32 remaining;
    u8 pad4C[0x20];
    u32 restart_value;
} ScriptMotion;

void func_80040C04(s16 *script, u32 *position, ScriptMotion *state);
void interface_runtime_prepare(s16 *script, u32 *position, ScriptMotion *state);

#endif
