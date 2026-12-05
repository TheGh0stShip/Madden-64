#include "types.h"

void func_800AA1A8(u8* object) {
    *(u32*)(object + 0xB0) = 0xFD700000;
    *(u32*)(object + 0xB4) = 0x02900000;
    if (object[0]) {
        *(u32*)(object + 0xB8) = 0xFB100000;
        *(u32*)(object + 0xBC) = 0x04F00000;
    } else {
        *(u32*)(object + 0xB8) = 0xFB100000;
        *(u32*)(object + 0xBC) = 0x04F00000;
    }
}
