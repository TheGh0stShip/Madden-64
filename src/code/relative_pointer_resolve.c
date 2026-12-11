#include "types.h"

typedef struct { u16 active; u16 id; s32 arg; u8 *base; } ResourceContext;
extern ResourceContext D_8006928C;
u8* func_8001B02C(u32 offset) {
    return (u8*)(*(u32*)((offset & 0xFFFC) + (u32)D_8006928C.base) + (u32)D_8006928C.base);
}
