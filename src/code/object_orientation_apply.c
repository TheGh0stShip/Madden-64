#include "types.h"
#include "../../include/fixmul.h"
/* original-inline-asm: FIXMUL expands to inline asm in fixmul.h. */

typedef struct Object {
    u8 pad0[0x18];
    s16 pos[3];
    s16 unk1E;
    s16 rot[3];
    u8 pad26[0x1E0];
    u16 flags;
} Object;

void object_orientation_apply(Object *object, s32 *values)
{
    if (object->flags & 0x100) {
        object->rot[0] = -values[0] >> 16;
        object->rot[1] = -values[1] >> 16;
        object->pos[0] = -FIXMUL8(values[0], 0x4CCCC) >> 16;
        object->pos[1] = -FIXMUL8(values[1], 0x4CCCC) >> 16;
    } else {
        object->rot[0] = values[0] >> 16;
        object->rot[1] = values[1] >> 16;
        object->pos[0] = FIXMUL8(values[0], 0x4CCCC) >> 16;
        object->pos[1] = FIXMUL8(values[1], 0x4CCCC) >> 16;
    }
    object->rot[2] = values[2] >> 16;
    object->pos[2] = FIXMUL8(values[2], 0x4CCCC) >> 16;
}
