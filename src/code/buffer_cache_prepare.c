#include "types.h"

extern s32 D_8008617C;
extern void func_8004F158();
extern void rom_dma_read(void *buffer, u32 address, u32 size);
extern void func_80046CF8();

s32 func_800365B8(void* unused, void* buffer, s32 size) {
    size += 3;
    size &= ~3;
    func_8004F158(buffer, size);
    rom_dma_read(buffer, (u32)D_8008617C, size);
    func_80046CF8(buffer, size);
    return size;
}
