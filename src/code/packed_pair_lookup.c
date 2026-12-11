#include "types.h"

extern u8 *D_800869EC;

void func_800221E8(u16 row, u16 column, s16 *output) {
    u32 row_index;
    u32 column_index;
    u32 base;
    u32 row_offset;
    u32 column_offset;
    u32 row_addr;
    u8 *entry;

    row_index = row;
    column_index = column;
    base = (u32)D_800869EC;
    column_offset = column_index * 2;
    row_offset = row_index * 25;
    row_addr = row_offset + base;
    entry = (u8 *)(column_offset + row_addr);
    output[0] = (s8)entry[0];
    output[1] = entry[1] & 0x3F;
}
