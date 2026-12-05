#include "types.h"

typedef struct {
    u32 w0;
    u32 w1;
} GfxCommand;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    u8 unk_00[0x1C];
    s32 unk_1C;
    s32 unk_20;
} Body;

typedef struct {
    u16 width;
    u16 height;
    u32 tex;
    s32 pal;
    s32 flags;
    Body *body;
} Icon;

typedef struct {
    u8 unk_00[0x8];
    Icon *unk_08;
    u8 unk_0C[0x10];
    s32 unk_1C;
    s32 unk_20;
} Holder;

typedef struct {
    u8 unk_000[0x206];
    u16 unk_206;
} Camera;

s32 func_800956B0(f32 *, Vec3f *);
void func_80009310(s32, s32);
void func_8000979C(u32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_80009E14(s32);
void func_80009E58(s32);
void func_8000A3C0(s32);
void func_8000A404(s32);
void func_8000A5D4(s32, s32);
void func_8000A63C(s32, s32);
void func_8000A874(s32);
void func_8000A8B8(s32);
void func_8000A8FC(s32);
void func_8000A940(s32);
void func_8000A984(s32);
extern Camera *D_8008B654;
extern GfxCommand *D_80084F5C;

void func_80097968(Holder *arg0) {
    Icon *icon = arg0->unk_08;
    Body *body;
    Vec3f vec;
    f32 pos[4];
    s32 projected;
    s32 x0;
    s32 y0;
    s32 x1;
    s32 y1;
    s32 s;
    s32 t;

    if (icon->tex == 0) {
        return;
    }
    body = icon->body;
    projected = 0;
    if (body != 0) {
        f32 x;
        f32 y;

        if (D_8008B654->unk_206 & 0x100) {
            x = (f32)body->unk_1C * 0.0000732421875;
            y = (f32)body->unk_20 * 0.0000732421875;
        } else {
            x = -((f32)body->unk_1C * 0.0000732421875);
            y = -((f32)body->unk_20 * 0.0000732421875);
        }
        vec.x = x;
        vec.y = y;
        vec.z = 0;
        if (func_800956B0(pos, &vec) != 0) {
            return;
        }
        x = pos[0];
        y = pos[1];
        arg0->unk_1C = (s32)x - (icon->width >> 1);
        if (!(icon->flags & 4)) {
            arg0->unk_20 = (s32)y + 7;
        } else {
            arg0->unk_20 = (s32)y + 15;
        }
        projected = 1;
    }
    x0 = arg0->unk_1C;
    y0 = arg0->unk_20;
    x1 = x0 + icon->width;
    y1 = y0 + icon->height;
    if (x1 >= 0 && y1 >= 0 && x0 < 320 && y0 < 240) {
        s = 0;
        t = 0;
        if (x0 < 0) {
            s = -x0;
            x0 = 0;
            s <<= 5;
        }
        if (y0 < 0) {
            t = -y0;
            y0 = 0;
            t <<= 5;
        }
        x0 <<= 2;
        y0 <<= 2;
        x1 <<= 2;
        y1 <<= 2;
        {
            GfxCommand *_g = (GfxCommand *)(D_80084F5C++);
            _g->w0 = 0xE7000000;
            _g->w1 = 0;
        }
        func_8000A3C0(0);
        func_80009E14(0x800000);
        func_8000A984(0);
        func_8000A8B8(0);
        func_8000A874(0);
        func_8000A8FC(0);
        func_80009E58(0);
        if (projected) {
            func_8000A404(4);
            func_8000A63C(0x442230, 0x112230);
            func_8000A5D4((u16)pos[3] - 10, 0);
        } else {
            func_8000A63C(0, 0);
        }
        {
            GfxCommand *_g = (GfxCommand *)(D_80084F5C++);
            _g->w0 = 0xFCFFFFFF;
            _g->w1 = 0xFFFCF279;
        }
        func_8000A940(0x8000);
        func_80009310(0, icon->pal);
        func_8000979C(icon->tex, 2, icon->width, icon->height, 0, 2, 2, 0, 0, 0, 0);
        {
            GfxCommand *_g = (GfxCommand *)(D_80084F5C++);
            _g->w0 = 0xE4000000 | ((x1 & 0xFFF) << 12) | (y1 & 0xFFF);
            _g->w1 = ((x0 & 0xFFF) << 12) | (y0 & 0xFFF);
        }
        {
            GfxCommand *_g = (GfxCommand *)(D_80084F5C++);
            _g->w0 = 0xB4000000;
            _g->w1 = (s << 16) | (t & 0xFFFF);
        }
        {
            GfxCommand *_g = (GfxCommand *)(D_80084F5C++);
            _g->w0 = 0xB3000000;
            _g->w1 = 0x04000400;
        }
    }
}
