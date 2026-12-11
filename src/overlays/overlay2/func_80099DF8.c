#include "types.h"
#include "fixmul.h"

typedef struct {
    u8 pad00[0xC];
    s32 unkC;
} Inner;

typedef struct {
    u8 pad00[0xC];
    Inner *inner;
    u8 pad10[0x19];
    u8 unk29;
} Obj;

typedef struct {
    u8 pad00[8];
    u16 unk8;
    u8 pad0A[0x3A];
    s32 unk44;
} Menu;

typedef struct {
    u8 pad00[9];
    u8 flags;
    u8 pad0A[2];
    Menu *menu;
} Node;

typedef struct {
    u8 pad00[9];
    u8 flags;
    u8 pad0A[2];
    Obj *obj;
} Root;

typedef struct {
    u8 pad00[0x14];
    s32 flags;
} Panel;

typedef struct {
    s32 count;
    char *rows[1][4];
} List;

typedef struct {
    s32 ids[200];
    u16 count;
} Table;

typedef struct {
    u8 pad00[0xD];
    u8 unkD;
    u8 unkE;
    u8 unkF;
    u8 unk10;
    u8 pad11[0x13];
    u8 hi;
    u8 lo;
} Player;

typedef struct {
    s32 items[3];
    void *unkC;
    void *unk10;
    s32 unk14;
    s32 unk18;
} Request;

typedef struct {
    u8 pad00[4];
    u8 text;
    u8 kind;
    u8 pad06[2];
} StatFormat;

typedef struct {
    s32 value;
    s32 unk4;
} Pair;

typedef struct {
    u8 pad00[0x190];
    s32 rating;
} Team;

typedef struct { u8 name[13]; } Name;

typedef struct {
    u8 pad00[0x12];
    s8 unk12;
} Global;

typedef struct {
    Root *root;
    u8 pad04[0xC];
    Panel *panel;
    u8 pad14[0x10];
    Node *node;
    u8 pad28[0x10];
    Panel *panel2;
    Panel *panel3;
    u8 pad40[0x20];
    List *list;
    u8 pad64[0x10];
    void *slots[0x43];
} Screen;

extern s8 D_8007A288;
extern u8 *D_8007A28C;
extern void *D_8007A290;
extern void *D_8007A294;
extern char D_8007A280[];
extern s8 D_80080C28;
extern Team *D_8008B2B0[];
extern s32 D_800BDFAC;
extern s32 D_800BDFB0;
extern u8 D_800BEF98[];
extern u8 D_800BFF34[2][16];
extern StatFormat D_800BFFE0[];
extern Pair D_800BFFE8[];
extern s8 D_800C00E4[];
extern s8 D_800C00EC[];
extern s32 D_800C0104[];
extern u8 D_800C0178[];
extern u8 D_800C01D4[];
extern u8 D_800C110C[];
extern u8 D_800C22EC[];
extern u8 D_800C230C[];
extern u8 D_800C29D4[];
extern u8 D_800C29E0[];
extern char D_800C3A70[];
extern s8 D_800C4AD2;
extern Name D_800C4AD4[];
extern s8 D_800C4B3C[];
extern u8 D_800C4B44[];
extern u8 D_800C4B54[];
extern u8 D_800C4EDE[];
extern s16 D_800C507C;
extern Table *D_800C5094;
extern u8 D_800C5CE8;
extern u8 D_800C5D32;
extern char D_800C5D38[];
extern char D_800C5D40[];
extern u8 D_8006BC30[];
extern u8 D_8006BC34[];
extern u8 D_8006BCA4[];
extern u8 D_8006BCA8[];
extern void *D_800E6B78[];
extern s16 D_800E7A90;
extern Global *D_80072380;

char *strcpy(char *, const char *);
s32 func_800E0170(Root *);
void func_800DB44C(Menu *, s32 *, s32 *, s32 *);
s32 func_80030DF0(void);
void func_800DF72C(void);
void func_800D67B8(Request *);
s16 func_800D6454(Request *);
void func_800E08A4(s32);
Player *func_8003AA28(u16);
void func_800D5290(s16, s32);
void func_800167FC(s32, char *);
void func_8001F25C(s32, s32, s32);
void func_8001F2B4(s32, Player *);
void func_8002E65C(char *, void *);
void func_8003E850(u16, char *);
void func_8001EC20(s32, s32);
void func_800DD4B8(void);
void func_80032F3C(s32, void *);
void func_800D5E0C(Obj *, s32, u8, Panel *);
void func_8009B074(Panel *, s32, Screen *);
void func_800D5DA0(Screen *);
void func_800D63B4(Screen *);
u8 *func_800E0124(Root *);
u32 func_800E0138(u8 *);
Table *func_800D40A4(s32, s32, u8 *, u8, s32, u8 *, u8);
void func_800DB0AC(Menu *, s32, s32);
void func_800DB478(Menu *);
void func_8009AE80(s32, s32);
Node *func_800E09F8(void);
s32 func_8009B0F4(s32, Screen *);
void func_8001B314(Panel *);
void func_8003E460(void);
void func_800E10D8(Global *, u8 *);
s16 func_800E11AC(Global *);
void func_800E1220(Global *);
void func_80092B98(void);
void func_8009AD80(s32, s32);
s32 func_8009B43C(void);
void func_8009CDAC(void);
void func_800DD5B8(u8 *);
void func_800DE7B8(u8 *);
s32 func_8009AE00(s32);
s32 func_8009B368(s32);

/* Screen-config event handler: called only through D_800BFEC8.event by the
 * overlay5 dispatcher func_800DCC14 as event(buffer, data, code). */
void func_80099DF8(void *buffer, void *data, s16 event) {
    Screen *screen = (Screen *)buffer;
    char line1[32];
    char line2[32];
    Request msg;
    Request ask;
    s32 col;
    s32 row;
    s32 extra;
    Root *root;
    Node *node;
    List *list;
    Menu *menu;
    s32 model;
    s32 pad;
    Player *player;
    void *posName;
    u32 i;
    s32 best;
    s32 bestId;
    s32 full;
    u8 *w;
    Panel *panel;
    s16 shown;
    Team *team;
    s32 score;

    root = screen->root;
    node = screen->node;
    list = screen->list;
    menu = node->menu;
    model = func_800E0170(root);
    func_800DB44C(menu, &col, &row, &extra);
    bestId = 0;
    pad = func_80030DF0();
    if (D_800C5D32 == 0 && (pad & 0x1000)) {
        func_800DF72C();
        strcpy(line1, "DO YOU WANT TO LET");
        strcpy(line2, "THE CPU FINISH?");
        func_800D67B8(&msg);
        msg.items[0] = (s32)line1;
        msg.items[1] = (s32)line2;
        msg.unkC = D_8006BCA4;
        msg.unk10 = D_8006BCA8;
        msg.unk18 = 1;
        if (func_800D6454(&msg) == 0) {
            D_800C5D32 = 1;
            node->flags |= 1;
            root->flags |= 1;
            func_800E08A4(0);
        }
    }
    if (row != D_800BDFAC) {
        player = func_8003AA28(D_800C5094->ids[row]);
        D_800E7A90 = player->lo | (player->hi << 8);
        func_800D5290(D_800E7A90, 0);
        func_800167FC(player->unkD, D_8007A280);
        screen->slots[0x40] = D_8007A280;
        func_8001F25C(0, D_800C4B44[D_8007A288], 0);
        func_8001F2B4(0, player);
        func_8002E65C(D_800C3A70, player);
        screen->slots[0x41] = D_800C3A70;
        posName = D_800E6B78[player->unkE & 0x3F];
        screen->slots[12] = "POS:";
        screen->slots[0x42] = posName;
        func_800167FC(player->unkF + 0x91, D_800C5D40);
        screen->slots[11] = D_800C5D40;
        screen->slots[8] = D_8006BC30;
        func_8003E850(player->unk10, D_800C5D38);
        screen->slots[10] = D_800C5D38;
        screen->slots[9] = D_8006BC34;
        func_8001EC20(model, 4);
        func_8001EC20(model, 8);
        func_8001EC20(model, 9);
        func_8001EC20(model, 10);
        func_8001EC20(model, 11);
        func_8001EC20(model, 12);
        func_8001EC20(model, 0x40);
        func_8001EC20(model, 0x41);
        func_8001EC20(model, 0x42);
        D_800BDFAC = row;
    }
    if (extra != D_800BDFB0) {
        for (i = 0; i < 5; i++) {
            screen->slots[D_800C00E4[i]] = (void *)D_800BFFE8[i + extra].value;
            func_8001EC20(menu->unk44, D_800C00E4[i]);
            D_800BDFB0 = extra;
        }
    }
    switch (event) {
    case 17:
        if (D_800C5D32 == 0) {
            func_800DF72C();
            func_800D67B8(&ask);
            ask.items[0] = (s32)D_800C22EC;
            ask.items[1] = (s32)D_800C230C;
            ask.unkC = D_800C29D4;
            ask.unk10 = D_800C29E0;
            ask.unk18 = 1;
            if (func_800D6454(&ask) == 0) {
                func_800DD4B8();
                func_80032F3C(0, D_8007A28C);
                func_80032F3C(0, D_8007A290);
                func_80032F3C(0, D_8007A294);
            }
        }
        break;
    case 13:
        func_800D5E0C(screen->root->obj, screen->root->obj->inner->unkC, screen->root->obj->unk29, screen->panel);
        screen->panel->flags &= ~1;
        func_8009B074(screen->panel2, 0, screen);
        screen->panel2->flags |= 1;
        break;
    case 12:
        func_800D5DA0(screen);
        func_800D63B4(screen);
        break;
    case 26:
        w = func_800E0124(screen->root);
        if (w == D_800BFF34[0]) {
            func_80032F3C(0, D_800C5094);
            D_800C5CE8 = func_800E0138(w);
            D_800C5094 = func_800D40A4(0x1C100014, 0x63, &D_800BFFE0[D_800C507C].text, D_800BFFE0[D_800C507C].kind, 0, D_8007A28C, D_800C5CE8);
            func_800DB0AC(menu, 0, 0);
            menu->unk8 = D_800C5094->count;
            func_800DB478(menu);
            D_800BDFAC = D_800BDFB0 = 0xFFFF;
            func_8009AE80(model, 0x44);
        }
        if (w == D_800BFF34[1]) {
            func_80032F3C(0, D_800C5094);
            D_800C507C = func_800E0138(w);
            D_800C5094 = func_800D40A4(0x1C100014, 0x63, &D_800BFFE0[D_800C507C].text, D_800BFFE0[D_800C507C].kind, 0, D_8007A28C, D_800C5CE8);
            func_800DB0AC(menu, 0, 0);
            menu->unk8 = D_800C5094->count;
            func_800DB478(menu);
            D_800BDFAC = D_800BDFB0 = 0xFFFF;
        }
        break;
    case 8:
        if (D_800C5D32 == 0 && func_800E09F8() == node) {
            s32 id;
            id = D_800C5094->ids[row];
            func_800DF72C();
            if (func_8009B0F4(D_800C5094->ids[row], screen)) {
                player = func_8003AA28(id);
                func_8002E65C((D_8007A288 + list->rows)[0][0], &D_800C4AD4[D_8007A288]);
                func_8002E65C((D_8007A288 + list->rows)[0][1], player);
                func_8002E65C((D_8007A288 + list->rows)[0][2], D_800E6B78[player->unkE & 0x3F]);
                func_800167FC(player->unkD, line1);
                func_8002E65C((D_8007A288 + list->rows)[0][3], line1);
                if (D_800C4B3C[D_8007A288]) {
                    func_8009AE80(model, 0x44);
                }
                if (D_8007A288 < D_800C4AD2 - 1) {
                    D_8007A288++;
                } else {
                    panel = screen->panel3;
                    pad = 0;
                    shown = 0;
                    panel->flags |= 1;
                    func_8001B314(panel);
                    func_8003E460();
                    do {
                        if (!shown) {
                            pad = func_80030DF0();
                        }
                        if ((pad & 2) && !shown) {
                            func_800E10D8(D_80072380, D_800C110C);
                            pad = 2;
                            shown = 1;
                        }
                        if (shown) {
                            if (func_800E11AC(D_80072380) == 0x11) {
                                func_800E1220(D_80072380);
                                shown = 0;
                                pad = func_80030DF0();
                            }
                        }
                        func_80092B98();
                    } while (!(pad & 0xC000));
                    func_800DF72C();
                    panel->flags &= ~1;
                    D_800C4EDE[0]++;
                    func_8009AD80(model, 0x43);
                    D_8007A288 = 0;
                }
                screen->slots[4] = &D_800C4AD4[D_8007A288];
                func_8001EC20(model, 4);
                if (func_8009B43C()) {
                    func_8009CDAC();
                    func_800DD5B8(D_800C0178);
                    D_80072380->unk12 = -1;
                    func_800DE7B8(D_800BEF98);
                    func_800DE7B8(D_800C01D4);
                    D_80080C28 = 1;
                    func_80032F3C(0, D_8007A28C);
                    func_80032F3C(0, D_8007A290);
                    func_80032F3C(0, D_8007A294);
                }
                if (D_800C4B3C[D_8007A288]) {
                    func_8009AE80(model, 0x44);
                }
            }
        }
        break;
    }
    if ((D_800C4B3C[D_8007A288] == 0 || D_800C5D32 != 0) && D_80080C28 == 0) {
        best = 0;
        full = 0;
        if (D_800C4B54[D_8007A288] == 0) {
            for (i = 0; i < 23; i++) {
                if (func_8009AE00(i) < D_800C00EC[i]) {
                    team = D_8008B2B0[i];
                    score = FIXMUL8(team->rating << 16, D_800C0104[i]) >> 16;
                    if (score >= best) {
                        bestId = *(s32 *)team;
                        best = score;
                    }
                } else {
                    full++;
                }
            }
            if (full == 23) {
                D_800C4B54[D_8007A288] = 1;
            }
        }
        if (D_800C4B54[D_8007A288] != 0) {
            for (i = 0; i < 23; i++) {
                if (func_8009B368(i) == 0) {
                    team = D_8008B2B0[i];
                    if (team->rating >= best) {
                        bestId = *(s32 *)team;
                        best = team->rating;
                    }
                }
            }
        }
        player = func_8003AA28(bestId);
        func_8002E65C((D_8007A288 + list->rows)[0][0], &D_800C4AD4[D_8007A288]);
        func_8002E65C((D_8007A288 + list->rows)[0][1], player);
        func_8002E65C((D_8007A288 + list->rows)[0][2], D_800E6B78[player->unkE & 0x3F]);
        func_800167FC(player->unkD, line1);
        func_8002E65C((D_8007A288 + list->rows)[0][3], line1);
        func_8009B0F4(bestId, screen);
        func_800DF72C();
        if (D_8007A288 < D_800C4AD2 - 1) {
            D_8007A288++;
        } else {
            if (D_800C5D32 != 1) {
                panel = screen->panel3;
                pad = 0;
                shown = 0;
                panel->flags |= 1;
                func_8001B314(panel);
                func_8003E460();
                do {
                    if (!shown) {
                        pad = func_80030DF0();
                    }
                    if ((pad & 2) && !shown) {
                        func_800E10D8(D_80072380, D_800C110C);
                        pad = 2;
                        shown = 1;
                    }
                    if (shown) {
                        if (func_800E11AC(D_80072380) == 0x11) {
                            func_800E1220(D_80072380);
                            shown = 0;
                            pad = func_80030DF0();
                        }
                    }
                    func_80092B98();
                } while (!(pad & 0xC000));
                func_800DF72C();
                panel->flags &= ~1;
            }
            D_800C4EDE[0]++;
            func_8009AD80(model, 0x43);
            D_8007A288 = 0;
        }
        if (D_800C4B3C[D_8007A288]) {
            func_8009AE80(model, 0x44);
        }
        screen->slots[4] = &D_800C4AD4[D_8007A288];
        func_8001EC20(model, 4);
        if (func_8009B43C()) {
            func_8009CDAC();
            func_800DD5B8(D_800C0178);
            D_80072380->unk12 = -1;
            func_800DE7B8(D_800BEF98);
            func_800DE7B8(D_800C01D4);
            D_80080C28 = 1;
            func_80032F3C(0, D_8007A28C);
            func_80032F3C(0, D_8007A290);
            func_80032F3C(0, D_8007A294);
        }
    }
}
