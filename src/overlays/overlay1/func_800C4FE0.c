#include "types.h"
#include "fixmul.h"

typedef struct Body {
    u8 pad00[0x14];
    s32 flags;
    u8 pad18[0x14];
    s32 unk_2C;
    s32 unk_30;
} Body;

typedef struct Obj {
    u8 pad00[0x24];
    Body *body;
} Obj;

#include "frame_delta.h"
extern s32 func_8002E99C(s32);
extern s16 func_800B9208(s32 *);
extern s32 func_8002E7A0(s32, s32);
extern void func_800B9274(s16, s32 *, s32);

void func_800C4FE0(Obj *obj, s32 *push, s32 scale, s32 limitSq)
{
    s32 vec[4];
    s32 step[4];
    s32 limit;
    s32 i;
    s32 t;
    s32 k;
    s32 a;

    obj->body->flags &= ~0x20;
    limit = limitSq;
    limitSq = FIXMUL8(limitSq, limitSq);
    for (i = 0; i < D_8008A5B4; i++) {
        vec[0] = obj->body->unk_2C;
        vec[1] = obj->body->unk_30;
        t = func_8002E99C(FIXMUL8(vec[0], vec[0]) + FIXMUL8(vec[1], vec[1]));
        a = func_800B9208(vec);
        k = func_8002E7A0(t, limit);
        k = FIXMUL8(k, k);
        func_800B9274(a, step, FIXMUL8(k, scale));
        vec[0] -= step[0];
        vec[1] -= step[1];
        obj->body->unk_2C = vec[0];
        obj->body->unk_30 = vec[1];
        vec[0] += push[0];
        vec[1] += push[1];
        t = FIXMUL8(vec[0], vec[0]) + FIXMUL8(vec[1], vec[1]);
        if (t <= limitSq) {
            obj->body->unk_2C = vec[0];
            obj->body->unk_30 = vec[1];
        }
    }
}
