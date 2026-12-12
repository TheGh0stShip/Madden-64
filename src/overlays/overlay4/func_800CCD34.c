#include "types.h"
#include "fixmul.h"

typedef struct Sub {
    u8 pad0[0x1C];
    s32 x1C;
    s32 x20;
    u8 pad24[8];
    s32 x2C;
    s32 x30;
} Sub;

typedef struct Obj Obj;
struct Obj {
    u8 pad0[8];
    u8 x8;
    u8 pad9;
    u8 xA;
    u8 padB[3];
    u8 xE;
    u8 padF[4];
    u8 x13;
    u8 pad14[4];
    u8 x18;
    u8 pad19[3];
    u8 x1C;
    u8 pad1D[4];
    u8 x21;
    u8 pad22[2];
    Sub *sub;
    u8 pad28[8];
    s16 x30;
    s16 x32;
    u8 pad34[2];
    s16 x36;
    Obj *x38;
    u8 pad3C[2];
    s16 x3E;
    Obj *x40;
    Obj *x44;
    u16 x48;
    u8 pad4A[4];
    s16 x4E;
    u8 pad50[0x14];
    u8 x64;
};

typedef struct Vec {
    s32 x;
    s32 z;
    s32 pad[2];
} Vec;

extern volatile u16 D_8008A5B4;
extern s32 D_80080C10;
extern u16 D_80088AE4;
extern s16 D_80089320;
extern Sub *D_80086178;

extern u16 func_80031A1C(s32);
extern s16 func_8003BF54(u16);
extern s16 func_800B9208(Vec *);
extern void func_800B9274(s16, Vec *, s32);
extern s16 func_800C157C(Obj *);
extern void func_800C16A0(Obj *, s16);
extern void func_800CC61C(Obj *);

void func_800CCD34(Obj *a) {
    Obj *b;
    Obj *c;
    Vec v;
    Vec w;
    Vec u;
    Vec w2;
    s16 h1, h2, h3, h4;
    s16 y;
    u16 d1, d2, d3;
    u16 e;
    s32 angA, angC;
    s16 x, z, zz, q;
    s32 diff;
    s32 adiff;
    s16 ang;
    s16 opp;
    s32 m1, m2;
    s32 dist;
    s32 st;
    s32 lim;
    s32 k;
    s32 dir;
    u16 seed;

    b = a->x40;
    c = b->x44;
    v.x = b->sub->x1C - a->sub->x1C;
    v.z = b->sub->x20 - a->sub->x20;
    func_800B9208(&v);
    a->x48 -= D_8008A5B4;
    if ((s16)a->x48 <= 0) {
        a->x48 = 1;
        func_800CC61C(a);
    }
    h1 = a->xE + c->xE;
    h2 = a->x8 + c->x8;
    h3 = a->xA + c->xA;
    h4 = a->x13 + c->x13;
    if (func_80031A1C(100) < 90 && h4 >= 11) {
        a->x13 -= D_8008A5B4;
    }
    h1 = h1 * 3 / 4;
    h2 = h2 * 3 / 4;
    h3 = h3 * 3 / 4;
    h4 = h4 * 3 / 4;
    d1 = b->xE;
    d2 = b->x8;
    e = b->x18;
    d3 = b->xA;
    x = func_80031A1C(200) + (h4 + h2 / 2);
    zz = func_80031A1C(200) + (e += d2 / 2);
    z = zz;
    func_80031A1C(200);
    func_80031A1C(200);
    y = func_80031A1C(200) + (h1 + (h3 + (h4 + h2 / 2)));
    q = func_80031A1C(200) + (d1 + (d3 + e));
    if (D_80080C10 & 0x40) {
        q += 30;
        z = zz + 20;
        if (b->x64 == 0x16 || b->x64 == 0x12) {
            z = zz + 40;
        }
    } else {
        st = a->x1C;
        if (st < 10) {
            if (st >= 5) {
                x += 20;
                y += 10;
            }
        }
        if (D_80080C10 & 0x100) {
            x += 40;
        }
    }
    if (func_8003BF54(D_80088AE4) == 0) {
        z -= 50;
        q -= 50;
    }
    if (func_8003BF54(D_80088AE4) == 2) {
        z += 80;
        q += 50;
    }
    if ((b->x21 & 0xC0) == 0x40) {
        z += 50;
        q += 50;
    }
    x /= 2;
    z /= 2;
    diff = D_8008A5B4 * (x - z);
    D_8008A5B4;
    ang = func_800C157C(b);
    v.x = a->sub->x1C - b->sub->x1C;
    v.z = a->sub->x20 - b->sub->x20;
    ang = func_800B9208(&v) - ang;
    if (ang < 0) {
        ang = -ang;
    }
    ang &= 0xFFF;
    lim = diff;
    m1 = lim;
    if (m1 < 0) {
        m1 = -m1;
    }
    m2 = 0xAAAA;
    if (m1 < 40) {
        m1 = 0x8000;
    } else {
        m2 = 0x8000;
        if (m1 < 80) {
            m1 = 0xAAAA;
        } else if (m1 < 150) {
            m1 = 0x10000;
            m2 = 0x4000;
        } else {
            m1 = 0x20000;
            m2 = 0x2AAA;
        }
    }
    if (D_80080C10 & 0x40) {
        if (diff + 50 > 0) {
            b->sub->x2C = FIXMUL8(b->sub->x2C, m2);
            b->sub->x30 = FIXMUL8(b->sub->x30, m2);
        }
    } else if (diff + 50 > 0) {
        b->sub->x2C = FIXMUL8(b->sub->x2C, m2);
        b->sub->x30 = FIXMUL8(b->sub->x30, m2);
    }
    if (D_80080C10 & 0x08000000) {
        Sub *s = b->sub;
        s->x30 = 0;
        s->x2C = 0;
    }
    if (a->x36 != 0 && b->x36 != 0) {
        if (lim < 0) {
            if (b->x3E == -1) {
                b->x3E = func_800C157C(b);
            }
            func_800B9274(b->x3E, &w, FIXMUL8(0x9249, m1));
        } else {
            func_800B9274(ang, &w, FIXMUL8(0x9249, m1));
        }
        a->sub->x1C += w.x;
        a->sub->x20 += w.z;
        b->sub->x1C += w.x;
        b->sub->x20 += w.z;
        if (q > y) {
            seed = (y - q) + (func_80031A1C(100) + ((h3 + h1) + (h2 - d2)));
            if (func_80031A1C(seed) < 4) {
                a->x30 = 40;
                a->x32 = 40;
                a->x4E = 1;
                a->x38 = b;
                b->x32 = 10;
                b->x30 = 10;
                b->x38 = a;
            }
            if (func_80031A1C(seed) < 4) {
                c->x30 = 40;
                c->x32 = 40;
                c->x4E = 1;
                c->x38 = b;
                b->x32 = 10;
                b->x30 = 10;
                b->x38 = a;
            }
        }
        if (q < y) {
            if (func_80031A1C((u16)((q - y) + (func_80031A1C(100) + ((d3 + d1) + (d2 - h2))))) < 5) {
                b->x30 = 40;
                b->x32 = 40;
                b->x4E = 1;
                b->x38 = b;
                a->x32 = 10;
                a->x30 = 10;
                a->x38 = a;
            }
        }
    }
    lim += 15;
    if ((D_80080C10 & 0x100) && D_80089320 != -1) {
        lim += 100;
    }
    {
        s32 ax = v.x;
        s32 az;
        if (ax < 0) {
            ax = -ax;
        }
        az = v.z;
        if (az < 0) {
            az = -az;
        }
        if (ax < az) {
            dist = az + ax / 2;
        } else {
            dist = ax + az / 2;
        }
    }
    v.x = D_80086178->x1C - b->sub->x1C;
    v.z = D_80086178->x20 - b->sub->x20;
    m1 = func_800B9208(&v);

    opp = ang + 0x7FF;
    ang = m1 - opp;
    if (ang < 0) {
        ang = -ang;
    }
    k = 0;
    if (lim > 0 && diff >= -24 && ang < 0x400) {
        if (lim < 40) {
            k = 0x51E;
        } else if (lim < 70) {
            k = 0x71C;
        } else if (lim < 100) {
            k = 0xAAA;
        } else {
            k = 0x1000;
        }
        k = D_8008A5B4 * k;
        if (k != 0) {
            u.x = b->sub->x1C - a->sub->x1C;
            u.z = b->sub->x20 - a->sub->x20;
            angA = func_800B9208(&u);
            u.x = b->sub->x1C - c->sub->x1C;
            u.z = b->sub->x20 - c->sub->x20;
            angC = func_800B9208(&u);
if (angC < 0x800) { if (angA < angC) { dir = m1; } }
            func_800B9274(m1, &w, dist);
            w.x += b->sub->x1C;
            w.z += b->sub->x20;
            w.x -= a->sub->x1C;
            w.z -= a->sub->x20;
            w.x = FIXMUL8(w.x, k);
            w.z = FIXMUL8(w.z, k);
            a->sub->x1C = w.x + a->sub->x1C;
            a->sub->x20 = w.z + a->sub->x20;
            func_800B9274(m1, &w, dist);
            w.x += b->sub->x1C;
            w.z += b->sub->x20;
            w.x -= c->sub->x1C;
            w.z -= c->sub->x20;
            w.x = FIXMUL8(w.x, k);
            w.z = FIXMUL8(w.z, k);
            c->sub->x1C = w.x + c->sub->x1C;
            c->sub->x20 = w.z + c->sub->x20;
        }
    } else {
        if (lim < -100) {
            k = 0x11;
        } else if (lim < -70) {
            k = 0xE;
        } else if (lim < -40) {
            k = 0xB;
        } else if (lim < 0) {
            k = 8;
        }
        w.x = b->sub->x1C;
        w.z = b->sub->x20;
        w.x -= a->sub->x1C;
        w.z -= a->sub->x20;
        dir = func_800B9208(&w);
        if (b->x3E == -1) {
            b->x3E = func_800C157C(b);
        }
        if (((b->x3E - dir - 0x800) & 0xFFF) < 0x800) {
            dir = (dir - k) & 0xFFF;
        } else {
            dir = (dir + k) & 0xFFF;
        }
        w.x /= 2;
        w.z /= 2;
        {
            s32 ax = w.x;
            s32 az;
            if (ax < 0) {
                ax = -ax;
            }
            az = w.z;
            if (az < 0) {
                az = -az;
            }
            if (ax < az) {
                ax = az + ax / 2;
            } else {
                ax = ax + az / 2;
            }
            w.x += a->sub->x1C;
            w.z += a->sub->x20;
            func_800B9274(dir, &w2, ax);
        }
        b->sub->x1C = w.x + w2.x;
        b->sub->x20 = w.z + w2.z;
        a->sub->x1C = w.x - w2.x;
        a->sub->x20 = w.z - w2.z;
    }
    v.x = b->sub->x1C - a->sub->x1C;
    v.z = b->sub->x20 - a->sub->x20;
    ang = func_800B9208(&v);
    func_800C16A0(a, ang);
    a->x3E = ang;
    v.x = b->sub->x1C - c->sub->x1C;
    v.z = b->sub->x20 - c->sub->x20;
    ang = func_800B9208(&v);
    func_800C16A0(c, ang);
    c->x3E = ang;
}
