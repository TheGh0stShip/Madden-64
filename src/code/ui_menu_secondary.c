#include "types.h"

extern u8 D_80085027;
extern u8 D_800794FC;
extern u8 D_80079500;

void ui_menu_secondary(s8 x, s8 y, s8 surface_width, s8 surface_height,
                     u8 *surface, const u8 *font, u16 glyph)
{
    const u16 *table = (const u16 *)font;
    s32 offset = table[glyph + 1];
    u8 horizontal_bearing, vertical_bearing, glyph_width, glyph_height;
    u16 row, column;
    s16 stride;
    s8 pixel_x;
    const u8 *cursor;
    s8 start_x;

    D_800794FC = D_80085027;
    D_80079500 = D_800794FC << 4;
    offset += 2;
    offset += *table * 2;
    cursor = (const u8 *)table + offset;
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
    offset = y + (s8)vertical_bearing;
    if (offset + glyph_height >= surface_height) {
        return;
    }
    if (offset < 0) {
        return;
    }
    start_x = x - horizontal_bearing;
    row = 0;
    y += vertical_bearing;
    stride = surface_width / 2;
    offset = y * stride;
    for (; row < glyph_height; row++) {
        pixel_x = start_x;
        for (column = 0; column < glyph_width; column++) {
            u16 pixel = *cursor;
            if (pixel != 0) {
                u8 old = surface[offset + ((u8)pixel_x >> 1)];
                if (pixel_x & 1) {
                    old = (old & 0xF0) + (pixel + D_800794FC);
                } else {
                    old = (old & 0x0F) + (D_80079500 + (pixel << 4));
                }
                surface[offset + ((u8)pixel_x >> 1)] = old;
            }
            cursor++;
            pixel_x--;
        }
        offset += stride;
    }
}
