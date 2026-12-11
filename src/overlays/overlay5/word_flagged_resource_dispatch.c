#include "types.h"

extern s32 FLAG;
extern u8 RESOURCE;
void overlay5_resource_enqueue(void *resource);

#ifndef FLAG_VALUE
#define FLAG_VALUE 1
#endif

s32 overlay5_word_flagged_resource_dispatch(void) {
    FLAG = FLAG_VALUE;
    overlay5_resource_enqueue(&RESOURCE);
    return 25;
}
