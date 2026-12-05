#include "types.h"

typedef struct GfxPair {
    u32 w0;
    u32 w1;
} GfxPair;

typedef struct DisplayObject {
    u8 pad000[0x206];
    u16 flags;
    u8 pad208[0x38];
    u8 mode;
    u8 alpha;
    s8 alpha_step;
} DisplayObject;

typedef struct LightBlock {
    u8 pad00[0xF];
    u8 a;
    u8 pad10[0xF];
    u8 b;
    u8 pad20[0xF];
    u8 c;
    u8 pad30[0xF];
    u8 d;
} LightBlock;

extern GfxPair *D_80084F5C;
extern LightBlock D_80087FF0[];
extern u16 D_8008AFD4;
extern u8 *D_8008B654;
extern void object_display_segment_enable(u8 *object);
extern void func_8000A3C0(u32);
extern void func_80009E14(u32);
extern void func_8000A63C(u32, u32);
extern void func_8000B008(u32);
extern void func_8000AFA8(u32);
extern void func_8000A22C(u32);
extern void func_8000A984(u32);
extern void func_8000A270(u32);
extern void func_80009E58(u32);
extern void func_80009E9C(u32);
extern void func_8000A830(u32);
extern void display_texture_parameters_set(s32, s32, s32, s32, s32);

static inline void apply_alpha_step(DisplayObject *obj, s8 step)
{
    if (obj->alpha_step < 0) {
        if (-obj->alpha_step < obj->alpha) {
            obj->alpha = obj->alpha + step;
        } else {
            obj->alpha = 0;
        }
    } else {
        if (obj->alpha_step < 0xFF - obj->alpha) {
            obj->alpha = obj->alpha + step;
        } else {
            obj->alpha = 0xFF;
        }
    }
}

void display_object_transform(DisplayObject *obj)
{
    s8 color_a;
    s8 color_b;

    if (obj->alpha_step < 0) {
        if (obj->alpha == 0) {
            obj->flags = obj->flags & 0xFBF7;
        }
    } else if (obj->alpha == 0xFF) {
        obj->flags = obj->flags & 0xFBFF;
    }

    apply_alpha_step(obj, obj->alpha_step);

    /* object_active_children_update invokes this for modes 0 and 1. */
    switch (obj->mode) {
    case 0:
        color_b = ~obj->alpha;
        color_a = color_b;
        break;
    case 1:
        if (obj->alpha < 0x80) {
            color_a = ~(obj->alpha * 2);
        } else {
            color_a = 0;
        }
        color_b = ~obj->alpha;
        break;
    }

    object_display_segment_enable(D_8008B654);

    {
        GfxPair *command = D_80084F5C++;
        command->w0 = 0xE7000000;
        command->w1 = 0;
    }
    func_8000A3C0(0);
    func_80009E14(0);
    func_8000A63C(0x4041C8, 0x1041C8);
    func_8000B008(0xE3001);
    func_8000AFA8(0x204);
    func_8000A22C(0x80);
    func_8000A984(0x80000);
    {
        GfxPair *command = D_80084F5C++;
        command->w0 = 0xFCFFFFFF;
        command->w1 = 0xFFFE793C;
    }
    func_8000A270(0);
    func_80009E58(0);
    func_80009E9C(0x20);
    func_8000A830(0xC00);
    display_texture_parameters_set(0x8000, 0x8000, 0, 0, 0);

    D_80087FF0[D_8008AFD4].a = color_a;
    D_80087FF0[D_8008AFD4].b = color_a;
    D_80087FF0[D_8008AFD4].c = color_b;
    D_80087FF0[D_8008AFD4].d = color_b;
    {
        GfxPair *first = D_80084F5C++;
        first->w0 = 0x0400103F;
        first->w1 = (u32)&D_80087FF0[D_8008AFD4];
    }
    {
        GfxPair *second = D_80084F5C++;
        second->w0 = 0xB1000206;
        second->w1 = 0x604;
    }
}
