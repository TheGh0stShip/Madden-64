#ifndef OVERLAY2_STAT_FORMAT_H
#define OVERLAY2_STAT_FORMAT_H

#include "types.h"

typedef struct {
    u8 format;
    u8 kind;
    u8 reserved[2];
    char *label;
} Overlay2StatFormat;

extern Overlay2StatFormat D_800BFFE4[16];

#endif
