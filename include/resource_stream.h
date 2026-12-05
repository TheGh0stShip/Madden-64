#ifndef MADDEN64_RESOURCE_STREAM_H
#define MADDEN64_RESOURCE_STREAM_H

#include "types.h"

typedef struct TextPos {
    s16 x;
    s16 y;
} TextPos;

s16 func_80016A24(s16 font, u8 *text);
s32 func_80016BB0(s16 font, const u8 *text);
u8 *resource_stream_decode(s16 font, TextPos *pos, u8 *text, s32 mode);

#endif
