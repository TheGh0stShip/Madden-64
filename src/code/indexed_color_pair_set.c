#include "types.h"
extern u8 D_80078300[];
extern u8 D_80078310[];
void func_8000E05C(u8 index, u8 *color) {
    u32 offset = index * 40;
    u8 *entry = &D_80078300[offset];

    D_80078310[offset] = entry[0x14] = color[0];
    D_80078310[offset + 1] = entry[0x15] = color[1];
    D_80078310[offset + 2] = entry[0x16] = color[2];
}
