#include "types.h"

extern s8 D_80084FA8;
extern u8 FLAG;
s32 func_8009EC0C(s32 team);
void func_800DD514(void *resource);

s32 overlay5_conditional_null_dispatch(void) {
    if ((u16)func_8009EC0C(D_80084FA8)) {
        FLAG = 1;
        func_800DD514(0);
    }
    return 25;
}
