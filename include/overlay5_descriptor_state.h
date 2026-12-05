#ifndef MADDEN64_OVERLAY5_DESCRIPTOR_STATE_H
#define MADDEN64_OVERLAY5_DESCRIPTOR_STATE_H

#include "types.h"

typedef struct {
    u8 tag;
    u8 data[7];
} Overlay5DescriptorState;

extern Overlay5DescriptorState D_800E71B8;

#endif
