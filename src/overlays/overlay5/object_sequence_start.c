#include "types.h"

s16 func_800B2230(void);
void overlay5_resource_enqueue(void* resource);
extern void *D_800720D8[4];

s32 func_800C8B4C(void) {
    if (func_800B2230() == 1) {
        overlay5_resource_enqueue(D_800720D8);
    }
    return 25;
}
