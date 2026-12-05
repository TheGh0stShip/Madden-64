#include "types.h"

extern volatile u16 D_8008A5B4;

s16 func_800D3F4C(s16 steps, s32 *position, s16 limit, s16 direction) {
    s32 next;
    switch (direction) {
    case 0:
        next = *position + D_8008A5B4 * steps;
        if (next >= limit) {
            *position = limit;
            return -1;
        }
        *position = next;
        break;
    case 1:
        next = *position - D_8008A5B4 * steps;
        if (next <= limit) {
            *position = limit;
            return -1;
        }
        *position = next;
        break;
    }
    return 0;
}
