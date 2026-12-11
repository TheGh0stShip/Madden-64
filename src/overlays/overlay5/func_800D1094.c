#include "types.h"
#include "fixmul.h"

typedef struct ItemD1094 {
    u8 pad00[0x14];
    s32 unk_14;
} ItemD1094;

typedef struct ScrollD1094 {
    u8 pad00[0x1C];
    s32 unk_1C;
} ScrollD1094;

typedef struct ObjectD1094 {
    void *field0;
    ScrollD1094 *field4;
    ScrollD1094 *field8;
    u8 pad0C[0x117];
    u8 count;
    u8 unk_124;
    u8 unk_125;
    u8 timer;
    u8 pad127[5];
    ItemD1094 *items[30];
    s32 unk_1A4[30];
    s32 unk_21C[30];
} ObjectD1094;

typedef struct Vec3D1094 {
    s32 x;
    s32 y;
    s32 z;
} Vec3D1094;

extern s32 D_800721C8;
extern u8 *D_80086178;
extern void *D_80088090;
#include "frame_delta.h"
extern s8 D_8008B210;

void func_8000F8C0(s16 enabled);
s32 func_8000C8EC(void *handle);
u32 func_80030B54(s16 index);
void func_8003CE88(s32 arg0, s16 arg1, s16 arg2);
void func_8003E460(void);
void func_800A2DFC(void *object, Vec3D1094 *arg1);
void func_800A3004(void *object, s32 arg1, s32 arg2, s32 arg3);
void func_800A3164(void *arg0);
void func_800D1478(ObjectD1094 *object, u32 index);
s16 func_800D3F4C(s16, s32, s16, u8);
void overlay5_ui_runtime_setup(void);

void func_800D1094(ObjectD1094 *object) {
    Vec3D1094 target;
    s32 *pos;
    s32 sign;
    s32 step;
    u32 index;
    u32 i;
    u32 buttons;
    u8 max;
    u8 done;

    pos = (s32 *)(D_80086178 + 0x1C);
    func_8000F8C0(0);
    sign = 0x10000;
    index = 0;
    if (func_8000C8EC(D_80088090) == 0) {
        func_800A3004(object->field0, 0, 0xF, 0xBFF);
    } else {
        func_800A3004(object->field0, 0, 0xF, 0x3FF);
        sign = -0x10000;
    }
    step = FIXMUL8(0x190000, sign);
    pos[0] = FIXMUL8(0xFEE00000, sign);
    pos[1] = (object->unk_124 - 0x32) << 20;
    pos[2] = 0;
    pos[1] = FIXMUL8(pos[1], sign);
    target.x = pos[0] + FIXMUL8(0x1400000, sign);
    if (object->count != 0) {
        target.y = object->unk_1A4[0];
        pos[1] = object->unk_1A4[index];
        D_800721C8 = object->unk_21C[0];
    } else {
        target.y = (object->unk_124 - 0x32) << 20;
        D_800721C8 = 0;
    }
    target.z = 0x1400000;
    func_800A2DFC(object->field0, &target);
    i = 0;
    while (1) {
        func_800A3164(D_80088090);
        i++;
        if (i >= 0x46) {
            break;
        }
    }
    while (object->field4->unk_1C > 0 || object->field8->unk_1C < 0) {
        func_800D3F4C(10, (s32)&object->field4->unk_1C, 0, 1);
        func_800D3F4C(10, (s32)&object->field8->unk_1C, 0, 0);
        func_8003E460();
    }
    max = object->count - 1;
    if (object->count == 0) {
        max = 0;
    } else {
        func_800D1478(object, index);
    }
    done = 0;
    do {
        buttons = func_80030B54(D_8008B210);
        if (buttons & 0x5000) {
            func_8003CE88(0x28, 0x69, 0x10);
            done = 1;
        }
        if ((buttons & 0x800) && index != 0) {
            func_8003CE88(0x27, 0x69, 0x10);
            object->items[index]->unk_14 |= 1;
            object->timer = 0;
            index--;
            object->items[index]->unk_14 &= ~1;
            pos[0] -= step;
            pos[1] = object->unk_1A4[index];
            D_800721C8 = object->unk_21C[index];
            func_800D1478(object, index);
        } else if ((buttons & 0x400) && index < max) {
            func_8003CE88(0x27, 0x69, 0x10);
            object->items[index]->unk_14 |= 1;
            object->timer = 0;
            index++;
            object->items[index]->unk_14 &= ~1;
            pos[0] += step;
            pos[1] = object->unk_1A4[index];
            D_800721C8 = object->unk_21C[index];
            func_800D1478(object, index);
        } else if (buttons & 2) {
            overlay5_ui_runtime_setup();
        }
        object->timer += D_8008A5B4;
        if (object->timer >= 0x1F) {
            object->items[index]->unk_14 ^= 1;
            object->timer = 0;
        }
        func_8003E460();
    } while (!done);
    func_8000F8C0(1);
}
