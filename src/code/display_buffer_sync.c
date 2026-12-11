#include "types.h"

extern volatile u16 D_8008B070;
extern volatile u16 D_80089516;
extern u32 D_800855D8[];
extern volatile u32 D_80086170[];
extern u8 D_8008B398[];
extern u32 func_8004E1F8(void);
extern void func_8004CF48(void *context, u32 value, u32 count);

void display_buffer_sync(void)
{
    u32 *buffer;
    u32 current;

    if ((D_8008B070 & 1) == 0) {
        return;
    }

    buffer = &D_800855D8[D_80089516 ^ 1];
    current = func_8004E1F8();
    if (*buffer == current) {
        D_80086170[D_80089516 ^ 1] = 0;
        D_8008B070 &= ~1;
        func_8004CF48(D_8008B398, 0, 1);
    }
}
