#include "types.h"

typedef struct {
    s8 team1;
    u8 team2;
    u8 score1;
    u8 score2;
    u8 state;
    u8 pad;
} Game;

typedef struct {
    u8 unk_0[12];
    u8 unk_C;
} Team;

typedef struct {
    char name1[22];
    char name2[22];
} NamePair;

typedef struct {
    char score1[5];
    char score2[5];
} ScorePair;

typedef struct {
    u8 pad_00[0x14];
    s32 unk_14;
    s32 unk_18;
    s32 unk_1C;
    s32 unk_20;
} Sprite;

typedef struct {
    Sprite *unk_000;
    Sprite *unk_004;
    Sprite *unk_008;
    u8 pad_00C[4];
    char names[14][22];
    char scores[14][5];
    s32 unk_18C;
    s32 unk_190;
    s32 unk_194;
    s32 unk_198;
    s32 unk_19C;
    s32 unk_1A0;
    s32 unk_1A4;
} Screen;

typedef struct {
    u8 pad_00[0x14];
    s32 unk_14;
    s32 unk_18;
    s32 unk_1C;
    s32 unk_20;
    u8 pad_24[0x20];
    s32 unk_44;
} Ctx;

typedef struct {
    u8 pad_00[0x60];
    Screen *unk_60;
    u8 pad_64[0x10];
    void *unk_74[182];
} Obj;

typedef struct {
    s16 unk_00;
    void **unk_04;
    s32 unk_08;
    s32 unk_0C;
    s16 unk_10;
} SpriteDesc;

typedef struct {
    s8 unk_00;
    u8 pad_01;
    Team teams[16];
    Game games[7];
} Season;

extern Season D_800C4EEA;
extern char D_8006BFA0[];
extern s32 D_80072614[];
extern s32 D_80087AA4;
extern s32 D_80087AA8;

Ctx *func_800DD634(void);
s32 func_800A1E2C(void);
void *func_80032E00(s32, s32);
char *func_8003A7B8(s32);
void func_8002E65C(char *, char *);
void func_800167FC(s32, char *);
Sprite *func_8000D740(s32, s32, SpriteDesc *);
s16 func_800A01F4(s32);
s16 func_800A0208(s32);
void func_800A0588(void **, Screen *, s32, s32);
void func_800D6424(Sprite *, s32, s32, s32);
void func_8000C940(s32, s32, s32);
void func_8000C964(s32, s32, s32);

void func_8009F698(Obj *arg0) {
    Obj *obj;
    SpriteDesc desc;
    s32 counts[3] = { 4, 6, 6 };
    s32 nameSlot[6] = { 27, 29, 34, 36, 31, 38 };
    s32 teamSlot[6] = { 1, 3, 8, 10, 5, 12 };
    s32 scoreSlot[6] = { 15, 17, 21, 23, 19, 25 };
    Ctx *ctx;
    s32 mode;
    u32 i;
    Screen *scr;
    void **tbl;
    Sprite *spr;
    char *sc2;
    char *sc1;
    s8 home;
    s8 away;

    obj = arg0;
    ctx = func_800DD634();
    mode = (s16)func_800A1E2C();
    tbl = obj->unk_74;
    tbl[0] = (void *)181;
    for (i = 0; i < 180; i++) {
        tbl[i + 1] = 0;
    }
    tbl[i + 1] = 0;

    scr = func_80032E00(0, sizeof(Screen));
    scr->unk_18C = D_800C4EEA.unk_00;
    scr->unk_194 = 1;
    scr->unk_190 = 0;
    scr->unk_1A4 = 0;
    scr->unk_1A0 = 0;
    scr->unk_19C = 0;
    scr->unk_198 = 0;
    obj->unk_60 = scr;

    for (i = 0; i < counts[mode]; i++) {
        home = D_800C4EEA.games[i].team1;
        away = D_800C4EEA.games[i].team2;
        func_8002E65C(scr->names[i * 2], func_8003A7B8(D_800C4EEA.teams[home].unk_C) + 1);
        func_8002E65C(scr->names[i * 2 + 1], func_8003A7B8(D_800C4EEA.teams[away].unk_C) + 1);
        tbl[nameSlot[i]] = scr->names[i * 2];
        tbl[nameSlot[i] + 1] = scr->names[i * 2 + 1];
        tbl[teamSlot[i]] = &D_800C4EEA.teams[home];
        tbl[teamSlot[i] + 1] = &D_800C4EEA.teams[away];
        if (D_800C4EEA.games[i].state == 8) {
            char *sc2;
            char *sc1;
            sc1 = scr->scores[i * 2];
            func_800167FC(D_800C4EEA.games[i].score1, sc1);
            sc2 = scr->scores[i * 2 + 1];
            func_800167FC(D_800C4EEA.games[i].score2, sc2);
            tbl[scoreSlot[i]] = sc1;
            tbl[scoreSlot[i] + 1] = sc2;
        } else if (D_800C4EEA.unk_00 != 6) {
            char *sc2;
            char *sc1;
            sc1 = scr->scores[i * 2];
            func_8002E65C(sc1, D_8006BFA0);
            sc2 = scr->scores[i * 2 + 1];
            func_8002E65C(sc2, D_8006BFA0);
            tbl[scoreSlot[i]] = sc1;
            tbl[scoreSlot[i] + 1] = sc2;
        }
    }
    for (; i < 6; i++) {
        tbl[nameSlot[i]] = D_8006BFA0;
        tbl[nameSlot[i] + 1] = D_8006BFA0;
        tbl[teamSlot[i]] = D_8006BFA0;
        tbl[teamSlot[i] + 1] = D_8006BFA0;
        tbl[scoreSlot[i]] = D_8006BFA0;
        tbl[scoreSlot[i] + 1] = D_8006BFA0;
    }

    if (D_800C4EEA.games[4].state == 8 && D_800C4EEA.games[5].state == 8) {
        home = D_800C4EEA.games[6].team1;
        away = D_800C4EEA.games[6].team2;
        func_8002E65C(scr->names[6 * 2], func_8003A7B8(D_800C4EEA.teams[home].unk_C) + 1);
        func_8002E65C(scr->names[6 * 2 + 1], func_8003A7B8(D_800C4EEA.teams[away].unk_C) + 1);
        tbl[33] = scr->names[6 * 2];
        tbl[40] = scr->names[6 * 2 + 1];
        tbl[7] = &D_800C4EEA.teams[home];
        tbl[14] = &D_800C4EEA.teams[away];
        if (D_800C4EEA.games[6].state == 8) {
            sc1 = scr->scores[6 * 2];
            func_800167FC(D_800C4EEA.games[6].score1, sc1);
            sc2 = scr->scores[6 * 2 + 1];
            func_800167FC(D_800C4EEA.games[6].score2, sc2);
            tbl[46] = sc1;
            tbl[47] = sc2;
        }
    } else {
        tbl[33] = D_8006BFA0;
        tbl[40] = D_8006BFA0;
        tbl[7] = D_8006BFA0;
        tbl[14] = D_8006BFA0;
    }

    ctx->unk_14 = 0;
    ctx->unk_18 = 0;
    ctx->unk_1C = 0;
    ctx->unk_20 = 0;
    desc.unk_10 = 6;
    desc.unk_04 = tbl;
    desc.unk_08 = 0;
    desc.unk_00 = 1464;
    spr = func_8000D740(D_80087AA8, 1, &desc);
    scr->unk_000 = spr;
    spr->unk_1C = D_80072614[D_800C4EEA.unk_00];
    spr->unk_20 = 240;
    spr->unk_14 |= 1;
    desc.unk_00 = 1472;
    spr = func_8000D740(D_80087AA8, 1, &desc);
    scr->unk_004 = spr;
    spr->unk_1C = D_80072614[D_800C4EEA.unk_00] + 339;
    spr->unk_20 = 240;
    spr->unk_14 |= 1;
    ctx->unk_44 = 0;

    if (func_800A01F4(scr->unk_18C) == 1) {
        scr->unk_008 = scr->unk_000;
    } else if (func_800A0208(scr->unk_18C) == 1) {
        scr->unk_008 = scr->unk_004;
    } else {
        scr->unk_008 = 0;
    }
    func_800A0588(tbl, scr, scr->unk_18C, scr->unk_18C);
    func_800D6424(scr->unk_000, 0, 3, 10);
    func_800D6424(scr->unk_004, 0, 3, 10);
    func_8000C940(D_80087AA4, 30, 0);
    func_8000C964(D_80087AA4, 290, 240);
}
