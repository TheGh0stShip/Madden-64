#include "types.h"

typedef struct Position {
    u8 pad00[0x1C];
    s32 x;
    s32 y;
} Position;

typedef struct Object {
    u8 pad00[0xE];
    u8 xE;
    u8 pad0F[0x13 - 0xF];
    u8 x13;
    u8 pad14[0x20 - 0x14];
    u8 x20;
    u8 pad21[0x24 - 0x21];
    Position *pos;
    u16 flags;
    u8 pad2A[0x40 - 0x2A];
    s32 handler;
    u8 pad44[0x48 - 0x44];
    s16 timer;
    u8 pad4A[0x8C - 0x4A];
    s32 x8C;
    s32 x90;
    s32 x94;
    s32 countdown;
    s32 x9C;
    s32 xA0;
    s32 xA4;
} Object;

typedef struct Message {
    u8 type;
    u8 parameter;
    u8 angle;
    u8 reserved;
} Message;

typedef struct Vec3 {
    s32 x;
    s32 y;
    s32 z;
} Vec3;

s32 func_800C0018(Object *, s16, s32);
void func_800C058C(Object *, s16, s16, s32);
s16 func_800C0EE0(Object *);
s16 func_800C157C(Object *);
s16 func_800B9208(Vec3 *);
s16 func_800CC238(Object *);
s16 func_800CC4A0(Object *);
s32 func_800CC5C4(Object *, s16);
s32 func_800CC61C(Object *);
s32 func_800CC68C(Object *, s32, s32);
s32 func_800D4A74(Object *);
s32 func_800D4F84(Object *);
void func_800E1A84(Object *, Message *);
s32 func_800E1C98(Object *);

extern s32 D_80080C10;
extern Position *D_80086178;
extern s32 D_80084F30;
extern s32 D_80084F34;
extern s16 D_800894FC;
extern Object *D_8008A058;
extern u16 D_8008A5B2;
#include "frame_delta.h"

s32 func_800D1E38(Object *object) {
    Message message;
    Vec3 target;
    Vec3 delta;
    s16 result;
    s32 saved;
    s32 handler;
    s16 angle;
    s32 limit;
    u16 flags;

    if (object == D_8008A058) {
        func_800CC61C(object);
        message.type = 9;
        message.parameter = 0;
        message.angle = 0;
        func_800E1A84(object, &message);
        return 1;
    }
    flags = object->flags;
    if (flags & 1) {
        return 0;
    }
    if (D_800894FC != 0) {
        func_800E1C98(object);
        return 1;
    }
    if (!(flags & 8)) {
        message.type = 0x12;
        func_800E1A84(object, &message);
        return 1;
    }
    if (D_80080C10 & 8) {
        message.type = 0x11;
        func_800E1A84(object, &message);
        return 1;
    }
    if (func_800C0EE0(object) == 1) {
        func_800CC61C(object);
        return 0;
    }
    if (object->timer != 0) {
        return 0;
    }

    saved = object->handler;
    result = 0;
    handler = saved;
    if (saved != 0) {
        result = func_800CC238(object);
    } else {
        handler = func_800D4F84(object);
        if (handler != 0) {
            object->handler = handler;
            if (func_800CC4A0(object) != 0) {
                func_800CC68C(object, handler, 1);
            }
        }
    }
    if (result != 0) {
        func_800CC5C4(object, result);
        object->handler = saved;
        return 0;
    }

    if (object->x94 == 1) {
        if (D_80086178->x < D_80084F30 - 0x400000 || D_80084F30 + 0x400000 < D_80086178->x) {
            object->x94 = 0;
        }
        if (object->x90 < object->pos->y) {
            target.x = D_80084F30;
            target.y = D_80084F34 - 0x900000;
            target.x = object->pos->x - target.x;
            target.y = object->pos->y - target.y;
            angle = func_800B9208(&target);
            {
                s32 forward = angle;
                s32 heading;

                switch (forward < 0x800) {
                    case 0:
                        heading = (s16)forward;
                        break;
                    case 1:
                    default:
                        heading = forward;
                        break;
                }
                func_800C058C(object, (heading - 0x800) & 0xFFF, angle, object->x8C);
            }
            object->handler = saved;
            return 0;
        }
        object->x90 = 0x7FFFFFFF;
        if (handler != 0) {
            object->countdown -= D_8008A5B4;
            if (object->countdown < 0) {
                object->countdown = ((0xFF - ((object->x13 + object->xE) >> 1)) >> 5) + 2;
                func_800D4A74(object);
            }
            if (object->xA0 >= 0) {
                delta.x = D_80084F30;
                delta.y = D_80084F34 - 0x800000;
                delta.x -= object->pos->x;
                delta.y -= object->pos->y;
                if (delta.y < 0) {
                    angle = (func_800B9208(&delta) - 0x7FF) & 0xFFF;
                } else {
                    angle = object->xA0;
                }
                func_800C058C(object, object->xA0, angle, 0xCCCC);
                object->handler = saved;
                return 0;
            }
            object->handler = saved;
            return 0;
        }
        object->xA0 = -1;
        if (D_8008A5B2 == 5 && !(D_80080C10 & 1)) {
            message.type = 0x12;
            func_800E1A84(object, &message);
            return 1;
        }
        angle = func_800C157C(object);
        if (object->xA4 >= 0) {
            object->xA4 -= D_8008A5B4;
            if (object->xA4 <= 0) {
                object->xA4 = -20;
            }
            func_800C058C(object, (angle + 1080) & 0xFFF, angle, 0x6666);
        } else {
            object->xA4 = D_8008A5B4 + object->xA4;
            if (object->xA4 >= 0) {
                object->xA4 = 20;
            }
            func_800C058C(object, (angle - 1080) & 0xFFF, angle, 0x6666);
        }
    } else {
        object->countdown -= D_8008A5B4;
        if (object->countdown < 0) {
            object->countdown = ((0xFF - ((object->x13 + object->xE) >> 1)) >> 5) + 2;
            if (handler != 0) {
                func_800D4A74(object);
            } else {
                limit = D_80086178->x;
                if (limit > 0x1300000) {
                    limit = 0x1300000;
                } else if (limit < -0x1300000) {
                    limit = -0x1300000;
                }
                if ((u32)(object->x20 - 5) < 5) {
                    target.x = limit - (object->x20 - 7) * 0x180000 + 0x300000;
                    target.y = D_80084F34 - 0x300000;
                } else {
                    target.x = limit;
                    target.y = D_80084F34;
                }
                target.x -= object->pos->x;
                target.y -= object->pos->y;
                object->xA0 = func_800B9208(&target);
            }
        }
    }
    if (object->xA0 >= 0) {
        func_800C0018(object, object->xA0, 0);
    }
    object->handler = saved;
    return 0;
}
