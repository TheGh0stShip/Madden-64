#include "types.h"

enum { TEAM_ENTRY_SIZE = 1992 };

extern u8 D_800785A5[];
extern void *D_80086DD8;
extern u8 D_800908B8[];
extern u16 D_80087954;
extern void grid_pair_dispatch(u32 context, u32 player, u32 mode, u32 selection);

void player_index_selection_set(u32 player, u32 selection)
{
    u8 index = player;
    u16 choice = selection;
    u32 offset = index * TEAM_ENTRY_SIZE;

    if (D_800785A5[offset] != choice) {
        D_800785A5[offset] = selection;
        if (D_80086DD8 == D_800908B8) {
            grid_pair_dispatch(D_80087954, index, index < 1, choice);
        } else {
            grid_pair_dispatch(D_80087954, index, index, choice);
        }
    }
}
