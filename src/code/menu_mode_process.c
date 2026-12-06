#include "types.h"

typedef struct {
    u16 ids[0xB7A / 2];
    s16 stats[55][47];
    u8 pad[0x214C - 0xB7A - 55 * 94];
} RosterTeam;

extern RosterTeam D_80080CFC[2];
extern s32 func_80027EF0(s32 a, s32 b, s32 c, s32 d, s32 e);

s16 menu_mode_process(s16 stat, s16 *best_out, s16 *index_out)
{
    s32 best;
    s16 best_team;
    s16 team;
    s16 player;
    s32 value;

    best_team = 0;
    best = -1;
    *index_out = 0;
    for (team = 0; team < 2; team++) {
        for (player = 0; player < 55; player++) {
            if (D_80080CFC[team].ids[player] == 0xFFFF) {
                continue;
            }
            if (stat == 49) {
                if (D_80080CFC[team].stats[player][3] >= 15) {
                    value = func_80027EF0(D_80080CFC[team].stats[player][3], D_80080CFC[team].stats[player][4],
                                          D_80080CFC[team].stats[player][5], D_80080CFC[team].stats[player][6],
                                          D_80080CFC[team].stats[player][7]);
                } else {
                    value = 0;
                }
            } else {
                value = D_80080CFC[team].stats[player][stat];
            }
            if (best < value) {
                best = value;
                *index_out = player;
                best_team = team;
            }
        }
    }
    if (stat == 49) {
        best >>= 16;
    }
    *best_out = best;
    return best_team;
}
