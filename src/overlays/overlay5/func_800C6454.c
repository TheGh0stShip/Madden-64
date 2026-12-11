#include "types.h"

typedef struct StateC6454 {
    u8 pad00[0x50];
    u16 first_id;
    u16 second_id;
    u16 pad54;
    u16 mode;
} StateC6454;

s32 overlay5_random_event_select(void);
s16 func_800C61B8(s16 value);
s32 func_800C63A8(s32 value);
s32 func_80022538(u32 team, u32 roster, s32 first, s32 second);
s32 func_80022638(u32 team, u32 roster, s32 value, u32 occurrence);

s16 func_800C6454(StateC6454 *state, s16 value) {
    s16 handle;

    if (state->mode != 0) {
        if (state->mode == 1) {
            handle = overlay5_random_event_select();
        } else {
            handle = func_800C61B8(value);
        }
        if (handle & 0x8000) {
            handle = func_80022538(state->second_id, 3, handle & 0x7FFF, 1);
        } else {
            handle = func_80022538(state->second_id, 16, handle, 0);
        }
    } else {
        handle = func_80022638(state->first_id, 6, (s16)func_800C63A8(value), 0);
    }
    return handle;
}
