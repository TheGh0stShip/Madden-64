#include "types.h"

extern u8 D_80001190[];
extern s16 D_80088118[];
extern void *D_800895B8;
extern s16 *D_800885E4;
extern s16 D_8006BA22;
extern void *func_800E2124(void *resource, s32 zero);

void mode_resources_initialize(void)
{
    s16 i;

    D_800895B8 = func_800E2124(D_80001190, 0);
    D_800885E4 = D_80088118;
    D_8006BA22 = 0;
    for (i = 0; i < 8; i++) {
        if (D_800885E4[i + 0x44] != -1) {
            D_8006BA22 = 1;
        }
    }
}
