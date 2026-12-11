#include "types.h"
#include "fixmul.h"
/* original inline asm: FIXMUL8 (include/fixmul.h) at +0x130 and +0x148. */

typedef struct Body {
    u8 pad00[0x1C];
    s32 x;
    s32 y;
} Body;

typedef struct Actor {
    u8 pad00[0x1E];
    u8 team;
    u8 pad1F[5];
    Body *body;
    u16 flags;
    u8 pad2A[0xC];
    s16 active;
    u8 pad38[0x64];
    s32 nearest;
} Actor;

extern Actor *D_8008A058;
extern s32 D_80087A70[2];
extern Body *D_80086178;
extern u16 D_8008B672;
extern Actor *D_80085040[2][22];

void func_800D5FA8(Actor *actor)
{
    s32 pos[4];
    s32 target_y;
    s32 best;
    s16 i;
    Actor *other;
    s32 ex;
    s32 ey;

    pos[0] = actor->body->x;
    pos[1] = actor->body->y;
    if (D_8008A058 != 0) {
        target_y = D_8008A058->body->y;
    } else if (D_80087A70[0] == 0x7FFFFFFF) {
        target_y = D_80086178->y;
    } else {
        target_y = D_80087A70[1];
    }
    target_y -= actor->body->y;
    if (target_y > -0x1400000 && target_y < 0x1000000) {
        best = 0x1000000;
        for (i = 0; i < D_8008B672 / 2; i++) {
            other = D_80085040[actor->team ^ 1][i];
            if (!(other->flags & 0x20) && other->active != 0) {
                ex = (other->body->x - pos[0]) >> 4;
                ey = (other->body->y - pos[1]) >> 4;
                target_y = FIXMUL8(ex, ex) + FIXMUL8(ey, ey);
                if (target_y < best) {
                    actor->nearest = i;
                    best = target_y;
                }
            }
        }
    }
}
