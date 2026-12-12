#include "types.h"
#include "fixmul.h"

#define ABS(x) ((x) < 0 ? -(x) : (x))
/* original-inline-asm: FIXMUL8 expands to inline asm in fixmul.h (original_inline_asm). */

typedef struct Body {
    u8 pad0[0x1C];
    s32 x;
    s32 y;
} Body;

typedef struct Obj {
    u8 pad0[0x21];
    u8 x21;
    u8 pad22[0x24 - 0x22];
    Body *body;
    u16 flags;
    u8 pad2A[0x2C - 0x2A];
    s32 x2C;
    s16 x30;
    u8 pad32[0x38 - 0x32];
    s32 x38;
    u8 pad3C[0x9C - 0x3C];
    s32 x9C;
    s32 xA0;
} Obj;

typedef struct Mask {
    u8 pad0[0xC];
    s32 bits;
} Mask;

typedef struct Target {
    s32 x;
    s32 y;
} Target;

extern s8 D_8008B2A8[];
extern Mask *D_80072720[];
extern s32 D_800878A8[];
extern s16 D_80089320;
extern Target D_80087A70;
extern s32 D_80080C10;
extern s16 D_800894FC;
#include "frame_delta.h"
extern u16 D_8008A5B2;
extern s16 D_80086CB2;
extern Body *D_80086178;

extern void func_8001FA68(s32 id, s32 a, s32 b, s32 c);
extern void func_800E1C98(Obj *obj);
extern void func_800D1D90(Obj *obj);
extern void func_800E1A84(Obj *obj, u8 *cmd);
extern s32 func_800C0BBC(Obj *obj, s32 arg);
extern void func_800C0018(Obj *obj, s16 arg, s32 arg2);
extern s16 func_800B9208(s32 *delta);

s32 func_800D1E3C(Obj *obj)
{
    u8 cmd[8];
    s32 delta[3];
    s32 dx;
    s32 dy;
    s32 dist;
    u8 idx;

    if (obj->flags & 1) {
        idx = obj->x21 & 0xBF;
        if (D_800878A8[idx] & D_80072720[D_8008B2A8[idx]]->bits) {
            obj->flags &= ~1;
        }
    }
    if (D_80089320 != -1 && obj->x30 != 0 && D_80087A70.x != 0x7FFFFFFF) {
        dx = obj->body->x - D_80087A70.x;
        if (dx < 0) {
            dx = -dx;
        }
        dy = obj->body->y - D_80087A70.y;
        if (dy < 0) {
            dy = -dy;
        }
        if (dx < dy) {
            dist = dy + dx / 2;
        } else {
            dist = dx + dy / 2;
        }
        if (dist < 0x300000) {
            if (D_80080C10 & 0x4000000) {
                func_8001FA68(0x10, obj->x38, obj->body->y, obj->body->y);
            } else {
                func_8001FA68(0x11, obj->x38, obj->body->y, obj->body->y);
            }
        }
    }
    if (obj->flags & 1) {
        return 0;
    }
    if (D_800894FC != 0) {
        func_800E1C98(obj);
        return 1;
    }
    obj->xA0 -= D_8008A5B4;
    if (obj->xA0 < 0) {
        obj->xA0 = -1;
        if (D_80087A70.x != 0x7FFFFFFF) {
            delta[0] = D_80087A70.x - obj->body->x;
            delta[1] = D_80087A70.y - obj->body->y + 0x80000;
            if ((D_80080C10 & 1) && D_8008A5B2 == 5 && D_80087A70.y < (s32)0xFD600000) {
                delta[0] = D_80087A70.x - obj->body->x;
                delta[1] = obj->body->y - 0x500000;
                delta[1] = D_80087A70.y - delta[1];
            }
            if (FIXMUL8(delta[0] >> 4, delta[0] >> 4) + FIXMUL8(delta[1] >> 4, delta[1] >> 4) < 0x8000) {
                obj->x9C = -1;
                obj->body->x += delta[0];
                obj->body->y += delta[1];
                func_800D1D90(obj);
                if (D_80086CB2 < 12 && obj->x2C != 0x63) {
                    func_800C0BBC(obj, 0x63);
                    return 0;
                }
                return 0;
            }
            obj->x9C = func_800B9208(delta);
            if (D_8008A5B2 == 5) {
                if (ABS(D_80087A70.x) > 0x1880000 && ABS(obj->body->x) > 0x1600000) {
                    obj->x9C = -1;
                }
            } else {
                if (ABS(D_80087A70.x) > 0x1700000 && ABS(obj->body->x) > 0x1500000) {
                    obj->x9C = -1;
                }
            }
        } else {
            if ((D_80080C10 & 1) && D_8008A5B2 == 5 && D_80086178->y < (s32)0xFDA00000) {
                func_800D1D90(obj);
                return 0;
            }
            cmd[0] = 0xD;
            func_800E1A84(obj, cmd);
            return 1;
        }
    }
    if (obj->x9C >= 0) {
        func_800C0018(obj, obj->x9C, 0);
    }
    return 0;
}
