#include "types.h"

/*
 * controller_axes_resolve: produces the horizontal/vertical stick values for a controller, either
 * from the mapped axis table or synthesised from the d-pad flag bits.
 */

extern u8 D_800880E8[];
extern s8 D_80086DE4[];
typedef struct AxisMap {
    u8 pad[2];
    u8 horizontal;
    u8 vertical;
    u8 pad4[2];
} AxisMap;

extern AxisMap D_8008B3B0[];
extern void func_80030B9C(s16 index, s32 *flags);

void controller_axes_resolve(index, horizontal, vertical)
    s16 index;
    s8 *horizontal;
    s8 *vertical;
{
    s32 flags;
    s32 x;
    s32 y;

    if (D_800880E8[index] != 1) {
        func_80030B9C(index, &flags);
        x = (flags & 0x800) ? 0xB0 : 0;
        y = 0;
        if (flags & 0x400) {
            x = 0x50;
        }
        if (flags & 0x200) {
            y = -0x50;
        }
        if (flags & 0x100) {
            x = 0x50;
        }
        *horizontal = y;
        *vertical = x;
    } else {
        *horizontal = D_8008B3B0[D_80086DE4[index]].horizontal;
        *vertical = D_8008B3B0[D_80086DE4[index]].vertical;
    }
}
