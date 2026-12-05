#include "types.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;
    s32 w;
} Vec4i;

extern u16 D_8008B3D4;
extern void func_80099814(Vec4i *src, Vec4i *dst);
extern s32 func_800998F8(Vec4i *m, Vec4i *src, Vec4i *dst, void *arg);
extern void func_80099ABC(Vec4i *src, Vec4i *dst);

void func_8009951C(s16 *rect, s16 *out, void *arg) {
    Vec4i pts[4];
    Vec4i tmp[4];
    Vec4i res[4];
    Vec4i a;
    Vec4i b;
    s32 x0, y0, x1, y1;
    s16 w, h;
    s16 m;
    s32 i;
    s32 d;
    s32 mn, mx, v;

    w = rect[2];
    x0 = rect[0];
    h = rect[3];
    y0 = rect[1];
    x1 = x0 + w;
    y1 = y0 + h;
    m = w;
    if (w < h) {
        m = h;
    }
    d = (s16)(m / 20);
    pts[0].x = x0; pts[0].y = y0; pts[0].z = D_8008B3D4;
    pts[1].x = x1; pts[1].y = y0; pts[1].z = D_8008B3D4;
    pts[2].x = x0; pts[2].y = y1; pts[2].z = D_8008B3D4;
    pts[3].x = x1; pts[3].y = y1; pts[3].z = D_8008B3D4;
    a.x = 0; a.y = 0; a.z = 0;
    func_80099814(&a, &b);
    for (i = 0; i < 4; i++) {
        func_80099814(&pts[i], &tmp[i]);
        if (func_800998F8(&b, &tmp[i], &res[i], arg)) {
            func_80099ABC(&res[i], &pts[i]);
            pts[i].x = (pts[i].x < (x0 - d)) ? (x0 - d) : ((pts[i].x > (x1 + d)) ? (x1 + d) : pts[i].x);
            pts[i].y = (pts[i].y < (y0 - d)) ? (y0 - d) : ((pts[i].y > (y1 + d)) ? (y1 + d) : pts[i].y);
            func_80099814(&pts[i], &tmp[i]);
            func_800998F8(&b, &tmp[i], &res[i], arg);
        }
    }
    mn = res[2].x; if (res[3].x < mn) mn = res[3].x;
    v = res[0].x; if (res[1].x < v) v = res[1].x;
    if (mn < v) v = mn;
    out[0] = v;
    mn = res[2].y; if (res[3].y < mn) mn = res[3].y;
    v = res[0].y; if (res[1].y < v) v = res[1].y;
    if (mn < v) v = mn;
    out[1] = v;
    mx = res[2].x; if (mx < res[3].x) mx = res[3].x;
    v = res[0].x; if (v < res[1].x) v = res[1].x;
    if (v < mx) v = mx;
    out[2] = v - out[0];
    mx = res[2].y; if (mx < res[3].y) mx = res[3].y;
    v = res[0].y; if (v < res[1].y) v = res[1].y;
    if (v < mx) v = mx;
    out[3] = v - out[1];
}
