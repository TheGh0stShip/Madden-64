#include "types.h"

typedef struct Sub {
    u8 pad0[0x14];
    s32 unk_14;
    u8 pad18[0x4];
    s32 unk_1C;
    s32 unk_20;
    s32 unk_24;
    s32 unk_28;
    s32 unk_2C;
    s32 unk_30;
    s32 unk_34;
} Sub;

typedef struct Obj {
    u8 pad0[0x1E];
    u8 unk_1E;
    u8 pad1F;
    u8 unk_20;
    u8 pad21[3];
    Sub *sub;
    u16 flags;
    u8 pad2A[6];
    s16 unk_30;
    u8 pad32[0x5A];
    s32 unk_8C;
    s32 unk_90;
} Obj;

typedef struct Team {
    u8 unk_00;
    u8 pad[0x214C - 1];
} Team;

extern s16 D_80073D88;
extern Team D_80080C90[];
extern Sub *D_80086178;
extern u8 D_80086CE8[];
extern u16 D_8008799C;
extern u8 D_80087A6A;
extern s32 D_8008929C;
extern s16 D_800894FC;
extern u16 D_8008A71C;

extern void func_8000BEE8(s32);
u32 func_8003312C(s32);
s32 func_800C0BBC(Obj *, s32);
extern void func_800C6330(s32);
extern void func_800E0BF0(Obj *, s32);
extern void func_800E0EF8(u8 *, Sub *);
extern void func_800E1BAC(Obj *, u8 *);

s32 func_800D2260(Obj *obj) {
    u8 command[8];
    u16 mode;

    if ((D_8008A71C & 2) && D_8008929C != 2) {
        return 1;
    }
    if (D_800894FC == 0) {
        return 1;
    }
    if (func_8003312C(0) <= 0xAFC7) {
        return 1;
    }
    if ((u32)(D_80080C90[obj->unk_1E].unk_00 - 0x1E) < 0x1A) {
        return 1;
    }
    if (obj->unk_20 & 0x3F) {
        obj->sub->unk_14 &= ~0x200;
        D_800894FC = 0x1E;
        obj->unk_30 = 0;
        obj->flags |= 0x10;
        D_8008A71C |= 2;
        func_800C0BBC(obj, 0x2E0003);
        func_800E0EF8(D_80086CE8, obj->sub);
        if (D_8008799C == 4) {
            func_800C0BBC(obj, 0x60000);
            obj->sub->unk_14 |= 0x100000;
            if (D_80087A6A == 0) {
                obj->unk_8C = 0xFFF40000;
                obj->unk_90 = 0x03D30000;
            } else {
                obj->unk_90 = 0x03340000;
                obj->unk_8C = (D_80073D88 << 16) + 0xFFF40000;
            }
            obj->unk_8C = 0;
            obj->unk_90 = 0x03E40000;
            D_80086178->unk_1C = obj->sub->unk_1C;
            D_80086178->unk_20 = obj->sub->unk_20;
            D_80086178->unk_24 = 0x80000;
            D_80086178->unk_2C = 0;
            D_80086178->unk_30 = 0;
            D_80086178->unk_34 = 0x400;
            func_800C6330(0);
        }
        mode = D_8008799C;
        if (mode == 1 || mode == 6 || mode == 7 || mode == 8 || D_8008799C == 11) {
            D_80086178->unk_1C = obj->sub->unk_1C;
            D_80086178->unk_20 = obj->sub->unk_20;
            D_80086178->unk_24 = 0x80000;
            D_80086178->unk_2C = 0;
            D_80086178->unk_30 = 0;
            D_80086178->unk_34 = 0x400;
            func_800C6330(0);
        }
        func_8000BEE8(2);
        func_800E0BF0(obj, 0);
        command[0] = 7;
        func_800E1BAC(obj, command);
    } else {
        return 1;
    }
    return 0;
}
