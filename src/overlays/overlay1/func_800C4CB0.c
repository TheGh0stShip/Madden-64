#include "types.h"
#include "fixmul.h"

typedef struct Body {
    u8 pad00[0x1C];
    s32 unk_1C;
    u8 pad20[0xC];
    s32 unk_2C;
} Body;

typedef struct Obj {
    u8 pad00[0xA];
    u8 unk_0A;
    u8 pad0B;
    u16 unk_0C;
    u8 pad0E[0x10];
    u8 unk_1E;
    u8 pad1F[2];
    u8 unk_21;
    u8 pad22[2];
    Body *unk_24;
    u16 flags;
    u8 pad2A[0x12];
    s16 unk_3C;
    s16 unk_3E;
    u8 pad40[8];
    s16 unk_48;
    u8 pad4A[2];
    s16 unk_4C;
    u8 pad4E[0x16];
    u8 unk_64;
} Obj;

extern s32 D_80087B60;
extern s32 D_80087B64;
extern s16 D_800886E0;
extern Obj *D_8008A058;

extern s32 func_8002E7A0(s32, s32);
extern s16 func_800B9208(void *);
extern void func_800B9274(s16, s32 *, s32);
extern void func_800C08BC(Obj *, s32 *, s32, s32);
extern s32 func_800C157C(Obj *);
extern void func_800C16A0(Obj *, s16);
extern void func_800C1F78(s16);

void func_800C4CB0(Obj *obj, s16 arg1, s16 arg2, s32 arg3)
{
    s32 vec[4];
    s32 turn;
    s32 speed;
    s32 force;
    s32 cur;
    s16 tgt;
    s16 diff;
    s32 step;
    s32 flag;
    s32 vol;
    s16 d;

    turn = 0x10000;
    obj->unk_3C = arg1;
    obj->flags &= 0xFFBF;
    if (D_8008A058 == obj) {
        func_800C1F78(arg1);
    }
    speed = obj->unk_0C;
    if (!(obj->flags & 8)) {
        speed += 0x14;
        if (obj->unk_4C != 0) {
            obj->unk_3E = arg1;
            return;
        }
    } else if (obj->unk_48 != 0) {
        return;
    }
    cur = func_800C157C(obj);
    tgt = arg2 & 0xFFF;
    arg2 = tgt;
    diff = (cur - tgt) & 0xFFF;
    if (diff >= 0x800) {
        diff = 0xFFF - diff;
    }
    if ((diff & 0xFFF) >= 0xAB) {
        step = (obj->unk_0A >> 3) + 0x66;
        flag = 1;
        if ((((s16)cur - tgt) & 0xFFF) < 0x800) {
            flag = 0;
        }
        if ((diff & 0xFFF) > 0x600) {
            switch (obj->unk_64) {
            case 0x2B:
            case 0x2C:
            case 0x2D:
                flag = (u32)~obj->unk_24->unk_1C >> 31;
                break;
            case 0x19:
                flag = (u32)obj->unk_24->unk_1C >> 31;
                break;
            }
        }
        if (flag) {
            arg2 = cur + step;
        } else {
            arg2 = cur - step;
        }
        turn -= func_8002E7A0(diff << 16, 0x7FF0000) / 4;
    }
    func_800C16A0(obj, arg2);
    vol = obj->unk_0A;
    if (!(obj->unk_21 & 0xC0) && obj->unk_1E == D_800886E0) {
        vol = ((u32)vol >> 1) + 0x80;
    }
    step = vol / 2 + 0x180;
    force = ((s16)speed << 7) + 0x1A8F5;
    force = FIXMUL8(force, arg3);
    if (tgt != (s16)arg1) {
        force = FIXMUL8(force, turn);
    }
    vol = FIXMUL8(D_80087B64, 0x1745);
    vol = FIXMUL8(vol, step << 7);
    func_800B9274(arg1, vec, vol);
    func_800C08BC(obj, vec, vol, force);
    cur = func_800C157C(obj);
    d = cur - func_800B9208(&obj->unk_24->unk_2C);
    if (d < 0) {
        d += 0xFFF;
    }
    if (d < 0x200) {
        return;
    }
    if (d < 0x600) {
        D_80087B60 = 0x34;
        obj->flags |= 0x40;
    } else if (d < 0xA00) {
        D_80087B60 = 0x2F;
        obj->flags |= 0x40;
    } else if (d < 0xE00) {
        D_80087B60 = 0x33;
        obj->flags |= 0x40;
    }
}
