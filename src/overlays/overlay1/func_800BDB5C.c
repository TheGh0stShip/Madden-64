#include "types.h"
#include "../../../include/fixmul.h"
/* original-inline-asm: FIXMUL expands to inline asm in fixmul.h. */

typedef struct Projectile {
    u8 pad0[0x1C];
    s32 x;
    s32 y;
    s32 vz;
    u8 pad28[4];
    s32 dirX;
    s32 dirY;
    s32 z;
    u8 pad38[8];
    s32 gravity;
} Projectile;

extern s32 func_8002E99C(s32 value);
extern s32 func_8002E7A0(s32 a, s32 b);

void func_800BDB5C(Projectile *p, s32 *out)
{
    s32 t;

    if (p->vz != 0) {
        t = func_8002E99C(FIXMUL8(p->z, p->z) + (FIXMUL8(-p->gravity, -p->vz) << 1));
        t = func_8002E7A0(-t - p->z, -p->gravity);
        out[0] = FIXMUL8(p->dirX, t);
        out[1] = FIXMUL8(p->dirY, t);
        out[0] = p->x + out[0];
        out[1] = p->y + out[1];
        out[2] = t;
    } else {
        out[0] = p->x;
        out[1] = p->y;
        out[2] = 0;
    }
}
