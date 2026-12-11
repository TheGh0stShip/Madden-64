#include "types.h"

extern s16 D_80089320;
extern u16 D_80082D50[]; /* team records, 0x214C bytes each */

void roster_stat_add(u16 team, u16 stat, s32 amount)
{
    u32 offset;
    u8 *base;

    if (D_80089320 == 0) {
        switch (stat) {
        case 8:
        case 9:
        case 13:
        case 14:
            break;
        default:
            return;
        }
    }
    switch (stat) {
    case 23:
    case 24:
    case 25:
    case 26:
        return;
    }
    offset = team * 0x214C;
    base = (u8 *)D_80082D50;
    ((u16 *)(base + offset))[stat] += amount;
}
