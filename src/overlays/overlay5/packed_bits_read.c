#include "types.h"

s32 overlay5_packed_bit_get(u8 *data, s16 bit);

s16 overlay5_packed_bits_read(u8 *data, s16 bit, s16 count) {
    s32 shift;
    s32 result;
    s16 remaining;

    shift = 0;
    result = 0;
    remaining = count - 1;
    if (count != 0) {
        do {
            result |= (u16)overlay5_packed_bit_get(data, bit) << shift;
            bit++;
            shift++;
        } while (remaining-- != 0);
    }
    return result;
}
