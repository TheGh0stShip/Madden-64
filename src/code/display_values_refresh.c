#include "types.h"

extern s32 D_80088620;
extern s32 D_80086180;
extern s16 D_80086DA8;
extern s8 D_80086DE4[];
typedef struct DisplayValueRecord {
    u16 value;
    u8 pad02[4];
} DisplayValueRecord;

extern DisplayValueRecord D_8008B3B0[];
extern u32 D_80087100[];

void display_values_refresh(void)
{
    s32 index;
    s16 count;

    if (D_80088620 != D_80086180) {
        count = D_80086DA8;
        for (index = 0; index < count; index++) {
            D_80087100[index] = D_8008B3B0[D_80086DE4[index]].value & 0xFF3F;
        }
        D_80086180 = D_80088620;
    }
}
