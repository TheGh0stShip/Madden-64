#include "types.h"

extern s16 D_80084F34;
extern s16 D_80089480;
extern s16 D_80089482;
extern s16 D_80089484;
extern s16 D_80089486;
extern s16 D_80089488;
extern s16 D_8008948A;
void func_800D6A50(void) {
    s32 base = D_80084F34;
    s16 t = base + 0x10;
    s32 a = base + 0xA0;
    s16 c = base - 0x20;
    s32 out;

    D_80089484 = t;
    D_80089482 = t;
    D_80089480 = c;
    if (a > 0x370) {
        a = 0x370;
    }
    out = a;
    a = base + 0x140;
    D_80089488 = out;
    D_80089486 = out;
    if (a > 0x3C0) {
        a = 0x3C0;
    }
    D_8008948A = a;
}
