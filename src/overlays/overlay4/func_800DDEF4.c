#include "types.h"

extern u8 D_80085A48[11];

void func_800DDEF4(void) {
    s32 i = 10;
    u32 address = (u32)&D_80085A48[10];

    do {
        *(u8 *)address = 0;
        address--;
    } while (--i >= 0);
}
