#include "types.h"
#include "../../../include/fixmul.h"
/* assembly-assisted: FIXMUL expands to inline asm in fixmul.h. */

#ifndef NULL
#define NULL 0
#endif

typedef struct {
    u8 pad00[0x14];
    s32 flags;
    u8 pad18[4];
    s32 x;
    s32 y;
    u8 pad24[8];
    s32 unk2C;
    s32 unk30;
    u8 pad34[0xA];
    s16 unk3E;
} Model;

typedef struct {
    u8 pad00[0x1B];
    u8 unk1B;
    u8 pad1C[5];
    u8 unk21;
    u8 pad22[2];
    Model *model;
    u16 flags;
    u8 pad2A[2];
    u32 anim;
    u16 timer;
    s16 unk32;
    u8 pad34[0x14];
    s16 unk48;
    s16 unk4A;
    s16 unk4C;
    u8 pad4E[0x16];
    u8 unk64;
    u8 pad65[0x43];
    s32 unkA8;
    s32 unkAC;
} Object;

typedef struct {
    u8 pad00[0x10];
    Object *object;
    s32 unk14;
    u8 pad18[0xC];
    s32 unk24;
} Controller;

typedef struct {
    u8 pad00[0x1C];
    s32 x;
    s32 y;
} Camera;

extern s32 D_80080C10;
extern Camera *D_80086178;
extern Object *D_800876CC;
extern s32 D_80087B60;
extern Object *D_8008A058;
extern u16 D_8008A5B2;
extern volatile u16 D_8008A5B4;

void func_80020B78(Object *);
void func_8002117C(Object *);
s32 func_8002E7A0(s32, s32);
s32 func_8002E99C(s32);
void func_800340A0(Model *, s32);
u8 func_800A6580(void);
u16 three_stage_value_update(Controller *, u16);
void func_800B9820(Camera *);
void func_800B98F4(Controller *);
void func_800C0BBC(Object *, s32);
void object_resource_prepare(Object *, s32);
s32 func_800C0D00(Object *, s32);
void func_800C2368(void);
void func_800E199C(Object *);

static inline s32 anim_kind(Object *obj) {
    s32 kind;
    s32 group;
    u32 anim;

    group = (obj->anim >> 16) & 0xFF;
    anim = obj->anim;
    kind = 0;
    if (group < 0x2E) {
        kind = (group >= 0x2B) << 1;
    }
    if (kind == 0) {
        switch (anim) {
        case 0x13:
        case 0x35:
        case 0x3A:
        case 0x302:
            kind = 2;
            break;
        case 0x2A:
        case 0x38:
            kind = 1;
            break;
        default:
            kind = 0;
            break;
        }
    }
    return kind;
}

void func_800C4090(Controller *ctrl) {
    Object *obj;
    s32 dx;
    s32 dy;
    s32 level;

    obj = ctrl->object;
    D_800876CC = obj;
    if (obj == D_8008A058) {
        D_80087B60 = 0x60008;
        if ((func_800A6580() != 7 || (obj->unk21 & 0xC0) != 0x40) && ((D_80080C10 & 0x10) || obj->unk64 == 0x13)) {
            if (obj->unk1B == 0) {
                D_80087B60 = 0x2C;
            } else {
                D_80087B60 = 0x2D;
            }
        }
    } else {
        D_80087B60 = 0x60000;
    }
    if ((obj->flags & 0x40) && (obj->model->unk2C | obj->model->unk30)) {
        D_80087B60 = obj->anim;
    }
    obj->unkA8 = obj->model->x;
    obj->unkAC = obj->model->y;
    func_80020B78(obj);
    func_8002117C(obj);
    if (obj->flags & 8) {
        if (obj->unk48 == 0) {
            if (obj->unk4A < 0x7000) {
                obj->unk4A += D_8008A5B4;
            }
        }
    } else {
        if (obj->unk4C == 0) {
            if (obj->unk4A < 0x7000) {
                obj->unk4A += D_8008A5B4;
            }
        }
    }
    func_800E199C(obj);
    obj->unk32 = 0;
    obj->model->unk3E = 0;
    if (three_stage_value_update(ctrl, D_8008A5B4) != 0) {
        func_800B98F4(ctrl);
        if (!(ctrl->unk14 & 0x10000)) {
            if (obj->unk4A < 10) {
                D_80087B60 = 0xF0001;
            }
            object_resource_prepare(obj, D_80087B60);
        }
        switch (obj->anim) {
        case 2:
        case 9:
        case 10:
        case 0x2E:
        case 0x39:
        case 0x60000:
        case 0x60008:
            dx = obj->unkA8 - obj->model->x;
            dy = obj->unkAC - obj->model->y;
            level = 0x10000 - func_8002E7A0(func_8002E99C(FIXMUL8(dx, dx) + FIXMUL8(dy, dy)), D_8008A5B4 * 0x23A75);
            if (level < 0) {
                level = 0;
            } else {
                level >>= 14;
                if (level >= 3) {
                    level = 2;
                }
            }
            func_800340A0(obj->model, level);
            break;
        }
    } else {
        if (D_8008A5B2 == 6) {
            func_800B98F4(ctrl);
        }
        if (ctrl->unk24 == 0 && !(ctrl->unk14 & 0x20000)) {
            switch (anim_kind(obj)) {
            case 1:
                func_800C0BBC(obj, 0x13);
                break;
            case 2:
                break;
            case 0:
                if (obj != D_8008A058) {
                    D_80087B60 = 0x2E0003;
                    if (!(obj->flags & 8) && obj->unk64 == 0x1E) {
                        D_80087B60 = 0x3A;
                    }
                    if ((D_80080C10 & 0x4000) && ((obj->unk64 >= 0x2B && obj->unk64 <= 0x2C) || ((obj->unk64 == 0x2D) | (obj->unk64 == 0x19)))) {
                        D_80087B60 = 0x3A;
                    }
                    if (obj->unk4A < 10) {
                        D_80087B60 = 0xF0001;
                    }
                    if (obj->anim != D_80087B60) {
                        if (D_80087B60 == 0x2E0003) {
                            if (((obj->anim >> 16) & 0xFF) != 0x2E) {
                                func_800C0D00(obj, 0x2E);
                            }
                        } else {
                            func_800C0BBC(obj, D_80087B60);
                        }
                    }
                } else if ((u32)(D_80087B60 - 0x2C) < 2 || ((D_80087B60 == 0x19) | (D_80087B60 == 0xC))) {
                    if ((obj->anim != 0x60) | (obj->anim != 0x5F)) {
                        if (obj->unk1B == 0) {
                            func_800C0BBC(obj, 0x60);
                        } else {
                            func_800C0BBC(obj, 0x5F);
                        }
                    }
                } else if (obj->anim != 0x2F0029) {
                    func_800C0BBC(obj, 0x2F0029);
                }
                break;
            }
        }
    }
    obj->model->flags |= 0x20;
    obj->timer -= D_8008A5B4 * 2;
    if ((s16)obj->timer < 0) {
        obj->timer = 0;
    }
    if ((s16)obj->timer > 0x50) {
        obj->timer = 0x50;
    }
    if (D_8008A058 == obj) {
        D_80086178->x = D_8008A058->model->x;
        D_80086178->y = D_8008A058->model->y;
        func_800B9820(D_80086178);
        func_800C2368();
    }
    D_800876CC = NULL;
}
