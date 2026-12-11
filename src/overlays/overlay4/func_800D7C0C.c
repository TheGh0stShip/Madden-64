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
    s32 vz;
} Body;

typedef struct Actor {
    u8 pad0[0xC];
    s16 speed;
    u8 skill;
    u8 padF[0x1F - 0xF];
    u8 role;
    u8 pad20[4];
    Body *body;
    u16 flags;
    u8 pad2A[0x64 - 0x2A];
    u8 state;
    u8 pad65[0x8C - 0x65];
    s32 heading;
    s32 target_x;
    s32 target_y;
    s32 mode;
    s32 angle;
    s32 delay;
} Actor;

typedef struct Message {
    u8 type;
    u8 value;
    u8 pad[2];
} Message;

extern s16 D_800894FC;
extern s16 D_800857F0;
#include "frame_delta.h"
extern u16 D_8008A5B2;
extern s32 D_80080C10;
extern Actor *D_8008A058;
extern s32 D_80087A70;
extern s32 D_80087A74;
extern Body *D_80086178;
extern s32 D_80084F34;
extern s32 D_80084F30;
extern s8 D_80085A48[];
extern s16 D_80089320;
extern s8 D_8008B310[];
extern Actor *D_80080C2C;
extern s32 D_800880C8;

int abs(int value);

extern void func_800E1C98(void);
extern s16 func_800C0EE0(Actor *actor);
extern void func_800E1A84(Actor *actor, Message *message);
extern void func_800E1BCC(Actor *actor, Message *message);
extern s32 func_8002E99C(s32 value);
extern s16 func_800B9208(s32 *delta);
extern void func_800B9274(s16 angle, s32 *out, s32 length);
extern s16 func_800C157C(Actor *actor);
extern s32 func_8002E7A0(s32 a, s32 b);
extern s32 func_8002E828(s32 angle);
extern s32 func_8002E848(s32 angle);
extern s32 func_8002E890(s32 a, s32 b);
extern u16 func_80031A1C(s32 range);
extern void func_800C9750(Actor *actor);
extern void func_800C0018(Actor *actor, s16 angle, s32 mode);
extern void func_800C058C(Actor *actor, s16 angle, s16 facing, s32 rate);

s32 func_800D7C0C(Actor *actor)
{
    Message message;
    s32 target[3];
    s32 delta[3];
    s32 step[3];
    s32 aim[3];
    s32 lead[3];
    s32 dist;
    s32 speed;
    s32 heading;
    s32 rel;
    s32 bearing;
    s32 lead_speed;
    s32 range;
    s32 base;
    s32 time;
    s32 eta;
    s32 limit;
    s32 cross;
    s32 time_y;
    s32 turn;
    s32 sine;
    s32 cosine;
    s32 i;
    s32 ax;
    s32 ay;
    s32 near;
    s32 throw;
    s16 facing;
    Body *body;
    s32 mid_y;

    if (actor->flags & 1) {
        return 0;
    }
    if (D_800894FC != 0 && D_800857F0 == 0) {
        func_800E1C98();
        return 1;
    }
    if (func_800C0EE0(actor) == 1) {
        return 0;
    }
    actor->delay -= D_8008A5B4;
    if (actor->delay < 0) {
        actor->mode = 0;
        actor->delay = (0xFF - actor->skill) >> 6;
        if ((D_8008A5B2 != 5 || (D_80080C10 & 1)) && (actor->flags & 8)) {
            message.type = 0x11;
            func_800E1A84(actor, &message);
            return 1;
        }
        if (D_8008A058 != 0) {
            delta[0] = (actor->body->x - D_8008A058->body->x) >> 4;
            delta[1] = (actor->body->y - D_8008A058->body->y) >> 4;
            dist = func_8002E99C(FIXMUL8(delta[0], delta[0]) + FIXMUL8(delta[1], delta[1]));
            base = actor->speed;
            range = base + 0x2C;
            target[0] = D_8008A058->body->vx >> 4;
            target[1] = D_8008A058->body->vy >> 4;
            speed = func_8002E99C(FIXMUL8(target[0], target[0]) + FIXMUL8(target[1], target[1]));
            heading = func_800B9208(target);
            rel = heading;
            if (D_80085A48[actor->role] == 7) {
                range = base - 0x38;
            } else if (heading > 0x600 && heading < 0xA00) {
                range = base + 0x608;
            }
            if (dist < 0x400000 && ((heading + 0x200) & 0xFFF) < 0x400) {
                if (((func_800C157C(actor) + 0x200) & 0xFFF) != 0) {
                    range += 0x96;
                }
            }
            lead_speed = (range * 128 + 0x1A8F5) >> 4;
            bearing = func_800B9208(delta);
            if (actor->heading > 0) {
                rel = ((rel - actor->heading) * 4 + rel) & 0xFFF;
            }
            rel -= bearing;
            range = FIXMUL8(dist, lead_speed);
            range = func_8002E7A0(range, lead_speed + speed);
            eta = func_8002E7A0(FIXMUL8(dist, speed), lead_speed + speed);
            if (((rel + 0x3FF) & 0xFFF) >= 0x800) {
                rel = (0x7FF - rel) & 0xFFF;
            }
            cosine = FIXMUL8(func_8002E848(rel), eta);
            sine = func_8002E828(rel);
            if (sine / 256 == 0) {
                sine = 0x100;
            }
            sine = func_8002E890(range, func_8002E7A0(cosine, sine));
            bearing = (bearing - 0x7FF) & 0xFFF;
            actor->angle = (bearing - sine) & 0xFFF;
            func_800B9274(actor->angle, step, lead_speed);
            step[0] = target[0] - step[0];
            step[1] = target[1] - step[1];
            if (step[0] >> 8) {
                time = func_8002E7A0(delta[0], step[0]);
            } else {
                time = 0;
            }
            time_y = 0;
            if (step[1] >> 8) {
                time_y = func_8002E7A0(delta[1], step[1]);
            }
            if (time < time_y) {
                time = time_y;
            }
            if (time < 0) {
                time = 0;
            }
            if (time > 0x1E00000) {
                time = 0x1E00000;
            }
            target[0] = FIXMUL8(target[0], time << 4);
            target[1] = FIXMUL8(target[1], time << 4);
            target[0] += D_8008A058->body->x;
            target[1] += D_8008A058->body->y;
            actor->heading = heading;
        } else {
            if (D_80087A70 != 0x7FFFFFFF) {
                if (D_8008A5B2 != 3 && D_8008A5B2 != 7) {
                    target[0] = D_80087A70;
                    target[1] = D_80087A74;
                    if (D_8008A5B2 == 5 && actor->body->y < D_80084F34 - 0x600000 && !(D_80080C10 & 8)) {
                        target[0] = actor->target_x;
                        target[1] = actor->target_y + 0x33333;
                    }
                } else {
                    target[0] = actor->target_x;
                    target[1] = actor->target_y + 0x33333;
                }
            } else {
                target[0] = D_80086178->x;
                target[1] = D_80086178->y;
            }
            delta[0] = (actor->body->x - target[0]) >> 4;
            delta[1] = (actor->body->y - target[1]) >> 4;
            dist = func_8002E99C(FIXMUL8(delta[0], delta[0]) + FIXMUL8(delta[1], delta[1]));
            actor->angle = (func_800B9208(delta) + 0x800) & 0xFFF;
            time = func_8002E7A0(dist, ((actor->speed + 0x24) * 128 + 0x1A8F5) >> 4);
            actor->heading = -1;
        }
        if (D_8008A058 != 0) {
            if (dist > 0x40000) {
                limit = 0;
                if (target[0] > 0x1900000) {
                    limit = 0x1900000;
                } else if (target[0] < -0x1900000) {
                    limit = -0x1900000;
                }
                if (limit != 0) {
                    body = D_8008A058->body;
                    if (body->vx >> 8) {
                        cross = func_8002E7A0(limit - body->x, body->vx);
                        range = FIXMUL8(D_8008A058->body->vy, cross) + D_8008A058->body->y;
                        if (time >> 8) {
                            cross = func_8002E7A0(cross, time);
                            mid_y = FIXMUL8(target[1] - actor->body->y, cross) + actor->body->y;
                            target[0] = limit;
                            target[1] = (range - mid_y) / 2 + mid_y;
                            step[0] = limit - actor->body->x;
                            step[1] = target[1] - actor->body->y;
                            actor->angle = func_800B9208(step);
                        }
                    }
                }
            }
            limit = 0x3200000;
            if (target[1] > limit) {
                if (actor->body->y <= 0x31FFFFF) {
                    i = target[1] - D_8008A058->body->y;
                    if (i >> 8) {
                        sine = func_8002E7A0(limit - D_8008A058->body->y, i);
                        target[0] = FIXMUL8(sine, target[0] - D_8008A058->body->x) + D_8008A058->body->x;
                        target[1] = limit;
                        step[0] = target[0] - actor->body->x;
                        step[1] = limit - actor->body->y;
                        actor->angle = func_800B9208(step);
                    }
                } else {
                    target[1] = limit;
                    step[0] = target[0] - actor->body->x;
                    step[1] = limit - actor->body->y;
                    actor->angle = func_800B9208(step);
                }
            }
        }
        actor->target_x = target[0];
        actor->target_y = target[1];
        switch (D_80085A48[actor->role]) {
        case 6:
            if (!(D_80080C10 & 8) && delta[1] > 0x30000 && dist > 0x80000) {
                if (((actor->angle + 0x3FF) & 0xFFF) >= 0x800 && actor->angle < 0x7FF) {
                    actor->angle = 0x7FF - (0x7FF - actor->angle) / 2;
                }
            }
            break;
        case 9:
            actor->mode = 1;
            break;
        case 8:
            if (D_80089320 == -1) {
                if (time > 0xB40000) {
                    if (((actor->angle + 0x200) & 0xFFF) < 0x400) {
                        actor->angle = 0;
                    } else {
                        actor->angle = 0x7FF;
                    }
                }
            } else {
                for (i = 0; i < 11; i++) {
                    if (D_8008B310[i] == actor->role) {
                        break;
                    }
                }
                aim[0] = (5 - i) * 0x300000;
                if (D_80087A70 != 0x7FFFFFFF) {
                    aim[0] += D_80087A70;
                } else {
                    aim[0] += D_80086178->x;
                }
                if (abs(aim[0]) <= 0x1800000) {
                    aim[0] -= actor->body->x;
                    if (((actor->angle + 0x200) & 0xFFF) < 0x201) {
                        aim[1] = 0xF00000;
                    } else {
                        aim[1] = -0xF00000;
                    }
                    actor->angle = func_800B9208(aim);
                }
            }
            break;
        }
        if (D_8008A058 != 0 && D_800857F0 == 0) {
            facing = func_800B9208(delta);
            throw = 0;
            turn = (facing - func_800B9208(&D_8008A058->body->vx)) & 0xFFF;
            if (turn > 0x800) {
                turn = 0xFFF - turn;
            }
            if (turn >= 0x156) {
                aim[0] = FIXMUL8(D_8008A058->body->vx, 0x8000);
                aim[1] = FIXMUL8(D_8008A058->body->vy, 0x8000);
                aim[0] = delta[0] - aim[0];
                aim[1] = delta[1] - aim[1];
            } else {
                aim[0] = delta[0];
                aim[1] = delta[1];
            }
            ax = aim[0];
            if (ax < 0) {
                ax = -ax;
            }
            ay = aim[1];
            if (ay < 0) {
                ay = -ay;
            }
            if (ax < ay) {
                ay = ay + ax / 2;
            } else {
                ay = ax + ay / 2;
            }
            if (ay < 0x20000) {
                throw = 1;
            } else if (ay < 0x30000 && func_80031A1C(100) < 5) {
                throw = 1;
            }
            if (throw == 1 && func_80031A1C(8) < 2) {
                message.type = 5;
                actor->angle = (func_800B9208(aim) + 0x800) & 0xFFF;
                message.value = actor->angle >> 4;
                func_800E1BCC(actor, &message);
                return 1;
            }
            if (dist < 0x20000 && (D_80080C10 & 0x40)) {
                if (actor->body->y > D_8008A058->body->y && D_8008A058->state == 0xE) {
                    if (func_80031A1C(10) == 0) {
                        func_800C9750(actor);
                        return 1;
                    }
                }
            }
        }
        if (D_8008A5B2 == 7) {
            if (D_80086178->y > actor->body->y) {
                return 1;
            }
            if (dist > 0x30000) {
                if (abs(actor->body->x - D_80084F30) < 0x300000 && func_80031A1C(10) == 0) {
                    func_800C9750(actor);
                    return 1;
                }
            }
        }
        if (D_80080C10 & 0x100) {
            near = 0;
            if (dist < 0x40000) {
                if (D_80080C2C != 0) {
                    near = D_80080C2C == D_8008A058;
                }
                if (D_80086178->z < 0x200000 && D_80086178->vz > 0) {
                    near = 1;
                }
                if (near && func_80031A1C(2) == 0) {
                    lead[0] = D_80086178->x - actor->body->x;
                    lead[1] = D_80086178->y - actor->body->y;
                    if (lead[0] < 0) {
                        lead[1] -= 0x100000;
                    } else {
                        lead[1] += 0x100000;
                    }
                    message.type = 5;
                    lead[1] += 0x100000;
                    message.value = (u16)func_800B9208(lead) >> 4;
                    func_800E1BCC(actor, &message);
                    return 1;
                }
            }
        }
    }
    if (D_8008A5B2 == 5 && D_80087A70 != 0x7FFFFFFF && D_800880C8 != 0) {
        ax = actor->body->x - D_80087A70;
        if (ax < 0) {
            ax = -ax;
        }
        ay = actor->body->y - D_80087A74;
        if (ay < 0) {
            ay = -ay;
        }
        if (ax < ay) {
            ay = ay + ax / 2;
        } else {
            ay = ax + ay / 2;
        }
        if (ay <= 0xA00000) {
            actor->mode = 1;
        }
    }
    if (actor->angle >= 0) {
        if (actor->mode == 0) {
            func_800C0018(actor, actor->angle, 0);
        } else {
            func_800C058C(actor, actor->angle, actor->angle, 0x9999);
        }
    }
    return 0;
}
