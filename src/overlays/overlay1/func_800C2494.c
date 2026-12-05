#include "types.h"

typedef struct {
    u8 unk_00[0x1E];
    u8 unk_1E;
    u8 unk_1F;
    u8 unk_20;
    u8 unk_21;
} Player;

typedef struct {
    u8 pad0[0x8];
    u8 *unk_8;
} Lineup;

typedef struct {
    Lineup *unk_0;
    u8 pad4[0x2148];
} Team;

void func_800BFF9C(Player *, u16);
extern Team D_80082DB4[];
extern Player *D_80085040[][22];

void func_800BDD70(Player *player, s32 arg1)
{
    s16 i;

    for (i = 0; i < 11; i++) {
        if (player->unk_1F == D_80082DB4[player->unk_1E].unk_0->unk_8[i]) {
            break;
        }
    }
    i = (i == 10) ? 0 : i;
    while ((D_80085040[player->unk_1E][D_80082DB4[player->unk_1E].unk_0->unk_8[i]]->unk_21 & 0xC0) == 0x40) {
        if (i++ == 10) {
            i = 0;
        }
    }
    func_800BFF9C(D_80085040[player->unk_1E][D_80082DB4[player->unk_1E].unk_0->unk_8[i]], (u16)arg1);
}
