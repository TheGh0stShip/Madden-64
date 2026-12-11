#include "types.h"

extern u8 D_800816A7[];

u8 func_80022188(u16 primary, u16 secondary, u16 field) {
    u32 row_offset;
    u32 index;
    u32 base;
    u32 entry_offset;
    u32 row;
    u32 entry;

    row_offset = primary * 8524;
    index = secondary;
    base = (u32)D_800816A7;
    entry_offset = index * 11;
    row = base + row_offset;
    entry = entry_offset + row;
    return *(u8 *)(entry + field);
}
