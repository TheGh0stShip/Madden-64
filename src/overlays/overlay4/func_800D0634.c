#include "types.h"
#include "fixmul.h"

typedef struct Body {
    u8 pad0[0x1C];
    s32 x;
    s32 y;
    s32 z;
    u8 pad28[4];
    s32 vx;
    s32 vy;
} Body;

typedef struct Actor {
    u8 pad0[0xE];
    u8 skill;
    u8 padF[0x24 - 0xF];
    Body *body;
    u16 flags;
    u8 pad2A[0x8C - 0x2A];
    s32 timer;
    u8 pad90[0x9C - 0x90];
    s32 angle;
    s32 delay;
} Actor;

typedef struct Message {
    u8 type;
    u8 value;
    u8 pad[2];
} Message;

extern Message D_80000B90;
extern s16 D_800894FC;
#include "frame_delta.h"
extern u16 D_8008A5B2;
extern s32 D_80080C10;
extern s32 D_80087A70;
extern s32 D_80087A74;
extern Body *D_80086178;
extern s32 D_80084F34;
extern s16 D_80086CB2;

extern void func_800E1C98(Actor *actor);
extern void func_800E1A84(Actor *actor, Message *message);
extern s32 func_800D5D2C(Actor *actor, s32 *delta);
extern s32 func_800D5DDC(void);
extern s16 func_800B9208(s32 *delta);
extern void func_800B9274(s16 angle, s32 *out, s32 length);
extern void func_800C0018(Actor *actor, s16 angle, s32 mode);
extern void func_800C9778(Actor *actor, s32 mode);

s32 func_800D0634(Actor *actor)
{
    Message message = D_80000B90;
    s32 delta[3];
    s32 lead[3];
    s32 value;
    s32 skill;
    s32 dist;
    s16 dir_a;
    s32 dir_b;
    s32 ax;
    s32 ay;

    if (actor->flags & 1) {
        return 0;
    }
    if (D_800894FC != 0) {
        func_800E1C98(actor);
        return 1;
    }
    actor->timer -= D_8008A5B4;
    if (actor->timer < 0) {
        actor->timer = 0;
    }
    actor->delay -= D_8008A5B4;
    if (actor->delay < 0) {
        skill = 0xFF - actor->skill;
        actor->delay = skill >> 4;
        if ((actor->flags & 8) || !(D_80080C10 & 4)) {
            actor->delay = skill >> 5;
        }
        if (D_8008A5B2 == 5 && (actor->flags & 8)) {
            message.type = 0x11;
        }
        if (D_80087A70 == 0x7FFFFFFF) {
            func_800E1A84(actor, &message);
            return 1;
        }
        delta[0] = D_80087A70 - actor->body->x;
        delta[1] = D_80087A74 - actor->body->y;
        if (!(actor->flags & 8)) {
            lead[0] = D_80086178->x - D_80087A70;
            lead[1] = D_80086178->y - D_80087A74;
            value = func_800D5D2C(actor, delta);
            value -= value / 5;
            if (value < func_800D5DDC() + 0x2000) {
                func_800B9274(func_800B9208(lead), lead, 0x180000);
                delta[0] += lead[0];
                delta[1] += lead[1];
                if (D_80087A74 < D_80084F34 && actor->body->y < D_80084F34) {
                    delta[1] = 0;
                }
            } else {
                delta[1] += FIXMUL8(value, 0x300000);
                if (D_80087A74 < D_80084F34 && actor->body->y < D_80084F34) {
                    delta[1] = 0;
                }
            }
            if (FIXMUL8(delta[0] >> 4, delta[0] >> 4) + FIXMUL8(delta[1] >> 4, delta[1] >> 4) > 0xFFFF) {
                actor->angle = func_800B9208(delta);
            } else {
                actor->angle = -1;
            }
        } else {
            if (FIXMUL8(delta[0] >> 4, delta[0] >> 4) + FIXMUL8(delta[1] >> 4, delta[1] >> 4) < 0x4000) {
                actor->angle = -1;
            } else {
                actor->angle = func_800B9208(delta);
            }
        }
    }
    if (actor->angle >= 0) {
        if (actor->angle < 0x7FF) {
            if (actor->body->x > 0x1780000) {
                actor->body->vx /= 2;
                if (actor->angle < 0x3FF) {
                    actor->angle = 0;
                } else {
                    actor->angle = 0x7FF;
                }
            }
        } else {
            if (actor->body->x < -0x1780000) {
                actor->body->vx /= 2;
                if (actor->angle < 0xBFF) {
                    actor->angle = 0x7FF;
                } else {
                    actor->angle = 0;
                }
            }
        }
        if (actor->body->y > 0x3A80000) {
            if (((actor->angle + 0x3FF) & 0xFFF) < 0x7FF) {
                actor->body->vy /= 2;
                if (actor->angle < 0x7FF) {
                    actor->angle = 0x3FF;
                } else {
                    actor->angle = 0xBFF;
                }
            }
        }
        func_800C0018(actor, actor->angle, 0);
    }
    if (D_80086CB2 >= 0x19) {
        return 0;
    }
    if ((D_80080C10 & 0x40000) && D_80086178->z <= 0x1A0000) {
        return 0;
    }
    delta[0] = D_80087A70 - actor->body->x;
    delta[1] = D_80087A74 - actor->body->y;
    if (!(actor->flags & 8)) {
        lead[0] = D_80086178->x - D_80087A70;
        lead[1] = D_80086178->y - D_80087A74;
        func_800B9274(func_800B9208(lead), lead, 0x100000);
        lead[0] /= 2;
        delta[0] += lead[0];
        delta[1] += lead[1];
        if (D_80087A74 < D_80084F34 && actor->body->y < D_80084F34) {
            delta[1] = 0;
        }
    }
    dist = FIXMUL8(delta[0] >> 4, delta[0] >> 4) + FIXMUL8(delta[1] >> 4, delta[1] >> 4);
    if (actor->flags & 8) {
        if (dist > 0x240000) {
            actor->angle = func_800B9208(delta);
            return 0;
        }
        if (D_80086CB2 < 8 && actor->timer == 0 && !(D_80080C10 & 0x40000)) {
            func_800C9778(actor, 1);
            return 0;
        }
    }
    if (dist < 0x190000) {
        dir_a = (u32)((func_800B9208(&D_80086178->vx) + 7) & 0xFFF) >> 8;
        lead[0] = actor->body->x - D_80086178->x;
        lead[1] = actor->body->y - D_80086178->y;
        ax = lead[0];
        if (ax < 0) {
            ax = -ax;
        }
        ay = lead[1];
        if (ay < 0) {
            ay = -ay;
        }
        if (ax < ay) {
            value = ay + ax / 2;
        } else {
            value = ax + ay / 2;
        }
        dir_b = ((func_800B9208(lead) + 7) & 0xFFF) >> 8;
        if (dir_a != dir_b && value > 0x17FFFF) {
            actor->angle = func_800B9208(delta);
            return 0;
        }
        lead[0] = (D_80086178->x - D_80087A70) >> 4;
        lead[1] = (D_80086178->y - D_80087A74) >> 4;
        lead[2] = FIXMUL8(lead[0], lead[0]) + FIXMUL8(lead[1], lead[1]);
        lead[0] = (D_80086178->x - actor->body->x) >> 4;
        lead[1] = (D_80086178->y - actor->body->y) >> 4;
        value = FIXMUL8(lead[0], lead[0]) + FIXMUL8(lead[1], lead[1]);
        if (value >= lead[2] || actor->timer != 0 || actor->body->y >= D_80087A74) {
            actor->angle = func_800B9208(delta);
            return 0;
        }
        if ((actor->flags & 8) || dir_a == dir_b) {
            func_800C9778(actor, 1);
        } else {
            func_800C9778(actor, 0);
        }
        return 0;
    }
    if (dist < 0x100000 && (actor->flags & 8) && actor->body->y >= D_80084F34) {
        delta[0] += D_80086178->vx << 3;
        delta[1] += D_80086178->vy << 3;
        message.type = 5;
        message.value = (u16)func_800B9208(delta) >> 4;
        func_800E1A84(actor, &message);
        return 1;
    }
    return 0;
}
