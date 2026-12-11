#include "types.h"

typedef struct MemoryPoolRegion {
    u32 base;
    u32 end;
    u16 block_count;
    u16 alignment;
} MemoryPoolRegion;

extern u16 D_8007A3F0[];
extern u16 D_8007A3FC[];
extern u32 D_8007A3F4[];
extern u32 D_8007A3F8[];
extern u32 D_8007A400[];
extern u32 D_8007A404[];
extern u32 memory_pool_range_take(s32 pool, u32 size);
extern void memory_pool_initialize(s16 pool);

void memory_pool_region_configure(s16 pool, MemoryPoolRegion *region)
{
    s32 index = pool;
    u32 alignment;
    u32 size;
    u32 index_bytes;
    u32 allocation;

    D_8007A3F0[index] = region->block_count;
    alignment = region->alignment;
    D_8007A3FC[index] = alignment;
    size = alignment - 1;
    region->base = (region->base + size) & ~size;
    index_bytes = region->block_count * 2;
    size = region->block_count * 28;
    if (index == 0) {
        D_8007A3F4[0] = region->base + size + index_bytes;
        D_8007A3F8[0] = region->end - D_8007A3F4[0];
        D_8007A400[0] = region->base + index_bytes;
        D_8007A404[0] = region->base;
    } else {
        D_8007A3F4[index] = region->base;
        allocation = memory_pool_range_take(0, size + index_bytes);
        D_8007A3F8[index] = region->end - D_8007A3F4[index];
        D_8007A400[index] = allocation + index_bytes;
        D_8007A404[index] = allocation;
    }
    memory_pool_initialize(pool);
}
