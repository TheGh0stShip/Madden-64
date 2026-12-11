#include "types.h"

extern s16 D_80088B44[][108];

s32 func_80016B70(s16 row, u8 column) {
    s32 offset;
    u32 index;
    s16 *table;
    s16 *entry;

    offset = row * 216;
    index = column;
    table = D_80088B44[0];
    entry = &table[index];
    return *(s16 *)((u8 *)entry + offset);
}
