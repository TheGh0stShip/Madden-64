#include "types.h"

typedef struct FontMetrics {
    u8 pad00[2];
    s16 line_height;
    s16 proportional;
    s16 rows;
    s16 width;
    u8 pad0A[2];
    u16 column_widths[96];
    u8 *data;
    u8 padD0[8];
} FontMetrics;

typedef struct TextPos {
    s16 x;
    s16 y;
} TextPos;

extern FontMetrics D_80088B78[];
extern s16 D_80069280;
extern s32 D_8006BFA0;
typedef struct TextBounds {
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
} TextBounds;

extern TextBounds D_80086C30;

s16 func_80016A24(s16, u8 *);
s16 func_80016BB0(s16, const u8 *);
s16 func_80031A58(void);
u32 memory_pool_range_take(s32, u32);
s16 resource_stream_process(s16, s16, s16);

u8 *resource_stream_decode(s16 font, TextPos *pos, u8 *text, s32 mode) {
    u16 ypos;
    u8 *out;
    u8 *src;
    u8 *dst;
    u8 *cursor;
    u8 *p;
    s16 x;
    s16 prev;
    s16 stride;
    s16 height;
    s16 col;
    s16 row;
    u16 w;
    s16 glyph;
    u16 gw;
    u8 c;

    prev = -1;
    if (*text == 0) {
        text = (u8 *)&D_8006BFA0;
    }
    x = pos->x;
    ypos = pos->y;
    if (x < D_80086C30.x0) {
        D_80086C30.x0 = x;
    }
    if (pos->y < D_80086C30.y0) {
        D_80086C30.y0 = pos->y;
    }
    stride = func_80016A24(font, text);
    height = func_80016BB0(font, text);
    while (stride & 0xF) {
        stride++;
    }
    out = (u8 *)memory_pool_range_take(0, stride * height / 2);
    dst = out;
    for (col = 0; col < stride * height / 2; col += 4) {
        *(s32 *)dst = 0;
        dst += 4;
    }
    p = text;
    c = *p;
    if (c != 0) {
        do {
            glyph = c;
            glyph -= 0x20;
            if (glyph != 0) {
                w = D_80088B78[font].column_widths[glyph];
                gw = w;
                if (D_80088B78[font].width < (s16)gw) {
                    gw = D_80088B78[font].width;
                }
                src = D_80088B78[font].data;
                src += (glyph - 1) * D_80088B78[font].width / 2;
                if (D_80069280 == 1) {
                    if ((u16)(prev - 0x10) >= 10) {
                        if (glyph < 0x10 || glyph >= 0x1A) {
                            x -= resource_stream_process(prev, glyph, font);
                        }
                    }
                }
                cursor = out + x / 2;
                for (row = 0; row < D_80088B78[font].rows; row++) {
                    for (col = 0; col < (s16)gw; col += 2) {
                        if (!(x & 1)) {
                            *cursor |= (*src & 0xF) << 4;
                            *cursor |= *src++ >> 4;
                            cursor++;
                        } else {
                            *cursor++ |= *src & 0xF;
                            *cursor |= *src++ & 0xF0;
                        }
                    }
                    cursor += col < (s16)w;
                    cursor += (stride - (s16)w) / 2;
                    src += D_80088B78[font].width * D_80088B78[font].line_height / 2 - (s16)gw / 2;
                    src -= gw & 1;
                }
            }
            if (D_80088B78[font].proportional == 1) {
                x += D_80088B78[font].column_widths[glyph];
            } else {
                x += D_80088B78[font].column_widths[0];
            }
            if (x < func_80031A58()) {
                p++;
                c = *p;
                prev = glyph;
            } else {
                break;
            }
        } while (c != 0);
    }
    if (x - pos->x > D_80086C30.x1) {
        D_80086C30.x1 = x - pos->x;
    }
    if ((s16)ypos - pos->y > D_80086C30.y1) {
        D_80086C30.y1 = (s16)ypos - pos->y;
    }
    return out;
}
