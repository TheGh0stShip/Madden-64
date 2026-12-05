#include "types.h"

extern void* volatile D_800726D0;
extern void* func_80033174(s32 arena, u16 count, s32 size);

void func_800BDC9C(u16 count) {
    D_800726D0 = func_80033174(0, count, 0x18);
}
