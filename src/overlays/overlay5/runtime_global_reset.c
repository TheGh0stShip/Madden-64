#include "os_internal.h"

extern void *D_80084F28[];
extern s16 D_80084F6C;
extern void *D_80085018;
extern OSMesgQueue D_800880D0;
extern OSMesg D_800878D4[1];

void overlay5_runtime_global_reset(void) {
    s8 index;

    index = 0;
    do {
        D_80084F28[index] = 0;
        index++;
    } while (index <= 0);
    osCreateMesgQueue(&D_800880D0, D_800878D4, 1);
    D_80084F6C = 0;
    D_80085018 = 0;
}
