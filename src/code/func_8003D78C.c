#include "types.h"

typedef struct AudioChannelState {
    volatile s32 field00;
    volatile s32 field04;
    u8 pad08[0x10];
    volatile u32 flags18;
} AudioChannelState;

extern void *D_80064A00;
extern s32 D_800734F8;
extern AudioChannelState *D_80087B6C;
extern s32 D_80084F60[];
extern u8 D_800885F0[];
extern s32 D_800712C8;
extern s32 func_80004B40(void);
extern void func_8004CDA8(void *entry, s32 value, s32 count);

void func_8003D78C(void)
{
    s32 value;
    s32 i;
    AudioChannelState *state;
    s32 current;

    if (D_80064A00 == 0) return;
    while (D_800734F8 != -1) {
        state = D_80087B6C;
        if ((state->flags18 & 5) != 0) {
            value = state->field00;
            value -= 3;
            if (value < 0) {
                value = 0;
            }
            state->field04 = value;
            state->field00 = state->field04;
            i = func_80004B40();
            do {
                current = func_80004B40();
            } while (i == current);
            if (value == 0) {
                D_80087B6C->flags18 |= 8;
            }
        } else {
            D_800734F8 = -1;
        }
    }
    i = 1;
    do {
        if (D_80084F60[i] != 0) {
            func_8004CDA8(&D_800885F0[i * 0x18], 0, 1);
            D_80084F60[i] = 0;
        }
    } while (i-- != 0);
    D_800712C8 = 0;
}
