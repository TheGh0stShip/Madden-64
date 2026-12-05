#include "types.h"

extern s16 D_8007490C[4];
extern s16 D_80074914[4][2];
extern u8 D_800749B0[135];

extern void *memory_pool_prepare(u16 handle, s32 index);
extern void *memory_move_overlap(void *destination, u8 *source, u32 size);
extern void memory_pool_finalize(u16 handle, s32 selection);
extern void func_80036268(u32 handle, u32 selection, u32 value);
extern u32 func_80035598(u16 handle, s32 selection);

void func_80044530(u8 *destination, u16 handle, u16 sound, u8 alternate, u8 slot, u8 part)
{
    u16 use_fixed = 0;
    u16 length;
    u16 amount;
    u8 *source;
    u32 size;

    if (((u16)(sound - 30) < 94) & (sound != 116)) {
        use_fixed = sound != 117;
    }
    sound = D_800749B0[sound];
    source = memory_pool_prepare(handle, sound);
    length = (u16)D_8007490C[slot];
    size = length * 2;
    amount = (u16)size;
    if (alternate == 0) {
        memory_move_overlap(destination, source, amount);
    } else {
        memory_move_overlap(destination, source + size, amount);
    }
    memory_pool_finalize(handle, sound);
    if (use_fixed) {
        func_80036268((u16)handle, 75, (u32)(destination + length * 2));
    } else {
        func_80036268((u16)handle, D_80074914[slot][part], (u32)(destination + length * 2));
    }
    func_80035598((u16)handle, D_80074914[slot][part]);
}
