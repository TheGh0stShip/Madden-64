#include "types.h"
#include "fixmul.h"
/* original-inline-asm: FIXMUL8 expands to inline asm in fixmul.h (target contains 11 authentic FIXMUL8 blocks). */

typedef struct State {
    u8 pad00[0x1E];
    u8 unk_1E;
} State;

typedef struct {
    s16 unk_00;
    u8 pad02[8];
    s16 unk_0A;
    u8 pad0C[8];
    u16 unk_14;
    u16 mode;
} ObjectDescriptor;

typedef struct {
    u8 pad00[0x10];
    State *unk_10;
    u8 pad14[8];
    s32 unk_1C;
    s32 unk_20;
    s32 unk_24;
    u8 pad28[4];
    s32 unk_2C;
    s32 unk_30;
    s32 unk_34;
    u8 pad38[4];
    u16 unk_3C;
    s16 unk_3E;
    u8 pad40[8];
    ObjectDescriptor *unk_48;
} Obj;

extern State *D_8008A058;
extern s32 func_8002E7A0(s32, s32);
extern s32 func_8002E99C(s32);
extern void func_8004178C(s32);
extern void encoded_mode_dispatch(State *, u8, u8);
extern void object_mode_finalize(State *);

s32 func_800B9D38(Obj *a, Obj *b, u16 arg2) {
    s32 dx;
    s32 dy;
    s32 nx;
    s32 ny;
    s32 dot;
    s32 len;
    s32 impulse;
    s32 tangent;
    s32 ma;
    s32 mb;
    s16 power;
    s32 d0;
    s32 d1;
    s32 e0;
    s32 e1;

    power = 0;
    dx = b->unk_2C;
    dy = b->unk_30;
    nx = a->unk_1C - b->unk_1C;
    ny = a->unk_20 - b->unk_20;
    if (a->unk_48->unk_14 & 2) {
        s32 t;
        t = a->unk_48->unk_00;
        d0 = t << 16;
        e0 = a->unk_1C + d0;
        t = a->unk_48->unk_0A;
        e0 -= b->unk_1C;
        if (e0 < 0) {
            e0 = -e0;
        }
        d1 = t << 16;
        e1 = a->unk_1C + d1;
        e1 -= b->unk_1C;
        if (e1 < 0) {
            e1 = -e1;
        }
        if (e1 >= e0) {
            nx += d0;
        } else {
            nx += d1;
        }
    }
    dot = FIXMUL8(dy, ny);
    dot += FIXMUL8(dx, nx);
    if (dot < 0) {
        return 0;
    }
    len = func_8002E99C(FIXMUL8(nx, nx) + FIXMUL8(ny, ny));
    if (len < 0x800) {
        len = 0x800;
    }
    impulse = func_8002E7A0(dot, len);
    if (a->unk_48->mode == 3 && b->unk_48->mode == 0) {
        power = impulse / 4000;
        if (power < 15) {
            power = 15;
        } else {
            func_8004178C(power);
        }
        if (power > 0x50) {
            power = 0x50;
        }
        encoded_mode_dispatch(b->unk_10, power + 0x28, power / 8 + 10);
    }
    tangent = FIXMUL8(dx, ny) - FIXMUL8(dy, nx);
    tangent = func_8002E7A0(tangent, len);
    mb = (b->unk_3C + b->unk_3E - a->unk_3E) << 16;
    ma = (a->unk_3C + a->unk_3E - b->unk_3E) << 16;
    if (mb <= 0) {
        mb = 1;
    }
    if (ma <= 0) {
        ma = 1;
    }
    dot = func_8002E7A0(FIXMUL8(impulse, mb - ((ma * arg2) >> 4)), mb + ma);
    b->unk_2C = func_8002E7A0(FIXMUL8(tangent, ny) + FIXMUL8(dot, nx), len) + a->unk_2C;
    b->unk_30 = func_8002E7A0(FIXMUL8(dot, ny) - FIXMUL8(tangent, nx), len) + a->unk_30;
    if (power >= 0x10 && b->unk_10 != D_8008A058) {
        object_mode_finalize(b->unk_10);
    }
    return 1;
}
