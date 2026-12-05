#include "types.h"

typedef struct {
    u8 pad00[0x14];
    s32 unk_14;
} Motion;

typedef struct {
    u8 pad00[0x24];
    Motion *motion;
} Player;

typedef struct {
    u8 pad00[0xC];
    void *unk_0C;
    void *unk_10;
    s32 unk_14;
    u8 pad18[4];
    s32 unk_1C;
    s32 unk_20;
    s32 unk_24;
    u8 pad28[4];
    s32 unk_2C;
    s32 unk_30;
    s32 unk_34;
    u8 pad38[4];
    s16 unk_3C;
    s16 unk_3E;
    s32 unk_40;
    s32 unk_44;
} Obj;

typedef struct {
    Player *obj;
    u32 state;
    u32 timer;
    s32 flag;
    s32 off;
    s32 pos[3];
    u8 pad20[4];
    s32 unk_24[4];
    s32 unk_34[2];
    s16 unk_3C;
    u8 pad3E[3];
    u8 unk_41;
    u8 pad42;
    u8 unk_43;
} Ctl;

typedef struct {
    u8 pad00[0x24];
    Obj *obj;
} ObjHolder;

extern void func_8000F31C(void);
extern Obj *func_8000D740(u32, s32, void *);
extern void func_8000EC58(Obj *);
extern void func_8000EC8C(Obj *, void *);
extern void func_8000ECE4(Obj *, void *);
extern void func_8003CEB8(s32, s32, s32, s32);
extern void func_800A3704(s32, Motion *, s32);
extern void func_800A365C(s32);
extern void func_800AEA9C(s32);
extern void func_800A1D28(Obj *);

extern u16 D_80069BA8;
extern ObjHolder D_80080810;
extern u32 D_80085298;
extern u8 D_80085C00[];
extern u8 D_80085E48[];
extern s8 D_80087B50;
extern Ctl D_80087FA0;
extern u8 D_80088110[];
extern u8 D_80088488[];
extern u8 D_8008B790[];

void func_800A245C(void) {
    if (D_80087FA0.state == 8) {
        return;
    }
    func_8000F31C();
    D_80080810.obj = func_8000D740(D_80085298, 8, &D_80069BA8);
    func_8000EC58(D_80080810.obj);
    func_8000EC8C(D_80080810.obj, D_80087FA0.unk_34);
    func_8000ECE4(D_80080810.obj, D_80087FA0.unk_24);
    D_80080810.obj->unk_24 = 0;
    D_80080810.obj->unk_2C = 0;
    D_80080810.obj->unk_30 = 0;
    D_80080810.obj->unk_34 = 0;
    D_80080810.obj->unk_3E = 0;
    D_80080810.obj->unk_3C = 0x32;
    D_80080810.obj->unk_40 = 0x1000;
    D_80080810.obj->unk_44 = 0;
    D_80080810.obj->unk_14 = 0x30;
    D_80080810.obj->unk_10 = &D_80080810;
    D_80080810.obj->unk_1C = D_80087FA0.pos[0];
    D_80080810.obj->unk_20 = D_80087FA0.pos[1];
    D_80080810.obj->unk_24 = D_80087FA0.pos[2];
    D_80080810.obj->unk_0C = func_800A1D28;
    D_80080810.obj->unk_14 |= 1;
    if (D_80087FA0.state != 0 && D_80087FA0.unk_3C != 0) {
        s32 idx;

        func_8003CEB8(0x40, 0x3C, 0, 0x10);
        idx = D_80087B50;
        if (idx >= 0) {
            D_80088110[idx] = D_80088488[idx] = D_80087FA0.unk_43;
            D_80085C00[idx] = D_80085E48[idx] = D_80087FA0.unk_41;
            D_8008B790[idx] = 1;
        }
    }
    switch (D_80087FA0.state) {
    case 0:
        D_80080810.obj->unk_14 &= ~1;
        D_80087FA0.obj->motion->unk_14 |= 1;
        break;
    case 1:
        D_80080810.obj->unk_14 &= ~1;
        D_80087FA0.obj->motion->unk_14 |= 1;
        break;
    case 2:
        func_800A3704(0xB, D_80087FA0.obj->motion, 1);
        D_80087FA0.obj->motion->unk_14 |= 1;
        break;
    case 3:
        func_800A3704(0xB, D_80087FA0.obj->motion, 1);
        D_80087FA0.obj->motion->unk_14 &= ~1;
        break;
    case 4:
        D_80087FA0.obj->motion->unk_14 &= 0xFFC0FFFE;
        func_800A3704(0xB, D_80087FA0.obj->motion, 1);
        break;
    case 5:
        D_80087FA0.obj->motion->unk_14 &= ~1;
        func_800A3704(0xB, D_80087FA0.obj->motion, 1);
        break;
    case 6:
        func_800A365C(1);
        break;
    case 7:
        D_80087FA0.obj->motion->unk_14 |= 5;
        D_80087FA0.obj->motion->unk_14 &= 0xFFFDFFFF;
        break;
    }
    func_800AEA9C(1);
}
