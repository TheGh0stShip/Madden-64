#include "types.h"

extern void* D_80071934;
extern s32 D_80071938;
extern u8 D_80071948;
extern u8 D_80071949;

void* func_80033174(s32 pool, s32 count, s32 stride);

void func_800B6CC0(void) {
    void** resource = &D_80071934;

    if (*resource == 0) {
        *resource = func_80033174(0, 20, 36);
        D_80071938 = 0;
        D_80071949 = 0;
        D_80071948 = 0;
    }
}
