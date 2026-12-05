#include "memory_pool.h"

extern s16 D_80085D32;
extern s16 D_80085D30;
extern s16 D_8008B284;
void func_80032B00(MemoryPoolRegion *regions) {
    s16 index = 0;

    do {
        memory_pool_region_configure(index, &regions[index]);
        index++;
    } while (index <= 0);

    D_80085D32 = 0;
    D_80085D30 = 0;
    D_8008B284 = 0;
}
