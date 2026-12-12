#include "types.h"

typedef struct {
    u32 w0;
    u32 w1;
} Gfx;

typedef struct {
    u16 w0;
    u16 w2;
    u16 w4;
    u16 w6;
    u8 mode;
    u8 pad9[3];
    s32 unkC;
    s32 tex;
} DispObj;

typedef struct {
    u8 pad0[8];
    DispObj *obj;
} DispProc;

typedef struct {
    u8 pad0[0x18];
    s16 x;
    s16 y;
    s16 z;
} Cam;

typedef struct {
    u8 pad0[8];
    s32 ax;
    u8 padC[8];
    s32 ay;
    u8 pad18[8];
    s32 az;
} Task;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Vec4;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;


extern u16 D_80064A48;
extern u16 D_80064A4C;
extern u16 D_80064A4E;
extern s16 D_80065458;
extern s16 *D_8006545C;
extern f32 D_80065464;
extern f32 D_80065468;
extern f64 D_80065470;
extern f64 D_80065478;
extern u16 D_80065480;
extern s16 D_80065482;
extern s16 D_80065484;
extern Gfx *D_80084F5C;
extern s16 D_8008955C;
extern volatile u16 D_8008A5B4;
extern Cam *D_8008B654;

extern s32 func_8002E828(s16);
extern s32 func_8002E848(s16);
extern void func_800109A4(s32, s32);
extern void func_80009E14(s32);
extern void func_8000A404(s32);
extern void func_8000A63C(u32, u32);
extern void func_8000979C(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern u16 func_80031A1C(u16);
extern Task *func_8002DED0(void);
extern s32 func_80010AB4(Vec4 *, Vec3 *);
extern void func_8000A5D4(s32, s32);
extern void func_80010C78(DispProc *, DispObj *, s32);

void display_object_process(DispProc *arg0)
{
    f32 px = 0.0f;
    f32 py = px;
    DispObj *obj = arg0->obj;
    u8 mode = obj->mode;

    if ((mode == 1 || mode == 2) && D_80065458 != 0) {
        s16 j;
        s16 k;
        s16 idx;
        f32 ax, ay, az;
        f32 dot0;
        s32 gx, gy;
        s16 cy;
        f32 fy;
        s16 i;
        s16 cx;
        s32 nx, ny;
        s16 o;
        u8 m;
        s16 dx, dy;
        Task *task;
        f32 fx;
        s16 iy;
        f32 t;
        s16 ix;

        cy = D_8008B654->y;
        cx = D_8008B654->x;
        D_8008955C = (D_80064A4C + 0xC00) & 0xFFF;
        fx = cx;
        fy = cy;
        D_80065468 = (u16)(D_80064A4E / 96);
        D_80065470 -= func_8002E828(D_8008955C) * D_80065464 * D_80065468;
        D_80065478 += func_8002E848(D_8008955C) * D_80065464 * D_80065468;
        ix = D_80065470 + fx;
        t = 0.0009765625 * (f32)ix;
        iy = D_80065478 + fy;
        nx = t;
        gx = (t < 0.0) ? (f32)(nx - 1) : (f32)nx;
        t = 0.0009765625 * (f32)iy;
        ny = t;
        gy = (t > 0.0) ? (f32)(ny + 1) : (f32)ny;
        gx <<= 10;
        gy <<= 10;
        dx = ix - gx;
        gx = cx - dx;
        dy = gy - iy;
        gy = cy + dy;
        func_800109A4(0x3FFF, obj->unkC);
        func_80009E14(0x800000);
        func_8000A404(4);
        m = mode;
        if (m == 1) {
            func_8000A63C(0x443078, 0x113078);
        }
        if (m == 2) {
            func_8000A63C(0x4049D8, 0x4049D8);
        }
        func_8000979C(obj->tex, 2, obj->w0, obj->w2, 0, 2, 2, obj->w4, obj->w6, 0, 0);
        i = 0;
        for (; i < 0x400; i++) {
            if (m == 1) {
                s16 v = D_8006545C[i];
                if (v >= 1 && v <= 8) {
                    D_8006545C[i] = v - D_8008A5B4;
                } else if (v >= 9) {
                    D_8006545C[i] = v - D_8008A5B4 * 3;
                }
            }
            if (m == 2) {
                if (D_8006545C[i] != 0) {
                    D_8006545C[i] -= D_8008A5B4;
                }
            }
        }
        for (i = 0; i < 0x400; i++) {
            if (D_8006545C[i] < 0) {
                D_8006545C[i] = 0;
            }
        }
        m = mode;
        if (m == 1) {
            D_8006545C[func_80031A1C(0x400)] = 0x12E;
            D_8006545C[func_80031A1C(0x400)] = 0x12E;
        }
        if (m == 2) {
            D_8006545C[func_80031A1C(0x400)] = 0x12C;
        }
        task = func_8002DED0();
        ax = task->ax * D_80065464;
        ay = task->ay * D_80065464;
        az = task->az * D_80065464;
        dot0 = ax * D_8008B654->x + ay * D_8008B654->y + az * D_8008B654->z;

        for (i = 0; i < 0x20; i++) {
            s32 yoff = 32 * i;
            s32 yb = yoff - 0x800;
            s32 yA = gy + yb;
            for (j = 0; j < 0x20; j++) {
                s32 x0;
                s32 y0;
                s32 x2;
                s32 y1;
                s32 x1;
                s32 xoff;
                s32 xa, xb, ya;
                idx = j + (i << 5);
                if (D_8006545C[idx] == 0) {
                    continue;
                }
                xoff = 32 * j;
                k = 0;
                xa = xoff - 0x400;
                xb = xoff + 0x400;
                ya = yoff - 0x400;
                x0 = gx + xa;
                x1 = gx + xoff;
                x2 = gx + xb;
                y0 = gy + ya;
                y1 = gy + yoff;
                for (; k < 9; k++) {
                    f32 scale;
                    f32 b, c, d;
                    s16 vis;
                    f32 ox, oy, oz;
                    s32 r[4];
                    f32 a;
                    Vec4 out;
                    Vec3 in;
                    f32 h;
                    s32 two;

                    if (k == 0) { px = x0; py = yA; }
                    two = 2;
                    if (k == 1) { px = x1; py = yA; }
                    else if (k == two) { px = x2; py = yA; }
                    else if (k == 3) { px = x0; py = y0; }
                    else if (k == 4) { px = x1; py = y0; }
                    else if (k == 5) { px = x2; py = y0; }
                    else if (k == 6) { px = x0; py = y1; }
                    else if (k == 7) { px = x1; py = y1; }
                    else if (k == 8) { px = x2; py = y1; }
                    o = idx;
                    h = D_8006545C[o];
                    if (m == 1 && D_8006545C[o] < 7) {
                        h = 0.0f;
                    }
                    if (!(dot0 < ax * px + ay * py + az * h)) {
                        continue;
                    }
                    in.x = -px;
                    in.y = -py;
                    if (m == 2) {
                        in.z = -h * D_80065482;
                    } else {
                        in.z = -h * D_80065484;
                    }
                    r[3] = func_80010AB4(&out, &in);
                    ox = out.x;
                    oy = out.y;
                    oz = out.z;
                    vis = 1;
                    if (oz < 0.0) {
                        vis = 0;
                    }
                    if (ox < 0.0 || ox >= 340.0) {
                        vis = 0;
                    }
                    if (oy < 0.0 || oy >= 260.0) {
                        vis = 0;
                    }
                    scale = 50.0 / oz;
                    if (scale > 1.5) {
                        scale = 1.5f;
                    }
                    if (m == 1 && D_8006545C[idx] >= 7 && scale > 0.06) {
                        scale = 0.06f;
                    }
                    if (m == 2) {
                        b = 1.0f;
                        d = 3.0f;
                        a = b;
                        c = d;
                    } else {
                        a = 6.0f;
                        b = 1.0f;
                        c = 8.0f;
                        d = 4.0f;
                    }
                    if (m == 1) {
                        s16 v;
                        o = idx;
                        v = D_8006545C[o];
                        if (v < 8) {
                            if ((u16)(v - 5) < 2) {
                                a = 3.0f; b = 6.0f; c = 12.0f; d = 15.0f;
                                scale *= 2.0;
                            } else if ((u16)(v - 3) < 2) {
                                a = 3.0f; b = 14.0f; c = 12.0f; d = 23.0f;
                                scale *= 2.0;
                            } else if ((u16)(v - 1) < 2) {
                                a = 3.0f; b = 23.0f; c = 12.0f; d = 32.0f;
                                scale *= 2.0;
                            }
                        }
                    }
                    if (vis) {
                        f64 s = 32.0 * scale;
                        f32 xr = ox + s;
                        f32 xl = ox - s;
                        s16 t3;
                        f64 kinv, k1024, keps;
                        f32 k32;
                        s16 sxr;
                        s16 fr;
                        s16 s0;
                        u16 sxl;
                        s32 iyr, iyl;
                        f32 f;
                        s16 s1;
                        s32 ixr;
                        f64 slope;
                        u16 syr;
                        s16 fl;
                        Gfx *g;
                        f32 yr, yl;
                        s16 t2;
                        u16 syl;
                        f64 kone; f64 slope2;
                        f32 du, dv;
                        s32 ixl;

                        if (xr < 0.0) {
                            return;
                        }
                        if (xl < 0.0) {
                            du = c - a;
                            { f32 na = (-xl / (xr - xl)) * du + a; a = na; }
                            xl = 0.0f;
                        }
                        keps = 1e-05;
                        ixr = xr;
                        { f32 tx = xr - (s16)ixr;
                        ixl = xl;
                        k32 = 32.0f;
                        fr = (s16)(k32 - tx * k32); }
                        kone = 1.0;
                        kinv = 0.03125;
                        fl = (s16)(k32 - (xl - (s16)ixl) * k32);
                        du = c - a;
                        slope2 = du / (xr - xl);
                        c = c - (kone - (f32)fr * kinv) * slope2;
                        a = a - (kone - (f32)fl * kinv) * slope2;
                        yl = oy - s;
                        k1024 = 1024.0;
                        du = c - a;
                        f = du / (f32)((s16)ixr - (s16)ixl + keps);
                        yr = oy + s;
                        s1 = k1024 * f;
                        sxl = 4 * ixl;
                        s0 = 32.0 * a;
                        sxr = 4 * ixr;
                        if (m == 1) {
                            f64 s2 = 96.0 * scale;
                            yl = oy - s2;
                            yr = oy + s2;
                        }
                        if (yr < 0.0) {
                            return;
                        }
                        if (yl < 0.0) {
                            dv = d - b;
                            { f32 nb = (-yl / (yr - yl)) * dv + b; b = nb; }
                            yl = 0.0f;
                        }
                        iyr = yr;
                        dv = d - b;
                        slope = dv / (yr - yl);
                        iyl = yl;
                        fr = (s16)(k32 - (yr - (s16)iyr) * k32);
                        d = d - (kone - (f32)fr * kinv) * slope;
                        syl = 4 * iyl;
                        fl = (s16)(k32 - (yl - (s16)iyl) * k32);
                        b = b - (kone - (f32)fl * kinv) * slope;
                        dv = d - b;
                        f = dv / (f32)((s16)iyr - (s16)iyl + keps);
                        t3 = k1024 * f;
                        syr = 4 * iyr;
                        t2 = 32.0 * b;
                        func_8000A5D4((u16)out.w, 0);
                        g = D_80084F5C++;
                        g->w0 = 0xE4000000 | ((sxr & 0xFFC) << 12) | (syr & 0xFFC);
                        g->w1 = ((sxl & 0xFFC) << 12) | (syl & 0xFFC);
                        g = D_80084F5C++;
                        g->w0 = 0xB4000000;
                        g->w1 = (s0 << 16) | (t2 & 0xFFFF);
                        g = D_80084F5C++;
                        g->w0 = 0xB3000000;
                        g->w1 = (s1 << 16) | (t3 & 0xFFFF);
                    }
                }
            }
        }
    } else if (obj->mode == 0) {
        D_80065480 = D_80064A48;
        if (D_80064A48 == 0) {
            func_80010C78(arg0, obj, 0);
        }
    }
}
