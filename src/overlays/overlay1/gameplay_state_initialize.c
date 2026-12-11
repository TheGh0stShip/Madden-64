#include "types.h"
extern u32 D_80080C10;
extern u8 D_80084F70;
extern s16 D_80085288;
extern s16 D_800857F0;
extern u8 D_80085BFA;
extern s16 D_80087758;
extern u16 D_80087A60;
extern u16 D_80087AAC;
extern s16 D_80087B5E;
extern s16 D_800892A8;

void func_800A0364(void)
{
    D_80085288 = 50;
    D_80087758 = 25;
    D_800892A8 = 50;
    D_80087B5E = 50;
    D_800857F0 = 0;
    D_80085BFA = 0;
    D_80084F70 = 0;
    D_80087AAC = D_80087A60;
    D_80080C10 &= ~0x600;
}
