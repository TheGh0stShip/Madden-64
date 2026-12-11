#include "types.h"

extern u8 FLAG;
void overlay5_resource_enqueue(void *resource);

void overlay5_flagged_null_dispatch(void) {
    FLAG = 1;
    overlay5_resource_enqueue(0);
}
