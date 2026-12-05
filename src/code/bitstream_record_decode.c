#include "types.h"

typedef struct BitstreamGlyph {
    u8 rows;
    u8 width;
    u8 pad[2];
    u32 bits[10];
} BitstreamGlyph;

typedef struct BitstreamRecord {
    u8 pad0[4];
    u8 stride;   /* 0x4 */
    u8 pad5;
    u8 orient;   /* 0x6 */
    u8 style;    /* 0x7 */
    u8 pad8[4];
    u8 x;        /* 0xC */
    u8 y;        /* 0xD */
    s8 shape_hi;  /* 0xE */
    s8 shape_lo;  /* 0xF */
} BitstreamRecord;

extern BitstreamGlyph *D_80088638[40];
extern BitstreamGlyph *D_80088508[40];
extern u16 D_80071C58[6];

void bitstream_record_decode(u8 *dst, const BitstreamRecord *rec, u32 value, u32 flags)
{
    s32 pitch, xstep;
    u32 row, col, quotient, digit_hi, digit_lo, bits_hi, bits_lo, row_skew, col_skew, i, j, skew;
    BitstreamGlyph *glyph;
    u8 *line, *p;
    s8 shape;
    u8 orient;

    xstep = 1;
    if (rec->x == 0) {
        return;
    }
    pitch = rec->stride * 2;
    row = (rec->style >> 4) * 10;
    col = rec->style & 0xF;
    if (row > 30) {
        row = 30;
    }
    if (!(flags & 0x4000)) {
        glyph = D_80088638[row + col];
        digit_hi = value / 10;
        digit_lo = value - digit_hi * 10;
        quotient = digit_hi;
    } else {
        glyph = D_80088508[row + col];
        digit_lo = value / 10;
        digit_hi = value % 10;
        quotient = digit_lo;
    }
    if (quotient == 0 && (flags & 0x4000)) {
        digit_lo = digit_hi;
    }
    if (glyph == 0) {
        return;
    }
    bits_hi = glyph->bits[digit_hi];
    bits_lo = glyph->bits[digit_lo];
    shape = rec->shape_lo;
    if (shape >= 0) {
        row_skew = D_80071C58[shape];
    } else {
        row_skew = D_80071C58[-shape] << 1;
    }
    col_skew = D_80071C58[0];
    if (quotient != 0) {
        shape = rec->shape_hi;
        if (shape >= 0) {
            col_skew = D_80071C58[shape];
        } else {
            col_skew = D_80071C58[-shape] << 1;
        }
    }
    if (col < 5) {
        row_skew >>= 2;
    }
    line = dst + rec->y * pitch + rec->x;
    orient = rec->orient;
    if (orient & 0x1C) {
        if (orient & 0x10) {
            pitch = -pitch;
            xstep = -xstep;
        }
        if (orient & 0x08) {
            xstep = pitch;
            pitch = -1;
        }
        if (orient & 0x04) {
            xstep = -pitch;
            pitch = 1;
        }
    }
    for (i = 0; i < glyph->rows; i++) {
        p = line;
        skew = col_skew;
        if (quotient != 0) {
            for (j = 0; j < glyph->width; j++) {
                if ((bits_hi & 1) && *p >= 0x78) *p -= 0x18;
                if (skew & 1) {
                    p -= pitch;
                }
                if (skew & 2) {
                    p += pitch;
                }
                bits_hi >>= 1;
                skew >>= 2;
                p += xstep;
            }
        } else {
            if (skew & 1) {
                p -= pitch;
            }
            if (skew & 2) {
                p += pitch;
            }
            skew >>= 2;
            p += xstep;
        }
        if (skew & 1) {
            p -= pitch;
        }
        if (skew & 2) {
            p += pitch;
        }
        skew >>= 2;
        p += xstep;
        for (j = 0; j < glyph->width; j++) {
            if ((bits_lo & 1) && *p >= 0x78) *p -= 0x18;
            if (skew & 1) {
                p -= pitch;
            }
            if (skew & 2) {
                p += pitch;
            }
            bits_lo >>= 1;
            skew >>= 2;
            p += xstep;
        }
        line += pitch;
        if (row_skew & 1) {
            line -= xstep;
        }
        if (row_skew & 2) {
            line += xstep;
        }
        row_skew >>= 2;
    }
}
