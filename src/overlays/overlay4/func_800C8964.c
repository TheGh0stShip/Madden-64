#include "types.h"
#include "fixmul.h"
/* original inline asm: FIXMUL8 (include/fixmul.h) at +0x54 and +0x70. */

typedef struct Ball {
    u8 pad00[0x1C];
    s32 x;
    s32 y;
    u8 pad24[8];
    s32 vx;
    s32 vy;
    s32 vz;
    u8 pad38[8];
    s32 gravity;
} Ball;

typedef union Fixed {
    s32 word;
    s16 whole;
} Fixed;

typedef struct Offset {
    Fixed x;
    Fixed y;
} Offset;

extern Ball *D_80086178;
extern s32 D_80087A70[2];
extern s16 D_800893A0;
extern s16 D_800878D2;
extern s16 D_80086CB2;

extern s32 func_8002E99C(s32);

void func_800C8964(Offset *offset, s32 speed)
{
    s32 distance;
    s32 vx;
    s32 vy;
    s32 time;
    Ball *ball;

    D_80087A70[0] = offset->x.word + D_80086178->x;
    D_80087A70[1] = offset->y.word + D_80086178->y;
    distance = func_8002E99C(FIXMUL8(offset->x.word >> 4, offset->x.word >> 4) +
                             FIXMUL8(offset->y.word >> 4, offset->y.word >> 4)) >> 12;
    D_800893A0 = -1;
    if (distance > 16) {
        if (distance >= 0xA0) {
            D_800893A0 = 0;
        }
        distance += distance / 4;
        vx = ((speed << 9) + 0x300) * offset->x.whole / distance;
        time = distance * 60 / speed;
        ball = D_80086178;
        ball->vx = vx << 5;
        vy = ((speed << 9) + 0x300) * offset->y.whole / distance;
        D_800878D2 = 0;
        D_80086CB2 = time;
        ball->vz = (ball->gravity * D_80086CB2) >> 5;
        D_80086CB2 >>= 4;
        ball->vy = vy << 5;
    } else {
        D_80086178->vx = 0;
        D_80086178->vy = 0;
        D_80086178->vz = 0;
    }
}
