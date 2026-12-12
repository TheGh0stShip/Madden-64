#include "types.h"
#include "../../../include/fixmul.h"
/* original-inline-asm: FIXMUL expands to inline asm in fixmul.h. */

f32 sqrtf(f32 value);
#pragma intrinsic(sqrtf)

typedef struct Obj {
    u8 pad0[0x18]; s32 unk18; u8 pad1C[0x24 - 0x1C]; s32 unk24; u8 pad28[0x5C - 0x28];
    u16 unk5C; u8 pad5E[2]; s16 unk60; u8 pad62[2]; u16 unk64; u8 pad66[0x98 - 0x66]; s32 unk98;
} Obj;

s32 func_8002E7A0(s32, s32);
s32 func_8002E828(s16);
s32 func_8002E848(s16);
extern f64 D_80001608;
extern f64 D_80001610;
extern s32 D_8007A1E0;
extern s32 D_8007A1E4;
extern s32 D_8007A1E8;
extern f32 D_8007A1EC;
extern f32 D_8007A1F0;
extern f32 D_8007A1F4;
extern f32 D_8007A1F8;
extern s32 D_8007A1FC[3];
extern s16 D_8007A20C;

void func_800E286C(Obj *arg0) {
    s32 t;
    s32 x;
    s32 y;
    f32 fx;
    f32 fy;
    f32 fz;
    f32 d;

    D_8007A20C = 0x800 - arg0->unk5C;
    t = func_8002E848(D_8007A20C);
    D_8007A1E8 = FIXMUL(arg0->unk24, t);
    D_8007A1E8 = func_8002E7A0(D_8007A1E8, func_8002E828(D_8007A20C));
    D_8007A1E0 = func_8002E848(arg0->unk60);
    D_8007A1E4 = func_8002E828(arg0->unk60);
    x = FIXMUL(D_8007A1E4, D_8007A1E8);
    y = FIXMUL(D_8007A1E0, D_8007A1E8);
    D_8007A1FC[0] = x;
    D_8007A1FC[1] = y;
    D_8007A1FC[2] = 0;
    fx = (f32)D_8007A1FC[0] * D_80001608;
    fy = (f32)D_8007A1FC[1] * D_80001608;
    fz = (f32)D_8007A1FC[2] * D_80001608;
    D_8007A1F4 = fz;
    arg0->unk64 = arg0->unk5C;
    D_8007A1F4 = fz * fz;
    D_8007A1EC = fx;
    D_8007A1F0 = fy;
    D_8007A1EC = fx * fx;
    D_8007A1F0 = fy * fy;
    D_8007A1F8 = d = sqrtf(fx * fx + fy * fy + fz * fz);
    arg0->unk18 = arg0->unk98 = d * D_80001610;
}
