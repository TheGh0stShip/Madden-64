#include "types.h"
#include "fixmul.h"
/* original-inline-asm: FIXMUL8 expands to inline asm in fixmul.h (original_inline_asm). */

typedef struct Body {
    u8 pad0[0x1C];
    s32 x;
    s32 y;
    u8 pad24[0x2C - 0x24];
    s32 vx;
    s32 vy;
} Body;

typedef struct Actor {
    u8 pad0[0xE];
    u8 xE;
    u8 padF[0x24 - 0xF];
    Body *body;
    u8 pad28[0x66 - 0x28];
    u8 x66;
    u8 pad67[0x98 - 0x67];
    s32 x98;
    struct Actor *x9C;
} Actor;

extern Body *D_80086178;
extern s32 D_80084F34;

extern s32 func_800D5D2C(Actor *actor, s32 *delta);
extern s16 func_800B9208(s32 *delta);
extern s16 func_800C157C(Actor *actor);

void func_800DB1A4(Actor *self)
{
    s32 delta[3];
    Actor *target;
    s32 scale;
    s32 diff;
    s32 k;

    if (self->x9C == 0) {
        return;
    }
    target = self->x9C;
    delta[1] = target->body->y - self->body->y;
    delta[0] = target->body->x - self->body->x;
    scale = func_800D5D2C(self, delta);
    scale += 0x4000;

    diff = (func_800B9208(&self->body->vx) - func_800C157C(target)) & 0xFFF;
    if (diff >= 0x800) {
        diff = 0xFFF - diff;
    }
    if (diff < 0x156) {
        diff = 0;
    } else {
        diff = (func_800C157C(self) - func_800C157C(target)) & 0xFFF;
        if (diff >= 0x800) {
            diff = 0xFFF - diff;
        }
    }
    diff = (diff >> 6) + (k = (scale >> 13) + 12);
    delta[0] += FIXMUL8(target->body->vx * diff, scale);
    delta[1] += FIXMUL8(target->body->vy * diff, scale);

    if (!(self->x66 & 2)) {
        if (((func_800C157C(target) + 0x2AA) & 0xFFF) < 0x555) {
            if (target->body->y - self->body->y < -0x100000) {
                delta[1] = delta[1] / 2;
            } else {
                delta[1] += 0x80000;
            }
        } else {
            if (target->body->y - self->body->y < -0x100000) {
                delta[1] += 0x100000;
            } else {
                delta[1] += 0x80000;
            }
        }
    } else {
        if (((func_800C157C(target) + 0x2AA) & 0xFFF) < 0x555) {
            if (target->body->y - self->body->y > 0) {
                delta[1] += -0x40000;
            } else if (((func_800C157C(self) + 0x2AA) & 0xFFF) < 0x555) {
                delta[1] += -0x40000;
            }
        } else {
            if (target->body->y - self->body->y > -0x200000) {
                delta[1] += 0xC0000;
            } else {
                delta[1] = (delta[1] + 0xC0000) / 2;
            }
        }
    }

    scale = self->x66 & 1;
    if (self->x9C->body->x - D_80086178->x < 0) {
        scale ^= 1;
    }
    if (scale == 0) {
        delta[0] += -0x100000 + (self->xE << 10);
    } else {
        delta[0] += 0x100000 - (self->xE << 10);
    }
    if (self->body->y <= D_80084F34 - 0x200000) {
        if (delta[1] < 0) {
            delta[1] = 0;
        }
    }
    self->x98 = func_800B9208(delta);
}
