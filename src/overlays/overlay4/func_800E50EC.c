#include "types.h"
#include "fixmul.h"
/* original inline asm: FIXMUL8 (include/fixmul.h) at +0xB0 and +0xD0. */

typedef struct Body {
    u8 pad00[0x1C];
    s32 x;
    s32 y;
} Body;

typedef struct Actor {
    u8 pad00[0xE];
    u8 rate;
    u8 pad0F[0x15];
    Body *body;
    u16 flags;
    u8 pad2A[0x62];
    union {
        s32 word;
        struct {
            s16 hi;
            s16 lo;
        } half;
    } angle;
    u8 pad90[0x10];
    s32 timer;
} Actor;

typedef struct Vec4i {
    s32 x;
    s32 y;
    s32 z;
    s32 w;
} Vec4i;

typedef struct Command {
    u8 kind;
    u8 value;
} Command;

extern Body *D_80086178;
extern s16 D_800894FC;
extern u16 D_8008A5B2;
#include "frame_delta.h"

extern void func_800E1C98(void);
extern void func_800E1BCC(Actor *, Command *);
extern s16 func_800B9208(Vec4i *);
extern void func_800C0018(Actor *, s32, s32);

s32 func_800E50EC(Actor *actor)
{
    Vec4i delta;
    Command command;
    u32 distance;

    if (actor->flags & 1) {
        return 0;
    }
    if (D_800894FC != 0) {
        func_800E1C98();
        return 1;
    }
    actor->timer -= D_8008A5B4;
    if (actor->timer < 0) {
        actor->timer = (0xFF - actor->rate) >> 3;
        delta.x = D_80086178->x - actor->body->x;
        delta.y = D_80086178->y - actor->body->y;
        if ((u16)(D_8008A5B2 - 4) >= 2) {
            distance = FIXMUL8(delta.x, delta.x) + FIXMUL8(delta.y, delta.y);
            if (distance - 0x04000000 <= 0x05000000) {
                command.kind = 5;
                command.value = func_800B9208(&delta) >> 4;
                func_800E1BCC(actor, &command);
                return 1;
            }
        }
        actor->angle.word = func_800B9208(&delta);
    }
    func_800C0018(actor, actor->angle.half.lo, 0);
    return 0;
}
