#ifndef OVERLAY2_MENU_OPTION_H
#define OVERLAY2_MENU_OPTION_H

#include "types.h"

typedef struct {
    u8 count;
    u8 index;
    u8 reserved[2];
    void *items;
} Overlay2MenuIndex;

typedef struct {
    const u8 *label;
    u32 flags;
    Overlay2MenuIndex *index;
    s32 (*activate)(void);
} Overlay2MenuOption;

extern Overlay2MenuIndex D_800BFF24[2];

#endif
