#include "types.h"
#include "../../../include/fixmul.h"
/* assembly-assisted: FIXMUL expands to inline asm in fixmul.h. */

typedef struct Body {
    u8 pad00[0x1C];
    s32 unk_1C;
    s32 unk_20;
    u8 pad24[8];
    s32 unk_2C;
} Body;

typedef struct Obj {
    u8 pad00[0xA];
    u8 unk_0A;
    u8 pad0B;
    s16 unk_0C;
    u8 pad0E[0xD];
    u8 unk_1B;
    u8 pad1C[4];
    u8 unk_20;
    u8 unk_21;
    u8 pad22[2];
    Body *unk_24;
    u16 flags;
    u16 unk_2A;
    u8 pad2C[0x10];
    s16 unk_3C;
    s16 unk_3E;
    u8 pad40[0xC];
    s16 unk_4C;
    u8 pad4E[0x16];
    u8 unk_64;
} Obj;

typedef struct Team {
    Obj *objs[22];
} Team;

extern s32 D_800696D8;
extern s32 D_80080C10;
extern s32 D_80084F34;
extern Team D_80085040[];
extern u8 D_8008799E;
extern s32 D_80087B60;
extern s32 D_80087B64;
extern s16 D_800886E0;
extern s16 D_80089320;
extern Obj *D_8008A058;
extern Obj *D_8008A3DC;
extern volatile u16 D_8008A5B4;
extern s8 D_8008B320[];

extern u16 func_80031A1C(u16);
extern s16 func_800B9208(void *);
extern void func_800B9274(s16, s32 *, s32);
extern void func_800C08BC(Obj *, s32 *, s32, s32);
extern s32 func_800C157C(Obj *);
extern void func_800C16A0(Obj *, s16);
extern void func_800C1F78(s16);

void func_800C473C(Obj *obj, s32 arg1, s32 arg2) {
    s32 vec[4];
    s16 angle;
    s32 i;
    s32 speed;
    s32 vol;
    s32 diff;
    s32 step;
    s32 base;
    u16 flags;

    angle = arg1;
    obj->unk_3C = angle;
    obj->flags &= 0xFFBF;
    if (D_8008A058 == obj) {
        func_800C1F78(arg1);
    }
    if (obj == D_8008A058) {
        if (D_8008A3DC == 0) {
            speed = 10;
            if (D_80080C10 & 8) {
                if (D_80089320 != -1) {
                    speed = 20;
                }
            }
            if (D_80080C10 & 0x4000) {
                if (D_80085040[D_800886E0].objs[D_8008B320[0]]->unk_24->unk_20 + 0x500000 < obj->unk_24->unk_20) {
                    speed *= 2;
                }
            }
            for (i = 0; i < D_8008A5B4; i++) {
                if (func_80031A1C(speed) == 0) {
                    obj->unk_0C--;
                    if (obj->unk_0C < -0x8C) {
                        obj->unk_0C = -0x8C;
                    }
                }
            }
        }
    }
    speed = (u16)obj->unk_0C;
    if (obj == D_8008A3DC) {
        speed = D_8008799E;
        angle = func_800C157C(obj);
    }
    flags = obj->flags;
    if (!(flags & 8)) {
        speed += 0x14;
        if (obj->unk_4C != 0) {
            obj->unk_3E = angle;
            return;
        }
    } else if ((D_80080C10 & 0x4000) && (D_80080C10 & 0x140)) {
        Body *body = obj->unk_24;

        if (D_80084F34 >= body->unk_20) {
            step = body->unk_1C;
            if (step < 0) {
                step = -step;
            }
            if (step <= 0x8FFFFF && (u16)(angle - 0x5C7) < 0x472 && !(D_80080C10 & 8)) {
                switch (obj->unk_20) {
                case 0:
                    if (obj == D_8008A058) {
                        obj->flags = flags | 0x40;
                        func_800C16A0(obj, (angle + 0x7FF) & 0xFFF);
                        if (obj->unk_1B != 0) {
                            D_80087B60 = 0x18;
                        } else {
                            D_80087B60 = 0x19;
                        }
                        speed = (s16)speed / 2 - 0x15E;
                    }
                    break;
                case 4:
                case 5:
                case 6:
                case 7:
                case 8:
                case 9:
                    if (obj->unk_64 == 0x10) {
                        obj->flags |= 0x40;
                        func_800C16A0(obj, (angle + 0x7FF) & 0xFFF);
                        D_80087B60 = 0xF0001;
                        diff = (s16)speed - 0x113;
                        if (diff < 0) {
                            diff += 3;
                        }
                        speed = (u32)diff >> 2;
                    }
                    break;
                }
            }
        }
    }
    if (obj->unk_2A <= 0xFFEF) {
        obj->unk_2A += D_8008A5B4;
    }
    base = 0x1A8F5;
    vol = obj->unk_0A;
    speed = ((s16)speed << 7) + base;
    if (obj->flags & 8) {
        if (!(obj->unk_21 & 0xC0)) {
            if (obj == D_8008A058) {
                vol = ((u32)vol >> 1) + 0x80;
            }
        }
    } else {
        if (!(obj->unk_21 & 0xC0)) {
            vol = vol / 2 + 0x80;
        }
    }
    step = (D_800696D8 != 0 ? -0x180 : -0x140) - vol;
    step = -step;
    vol = FIXMUL8(D_80087B64, 0x1745);
    vol = FIXMUL8(vol, step << 7);
    angle = (s16)angle;
    func_800B9274(angle, vec, arg2 + vol);
    func_800C08BC(obj, vec, vol, speed);
    if (!(obj->flags & 0x40)) {
        vol = func_800B9208(&obj->unk_24->unk_2C) & 0xFFF;
        diff = (angle - vol) & 0xFFF;
        if (diff > 0x800) {
            diff -= 0xFFF;
        }
        vol = (vol + diff / 8) & 0xFFF;
        speed = (s16)func_800C157C(obj);
        diff = (speed - vol) & 0xFFF;
        if (diff >= 0x800) {
            diff = 0xFFF - diff;
        }
        if ((diff & 0xFFF) >= 0x200) {
            step = (obj->unk_0A >> 2) + 0x71;
            diff = (speed - angle) & 0xFFF;
            step += step / 24;
            if (diff < 0x800) {
                vol = speed - step;
            } else {
                vol = speed + step;
            }
        }
        func_800C16A0(obj, vol);
        speed = (s16)func_800C157C(obj);
        diff = speed - func_800B9208(&obj->unk_24->unk_2C);
        if (diff < 0) {
            diff += 0xFFF;
        }
        if (diff < 0x200) {
        } else if (diff < 0x600) {
        } else if (diff < 0xA00) {
            D_80087B60 = 0x2F;
            obj->flags |= 0x40;
        }
    }
}
