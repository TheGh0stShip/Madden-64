#include "types.h"

#define BOUND_X_MIN (-0x02900000)
#define BOUND_X_MAX 0x02900000
#define BOUND_Z_MIN (-0x04F00000)
#define BOUND_Z_MAX 0x04F00000

void func_800AA1A8(u8* object) {
    *(s32*)(object + 0xB0) = BOUND_X_MIN;
    *(s32*)(object + 0xB4) = BOUND_X_MAX;
    if (object[0]) {
        /* other side of the field: mirror the z range */
        *(s32*)(object + 0xB8) = -BOUND_Z_MAX;
        *(s32*)(object + 0xBC) = -BOUND_Z_MIN;
    } else {
        *(s32*)(object + 0xB8) = BOUND_Z_MIN;
        *(s32*)(object + 0xBC) = BOUND_Z_MAX;
    }
}
