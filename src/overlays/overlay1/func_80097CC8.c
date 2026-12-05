#include "types.h"

extern s16 D_80086CF2;
extern s32 D_80086D80;
extern s32 D_80086D84;
extern s32 D_80086D88;
extern s32 func_8009CA08(void);
extern void func_800A365C(s32);

void func_800935A4(s32 arg0)
{
    if (D_80086CF2 == 0 && func_8009CA08() != 0) {
        func_800A365C(6);
        D_80086D80 = 1;
        D_80086D84 = (u8)arg0;
        D_80086D88 = 0;
    }
}
