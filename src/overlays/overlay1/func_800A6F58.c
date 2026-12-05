#include "types.h"

extern s32 D_800854A4;
extern u16 D_8008B674;
extern u32 D_80080C10;

extern void func_8009BB00(void);
extern void func_800A365C(s32);
extern void func_8009E0CC(void);
extern void func_800A2BAC(s32);

void func_800A6F58(void)
{
    s32 state = D_800854A4;

    switch (state) {
        case 1:
            D_800854A4 = 0;
            break;
        case 0:
            return;
        default:
            D_800854A4 = 0;
            break;
    }

    func_8009BB00();
    if (!(D_80080C10 & 0x4000)) {
        D_8008B674 = 15;
    }
    func_800A365C(0);
    func_8009E0CC();
    func_800A2BAC(0);
}
