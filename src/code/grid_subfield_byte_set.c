#include "types.h"

extern u8 D_800816A7[];

void func_8002212C(u16 row, u8 value, u16 entry, u16 byte_index) {
    u32 row_offset;
    u32 index;
    u32 base;
    u32 entry_offset;
    u32 row_addr;
    u32 entry_addr;

    row_offset = row * 0x214C;
    index = entry;
    base = (u32)D_800816A7;
    entry_offset = index * 11;
    row_addr = base + row_offset;
    entry_addr = entry_offset + row_addr;
    *(u8 *)(entry_addr + byte_index) = value;
}
