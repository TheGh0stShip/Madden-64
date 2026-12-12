#include "types.h"
#include "../../../include/fixmul.h"
/* original-inline-asm: FIXMUL expands to inline asm in fixmul.h. */

typedef struct State {
    u8 pad00[0x1E];
    u8 unk_1E;
    u8 pad1F[0xD];
    s32 unk_2C;
    u16 unk_30;
    s16 unk_32;
    u8 pad34[4];
    struct State *unk_38;
} State;

typedef struct {
    u8 pad00[0x16];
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
extern u16 func_80031964(void);
extern void func_8004178C(s32);
extern void encoded_mode_dispatch(State *, u8, u8);
extern void runtime_checkpoint_refresh(State *);

s32 func_800BA0C8(Obj *a, Obj *b, u16 arg2) {
    s32 dx;
    s32 dy;
    s32 nx;
    s32 ny;
    s32 dot;
    s32 len;
    s32 impulse;
    s32 tangent;
    s32 tmp;
    s32 ma;
    s32 mb;
    s16 power;

    dx = b->unk_2C - a->unk_2C;
    dy = b->unk_30 - a->unk_30;
    nx = a->unk_1C - b->unk_1C;
    ny = a->unk_20 - b->unk_20;
    dot = FIXMUL8(dy, ny);
    tmp = FIXMUL8(dx, nx);
    dot += tmp;
    if (dot < 0) {
        return 0;
    }
    len = func_8002E99C(FIXMUL8(nx, nx) + FIXMUL8(ny, ny));
    if (len < 0x800) {
        len = 0x800;
    }
    impulse = func_8002E7A0(dot, len);
    if (a->unk_48->mode == 0 && b->unk_48->mode == 0 && a->unk_10->unk_1E != b->unk_10->unk_1E) {
        power = impulse / 4800;
        if (power < 10) {
            power = 10;
        } else {
            func_8004178C(power);
        }
        power += (a->unk_3C + b->unk_3C) / 32;
        {
            s32 n = power;
            if (n >= 0x1F) {
                if (n >= 0x33) {
                    n = 0x32;
                }
                n -= 0x14;
                n *= 3;
                encoded_mode_dispatch(a->unk_10, n + 0x1E, n / 6 + 4);
            }
        }
        {
            s32 n = power;
            if (n >= 0x1F) {
                if (n >= 0x33) {
                    n = 0x32;
                }
                n -= 0x14;
                n *= 3;
                encoded_mode_dispatch(b->unk_10, n + 0x1E, n / 6 + 4);
            }
        }
        a->unk_10->unk_30 += power;
        b->unk_10->unk_30 += power;
        a->unk_10->unk_32 = power;
        b->unk_10->unk_32 = power;
        a->unk_10->unk_38 = b->unk_10;
        b->unk_10->unk_38 = a->unk_10;
        if (a->unk_10 == D_8008A058) {
            runtime_checkpoint_refresh(b->unk_10);
        }
        if (b->unk_10 == D_8008A058) {
            runtime_checkpoint_refresh(a->unk_10);
        }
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
    tmp = dot + ((impulse * arg2) >> 4);
    b->unk_2C = func_8002E7A0(FIXMUL8(tangent, ny) + FIXMUL8(dot, nx), len) + a->unk_2C;
    b->unk_30 = func_8002E7A0(FIXMUL8(dot, ny) - FIXMUL8(tangent, nx), len) + a->unk_30;
    a->unk_2C += func_8002E7A0(FIXMUL8(tmp, nx), len);
    a->unk_30 += func_8002E7A0(FIXMUL8(tmp, ny), len);
    a->unk_2C += FIXMUL8(a->unk_2C, func_80031964() & 0x3FFF);
    a->unk_30 += FIXMUL8(a->unk_30, func_80031964() & 0x3FFF);
    if (a->unk_48->mode == 0 && a->unk_10->unk_2C == 0xB0006) {
        if (a->unk_24 != 0) {
            a->unk_2C /= 2;
            a->unk_30 /= 2;
        }
        if (a->unk_34 > 0 && a->unk_10->unk_32 != 0) {
            a->unk_34 = 0;
        }
    }
    if (b->unk_48->mode == 0 && b->unk_10->unk_2C == 0xB0006) {
        if (b->unk_24 != 0) {
            b->unk_2C /= 2;
            b->unk_30 /= 2;
        }
        if (b->unk_34 > 0 && b->unk_10->unk_32 != 0) {
            b->unk_34 /= 2;
        }
    }
    return 1;
}
