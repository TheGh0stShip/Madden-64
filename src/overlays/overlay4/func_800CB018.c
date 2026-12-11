#include "types.h"
#include "fixmul.h"

typedef struct Body {
    u8 pad0[0x14];
    s32 flags;      /* 0x14 */
    u8 pad18[0x1C - 0x18];
    s32 x;          /* 0x1C */
    s32 y;          /* 0x20 */
    s32 z;          /* 0x24 */
    u8 pad28[0x2C - 0x28];
    s32 vx;         /* 0x2C */
    s32 vy;         /* 0x30 */
    s32 vz;         /* 0x34 */
} Body;

typedef struct Actor {
    u8 pad0[0x24];
    Body *body;     /* 0x24 */
    u16 flags;      /* 0x28 */
} Actor;

typedef struct ActorEvent {
    u8 type;
    u8 accepted;
    u8 running;
    u8 pad;
} ActorEvent;

extern u16 D_8008A5B2;
extern Body *D_80086178;
extern s32 D_80084F34;
extern s32 func_8002E99C(s32 value);
extern s32 func_8002E7A0(s32 num, s32 den);
extern s16 func_800B9208(s32 *delta);
extern s16 func_800C157C(Actor *actor);
extern u16 func_800C0D00(Actor *actor, s32 action);
extern void func_800C0BBC(Actor *actor, s32 action);
extern void func_800C0C8C(Actor *actor, s32 action);
extern void func_800E1BCC(Actor *actor, ActorEvent *event);

#define AT_SIDELINE(actor) \
    (((actor)->body->x < -0x1680000 && func_800C157C(actor) > 0x800) || \
     ((actor)->body->x > 0x1680000 && func_800C157C(actor) < 0x800))

#define TRY_ACCEPT(action) \
    do { \
        result = func_800C0D00(actor, action); \
        if (result != 0) { \
            event.accepted = 0; \
        } \
    } while (0)

void func_800C9778(Actor *actor, s32 allow_deep)
{
    ActorEvent event;
    s32 delta[3];
    s32 result;
    s32 running;
    s32 speed;
    s32 ball_speed;
    s32 moving;
    s32 ball_heading;
    s32 heading;
    s32 angle;
    s32 distance;
    s32 t;
    s32 height;
    s32 behind;
    s32 turn_angle;
    s32 open;

    result = 0;
    running = 0;
    if (D_8008A5B2 == 3) {
        event.type = 0x28;
        speed = func_8002E99C(FIXMUL8(actor->body->vx, actor->body->vx) + FIXMUL8(actor->body->vy, actor->body->vy));
        ball_speed = func_8002E99C(FIXMUL8(D_80086178->vx, D_80086178->vx) + FIXMUL8(D_80086178->vy, D_80086178->vy));
        if ((ball_speed >> 8) == 0) {
            ball_speed = 0x100;
        }
        delta[0] = actor->body->x - D_80086178->x;
        delta[1] = actor->body->y - D_80086178->y;
        moving = speed > 0x11D39;
        if (moving) {
            s32 lead;

            lead = func_8002E7A0(func_8002E99C(FIXMUL8(delta[0] >> 4, delta[0] >> 4) + FIXMUL8(delta[1] >> 4, delta[1] >> 4)) << 4,
                              ball_speed) >> 16;
            delta[0] += lead * actor->body->vx;
            delta[1] += lead * actor->body->vy;
        }
        ball_heading = func_800B9208(&D_80086178->vx);
        heading = func_800B9208(delta);
        distance = func_8002E99C(FIXMUL8(delta[0] >> 4, delta[0] >> 4) + FIXMUL8(delta[1] >> 4, delta[1] >> 4)) << 4;
        angle = (ball_heading - heading) & 0xFFF;
        if (angle >= 0x800) {
            angle = 0xFFF - angle;
        }
        t = func_8002E7A0(distance, ball_speed);
        t >>= 16;
        height = t * t / 2;
        height = D_80086178->z + D_80086178->vz * t - height * 0xD00;
        turn_angle = (heading - func_800C157C(actor)) & 0xFFF;
        behind = turn_angle > 0x800;
        if (!moving) {
            event.accepted = 1;
            open = ((angle >= 0x2AB) | (distance > 0x400000)) ^ 1;
            if (height <= 0xFFFFF) {
                if (open == 1) {
                    TRY_ACCEPT(9);
                }
                if (result == 0) {
                    func_800C0BBC(actor, 0x30);
                }
            } else if ((height <= 0x23FFFF) | (allow_deep == 0)) {
                if (open == 1) {
                    result = func_800C0D00(actor, 0xA);
                }
                if (result == 0) {
                    if ((actor->flags & 8) && actor->body->y < D_80084F34) {
                        return;
                    }
                    func_800C0BBC(actor, 0x30);
                }
            } else {
                event.type = 0x17;
                if (open == 1 && func_800C0D00(actor, 8)) {
                    actor->body->flags |= 0x10000;
                }
            }
        } else {
            running = 1;
            event.accepted = 1;
            open = ((angle >= 0x556) | (distance > 0x400000)) ^ 1;
            if (height <= 0x7FFFF) {
                if (behind) {
                    if (open == 1) {
                        TRY_ACCEPT(0x24);
                    }
                    if (result == 0) {
                        func_800C0C8C(actor, 0x2E);
                    }
                } else {
                    if (open == 1) {
                        TRY_ACCEPT(0x23);
                    }
                    if (result == 0) {
                        func_800C0C8C(actor, 2);
                    }
                }
            } else if (height <= 0x1BFFFF) {
                if (behind) {
                    if (open == 1) {
                        if (AT_SIDELINE(actor)) {
                            result = func_800C0D00(actor, 0x1E);
                        }
                        if (result == 0) {
                            result = func_800C0D00(actor, 0x26);
                        }
                    }
                    if (result == 0) {
                        func_800C0C8C(actor, 0x2E);
                    }
                } else {
                    if (open == 1) {
                        if (AT_SIDELINE(actor)) {
                            result = func_800C0D00(actor, 0x1D);
                        }
                        if (result == 0) {
                            result = func_800C0D00(actor, 0x25);
                        }
                    }
                    if (result == 0) {
                        func_800C0C8C(actor, 2);
                    }
                }
            } else if ((height <= 0x27FFFF) | (allow_deep == 0)) {
                if (behind) {
                    if (open == 1) {
                        if (AT_SIDELINE(actor)) {
                            result = func_800C0D00(actor, 0x1E);
                        }
                        if (result == 0) {
                            result = func_800C0D00(actor, 0x22);
                        }
                    }
                    if (result == 0) {
                        func_800C0C8C(actor, 0x2E);
                    }
                } else {
                    if (open == 1) {
                        if (AT_SIDELINE(actor)) {
                            result = func_800C0D00(actor, 0x1D);
                        }
                        if (result == 0) {
                            result = func_800C0D00(actor, 0x21);
                        }
                    }
                    if (result == 0) {
                        func_800C0C8C(actor, 2);
                    }
                }
            } else {
                event.type = 0x17;
                if (behind) {
                    if (open != 1) {
                        goto send;
                    }
                    if ((result = func_800C0D00(actor, 0x20)) != 0) {
                        actor->body->flags |= 0x10000;
                    }
                    if (result == 0) {
                        if ((result = func_800C0D00(actor, 8)) != 0) {
                            actor->body->flags |= 0x10000;
                        }
                    }
                } else {
                    if (open != 1) {
                        goto send;
                    }
                    if ((result = func_800C0D00(actor, 0x1F)) != 0) {
                        actor->body->flags |= 0x10000;
                    }
                    if (result == 0) {
                        if ((result = func_800C0D00(actor, 8)) != 0) {
                            actor->body->flags |= 0x10000;
                        }
                    }
                }
            }
        }
    } else {
        event.type = 0x17;
    }
send:
    if (event.type == 0x28) {
        event.running = running;
    }
    func_800E1BCC(actor, &event);
}
