#include "types.h"

extern u8 FLAG;
s32 func_8009EC0C(s32 team);
void func_800DD514(void *resource);

s32 overlay5_conditional_null_dispatch(s32 team) {
    if ((u16)func_8009EC0C(team)) {
        FLAG = 1;
        func_800DD514(0);
    }
    return 25;
}
