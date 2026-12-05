#include "script_motion.h"

void func_80040C04(s16 *script, u32 *position, ScriptMotion *state)
{
    s16 loaded;
    s32 opcode;

    if (state->remaining != 0) {
        state->remaining--;
        return;
    }

    loaded = script[*position];
    opcode = loaded;
    switch (opcode & 0xF000) {
    case 0x0000:
        state->value = loaded & 0xFFF;
        break;
    case 0x1000:
        state->remaining = loaded & 0xFFF;
        break;
    case 0x2000:
        goto restart;
    case 0x3000:
    case 0x4000:
    case 0x5000:
    case 0x6000:
    case 0x7000:
    case 0x8000:
    case 0x9000:
        break;
    default:
        return;
    }
    (*position)++;
    return;

restart:
    *position = 0;
    state->value = state->restart_value;
    func_80040C04(script, position, state);
}
