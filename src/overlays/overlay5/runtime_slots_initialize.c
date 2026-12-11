#include "types.h"

void overlay5_runtime_storage_release(s8 index);

void overlay5_runtime_slots_initialize(void) {
    s8 index;

    index = 0;
    do {
        overlay5_runtime_storage_release(index);
        index++;
    } while (index <= 0);
}
