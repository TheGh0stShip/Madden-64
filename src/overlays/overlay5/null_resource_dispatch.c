#include "types.h"

void overlay5_resource_enqueue(void* resource);

s32 overlay5_null_resource_dispatch(void) {
    overlay5_resource_enqueue(0);
    return 25;
}
