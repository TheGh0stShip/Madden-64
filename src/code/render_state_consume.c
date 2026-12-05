#include "types.h"

typedef struct RenderSlot {
    u16 flags;
    s16 field_02;
    s16 field_04;
    s16 field_06;
    s16 field_08;
    s16 field_0A;
    s16 table[96];
    u16 *data_end;
    u16 *palette;
    s16 id;
    s16 pad_d6;
} RenderSlot;

extern RenderSlot D_80088B78[2];
extern u16 D_8008616C;
extern void *memory_pool_prepare(u16 id, s32 index);
extern s16 func_80016C24(s16);

s16 render_state_consume(s32 id)
{
    s16 slot = -1;
    s16 i = 0;
    s16 *src;
    s16 *next;
    u16 *palette;
    u16 color;
    s16 low;
    s16 high;
    s32 size;
    s32 flag;
    u32 r, g, b;

    /* The initialization path clears both slots before requesting one. */
    for (i = 0; i < 2; i++) {
        if (!(D_80088B78[i].flags & 1)) {
            slot = i;
            break;
        }
    }

    src = memory_pool_prepare(D_8008616C, (u16)id);
    D_80088B78[slot].id = id;
    func_80016C24(*src++);
    D_80088B78[slot].field_02 = func_80016C24(*src++);
    D_80088B78[slot].field_04 = func_80016C24(*src++);
    D_80088B78[slot].field_06 = func_80016C24(*src++);
    D_80088B78[slot].field_08 = func_80016C24(*src++);
    i = 0;
    D_80088B78[slot].field_0A = func_80016C24(*src++);
    do {
        D_80088B78[slot].table[i] = func_80016C24(*src++);
    } while (++i < 96);

    palette = (u16 *)src + 10;
    next = src + 4;
    src = next;
    i = 0;
    low = func_80016C24(next[0]);
    high = func_80016C24(next[1]);
    size = (s32)((u32)low | ((u32)(u16)high << 16));
    next = (s16 *)((u8 *)next + size);
    func_80016C24(next[0]);
    func_80016C24(next[1]);
    next += 6;
    D_80088B78[slot].data_end = (u16 *)next;
    D_80088B78[slot].palette = palette;
    do {
        color = func_80016C24(*palette);
        r = color & 0x1F;
        g = color & 0x3E0;
        b = color & 0x7C00;
        flag = (i & 0xF) != 0;
        *palette = flag | ((r << 11) | (g << 1) | (b >> 9));
        palette++;
    } while (++i < 256);
    D_80088B78[slot].flags = 1;
    return slot;
}
