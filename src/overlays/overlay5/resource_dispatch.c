#include "types.h"

void overlay5_resource_enqueue(void* resource);
extern u8 RESOURCE;

s32 overlay5_resource_dispatch(void) {
    overlay5_resource_enqueue(&RESOURCE);
    return 25;
}
