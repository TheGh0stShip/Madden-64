#include "types.h"

typedef struct {
    u8 idx[15];
} SlotMap;

typedef struct {
    s8 home;
    s8 away;
    u8 homeAbbr;
    u8 awayAbbr;
    u8 kind;
    u8 pad5;
} Matchup;

typedef struct {
    u8 unk_0[12];
    u8 nameId;
} TeamInfo;

typedef struct {
    u8 pad_00[0x14];
    s32 flags;
    u8 pad_18[4];
    s32 x;
    s32 y;
} Sprite;

typedef struct {
    s16 id;
    void *list;
    s32 unk8;
    s32 unkC;
    s16 unk10;
} SpriteDesc;

typedef struct {
    u8 pad_00[0x14];
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    u8 pad_24[0x20];
    s32 unk44;
} Hud;

typedef struct {
    char name[22];
    char name2[22];
} NamePair;

typedef struct {
    char abbr[5];
    char abbr2[5];
} AbbrPair;

typedef struct {
    Sprite *sprites[5];
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    u8 pad_24[4];
    char names[30][22];
    char abbrs[30][5];
    u8 pad_352[2];
    s32 unk354;
    s32 unk358;
    s32 unk35C;
    s32 unk360;
    s32 unk364;
    s32 unk368;
    s32 unk36C;
} Board;

typedef struct {
    u8 pad_00[0x60];
    Board *board;
    u8 pad_64[0x10];
    void *list[182];
} Screen;

extern SlotMap D_8000289C;
extern SlotMap D_800028AC;
extern SlotMap D_800028BC;
extern char D_8006BFA0[];
extern s16 D_80072650[];
extern s16 D_80072670[];
extern s32 D_80087AA4;
extern s32 D_80087AA8;
typedef struct {
    u16 magic;
    s8 sel;
    u8 pad3;
    TeamInfo teams[16];
    Matchup matchups[16];
} Season;

extern Season D_800C4EE8;

void func_8000C940(s32, s32, s32);
void func_8000C964(s32, s32, s32);
Sprite *func_8000D740(s32, s32, SpriteDesc *);
void func_800167FC(u8, char *);
void func_8002E65C(char *, char *);
void *func_80032E00(s32, s32);
char *func_8003A7B8(u8);
void func_800A10FC(Board *, s8);
void func_800A1658(void **, Board *, s32, s32);
s16 func_800A1DA4(void);
void func_800A1E2C(void);
void func_800D6424(Sprite *, s32, s32, s32);
Hud *func_800DD634(void);

void func_800A0720(void *arg) {
    SpriteDesc desc;
    u8 teamSlots[15] = { 1, 3, 51, 53, 8, 10, 58, 60, 5, 55, 12, 62, 93, 95, 105 };
    u8 nameSlots[15] = { 29, 31, 79, 81, 35, 37, 86, 88, 33, 83, 39, 90, 97, 99, 107 };
    u8 abbrSlots[15] = { 15, 17, 65, 67, 22, 24, 72, 74, 19, 69, 26, 76, 101, 103, 109 };
    Screen *arg0 = arg;
    Hud *hud;
    u32 count;
    void **list;
    Board *board;
    u32 i;
    char *name;
    char *name2;
    char *abbr;
    char *abbr2;
    s32 x;
    s32 y;

    hud = func_800DD634();
    func_800A1E2C();
    list = arg0->list;
    *(s32 *)&arg0->list[0] = 181;
    for (i = 0; i < 180; i++) {
        list[i + 1] = 0;
    }
    list[i + 1] = 0;
    board = func_80032E00(0, sizeof(Board));
    board->unk354 = D_800C4EE8.sel;
    board->unk358 = 0;
    board->unk35C = 1;
    board->unk36C = 0;
    board->unk368 = 0;
    board->unk364 = 0;
    board->unk360 = 0;
    arg0->board = board;
    count = func_800A1DA4() + 1;
    for (i = 0; i < count; i++) {
        s8 home = D_800C4EE8.matchups[i].home;
        s8 away = D_800C4EE8.matchups[i].away;

        name = board->names[i * 2];
        func_8002E65C(name, func_8003A7B8(D_800C4EE8.teams[home].nameId) + 1);
        name2 = board->names[i * 2 + 1];
        func_8002E65C(name2, func_8003A7B8(D_800C4EE8.teams[away].nameId) + 1);
        list[nameSlots[i]] = name;
        list[nameSlots[i] + 1] = name2;
        list[teamSlots[i]] = &D_800C4EE8.teams[home];
        list[teamSlots[i] + 1] = &D_800C4EE8.teams[away];
        if (D_800C4EE8.sel < 15) {
            if (D_800C4EE8.matchups[i].kind == 8) {
                abbr = board->abbrs[i * 2];
                func_800167FC(D_800C4EE8.matchups[i].homeAbbr, abbr);
                abbr2 = board->abbrs[i * 2 + 1];
                func_800167FC(D_800C4EE8.matchups[i].awayAbbr, abbr2);
                list[abbrSlots[i]] = abbr;
                list[abbrSlots[i] + 1] = abbr2;
            } else {
                abbr = board->abbrs[i * 2];
                func_8002E65C(abbr, D_8006BFA0);
                abbr2 = board->abbrs[i * 2 + 1];
                func_8002E65C(abbr2, D_8006BFA0);
                list[abbrSlots[i]] = abbr;
                list[abbrSlots[i] + 1] = abbr2;
            }
        }
    }
    hud->unk14 = 0;
    hud->unk18 = 0;
    hud->unk1C = 0;
    hud->unk20 = 0;
    desc.unk10 = 6;
    desc.list = list;
    desc.unk8 = 0;
    desc.id = 0x5C8;
    board->sprites[0] = func_8000D740(D_80087AA8, 1, &desc);
    desc.id = 0x5D0;
    board->sprites[2] = func_8000D740(D_80087AA8, 1, &desc);
    desc.id = 0x5E8;
    board->sprites[4] = func_8000D740(D_80087AA8, 1, &desc);
    desc.id = 0x5E0;
    board->sprites[1] = func_8000D740(D_80087AA8, 1, &desc);
    desc.id = 0x5D8;
    board->sprites[3] = func_8000D740(D_80087AA8, 1, &desc);
    x = D_80072650[D_800C4EE8.sel];
    y = D_80072670[D_800C4EE8.sel];
    board->sprites[0]->x = x;
    board->sprites[0]->y = y + 500;
    board->sprites[0]->flags |= 1;
    board->sprites[2]->x = x;
    board->sprites[2]->y = y + 640;
    board->sprites[2]->flags |= 1;
    board->sprites[4]->x = x + 286;
    board->sprites[4]->y = y + 580;
    board->sprites[4]->flags |= 1;
    board->sprites[1]->x = x + 551;
    board->sprites[1]->y = y + 497;
    board->sprites[1]->flags |= 1;
    board->sprites[3]->x = x + 551;
    board->sprites[3]->y = y + 635;
    board->sprites[3]->flags |= 1;
    hud->unk44 = 0;
    func_800A10FC(board, D_800C4EE8.sel);
    board->unk1C = board->unk14;
    board->unk20 = board->unk18;
    func_800A1658(list, board, board->unk354, board->unk354);
    func_800D6424(board->sprites[0], board->sprites[0]->y - 500, 3, 15);
    func_800D6424(board->sprites[1], board->sprites[1]->y - 500, 3, 15);
    func_800D6424(board->sprites[2], board->sprites[2]->y - 500, 3, 15);
    func_800D6424(board->sprites[3], board->sprites[3]->y - 500, 3, 15);
    func_800D6424(board->sprites[4], board->sprites[4]->y - 500, 3, 15);
    func_8000C940(D_80087AA4, 30, 72);
    func_8000C964(D_80087AA4, 290, 168);
}
