#include "types.h"

extern u8 D_80085027;
extern u8 D_800794FC;
extern u8 D_80079500;

static __inline__ u16 glyph_offset_at(u16 *table, u16 glyph)
{
    return table[glyph + 1];
}

void ui_text_line_finalize(s8 x, s8 y, s8 surface_width, s8 surface_height,
                         u8 *surface, u8 *font, u16 glyph)
{
    u16 *table = (u16 *)font;
    s32 glyph_offset = glyph_offset_at(table, glyph);
    u8 horizontal_bearing, vertical_bearing, glyph_width, glyph_height;
    u16 row, column;
    s16 stride;
    s8 pixel_x;
    s32 bit;
    u8 *cursor;
    s8 start_x;

    D_800794FC = D_80085027;
    D_80079500 = D_800794FC << 4;
    cursor = (u8 *)table + glyph_offset;
    horizontal_bearing = *cursor++;
    vertical_bearing = *cursor++;
    glyph_width = *cursor++;
    glyph_height = *cursor++;

    if (x - (s8)horizontal_bearing >= surface_width) {
        return;
    }
    if (x - (s8)horizontal_bearing - glyph_width < 0) {
        return;
    }
    glyph_offset = y + (s8)vertical_bearing;
    if (glyph_offset + glyph_height >= surface_height) {
        return;
    }
    if (glyph_offset < 0) {
        return;
    }
    start_x = x - horizontal_bearing;
    row = 0;
    y += vertical_bearing;
    stride = surface_width / 2;
    glyph_offset = y * stride;
    for (; row < glyph_height; row++) {
        pixel_x = start_x;
        bit = 0;
        for (column = 0; column < glyph_width; column++) {
            if (*cursor & (0x80 >> bit)) {
                u8 old = surface[glyph_offset + ((u8)pixel_x >> 1)];
                if (pixel_x & 1) {
                    old = (old & 0xF0) + (1 + D_800794FC);
                } else {
                    old = (old & 0x0F) + (16 + D_80079500);
                }
                surface[glyph_offset + ((u8)pixel_x >> 1)] = old;
            }
            bit++;
            if (bit == 8) {
                bit = 0;
                cursor++;
            }
            pixel_x--;
        }
        if (bit != 0) {
            u8 *next_byte = cursor + 1;
            cursor = next_byte;
        }
        glyph_offset += stride;
    }
}
