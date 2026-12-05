#include "audio_range.h"

extern s8 *D_80073470[23];

s16 audio_range_value_get(s16 position, s16 number)
{
    s8 *first = D_80073470[position];
    s16 offset = 0;

    if (first[0] != 0) {
        s8 *table = first;
        do {
            s8 *entry = table + offset;
            if (number >= entry[0] && number <= entry[1]) {
                break;
            }
            offset += 2;
        } while (table[offset] != 0);
    }
    return D_80073470[position][offset];
}
