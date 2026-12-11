#include "types.h"

typedef struct {
    u8 pad0[0x10];
    u8 *map;
    u8 pad14[0x14];
} Rec;

extern u8 D_800816A7[];
extern Rec *D_80088094;

u8 roster_attribute_lookup(u32 group, u32 index, u32 attribute)
{
    u32 team_offset;
    u32 idx;
    u32 row_offset;
    u8 *base;
    u8 *map;
    u8 *row;

    team_offset = (group & 0xFFFF) * 0x214C;
    idx = index & 0xFFFF;
    base = D_800816A7;
    row_offset = idx * 11;
    map = D_80088094[idx].map;
    row = (u8 *)(row_offset + (u32)(base + team_offset));
    return row[map[attribute & 0xFFFF]];
}
