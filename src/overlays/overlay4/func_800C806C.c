#include "types.h"

typedef struct {
    u8 pad0[0x2C];
    s32 unk2C;
    s32 unk30;
    s32 unk34;
} S6178;

extern s32 func_8002E890(s32, s32);
extern s16 func_800B9208(void *);
extern u16 D_80080C14;
extern s16 D_80085A38[3];
extern S6178 *D_80086178;
extern s16 D_800861B0;
extern s16 D_80086CC0[3];
extern s16 D_80086DD0[3];
extern s16 D_80086E28[3];
extern s16 D_800876E0[3];

void func_800C806C(s16 arg0, s16 arg1) {
    s32 ax;
    s32 ay;
    s32 d;
    s32 tmp;

    D_80080C14 = (D_80080C14 & 0xFFF9) | 1;
    D_80086CC0[2] = 0;
    D_80086DD0[2] = 0;
    D_80086E28[2] = arg0;
    ax = D_80086178->unk2C;
    if (ax < 0) {
        ax = -ax;
    }
    ay = D_80086178->unk30;
    if (ay < 0) {
        ay = -ay;
    }
    if (ax < ay) {
        d = ay + ax / 2;
    } else {
        d = ax + ay / 2;
    }
    D_80085A38[0] = D_800876E0[0] = 0x800 - func_8002E890(D_80086178->unk34, d);
    D_80085A38[1] = D_800876E0[1] = -func_800B9208(&D_80086178->unk2C);
    tmp = (u16)arg1 >> 2;
    D_80086E28[0] = tmp;
    D_80086E28[1] = tmp;
    D_80086CC0[1] = D_800876E0[1] - arg1;
    D_80086DD0[1] = D_800876E0[1] + arg1;
    D_800861B0 = arg1;
    D_80086CC0[0] = D_800876E0[0] - arg1;
    D_80086DD0[0] = D_800876E0[0] + arg1;
}
