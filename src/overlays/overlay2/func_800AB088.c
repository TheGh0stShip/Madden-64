#include "types.h"

typedef struct {
    u8 id0;
    u8 id1;
    u8 unk2[2];
    u8 kind;
    u8 unk5;
} Entry6;

typedef struct {
    s8 unk_0;
    s8 unk_1;
    s8 unk_2;
    u8 pad3[0xB];
} Stats14;

typedef struct {
    u8 pad0[0x144];
    char *unk_144;
    u8 pad148[0x4];
    char *unk_14C;
    u8 pad150[0x4];
    char *unk_154;
    char *unk_158;
    u8 pad15C[0x4];
    char *unk_160;
    u8 pad164[0x4];
    char *unk_168;
} Labels;

typedef struct {
    u8 pad0[0x28];
    s32 unk_28;
    u8 pad2C[0x34];
    char *unk_60;
    char *unk_64;
    char *unk_68;
    u8 pad6C[0x8];
    Labels unk_74;
} Screen;

extern s8 D_800C5C39;
extern Entry6 D_800C5C40[];
extern u8 D_800C48A0[];
extern s16 D_800C5016;
extern Stats14 D_800C5896[];

Entry6 *func_8008DC10(s16, s16);
s8 *func_8008DBEC(s16);
void func_800167FC(s16, char *);
void func_8001EC20(s32, s32);

void func_800AB088(Screen *screen, s32 team, s32 show) {
    Labels *labels;
    s32 week;
    s32 game;
    s32 bye;
    s32 wins;
    s32 losses;
    s32 ties;
    Entry6 *entry;
    s8 *record;
    s32 id;

    wins = 0;
    losses = 0;
    ties = 0;
    labels = &screen->unk_74;
    D_800C5C39 = 0;
    for (week = 0; week < 17; week++) {
        bye = 1;
        for (game = 0; game < 15; game++) {
            entry = func_8008DC10(week, game);
            if (entry->id0 == team || entry->id1 == team) {
                D_800C5C40[D_800C5C39] = *entry;
                D_800C48A0[D_800C5C39] = game;
                D_800C5C39++;
                bye = 0;
            }
        }
        if (bye == 1) {
            D_800C5C40[D_800C5C39].kind = 9;
            D_800C5C40[D_800C5C39].id0 = team;
            D_800C5C40[D_800C5C39].id1 = team;
            D_800C5C39++;
        }
    }
    for (week = 0; week < D_800C5C39; week++) {
        s32 kind = D_800C5C40[week].kind;
        if (kind != 9 && (kind & 0xF) == 8) {
            id = D_800C5C40[week].id0;
            if ((u8)id == D_800C5016) {
                record = func_8008DBEC(D_800C5C40[week].id1);
            } else {
                record = func_8008DBEC(id);
            }
            wins += record[0];
            losses += record[1];
            ties += record[2];
        }
    }
    func_800167FC(wins, screen->unk_60);
    func_800167FC(losses, screen->unk_64);
    func_800167FC(ties, screen->unk_68);
    labels->unk_144 = screen->unk_60;
    labels->unk_14C = screen->unk_64;
    labels->unk_154 = screen->unk_68;
    func_800167FC(D_800C5896[team].unk_0, screen->unk_60 + 10);
    func_800167FC(D_800C5896[team].unk_1, screen->unk_64 + 10);
    func_800167FC(D_800C5896[team].unk_2, screen->unk_68 + 10);
    labels->unk_158 = screen->unk_60 + 10;
    labels->unk_160 = screen->unk_64 + 10;
    labels->unk_168 = screen->unk_68 + 10;
    if (show) {
        func_8001EC20(screen->unk_28, 0x51);
        func_8001EC20(screen->unk_28, 0x53);
        func_8001EC20(screen->unk_28, 0x55);
        func_8001EC20(screen->unk_28, 0x56);
        func_8001EC20(screen->unk_28, 0x58);
        func_8001EC20(screen->unk_28, 0x5A);
    }
}
