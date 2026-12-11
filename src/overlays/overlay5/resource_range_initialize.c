#include "types.h"

extern void *CURRENT;
extern u8 RESOURCE;
extern u8 END;
void overlay5_resource_enqueue(void *resource);

s32 overlay5_resource_range_initialize(void) {
    CURRENT = &END;
    overlay5_resource_enqueue(&RESOURCE);
    return 25;
}
