#include "os_internal.h"

extern void *D_80085038;
extern u64 D_80050F78[];
extern u64 D_80075D00[];
extern u32 D_8008AF98;
extern void *D_80064B70;
extern void *D_80064B78;
extern void *D_80064B88;
extern void *D_80064B8C;
extern void *D_80064B90;
extern u32 D_80064B94;
extern void *D_8008B350[];
extern u32 D_80087A88[];
extern volatile u32 D_80086170[];

extern void osWritebackDCacheAll(void);
extern void osSpTaskLoad(OSTask *);
extern void osSpTaskStartGo(OSTask *);

void display_page_configure(u16 page)
{
    void *buffer = D_80085038;
    u32 buffer_size = D_8008AF98;
    u32 index = page * 4;
    u32 output = (u32)&D_80064B88;
    OSTask *task;
    void **page_slot;
    volatile u32 *state;

    D_80064B70 = D_80050F78;
    D_80064B78 = D_80075D00;
    *(void **)output = buffer;
    D_80064B8C = (u8 *)buffer + buffer_size;
    page_slot = (void **)((u8 *)D_8008B350 + index);
    D_80064B90 = *page_slot;
    D_80064B94 = *(u32 *)((u8 *)D_80087A88 + index) - (u32)*page_slot;

    osWritebackDCacheAll();
    /* The output-buffer field is 0x28 bytes into the RSP task. */
    task = (OSTask *)(output - 0x28);
    index += (u32)D_80086170;
    state = (volatile u32 *)index;
    *state = 1;
    osSpTaskLoad(task);
    osSpTaskStartGo(task);
}
