/* Ordinary-C probe for true function 0x800BA6DC (size 0x3A4) which contains
 * catalogue rows func_800BEE28 (0x800BA704/0x21C) and func_800BF044. */
typedef unsigned short u16; typedef short s16; typedef int s32;
#include "fixmul.h"

typedef struct Sub48 { char pad[0x16]; u16 kind; } Sub48;
typedef struct Sub10 { char pad[0x30]; u16 a30; s16 a32; char pad2[4]; void *a38; } Sub10;
typedef struct Obj {
    char p0[0x10]; Sub10 *s10; char p1[0x08]; s32 x1C; s32 x20; char p2[0x08];
    s32 x2C; s32 x30; char p3[0x08]; u16 w3C; char p4[0x0A]; Sub48 *s48;
} Obj;

extern s32 func_8002E99C(s32);
extern s32 func_8002E7A0(s32, s32);
extern void encoded_mode_dispatch(s32, s32, s32);


s32 func_800BA6DC(Obj *a, Obj *b, s32 t_arg) {
    s32 dz, dy, dx, dw, dot, len, r, cr, m1, m2, s, q;
    s16 imp;
    u16 t;
    Obj *o;

    dz = b->x30 - a->x30;
    dy = b->x2C - a->x2C;
    dx = a->x1C - b->x1C;
    dw = a->x20 - b->x20;
    dot = FIXMUL8(dz, dw);
    s = FIXMUL8(dy, dx);
    dot += s;
    t = t_arg;
    if (dot < 0) {
        return 0;
    }
    len = func_8002E99C(FIXMUL8(dx, dx) + FIXMUL8(dw, dw));
    if (len < 0x800) len = 0x800;
    r = func_8002E7A0(dot, len);
    imp = r / 4800;
    if (imp < 10) imp = 10;
    if (a->s48->kind == 2) {
        a->s10->a30 += imp;
        a->s10->a32 = imp;
        a->s10->a38 = b->s10;
    }
    if (b->s48->kind == 2) {
        b->s10->a30 += imp;
        b->s10->a32 = imp;
        b->s10->a38 = a->s10;
    }
    if (a->s48->kind == 0) {
        o = a;
    } else {
        o = (Obj *)((s32)b & -(b->s48->kind == 0));
    }
    if (o != 0) {
        encoded_mode_dispatch((s32)o->s10, 0x28, 5);
    }
    cr = FIXMUL8(dy, dw) - FIXMUL8(dz, dx);
    cr = func_8002E7A0(cr, len);
    m1 = b->w3C << 16;
    m2 = a->w3C << 16;
    if (m1 <= 0) m1 = 1;
    if (m2 <= 0) m2 = 1;
    q = func_8002E7A0(FIXMUL8(r, m1 - ((m2 * t) >> 4)), m1 + m2);
    s = q + ((r * t) >> 4);
    b->x2C = func_8002E7A0(FIXMUL8(cr, dw) + FIXMUL8(q, dx), len) + a->x2C;
    b->x30 = func_8002E7A0(FIXMUL8(q, dw) - FIXMUL8(cr, dx), len) + a->x30;
    a->x2C += func_8002E7A0(FIXMUL8(s, dx), len);
    a->x30 += func_8002E7A0(FIXMUL8(s, dw), len);
    return 1;
}
