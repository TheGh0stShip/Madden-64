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

extern u8 D_800784D0[];
extern s8 D_80085027;

extern void func_8001D088(UiText *, s32, u8 *, s32);
extern void func_80033308(s32, u8 *, s32, s32);
extern s32 func_8004DF94(u8 *);
extern void ui_menu_primary(s8 x, s8 y, s8 width, s8 height, s32 arg4, s32 arg5, u16 style);
extern void ui_menu_secondary(s8 x, s8 y, s8 width, s8 height, s32 arg4, s32 arg5, u8 style);
extern void ui_text_line_finalize(s8 x, s8 y, s8 width, s8 height, s32 arg4, s32 arg5, u16 tile);

void ui_text_layout_reverse(UiText *text, s32 arg1, u8 *cells, u8 *p, s32 arg4, s32 arg5) {
    u16 width;
    u16 height;
    u8 *table;
    u32 special;
    s32 use_special = 0;
    u32 bits;
    s8 x;
    u8 i;
    u8 mask;
    s32 tile;
    s8 y;
    u32 v;
    u8 head;
    u8 kind;
    u8 *q;
    s32 lo;
    s32 hi;
    s32 k;
    s8 xb;

    func_8001D088(text, arg1, p, arg5);
    width = text->unk8->unk1A;
    p++;
    height = text->unk8->unk1C;
    p += func_8004DF94(p) + 1;
    table = p;
    p += 0xB;
    func_80033308(0, D_800784D0, 0x16, 0);
    head = *p;
    special = 0;
    if (head == 0x90) {
        special = (p[1] << 16) | (p[2] << 8) | p[3];
    } else if (head & 0x80) {
        i = (head & 0xF) - 1;
        if (head & 0xF) {
            do {
                p++;
                k = (*p & 0x3F) * 2;
                D_800784D0[k] = 1;
            } while (i--);
        }
    } else {
        mask = head;
        if (head != 0) {
            mask <<= 3;
            if (mask) {
                do {
                    if (mask & 0x80) {
                        u32 w;
                        w = *++p;
                        w |= *++p << 8;
                        D_800784D0[(w & 0xF000) >> 11] = 2;
                    }
                    mask <<= 1;
                } while (mask);
            }
        }
    }

    p = table;
    bits = (cells[0x16] << 16) | (cells[0x17] << 8) | cells[0x18];
    i = 0;
    do {
        x = 0x63 - cells[i];
        y = cells[i + 1];
        y = (y & 0x3F) + 9;
        tile = *p;
        if (D_800784D0[i] != 0) {
            mask = 1;
        } else {
            mask = bits & 3;
        }
        if ((u8)tile != 0xFF) {
            ui_text_line_finalize(x, y, width, height, arg1, arg4, tile);
        }
        ui_menu_secondary(x, y, width, height, arg1, arg5, mask);
        p++;
        i += 2;
        bits >>= 2;
    } while (i < 0x16);

    p = table;
    bits = (cells[0x16] << 16) | (cells[0x17] << 8) | cells[0x18];
    i = 0;
    do {
        xb = 0x61 - cells[i];
        y = cells[i + 1];
        D_80085027 = (use_special ? (special & 3) : ((u32)(y << 24) >> 30)) + 1;
        y = (y & 0x3F) + 7;
        kind = D_800784D0[i];
        tile = *p;
        if (kind == 1) {
            mask = 1;
        } else {
            mask = bits & 3;
            if (kind == 2) {
                D_80085027 = 3;
            }
        }
        if ((u8)tile != 0xFF) {
            ui_text_line_finalize(xb, y, width, height, arg1, arg4, tile);
        }
        ui_menu_secondary(xb, y, width, height, arg1, arg5, mask);
        p++;
        bits >>= 2;
        special >>= 2;
        i += 2;
    } while (i < 0x16);

    head = *p;
    if (!(head & 0x80)) {
        mask = head;
        if (mask != 0) {
            mask <<= 3;
            D_80085027 = 1;
            if (mask) {
                tile = 8;
                do {
                    if (mask & 0x80) {
                        v = *++p;
                        v |= *++p << 8;
                        lo = v & 0x3F;
                        hi = (v >> 6) & 0x3F;
                        y = lo;
                        x = hi;
                        if (v & 0x20) {
                            y = lo | ~0x3F;
                        }
                        if ((v >> 6) & 0x20) {
                            x = hi | ~0x3F;
                        }
                        v &= 0xF000;
                        v >>= 11;
                        q = cells + v;
                        ui_menu_primary((0x5F - q[0]) - x, y + ((q[1] & 0x3F) + 7), width, height, arg1, arg5, tile);
                    }
                    mask <<= 1;
                    tile--;
                } while (mask);
            }
        }
    }
}
