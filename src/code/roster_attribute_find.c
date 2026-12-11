#include "types.h"

/* Same 0x214C-byte team record table as roster_stat_add; 11-byte attribute rows. */
extern u8 D_800816A7[];

s32 roster_attribute_find(u32 roster, u32 value, u32 attribute)
{
    u32 index = 0;
    u32 team_offset;
    u32 attr;
    u32 row_offset;
    u8 *base;
    u8 *row;

    team_offset = (roster & 0xFFFF) * 0x214C;
    attr = attribute & 0xFFFF;
    base = D_800816A7;
    row_offset = attr * 11;
    row = (u8 *)(row_offset + (u32)(base + team_offset));
    do {
        if (row[(u16)index] != (value & 0xFFFF)) {
            index++;
            continue;
        }
        return (s16)index;
    } while ((u16)index < 11);
    return -1;
}
