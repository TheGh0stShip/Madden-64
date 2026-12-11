#include "types.h"

#ifndef FLAG_VALUE
#define FLAG_VALUE 0
#endif

extern u8 FLAG;
extern u8 RESOURCE;
void overlay5_resource_enqueue(void* resource);

s32 overlay5_flagged_resource_dispatch(void) {
    FLAG = FLAG_VALUE;
    overlay5_resource_enqueue(&RESOURCE);
    return 25;
}
