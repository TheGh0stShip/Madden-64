#include "types.h"
#include "fixmul.h"

typedef struct TextureScale {
    u8 pad[0x3C];
    s32 scale;
    s32 unit;
    s32 width;
    s32 height;
} TextureScale;

void texture_scale_configure(TextureScale *object, u8 scale, u8 index)
{
    if (scale < 0x3C) {
        scale = 0x3C;
    }
    if (scale >= 0x57) {
        scale = 0x56;
    }
    object->scale = scale * 4 - 0x35;
    object->scale = FIXMUL(object->scale, 0x26666);
    object->unit = 0x10000;
    object->width = 0x10000 + index * 64;
    object->height = 0x10000 + index * 32;
}
