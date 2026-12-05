#include "types.h"

typedef struct GfxCommand {
    u32 w0;
    u32 w1;
} GfxCommand;

typedef struct Point {
    s16 x;
    s16 y;
    s16 pad[2];
} Point;

typedef struct Vtx16 {
    s16 x;
    s16 y;
    s16 pad[6];
} Vtx16;

typedef struct Inner {
    u8 pad0[0x12];
    u16 flags;
} Inner;

typedef struct Obj {
    u8 pad0[0x8];
    Inner *inner;
    u8 pad1[0x10];
    s32 x;
    s32 y;
} Obj;

typedef struct Rope {
    Obj *a;
    Obj *b;
    Point *cur;
    Point *target;
    Vtx16 *verts[2];
} Rope;

typedef struct Actor {
    u8 pad0[0x8];
    Rope *rope;
} Actor;

typedef struct Game {
    u8 pad0[0x206];
    u16 flags;
} Game;

extern GfxCommand *D_80084F5C;
extern u16 D_8008AFD4;
extern Game *D_8008B654;

s32 func_80031A1C(s32 range);
void func_8000C790(Game *game);
void func_80009E14(s32 value);
void func_80009E58(s32 value);
void func_8000A270(s32 value);
void func_8000A3C0(s32 value);
void func_8000A63C(s32 first, s32 second);
void func_8000A830(s32 value);
void func_8000A984(s32 value);
void func_8000AFA8(s32 value);
void func_8000B008(s32 value);
void func_8000B1D8(s32 first, s32 second, s32 third, s32 fourth, s32 fifth);

void func_8009AA1C(Actor *actor)
{
    Rope *rope;
    Obj *a;
    u32 kind;
    s32 ofs;
    Point p[2];
    s32 i;
    s32 dx;
    s32 dy;
    s32 d;
    Vtx16 *v;
    Vtx16 *w;

    rope = actor->rope;
    a = rope->a;
    kind = (a->inner->flags & 0xFFF) >> 8;
    ofs = (kind == 4) ? -38 : 0;
    if (kind == 12) {
        ofs = 38;
    }
    if (D_8008B654->flags & 0x100) {
        ofs >>= 1;
        p[0].x = (f32)a->x * 7.32421875e-5 - ofs;
        p[0].y = (f32)rope->a->y * 7.32421875e-5;
        p[1].x = (f32)rope->b->x * 7.32421875e-5 - ofs;
        p[1].y = (f32)rope->b->y * 7.32421875e-5;
    } else {
        p[0].x = (f32)-a->x * 7.32421875e-5 + ofs;
        p[0].y = (f32)-rope->a->y * 7.32421875e-5;
        p[1].x = (f32)-rope->b->x * 7.32421875e-5 + ofs;
        p[1].y = (f32)-rope->b->y * 7.32421875e-5;
    }

    dx = p[1].x - p[0].x;
    dy = p[1].y - p[0].y;
    for (i = 0; i < 16; i++) {
        rope->target[i].x = p[0].x + i * dx / 15;
        rope->target[i].y = p[0].y + i * dy / 15;
    }

    rope->cur[0].x = rope->target[0].x;
    rope->cur[0].y = rope->target[0].y;
    for (i = 1; i < 16; i++) {
        d = rope->target[i].x - rope->cur[i].x;
        d += rope->target[i - 1].x - rope->cur[i - 1].x;
        d /= 2;
        if (d < 0) {
            rope->cur[i].x = rope->target[i].x + func_80031A1C(4);
        } else if (d > 0) {
            rope->cur[i].x = rope->target[i].x - func_80031A1C(4);
        } else {
            rope->cur[i].x = rope->target[i].x;
        }
        d = rope->target[i].y - rope->cur[i].y;
        d += rope->target[i - 1].y - rope->cur[i - 1].y;
        d /= 2;
        if (d < 0) {
            rope->cur[i].y = rope->target[i].y + func_80031A1C(4);
        } else if (d > 0) {
            rope->cur[i].y = rope->target[i].y - func_80031A1C(4);
        } else {
            rope->cur[i].y = rope->target[i].y;
        }
    }

    v = rope->verts[D_8008AFD4];
    for (i = 0; i < 16; i++) {
        w = (Vtx16 *)((i * 2 + 1) * sizeof(Vtx16) + (u32)v);
        w->x = v[i * 2].x = rope->cur[i].x;
        w->y = v[i * 2].y = rope->cur[i].y;
    }

    func_8000C790(D_8008B654);
    {
        GfxCommand *g = D_80084F5C++;
        g->w0 = 0xE7000000;
        g->w1 = 0;
    }
    func_8000A3C0(0);
    func_80009E14(0);
    func_8000A63C(0x442048, 0x112048);
    func_8000B008(0xE3001);
    func_8000AFA8(0x204);
    func_8000A984(0);
    {
        GfxCommand *g = D_80084F5C++;
        g->w0 = 0xFCFFFFFF;
        g->w1 = 0xFFFE793C;
    }
    func_8000A270(0);
    func_80009E58(0);
    func_8000A830(0xC00);
    func_8000B1D8(0x8000, 0x8000, 0, 0, 0);
    {
        GfxCommand *g = D_80084F5C++;
        g->w0 = 0x040081FF;
        g->w1 = (u32)v;
    }
    for (i = 0; i < 30; i += 2) {
        GfxCommand *g = D_80084F5C++;
        g->w0 = (((i * 2) & 0xFF) << 16) | ((((i + 2) * 2) & 0xFF) << 8) | (((i + 3) * 2) & 0xFF) | 0xB1000000;
        g->w1 = (((i * 2) & 0xFF) << 16) | ((((i + 3) * 2) & 0xFF) << 8) | (((i + 1) * 2) & 0xFF);
    }
}
