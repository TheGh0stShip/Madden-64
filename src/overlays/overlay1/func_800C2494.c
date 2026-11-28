#include "types.h"

typedef struct Player {
    u8 pad00[0x1E];
    u8 team;
    u8 id;
    u8 pad20;
    u8 flags;
} Player;

typedef struct {
    u8 pad00[8];
    u8 *lineup;
} PlayEntry;

typedef struct {
    PlayEntry *entry;
    u8 pad04[0x214C - 4];
} TeamPlay;

typedef struct {
    Player *members[22];
} PlayerGroup;

extern TeamPlay D_80082DB4[];
extern PlayerGroup D_80085040[];

void func_800BFF9C(Player *, u16);

/* Hands the activation to the next lineup slot after this player that is not flagged 0x40. */
void func_800C2494(Player *player, u16 arg1) {
    s16 i;
    s16 old;

    for (i = 0; i < 11; i++) {
        if (player->id == D_80082DB4[player->team].entry->lineup[i]) {
            break;
        }
    }
    if (i == 10) {
        i = 0;
    }
    {
        PlayerGroup *group = D_80085040;

        while ((group[player->team].members[D_80082DB4[player->team].entry->lineup[i]]->flags & 0xC0) == 0x40) {
            old = i;
            i++;
            if (old == 10) {
                i = 0;
            }
        }
    }
    {
        PlayerGroup *groups = D_80085040;
        func_800BFF9C(groups[player->team].members[D_80082DB4[player->team].entry->lineup[i]], arg1);
    }
}
