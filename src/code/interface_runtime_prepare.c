#include "script_motion.h"

void interface_runtime_prepare(s16 *script, u32 *position, ScriptMotion *state)
{
    s16 instruction;

    if (script == 0) {
        return;
    }
    if (state->remaining != 0) {
        state->remaining--;
        state->value += state->step;
        return;
    }

    instruction = script[*position];
    switch (instruction & 0xF000) {
    case 0x0000: {
        s32 step = ((instruction & 0xFFF) << 16) / 1000;
        u32 value = state->value + step;
        state->step = step;
        state->value = value;
        (*position)++;
        break;
    }
    case 0x7000: {
        s32 step = -((instruction & 0xFFF) << 16) / 1000;
        u32 value = state->value + step;
        state->step = step;
        state->value = value;
        (*position)++;
        break;
    }
    case 0x9000: {
        s32 wide = instruction & 0xFFF;
        s32 step;
        (*position)++;
        wide += script[*position] * 4096;
        wide = (s32)((u32)wide << 16) / 1000;
        step = -wide;
        state->step = step;
        state->value += step;
        (*position)++;
        break;
    }
    case 0x8000: {
        s32 wide = instruction & 0xFFF;
        if (wide & 0x800) {
            wide |= -0x800;
        }
        (*position)++;
        wide += script[*position] * 4096;
        wide = (s32)((u32)wide << 16) / 1000;
        state->step = wide;
        state->value += wide;
        (*position)++;
        break;
    }
    case 0x1000: {
        u32 value = state->value;
        s32 step = state->step;
        state->remaining = instruction & 0xFFF;
        value += step;
        state->value = value;
        (*position)++;
        break;
    }
    case 0x2000:
        *position = 0;
        state->value = state->restart_value;
        interface_runtime_prepare(script, position, state);
        return;
    case 0x4000:
        state->remaining = instruction & 0xFFF;
        *position = state->remaining;
        func_80040C04(script, position, state);
        return;
    case 0x3000:
    case 0x5000:
    case 0x6000:
        (*position)++;
        break;
    }
}
