#include "types.h"
#include "fixmul.h"

typedef struct VectorScaleTarget {
    u8 pad[8];
    s32 *value;
} VectorScaleTarget;

void func_8000ED24(VectorScaleTarget *target, s32 *scale) {
    s32 *v = target->value;

    v[0xC4 / 4] = FIXMUL(v[0xC4 / 4], scale[0]);
    v[0xC8 / 4] = FIXMUL(v[0xC8 / 4], scale[1]);
    v[0xCC / 4] = FIXMUL(v[0xCC / 4], scale[2]);
}
