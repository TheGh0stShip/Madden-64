#include "types.h"
#include "../../include/fixmul.h"
/* assembly-assisted: FIXMUL8 expands to inline asm in fixmul.h. */

typedef struct Obj {
    u8 pad0[0x28];
    u8 mtx[2][64];
    u16 flags;
    u16 a, b, c;
    u8 pad1[0xB4 - 0xB0];
    s32 v[3];
    u8 pad2[0xC4 - 0xC0];
    s32 p0, p1, p2;
    u8 pad3[0xF8 - 0xD0];
    s32 resF8;
} Obj;
typedef struct Arg { u8 pad[8]; Obj *obj; u8 pad2[0x1C - 0xC]; s32 x, y, z; } Arg;
typedef struct Ctx { u8 pad[0x206]; u16 flags; } Ctx;
typedef struct Gfx { u32 w0, w1; } Gfx;

extern Ctx *D_8008B654;
extern u16 D_8008AFD4;
extern Gfx *D_80084F5C;
extern void func_8000C790(Ctx *);
extern void func_8000DE34(s32);
extern void func_8000E3C8(void);
extern void func_8000E20C(void);
extern void func_8002CBD4(void);
extern void func_8002DA14(s32 *);
extern void func_8002D350(void);
extern void func_8002D398(void);
extern void func_8002D3E0(void);
extern void func_8002D14C(s32);
extern void func_8002CF48(s32);
extern void func_8002CD44(s32);
extern void func_8000EAB4(Arg *);
extern void func_8002D8D0(s32, s32, s32);
extern void func_8002DEF4(void *);
extern void func_8000ED98(Obj *);
extern void func_8002CD28(void);



void object_resource_update(Arg *arg)
{
    Obj *o;

    func_8000C790(D_8008B654);
    o = arg->obj;
    func_8000DE34(o->resF8);
    func_8000E3C8();
    func_8000E20C();
    if (o->flags & 1) {
        if (D_8008B654->flags & 0x100) {
            o->v[0] = -FIXMUL8(0x4CCCC, arg->x);
            o->v[1] = -FIXMUL8(0x4CCCC, arg->y);
        } else {
            o->v[0] = FIXMUL8(0x4CCCC, arg->x);
            o->v[1] = FIXMUL8(0x4CCCC, arg->y);
        }
        o->v[2] = FIXMUL8(0x4CCCC, arg->z);
        func_8002CBD4();
        if (o->flags & 4) {
            func_8002DA14(o->v);
            func_8002D350();
            func_8002D398();
            func_8002D3E0();
            func_8002D14C(o->c & 0xFFF);
            func_8002CF48(o->b & 0xFFF);
            func_8002CD44(o->a & 0xFFF);
            goto tail;
        }
    } else {
        func_8000EAB4(arg);
        func_8002CBD4();
    }
    func_8002DA14(o->v);
    func_8002D350();
    func_8002D398();
    func_8002D3E0();
    func_8002CD44(o->a & 0xFFF);
    func_8002CF48(o->b & 0xFFF);
    func_8002D14C(o->c & 0xFFF);
tail:
    func_8002D8D0(o->p0, o->p1, o->p2);
    func_8002DEF4(o->mtx[D_8008AFD4]);
    {
        Gfx *_g = (Gfx *)(D_80084F5C++);
        _g->w0 = 0x01060040;
        _g->w1 = (u32)(o->mtx[D_8008AFD4]) - 0x80000000;
    }
    func_8000ED98(o);
    func_8002CD28();
    {
        Gfx *_g = (Gfx *)(D_80084F5C++);
        _g->w0 = 0xBD000000;
        _g->w1 = 0;
    }
}
