#include "types.h"
#include "fixmul.h"

typedef struct {
    u8 pad0[0x24];
    s32 unk_24;
    u8 pad28[0x2C - 0x28];
    s32 unk_2C;
    s32 unk_30;
    s32 unk_34;
} Cam;

typedef struct {
    u8 pad0[0x24];
    Cam *unk_24;
} Player;

s32 func_80031A1C(s32);
u16 func_80031964(void);
s32 func_800B9208(s32 *);
void func_800B9274(s16, s32 *, s32);
extern u16 D_80080C14;
extern Cam *D_80086178;
extern s16 D_80086E28[3];
extern Player *D_8008B330;

void func_800C7590(Player *arg0) {
    s32 angle;
    s32 dist;
    s32 ax;
    s32 az;
    Cam *cam;

    D_8008B330 = arg0;
    D_80080C14 = (D_80080C14 & 0xFFFA) | 2;
    D_80086E28[0] = func_80031A1C(0x111) - 0x88;
    D_80086E28[1] = func_80031A1C(0x111) - 0x88;
    D_80086E28[2] = func_80031A1C(0x111) - 0x88;
    angle = func_800B9208(&D_80086178->unk_2C);
    ax = D_80086178->unk_2C;
    if (ax < 0) {
        ax = -ax;
    }
    az = D_80086178->unk_30;
    if (az < 0) {
        az = -az;
    }
    if (ax < az) {
        dist = az + ax / 2;
    } else {
        dist = ax + az / 2;
    }
    if ((u16)func_80031A1C(100) < 50) {
        angle = (angle + func_80031A1C(0xFF) - 0x7F) & 0xFFF;
        cam = D_80086178;
        cam->unk_34 = FIXMUL8(cam->unk_34, 0xF000 - (func_80031964() >> 2));
        if (D_80086178->unk_34 < 0) {
            D_80086178->unk_34 = -D_80086178->unk_34 / 3;
        }
    } else {
        angle = (angle + func_80031A1C(0x800) - 0x400) & 0xFFF;
    }
    if (arg0 != 0 && (D_80086178->unk_24 < arg0->unk_24->unk_24 + 0x100000 || (u16)func_80031A1C(100) < 50)) {
        angle = (angle - 0x7FF) & 0xFFF;
        dist /= 16;
        if (D_80086178->unk_34 > 0) {
            D_80086178->unk_34 = -D_80086178->unk_34;
        }
    }
    dist = FIXMUL8(dist, 0x8000 - (u16)func_80031A1C(0x4000));
    func_800B9274(angle, &D_80086178->unk_2C, dist);
}
