#include "types.h"

s32 func_8003720C(u8* data, s32 size) {
    s32 encoded_size = 0;
    s32 index;
    s32 total = 0;

    for (index = 0; index < size; index++) {
        s32 value = *data++;

        value &= 0xFF;

        if (value != 0) {
            encoded_size += 2;
        }
        total += value;
        total += (value >> 8) & encoded_size;
    }
    return total;
}
