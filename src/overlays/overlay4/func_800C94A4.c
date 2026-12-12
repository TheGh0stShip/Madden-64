#include "types.h"
#include "fixmul.h"
/* original_inline_asm: FIXMUL8 expands to the original inline asm macro in fixmul.h. */

typedef struct {
    u8 pad0[0x2C];
    s32 unk2C;
    s32 unk30;
    s32 unk34;
} S6178;

extern s32 func_8002E828(s32);
extern s32 func_8002E848(s32);
extern s32 func_8002E99C(s32);
extern s32 func_80031964(void);
extern s32 func_80031A1C(s32);
extern s32 func_800B9208(void *);
extern void func_800B9274(s16, s32 *, s32);
extern void func_800C8058(void);
extern u16 D_80080C14;
extern s16 D_80085A38[3];
extern S6178 *D_80086178;
extern s16 D_800861B0;
extern s16 D_80086CC0[2];
extern s16 D_80086DD0[2];
extern s16 D_80086E28[3];
extern s16 D_800876E0[3];

void func_800C7C04(void) {
    s32 speed;
    s32 c;
    s32 h;
    s32 up;
    s32 a;
    s32 t;
    s32 len;
    s16 oy;
    s16 ang;
    u16 flags;

    speed = func_8002E99C(FIXMUL8(D_80086178->unk2C, D_80086178->unk2C) +
                          FIXMUL8(D_80086178->unk30, D_80086178->unk30));
    h = D_80086178->unk34 = -(D_80086178->unk34 / 4);
    if (h < 0) {
        h = -h;
    }
    if (speed + h / 16 < 0x800) {
        D_80086178->unk34 = 0;
        D_80086178->unk30 = 0;
        D_80086178->unk2C = 0;
        D_80086E28[2] = 0;
        D_80086E28[1] = 0;
        D_80086E28[0] = 0;
        D_80080C14 = 0;
        D_80085A38[0] = D_800876E0[0];
        D_80085A38[1] = D_800876E0[1];
        D_80085A38[2] = D_800876E0[2];
    } else if (speed + h / 2 < 0x30000) {
        if (!(D_80080C14 & 4)) {
            func_800C8058();
        }
    }

    flags = D_80080C14;
    if (flags & 1) {
        D_80080C14 = (flags & 0xFFFE) | 2;
        D_80086178->unk2C -= D_80086178->unk2C / 4;
        D_80086178->unk30 -= D_80086178->unk30 / 4;
    } else if (flags & 2) {
        s32 dir;

        dir = func_800B9208(&D_80086178->unk2C);
        { s32 i; for (i=0;i<0;i++){} }
        { u16 d = D_800876E0[0]; s32 s;
        D_80086E28[2] -= D_80086E28[2] >> 2;
        D_80086E28[1] = -D_80086E28[2] / 2;
        h = (d & 0x7FF) - (speed >> 10); }
        if (h < 0) {
            h = 0;
        }
        ang = (dir + func_80031A1C(0xE3) - 0x71) & 0xFFF;
        up = speed;
        c = func_8002E828(h);
        D_80086E28[0] = FIXMUL8(c, (s32)(u16)(func_80031964() | 0x4000)) >> 10;
        speed = FIXMUL8(speed, func_8002E828(h));
        if (speed < 0) {
            speed = up / 2;
        }
        up = FIXMUL8(up, 0x8000);
        D_80086178->unk34 = FIXMUL8(up, func_8002E848(h) / 2) + D_80086178->unk34 / 2;
        dir = ang;
        func_800B9274(dir, &D_80086178->unk2C, speed);
    } else if (flags & 4) {
        c = func_80031A1C(0x200);
        a = func_800B9208(&D_80086178->unk2C) + (c += 0xFF00);
        len = speed;
        D_80086E28[2] = -(len >> 10);
        t = len >> 7;
        D_800861B0 = t;
        oy = D_80085A38[1];
        D_80085A38[1] = -a + 0x400;
        D_80086CC0[1] = D_80085A38[1] - t;
        D_80086DD0[1] = D_80085A38[1] + t;
        D_80086E28[0] = (s16)t >> 3;
        D_80086E28[1] = (s16)t >> 3;
        D_800876E0[1] = a + (D_800876E0[1] - oy);
        D_80086CC0[0] = D_80085A38[0] - t;
        D_80086DD0[0] = D_80085A38[0] + t;
        func_800B9274(a, &D_80086178->unk2C, len);
    }
}
