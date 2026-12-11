#include "types.h"

typedef struct {
    u8 home;
    u8 away;
    u8 home_pic;
    u8 away_pic;
    u8 state;
} Game;

typedef struct {
    u8 pad0[0x1C];
    s32 x;
    s32 y;
} Sprite;

typedef struct {
    s16 id;
    void *data;
    s32 unk8;
    s32 unkC;
    s16 unk10;
} SpriteDesc;

typedef struct {
    s32 id;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
} TextDesc;

typedef struct {
    s32 v[3];
} Targets;

typedef struct {
    u8 pad0[0x74];
    s32 unk74;
    s32 names[11];
    s32 names_b[11];
    s32 *pics_a[10];
    s32 *pics_b[10];
} Bracket;

extern s32 D_80087AA4;
extern s32 D_8008931C;
extern Game *D_8008934C;
extern s8 D_800C509C;
extern s8 D_800C507A;
extern u8 D_80080C90[];
extern u8 D_80080CF0;
extern u8 D_8006BFA0[];
extern Targets D_8008C26C;
#include "frame_delta.h"
extern s32 D_80072380;
extern u8 D_800C1A54[];

s32 func_8000C8A0(s32);
Sprite *func_8000D740(s32, s32, void *);
void func_8000D834(s32, Sprite *);
void func_8000D874(s32, Sprite *);
void func_8000C940(s32, s32, s32);
void func_8000C964(s32, s32, s32);
void func_800167FC(s32, s32 *);
void func_80016FE4(Sprite *);
void func_8001EC20(Sprite *, s32);
void func_8002E65C(s32 *, void *);
void func_80030778(void);
s32 func_80030DF0(void);
void func_8003A7DC(s32, void *);
Game *func_8008DC10(s16, s16);
s32 func_8008DF68(s16);
void func_80092B98(void);
s16 func_80093EE8(s16, s16, s16, s16);
s16 func_80093F78(s16, s16, s16);
void func_8009458C(void);
void func_800D3F4C(s32, s32 *, s32, s32);
void func_800DD4B8(void);
void func_800DF72C(void);
void func_800E10D8(s32, void *);
s16 func_800E11AC(s32);
void func_800E1220(s32);

void func_800B7280(void *arg, s32 arg1, s16 arg2) {
    Bracket *arg0;
    SpriteDesc desc;
    TextDesc text;
    s32 pics_b[12];
    s32 pics_a[12];
    Sprite *bg;
    Sprite *box;
    Sprite *label;
    s16 result;
    s16 sel;
    u16 timer;
    u16 row;
    u16 g2a;
    s32 cursor;
    s16 mode;
    u16 g0;
    u16 g1;
    u16 g2b;
    s16 i;
    Game *game;
    s32 a;
    s32 b;
    s32 save0;
    s32 save1;
    s32 blink;
    s32 buttons;

    cursor = 0;
    if (arg2 != 0x19) {
        return;
    }
    arg0 = arg;
    desc.id = 0x4B8;
    desc.unk10 = 6;
    row = 0;
    sel = 0;
    g2a = 0;
    desc.data = &arg0->unk74;
    desc.unk8 = 0;
    bg = func_8000D740(func_8000C8A0(D_80087AA4), 1, &desc);
    bg->x = -0x12C;
    bg->y = 0;
    desc.id = 0x4C0;
    box = func_8000D740(func_8000C8A0(D_80087AA4), 1, &desc);
    mode = 0;
    box->x = 0x11F;
    box->y = 0;
    text.unkC = 0x10;
    text.unk4 = 4;
    text.unk6 = 0;
    text.unk8 = 0;
    text.unk10 = 0;
    text.id = 0x7D;
    label = func_8000D740(func_8000C8A0(D_80087AA4), 0, &text);
    g0 = 0;
    func_80016FE4(label);
    label->x = 0x142;
    for (i = 0; i < 11; i++) {
        func_8002E65C(&pics_b[i], D_8006BFA0);
        func_8002E65C(&pics_a[i], D_8006BFA0);
    }

    if (D_800C509C >= 0x11) {
        game = func_8008DC10(0x11, 2);
        if (game == D_8008934C) {
            sel = 0;
            mode = 0;
            row = 6;
        }
        arg0->names[0] = func_8008DF68(game->home);
        arg0->names[1] = func_8008DF68(game->away);
        if ((game->state & 0xF) == 8) {
            func_800167FC(game->home_pic, &pics_a[0]);
            func_800167FC(game->away_pic, &pics_a[1]);
        }
        game = func_8008DC10(0x11, 3);
        if (game == D_8008934C) {
            sel = 2;
            mode = 0;
            row = 6;
        }
        arg0->names[2] = func_8008DF68(game->home);
        arg0->names[3] = func_8008DF68(game->away);
        if ((game->state & 0xF) == 8) {
            func_800167FC(game->home_pic, &pics_a[2]);
            func_800167FC(game->away_pic, &pics_a[3]);
        }
        game = func_8008DC10(0x11, 0);
        if (game == D_8008934C) {
            mode = 1;
            sel = 0;
            row = 0;
        }
        arg0->names_b[0] = func_8008DF68(game->home);
        arg0->names_b[1] = func_8008DF68(game->away);
        if ((game->state & 0xF) == 8) {
            func_800167FC(game->home_pic, &pics_b[0]);
            func_800167FC(game->away_pic, &pics_b[1]);
        }
        game = func_8008DC10(0x11, 1);
        if (game == D_8008934C) {
            mode = 1;
            sel = 2;
            row = 0;
        }
        arg0->names_b[2] = func_8008DF68(game->home);
        arg0->names_b[3] = func_8008DF68(game->away);
        if ((game->state & 0xF) == 8) {
            func_800167FC(game->home_pic, &pics_b[2]);
            func_800167FC(game->away_pic, &pics_b[3]);
        }
    }

    if (D_800C509C >= 0x12) {
        if (func_80093EE8(0x11, 2, 0x12, 2)) {
            g2a = 2;
            g2b = 3;
        } else {
            g2a = 3;
            g2b = 2;
        }
        game = func_8008DC10(0x12, g2a);
        if (game == D_8008934C) {
            sel = 4;
            mode = 0;
            row = 6;
        }
        if (func_80093F78(0x11, 2, game->away)) {
            arg0->names[5] = func_8008DF68(game->home);
            arg0->names[4] = func_8008DF68(game->away);
            if ((game->state & 0xF) == 8) {
                func_800167FC(game->home_pic, &pics_a[5]);
                func_800167FC(game->away_pic, &pics_a[4]);
            }
        } else {
            arg0->names[4] = func_8008DF68(game->home);
            arg0->names[5] = func_8008DF68(game->away);
            if ((game->state & 0xF) == 8) {
                func_800167FC(game->home_pic, &pics_a[4]);
                func_800167FC(game->away_pic, &pics_a[5]);
            }
        }
        game = func_8008DC10(0x12, g2b);
        if (game == D_8008934C) {
            sel = 6;
            mode = 0;
            row = 6;
        }
        if (func_80093F78(0x11, 3, game->away)) {
            arg0->names[7] = func_8008DF68(game->home);
            arg0->names[6] = func_8008DF68(game->away);
            if ((game->state & 0xF) == 8) {
                func_800167FC(game->home_pic, &pics_a[7]);
                func_800167FC(game->away_pic, &pics_a[6]);
            }
        } else {
            arg0->names[6] = func_8008DF68(game->home);
            arg0->names[7] = func_8008DF68(game->away);
            if ((game->state & 0xF) == 8) {
                func_800167FC(game->home_pic, &pics_a[6]);
                func_800167FC(game->away_pic, &pics_a[7]);
            }
        }
        if (func_80093EE8(0x11, 0, 0x12, 0)) {
            g0 = 0;
            g1 = 1;
        } else {
            g0 = 1;
            g1 = 0;
        }
        game = func_8008DC10(0x12, g0);
        if (game == D_8008934C) {
            mode = 1;
            sel = 4;
            row = 0;
        }
        if (func_80093F78(0x11, 0, game->away)) {
            arg0->names_b[5] = func_8008DF68(game->home);
            arg0->names_b[4] = func_8008DF68(game->away);
            if ((game->state & 0xF) == 8) {
                func_800167FC(game->home_pic, &pics_b[5]);
                func_800167FC(game->away_pic, &pics_b[4]);
            }
        } else {
            arg0->names_b[4] = func_8008DF68(game->home);
            arg0->names_b[5] = func_8008DF68(game->away);
            if ((game->state & 0xF) == 8) {
                func_800167FC(game->home_pic, &pics_b[4]);
                func_800167FC(game->away_pic, &pics_b[5]);
            }
        }
        game = func_8008DC10(0x12, g1);
        if (game == D_8008934C) {
            mode = 1;
            sel = 6;
            row = 0;
        }
        if (func_80093F78(0x11, 1, game->away)) {
            arg0->names_b[7] = func_8008DF68(game->home);
            arg0->names_b[6] = func_8008DF68(game->away);
            if ((game->state & 0xF) == 8) {
                func_800167FC(game->home_pic, &pics_b[7]);
                func_800167FC(game->away_pic, &pics_b[6]);
            }
        } else {
            arg0->names_b[6] = func_8008DF68(game->home);
            arg0->names_b[7] = func_8008DF68(game->away);
            if ((game->state & 0xF) == 8) {
                func_800167FC(game->home_pic, &pics_b[6]);
                func_800167FC(game->away_pic, &pics_b[7]);
            }
        }
    }

    if (D_800C509C >= 0x13) {
        Game *prev;

        game = func_8008DC10(0x13, 1);
        if (game == D_8008934C) {
            sel = 8;
            mode = 0;
            row = 6;
        }
        prev = func_8008DC10(0x12, g2a);
        if (game->home == prev->home || game->home == prev->away) {
            a = 8;
            b = 9;
        } else {
            a = 9;
            b = 8;
        }
        arg0->names[a] = func_8008DF68(game->home);
        arg0->names[b] = func_8008DF68(game->away);
        if ((game->state & 0xF) == 8) {
            func_800167FC(game->home_pic, &pics_a[a]);
            func_800167FC(game->away_pic, &pics_a[b]);
        }
        game = func_8008DC10(0x13, 0);
        if (game == D_8008934C) {
            sel = 8;
            mode = 1;
            row = 0;
        }
        prev = func_8008DC10(0x12, g0);
        if (game->away == prev->home || game->away == prev->away) {
            a = 9;
            b = 8;
        } else {
            a = 8;
            b = 9;
        }
        arg0->names_b[a] = func_8008DF68(game->home);
        arg0->names_b[b] = func_8008DF68(game->away);
        if ((game->state & 0xF) == 8) {
            func_800167FC(game->home_pic, &pics_b[a]);
            func_800167FC(game->away_pic, &pics_b[b]);
        }
    }

    if (D_800C509C >= 0x14) {
        game = func_8008DC10(0x14, 0);
        if (game == D_8008934C) {
            sel = 10;
            mode = 2;
            row = 3;
        }
        func_8003A7DC(game->home, D_80080C90);
        if (D_80080CF0 != 0) {
            arg0->names_b[10] = func_8008DF68(game->home);
            arg0->names[10] = func_8008DF68(game->away);
            if ((game->state & 0xF) == 8) {
                func_800167FC(game->home_pic, &pics_b[10]);
                func_800167FC(game->away_pic, &pics_a[10]);
            }
        } else {
            arg0->names[10] = func_8008DF68(game->home);
            arg0->names_b[10] = func_8008DF68(game->away);
            if ((game->state & 0xF) == 8) {
                func_800167FC(game->home_pic, &pics_a[10]);
                func_800167FC(game->away_pic, &pics_b[10]);
            }
        }
    }

    for (i = 0; i < 10; i++) {
        arg0->pics_b[i] = &pics_b[i];
        arg0->pics_a[i] = &pics_a[i];
    }

    bg->y = 0xF4;
    box->y = 0xF4;
    label->y = 0x15C;
    while (bg->y > 0) {
        func_800D3F4C(10, &bg->y, 0, 1);
        box->y = bg->y;
        label->y = bg->y + 0x68;
        func_80092B98();
    }

    save1 = 0;
    save0 = 0;
    switch (mode) {
    case 0:
        save0 = arg0->names[sel];
        save1 = arg0->names[sel + 1];
        break;
    case 1:
        save0 = arg0->names_b[sel];
        save1 = arg0->names_b[sel + 1];
        break;
    case 2:
        save0 = arg0->names[sel];
        save1 = arg0->names_b[sel];
        break;
    }

    result = 0;
    blink = 0;
    timer = 0;
    if (D_800C507A != 0) {
        D_800C507A = 0;
        cursor = (s16)row / 3;
    }

    do {
        Targets targets = D_8008C26C;

        func_80092B98();
        func_80030778();
        buttons = func_80030DF0();
        if (buttons & 2) {
            func_800E10D8(D_80072380, D_800C1A54);
            do {
                func_80092B98();
            } while (func_800E11AC(D_80072380) != 0x11);
            func_800E1220(D_80072380);
        }
        if (targets.v[cursor] == bg->x) {
            if (buttons & 0x200) {
                cursor--;
                if (cursor < 0) {
                    cursor = 0;
                } else {
                    func_800DF72C();
                }
            }
            if (buttons & 0x100) {
                cursor++;
                if (cursor >= 3) {
                    cursor = 2;
                } else {
                    func_800DF72C();
                }
            }
        } else {
            s32 step;

            step = targets.v[cursor] - bg->x;
            step >>= 2;
            if (step == 0) {
                step = 1;
            }
            bg->x += step;
            box->x = bg->x + 0x167;
            label->x = bg->x + 0x142;
        }
        timer += D_8008A5B4;
        if ((s16)timer >= 0x2D) {
            switch (mode) {
            case 0:
                if ((s16)blink != 0) {
                    arg0->names[sel] = save0;
                    arg0->names[sel + 1] = save1;
                } else {
                    arg0->names[sel] = 0;
                    arg0->names[sel + 1] = 0;
                }
                func_8001EC20(bg, sel + 1);
                func_8001EC20(box, sel + 1);
                func_8001EC20(bg, sel + 2);
                func_8001EC20(box, sel + 2);
                break;
            case 1:
                if ((s16)blink != 0) {
                    arg0->names_b[sel] = save0;
                    arg0->names_b[sel + 1] = save1;
                } else {
                    arg0->names_b[sel] = 0;
                    arg0->names_b[sel + 1] = 0;
                }
                func_8001EC20(bg, sel + 12);
                func_8001EC20(box, sel + 12);
                func_8001EC20(bg, sel + 13);
                func_8001EC20(box, sel + 13);
                break;
            case 2:
                if ((s16)blink != 0) {
                    arg0->names[sel] = save0;
                    arg0->names_b[sel] = save1;
                } else {
                    arg0->names[sel] = 0;
                    arg0->names_b[sel] = 0;
                }
                func_8001EC20(bg, sel + 1);
                func_8001EC20(box, sel + 1);
                func_8001EC20(bg, sel + 12);
                func_8001EC20(box, sel + 12);
                break;
            }
            blink ^= 1;
            timer = 0;
        }
        if (buttons & 0x9000) {
            func_800DF72C();
            result = 1;
        }
        if (buttons & 0x4000) {
            func_800DF72C();
            result = 2;
        }
    } while (result == 0);

    while (bg->y < 0xF4) {
        func_800D3F4C(10, &bg->y, 0xF4, 0);
        box->y = bg->y;
        label->y = bg->y + 0x68;
        func_80092B98();
    }
    func_8000D874(func_8000C8A0(D_80087AA4), bg);
    func_8000D834(D_8008931C, bg);
    func_8000D874(func_8000C8A0(D_80087AA4), box);
    func_8000D834(D_8008931C, box);
    func_8000D874(func_8000C8A0(D_80087AA4), label);
    func_8000D834(D_8008931C, label);
    func_80092B98();
    func_80092B98();
    func_80092B98();
    func_80092B98();
    func_8000C940(D_80087AA4, 0, 0);
    func_8000C964(D_80087AA4, 0x140, 0xF0);
    if (result == 1) {
        func_8009458C();
    } else {
        func_800DD4B8();
    }
}
