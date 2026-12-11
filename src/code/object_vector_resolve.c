#include "types.h"
#include "fixmul.h"

typedef struct ObjectVectorSource {
    u8 pad00[0x1C];
    s32 x;
    s32 y;
    s32 z;
} ObjectVectorSource;

u32 object_vector_resolve(ObjectVectorSource *source, s32 *output, s32 angle, s32 negative)
{
    angle = -angle;
    if (negative != 0) {
        output[0] = FIXMUL8(-source->x, 0x4CCCC);
        output[1] = FIXMUL8(-source->y, 0x4CCCC);
    } else {
        output[0] = FIXMUL8(source->x, 0x4CCCC);
        output[1] = FIXMUL8(source->y, 0x4CCCC);
        angle -= 0x800;
    }
    output[2] = FIXMUL8(source->z, 0x4CCCC);
    return angle & 0xFFF;
}
