#include "types.h"
#include "../../../include/fixmul.h"
/* original-inline-asm: FIXMUL expands to inline asm in fixmul.h. */

typedef struct Body {
    u8 pad0[0x1C];
    s32 x;
    s32 y;
    s32 z;
    u8 pad28[4];
    s32 vx;
    s32 vy;
    s32 vz;
    u8 pad38[8];
    s32 gravity;
} Body;

typedef struct Actor {
    u8 pad0[0xC];
    u16 id;
    u8 padE[0x16];
    Body *body;
} Actor;

extern Body *D_80086178;
extern s16 D_80086CB2;
extern u8 D_8008799E;
typedef struct Target {
    s32 x;
    s32 y;
} Target;

typedef struct PassInfo {
    u8 state;
    u8 pad1;
    s16 x;
    s16 y;
    u8 pad6[6];
    Actor *receiver;
} PassInfo;

extern Target D_80087A70;
extern PassInfo D_80087AB0;
extern Actor *D_80088714;
extern Actor *D_8008A3DC;

extern s32 func_8002E99C(s32 value);
extern s16 func_800B9208(s32 *delta);
extern void func_800B9274(s16 angle, s32 *out, s32 length);
extern void func_800B9820(Body *body);
extern void func_800C5F80(void);
extern void func_800C67CC(s32 a, s32 b);
extern void func_800C6330(s32 mode);

void func_800D54B0(Actor *passer, Actor *receiver)
{
    s32 delta[3];
    s32 frames;

    delta[0] = receiver->body->x - passer->body->x;
    delta[1] = receiver->body->y - passer->body->y;
    func_800B9274(func_800B9208(delta), delta, 0xC0000);
    D_80086178->x = passer->body->x + delta[0];
    D_80086178->y = passer->body->y + delta[1];
    func_800B9820(D_80086178);
    delta[0] = receiver->body->x - D_80086178->x;
    delta[1] = receiver->body->y - D_80086178->y;
    frames = func_8002E99C(FIXMUL8(delta[0] >> 4, delta[0] >> 4) + FIXMUL8(delta[1] >> 4, delta[1] >> 4)) >> 14;
    if (frames == 0) {
        frames = 2;
    }
    frames += frames / 2;
    delta[0] += receiver->body->vx * frames;
    delta[1] += receiver->body->vy * frames;
    D_80087A70.x = delta[0] + D_80086178->x;
    D_80087A70.y = delta[1] + D_80086178->y;
    func_800C6330(2);
    D_80087AB0.state = 7;
    D_80087AB0.x = D_80086178->x >> 16;
    D_80087AB0.y = D_80086178->y >> 16;
    D_80087AB0.receiver = receiver;
    func_800C5F80();
    D_80086178->z = 0x100000;
    D_80086178->vx = delta[0] / frames;
    D_80086178->vy = delta[1] / frames;
    D_80088714 = 0;
    D_80086CB2 = frames;
    D_80086178->vz = frames * D_80086178->gravity / 2;
    func_800C67CC(0xCC, 0);
    D_8008A3DC = receiver;
    D_8008799E = receiver->id;
}
