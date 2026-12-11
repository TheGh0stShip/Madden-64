#include "types.h"

typedef struct UiLayout {
    u8 pad0[0x1A];
    u16 unk1A;
    u16 unk1C;
} UiLayout;

typedef struct UiText {
    u8 pad0[8];
    UiLayout *unk8;
} UiText;

extern u8 D_80085027;
extern u8 D_800784B8[];

extern void func_8001D088(UiText *object, u8 *dst, u8 *src, s32 arg3);
extern s32 func_8004DF94(u8 *);
extern void func_80033308(s32, u8 *, u32, u8);
extern void ui_text_line_update(s8 x, s8 y, s8 w, s8 h, u8 *surface, u8 *font, u16 k);
extern void ui_menu_primary(s8 x, s8 y, s8 surface_width, s8 surface_height, u8 *surface, const u8 *font, u16 glyph);

void ui_text_layout_forward(UiText *text, u8 *surface, u8 *cells, u8 *data, u8 *font, s32 arg5) {
    u16 width;
    u16 height;
    u8 *saved;
    u32 bits;
    u32 extra;
    s32 has_extra;
    u8 c;
    u8 i;
    u8 m;
    s8 x;
    s8 y;
    s16 k;
    u8 *base;
    u32 w;

    func_8001D088(text, surface, data, arg5);
    width = text->unk8->unk1A;
    height = text->unk8->unk1C;
    data++;
    data += func_8004DF94(data) + 1;
    saved = data;
    data += 11;
    func_80033308(0, D_800784B8, 0x16, 0);
    extra = 0;
    has_extra = 0;
    c = *data;
    if (c == 0x90) {
        has_extra = 1;
        extra = (data[1] << 16) | (data[2] << 8) | data[3];
    } else if (c & 0x80) {
        i = c & 0xF;
        while (i--) {
            data++;
            k = *data & 0x3F;
            D_800784B8[k << 1] = 1;
        }
    } else if ((m = c) != 0) {
        for (m <<= 3; m != 0; m <<= 1) {
            if (m & 0x80) {
                data++;
                w = *data;
                data++;
                w |= *data << 8;
                w &= 0xF000;
                w >>= 11;
                D_800784B8[w] = 2;
            }
        }
    }

    bits = (cells[0x16] << 16) | (cells[0x17] << 8) | cells[0x18];
    data = saved;
    for (i = 0; i < 0x16; i += 2) {
        x = cells[i];
        y = (cells[i + 1] & 0x3F) + 9;
        k = *data;
        if ((k & 0xFF) != 0xFF) {
            ui_text_line_update(x, y, width, height, surface, font, k);
        }
        if (D_800784B8[i] != 0) {
            m = 1;
        } else {
            m = bits & 3;
        }
        ui_menu_primary(x, y, width, height, surface, (const u8 *)arg5, m);
        data++;
        bits >>= 2;
    }

    bits = (cells[0x16] << 16) | (cells[0x17] << 8) | cells[0x18];
    data = saved;
    for (i = 0; i < 0x16; i += 2) {
        x = cells[i] - 2;
        y = cells[i + 1];
        if (has_extra) {
            D_80085027 = (extra & 3) + 1;
        } else {
            D_80085027 = ((y >> 6) & 3) + 1;
        }
        y = (y & 0x3F) + 7;
        c = D_800784B8[i];
        k = *data;
        if (c == 1) {
            m = 1;
        } else {
            m = bits & 3;
            if (c == 2) {
                D_80085027 = 3;
            }
        }
        if ((k & 0xFF) != 0xFF) {
            ui_text_line_update(x, y, width, height, surface, font, k);
        }
        ui_menu_primary(x, y, width, height, surface, (const u8 *)arg5, m);
        data++;
        bits >>= 2;
        extra >>= 2;
    }

    c = *data;
    if (!(c & 0x80)) {
        m = c;
        if (m != 0) {
            m <<= 3;
            D_80085027 = 1;
            for (k = 4; m != 0; m <<= 1, k++) {
                if (m & 0x80) {
                    data++;
                    w = *data;
                    data++;
                    w |= *data << 8;
                    y = w & 0x3F;
                    x = (w >> 6) & 0x3F;
                    if (w & 0x20) {
                        y |= -0x40;
                    }
                    if ((w >> 6) & 0x20) {
                        x |= -0x40;
                    }
                    w &= 0xF000;
                    w >>= 11;
                    base = cells + w;
                    x += base[0] - 2;
                    y += (base[1] & 0x3F) + 7;
                    ui_menu_primary(x, y, width, height, surface, (const u8 *)arg5, k);
                }
            }
        }
    }
}
