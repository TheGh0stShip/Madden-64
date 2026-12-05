#include "resource_stream.h"

typedef struct {
    u8 reserved[0xC];
    u16 column_widths[96];
    u8 reservedCC[0xC];
} FontMetrics;

extern FontMetrics D_80088B78[];
extern s16 D_80069280;
extern s16 resource_stream_process(s16 first, s16 second, s16 font);

s16 func_80016A24(s16 font, u8 *source)
{
    s16 previous = -1;
    s16 longest = 0;
    s16 width = 0;
    u8 *string = source;
    u8 character;
    s16 glyph;

    while ((character = *string) != 0) {
        glyph = character;
        glyph -= ' ';
        if (character == '\n') {
            if (width > longest) {
                longest = width;
            }
            width = 0;
        } else {
            width += D_80088B78[font].column_widths[glyph];
            if (D_80069280 == 1 &&
                (u16)(previous - 0x10) >= 10 &&
                (glyph < 0x10 || glyph >= 0x1A)) {
                width -= resource_stream_process(previous, glyph, font);
            }
        }
        previous = glyph;
        string++;
    }

    if (longest == 0) {
        longest = width;
    }
    return longest;
}
