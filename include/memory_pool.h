#ifndef MADDEN64_MEMORY_POOL_H
#define MADDEN64_MEMORY_POOL_H

#include "types.h"

typedef struct MemoryPoolRegion {
    u32 base;
    u32 end;
    u16 block_count;
    u16 alignment;
} MemoryPoolRegion;

extern MemoryPoolRegion D_800696DC;

void func_80032B00(MemoryPoolRegion *regions);
void memory_pool_region_configure(s16 pool, MemoryPoolRegion *region);

#endif
