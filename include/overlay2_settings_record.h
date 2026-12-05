#ifndef MADDEN64_OVERLAY2_SETTINGS_RECORD_H
#define MADDEN64_OVERLAY2_SETTINGS_RECORD_H

#include "types.h"

typedef struct {
    u8 data[0x28];
} Overlay2SettingsRecord;

extern Overlay2SettingsRecord D_80087960;

#endif
