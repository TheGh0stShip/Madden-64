#include "types.h"

typedef struct RuntimeDescriptor {
    u8 pad00[0x18];
    s32 end;
    s32 current;
    s32 count;
} RuntimeDescriptor;

extern u8 D_800E73C8[];

void overlay5_runtime_object_construct(s32 start, RuntimeDescriptor *descriptor, void *table);

void overlay5_runtime_descriptor_540_initialize(RuntimeDescriptor *descriptor) {
    descriptor->end = 0x548;
    descriptor->current = 0;
    descriptor->count = 0x14A;
    overlay5_runtime_object_construct(0x540, descriptor, D_800E73C8);
}
