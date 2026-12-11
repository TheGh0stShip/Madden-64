#include "types.h"

typedef struct UiScene {
    u16 *tiles;    /* 0x00: count, indices[count], attrs[] */
    u8 *pixels;    /* 0x04 */
    s32 palette;   /* 0x08 */
    u16 bits;      /* 0x0C */
    u16 cols;      /* 0x0E */
    u16 rows;      /* 0x10 */
    s16 tileW;     /* 0x12 */
    s16 tileH;     /* 0x14 */
    u16 x;         /* 0x16 */
    u16 y;         /* 0x18 */
    u8 pad1A[4];
    u16 width;     /* 0x1E */
    u8 pad20[0x10];
    s32 flags;     /* 0x30 */
    u8 pad34[4];
    s16 visible;   /* 0x38 */
    u8 pad3A[2];
    s16 pal;       /* 0x3C */
} UiScene;

typedef struct UiSceneObj {
    u8 pad0[8];
    UiScene *scene; /* 0x08 */
    u8 padC[0x10];
    s32 x;          /* 0x1C */
    s32 y;          /* 0x20 */
    u8 pad24[8];
    s32 timer;      /* 0x2C */
    s32 period;     /* 0x30 */
} UiSceneObj;

typedef struct ClipRect {
    u8 pad0[0x1F8];
    u16 left;
    u16 top;
    u16 w;
    u16 h;
} ClipRect;

typedef struct { u32 w0, w1; } Gfx;

extern Gfx *D_80084F5C;
extern ClipRect *D_8008B654;
extern u16 D_8008A5B4;
extern u16 D_80064AB0[];

extern void func_8000A3C0(s32);
extern void func_80009E14(s32);
extern void func_8000A22C(s32);
extern void func_80009E9C(s32);
extern void func_8000A13C(s32, s32, s32, s32);
extern void func_8000B008(s32);
extern void func_8000B1D8(s32, s32, s32, s32, s32);
extern void func_8000A63C(s32, s32);
extern void func_80009E58(s32);
extern void func_8000A984(s32);
extern void func_8000A8B8(s32);
extern void func_8000A830(s32);
extern void func_8000A874(s32);
extern void func_8000A8FC(s32);
extern void func_8000A940(s32);
extern void func_80009310(s32, s32);
extern void func_800093F4(s32);
extern void func_8000979C(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void display_texture_prepare(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_8001A520(UiSceneObj *);

#define SHIFTL(v, s, w) (((u32)(v) & ((1 << (w)) - 1)) << (s))

#define TEXRECT(xl, yl, xh, yh, s, t, dsdx, dtdy)                                 \
    {                                                                            \
        Gfx *_g = D_80084F5C++;                                                  \
        _g->w0 = SHIFTL(0xE4, 24, 8) | SHIFTL(xh, 12, 12) | SHIFTL(yh, 0, 12);   \
        _g->w1 = SHIFTL(xl, 12, 12) | SHIFTL(yl, 0, 12);                         \
        _g = D_80084F5C++;                                                       \
        _g->w0 = 0xB4000000;                                                     \
        _g->w1 = SHIFTL(s, 16, 16) | SHIFTL(t, 0, 16);                           \
        _g = D_80084F5C++;                                                       \
        _g->w0 = 0xB3000000;                                                     \
        _g->w1 = SHIFTL(dsdx, 16, 16) | SHIFTL(dtdy, 0, 16);                     \
    }

#define LOAD_TILE(addr, w, h)                                                    \
    switch (bits) {                                                              \
    case 4:                                                                      \
        func_8000979C(addr, 2, w, h, 0, 2, 2, 0, 0, 0, 0);                       \
        break;                                                                   \
    case 8:                                                                      \
        display_texture_prepare(addr, 2, 1, w, h, 0, 2, 2, 0, 0, 0, 0);          \
        break;                                                                   \
    case 16:                                                                     \
        display_texture_prepare(addr, 0, 2, w, h, 0, 2, 2, 0, 0, 0, 0);          \
        break;                                                                   \
    }

void ui_scene_render(UiSceneObj *obj)
{
    UiScene *scene = obj->scene;
    u32 r;
    u32 size;
    u16 idx;
    u16 w;
    u16 baseX;
    u16 baseY;
    u16 clipL;
    u16 clipT;
    u16 clipR;
    u16 clipB;
    u16 *attrs;
    u16 *idxp;
    u32 bits;
    s32 tw;
    s16 th;
    s16 h;
    u16 n;
    u16 last;
    u16 tex;
    u16 x, y;
    u16 x0, y0, x1, y1;
    s16 s, t;
    u32 c;
    s32 offs;
    u16 remaining;
    s32 lim;
    s32 rowBits;
    u32 rowSize;
    s16 xl, yl, xh, yh;

    if (scene->visible != 1) {
        return;
    }
    {
        Gfx *g = D_80084F5C++;
        g->w0 = 0xE7000000;
        g->w1 = 0;
    }
    func_8000A3C0(0x200000);
    func_80009E14(0x800000);
    func_8000A22C(0xC0);
    func_80009E9C(0x30);
    func_8000A13C(0, 0, 0, 0xFF);
    func_8000B008(0xE3205);
    func_8000B1D8(0x8000, 0x8000, 0, 0, 1);
    func_8000A63C(0, 0);
    func_80009E58(1);
    func_8000A984(0);
    func_8000A8B8(0);
    func_8000A830(0xC00);
    func_8000A874(0);
    func_8000A8FC(0);
    D_80084F5C->w0 = 0xFCFFFFFF;
    D_80084F5C->w1 = 0xFFFCF279;
    bits = scene->bits;
    D_80084F5C++;
    switch (bits) {
    case 4:
        func_8000A940(0x8000);
        func_80009310(0, scene->palette + (scene->pal << 5));
        break;
    case 8:
        func_8000A940(0x8000);
        func_800093F4(scene->palette);
        break;
    case 16:
        func_8000A940(0);
        break;
    }

    w = scene->tileW;
    tw = scene->tileW;
    th = scene->tileH;
    baseY = scene->y + obj->y;
    clipL = D_8008B654->left;
    clipT = D_8008B654->top;
    clipR = clipL + D_8008B654->w;
    clipB = clipT + D_8008B654->h;
    baseX = scene->x + obj->x;
    size = (u32)(tw * th * bits) >> 3;
    h = th;

    if (scene->tiles != 0) {
        s16 tw2 = tw;
        s16 th2 = th;
        idxp = scene->tiles;
        n = *idxp++;
        attrs = idxp + n;
        last = 0xFFFF;
        while (n--) {
            idx = *idxp++;
            x = baseX + tw2 * (idx % scene->cols);
            y = baseY + th2 * (idx / scene->cols);
            if ((s16)x + tw2 > (s16)clipL && (s16)x < (s16)clipR) {
                if ((s16)y + th2 > (s16)clipT && (s16)y < (s16)clipB) {
                    tex = attrs[idx] & 0x1FFF;
                    if (tex != last) {
                        LOAD_TILE(scene->pixels + tex * size, tw2, th2);
                        last = tex;
                    }
                    x0 = x;
                    y0 = y;
                    x1 = x + w;
                    y1 = y + h;
                    t = 0;
                    s = 0;
                    if ((s16)x0 < (s16)clipL) {
                        s = clipL - x0;
                        x0 = clipL;
                    }
                    if ((s16)y < (s16)clipT) {
                        t = clipT - y;
                        y0 = clipT;
                    }
                    if ((s16)clipR < (s16)x1) {
                        x1 = clipR;
                    }
                    if ((s16)clipB < (s16)y1) {
                        y1 = clipB;
                    }
                    xl = x0 << 2;
                    yl = y0 << 2;
                    x1--;
                    y1--;
                    xh = x1 << 2;
                    yh = y1 << 2;
                    switch (attrs[idx] >> 14) {
                    case 0:
                        TEXRECT(xl, yl, xh, yh, s << 5, t << 5, 0x1000, 0x400);
                        break;
                    case 1:
                        TEXRECT(xl, yl, xh, yh, (tw2 - (s16)s - 1) << 5, t << 5, -0x1000, 0x400);
                        break;
                    case 2:
                        TEXRECT(xl, yl, xh, yh, s << 5, (th2 - (s16)t - 1) << 5, 0x1000, -0x400);
                        break;
                    case 3:
                        TEXRECT(xl, yl, xh, yh, (tw2 - (s16)s - 1) << 5, (th2 - (s16)t - 1) << 5, -0x1000, -0x400);
                        break;
                    }
                }
            }
        }

        y = baseY;
        for (r = 0; r < scene->rows; r++) {
            x = baseX;
            for (c = 0; c < scene->cols; c++) {
                tex = *attrs++;
                if ((s16)x + (s16)w > (s16)clipL && (s16)x < (s16)clipR &&
                    (s16)y + h > (s16)clipT && (s16)y < (s16)clipB && !(tex & 0x2000)) {
                    s16 ss, tt;
                    last = tex & 0x1FFF;
                    LOAD_TILE(scene->pixels + last * size, (s16)w, h);
                    x0 = x;
                    y0 = y;
                    x1 = x + w;
                    y1 = y + h;
                    t = 0;
                    s = 0;
                    if ((s16)x0 < (s16)clipL) {
                        s = clipL - x0;
                        x0 = clipL;
                    }
                    if ((s16)y < (s16)clipT) {
                        t = clipT - y;
                        y0 = clipT;
                    }
                    if ((s16)clipR < (s16)x1) {
                        x1 = clipR;
                    }
                    if ((s16)clipB < (s16)y1) {
                        y1 = clipB;
                    }
                    xl = x0 << 2;
                    yl = y0 << 2;
                    x1--;
                    y1--;
                    xh = x1 << 2;
                    yh = y1 << 2;
                    ss = s << 5;
                    tt = t << 5;
                    TEXRECT(xl, yl, xh, yh, ss, tt, 0x1000, 0x400);
                }
                x += w;
            }
            y += h;
        }
    } else {
        offs = 0;
        y = baseY;
        if (scene->cols > 1 || scene->rows > 1) {
            for (r = 0; r < scene->rows; r++) {
                s16 tw3 = tw;

                x = baseX;
                for (c = 0; c < scene->cols; c++) {
                    if ((s16)x + tw3 > (s16)clipL && (s16)x < (s16)clipR &&
                        (s16)y + h > (s16)clipT && (s16)y < (s16)clipB) {
                        s16 ss, tt;
                        LOAD_TILE(scene->pixels + offs, tw3, h);
                        x0 = x;
                        y0 = y;
                        x1 = x + w;
                        y1 = y + h;
                        t = 0;
                        s = 0;
                        if ((s16)x0 < (s16)clipL) {
                            s = clipL - x0;
                            x0 = clipL;
                        }
                        if ((s16)y < (s16)clipT) {
                            t = clipT - y;
                            y0 = clipT;
                        }
                        if ((s16)clipR < (s16)x1) {
                            x1 = clipR;
                        }
                        if ((s16)clipB < (s16)y1) {
                            y1 = clipB;
                        }
                        xl = x0 << 2;
                        yl = y0 << 2;
                        x1--;
                        y1--;
                        xh = x1 << 2;
                        yh = y1 << 2;
                        ss = s << 5;
                        tt = t << 5;
                        TEXRECT(xl, yl, xh, yh, ss, tt, 0x1000, 0x400);
                    }
                    x += w;
                    offs += size;
                }
                y += h;
            }
        } else {
            remaining = h;
            w = scene->width;
            lim = 0x800;
            if (bits == 16) {
                lim = 0x1000;
            }
            rowBits = (s16)w * bits;
            rowSize = (u32)rowBits >> 3;
            h = lim / rowSize;
            rowSize = (u32)rowBits >> 6;
            if (D_80064AB0[rowSize] < h) {
                h = D_80064AB0[rowSize];
            }
            if (h == 0) {
                h = 1;
            }
            while (remaining != 0) {
                if (h > remaining) {
                    h = remaining;
                }
                if ((s16)baseX + (s16)w > (s16)clipL && (s16)baseX < (s16)clipR &&
                    (s16)y + h > (s16)clipT && (s16)y < (s16)clipB) {
                    LOAD_TILE(scene->pixels + offs, (s16)w, h);
                    y0 = y;
                    y1 = y + h;
                    x0 = baseX;
                    t = 0;
                    s = 0;
                    x1 = baseX + w;
                    if ((s16)x0 < (s16)clipL) {
                        s = clipL - x0;
                        x0 = clipL;
                    }
                    if ((s16)y < (s16)clipT) {
                        t = clipT - y;
                        y0 = clipT;
                    }
                    if ((s16)clipR < (s16)x1) {
                        x1 = clipR;
                    }
                    if ((s16)clipB < (s16)y1) {
                        y1 = clipB;
                    }
                    yl = y0 << 2;
                    xl = x0 << 2;
                    x1--;
                    y1--;
                    xh = x1 << 2;
                    yh = y1 << 2;
                    s <<= 5;
                    t <<= 5;
                    if (scene->flags & 0x10000) {
                        TEXRECT(xl, yl, xh, yh, s, (h << 5) - 0x20, 0x1000, -0x400);
                    } else {
                        TEXRECT(xl, yl, xh, yh, s, t, 0x1000, 0x400);
                    }
                }
                offs += (u32)((s16)w * h * bits) >> 3;
                remaining -= h;
                y += h;
            }
        }
    }

    if (scene->flags & 0x100) {
        obj->timer -= D_8008A5B4 * 60;
        if (obj->timer <= 0) {
            do {
                obj->timer += obj->period;
                func_8001A520(obj);
            } while (obj->timer <= 0);
        }
    }
}
