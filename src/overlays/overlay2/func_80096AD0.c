#include "types.h"

typedef struct {
    u8 pad_00[0x14];
    s32 flags;
} Sprite;

typedef struct {
    u8 pad_00[0x3C];
    s32 list;
    Sprite *left;
    Sprite *right;
    u8 pad_48[0x18];
    s32 row;
    s32 editing;
    u8 pad_68[4];
    u32 col;
    s32 done;
    u8 pad_74[0x24];
    void *icon[4];
} Menu;

typedef struct {
    void *sprite;
    s16 x04;
    s8 x06;
    s8 x07;
} Anim;

typedef struct {
    s16 state;
    u8 pad_02[2];
    u8 names[8][13];
    s8 used[8];
} Table;

extern Table D_800C4AD0;
extern u8 D_800C3094[];
extern u8 D_800C3093[];
extern u8 D_800C10C0[];
extern u8 D_800C10C4[];
extern s32 D_800892E0[2];
extern u8 D_800BFE88[];

void func_800DD634(void);
u16 func_80030DF0(void);
void func_80097144(Menu *menu, s32 row);
void func_800DF6EC(void);
void func_800DF72C(void);
u8 *func_8004DFBC(u8 *s, s32 c);
s32 func_8004DF94(u8 *s);
void func_8009723C(Menu *menu);
void func_8001EC20(s32 list, s32 id);
void func_80092B98(void);
void func_80016FF4(s32 handle);
void func_80016FE4(s32 handle);
void func_800DD514(void *arg);
void func_800973B8(void);
void func_800DD7E8(Anim *anim);
void func_80024F5C(void);

void func_80096AD0(void *arg0, s32 arg1, s16 event)
{
    Menu *menu = arg0;
    s32 list;
    Sprite *left;
    Sprite *right;
    u16 buttons;
    Anim anim;
    s32 row;
    u32 col;

    func_800DD634();
    list = menu->list;
    left = menu->left;
    right = menu->right;
    buttons = func_80030DF0();

    if (event == 13) {
        func_80097144(menu, 0);
        menu->done = 0;
    }
    if (menu->done == 1) {
        return;
    }

    if (buttons & 0x800) {
        func_800DF6EC();
        if (menu->editing == 0) {
            if (menu->row == 0) {
                menu->row = 3;
            } else {
                menu->row = menu->row - 1;
            }
            func_80097144(menu, menu->row);
        } else {
            u8 (*names)[13] = D_800C4AD0.names;
            u8 *p;
            u8 *q;
            row = menu->row;
            col = menu->col;
            p = &names[row][col];
            q = func_8004DFBC(D_800C3094, *p);
            if (q[1] != 0) {
                *p = q[1];
            } else {
                *p = D_800C3094[0];
            }
            func_8009723C(menu);
            func_8001EC20(list, menu->row + 5);
            func_80092B98();
        }
    }

    if (buttons & 0x400) {
        func_800DF6EC();
        if (menu->editing == 0) {
            if (menu->row == 3) {
                menu->row = 0;
            } else {
                menu->row = menu->row + 1;
            }
            func_80097144(menu, menu->row);
        } else {
            u8 (*names)[13] = D_800C4AD0.names;
            u8 *p;
            u8 *q;
            row = menu->row;
            col = menu->col;
            p = &names[row][col];
            q = func_8004DFBC(D_800C3094, *p);
            if (q == D_800C3094) {
                *p = D_800C3093[func_8004DF94(q)];
            } else {
                *p = D_800C3093[q - D_800C3094];
            }
            func_8009723C(menu);
            func_8001EC20(list, menu->row + 5);
            func_80092B98();
        }
    }

    if (buttons & 0x200) {
        func_800DF6EC();
        if (menu->editing == 0) {
            D_800C4AD0.used[menu->row] ^= 1;
            if (D_800C4AD0.used[menu->row] == 0) {
                menu->icon[menu->row] = D_800C10C0;
            } else {
                menu->icon[menu->row] = D_800C10C4;
            }
            func_8001EC20(list, menu->row + 9);
        } else if (menu->col != 0) {
            menu->col--;
            func_8009723C(menu);
        }
    }

    if (buttons & 0x100) {
        func_800DF6EC();
        if (menu->editing == 0) {
            D_800C4AD0.used[menu->row] ^= 1;
            if (D_800C4AD0.used[menu->row] == 0) {
                menu->icon[menu->row] = D_800C10C0;
            } else {
                menu->icon[menu->row] = D_800C10C4;
            }
            func_8001EC20(list, menu->row + 9);
        } else if (menu->col < 8) {
            menu->col++;
            if (D_800C4AD0.names[menu->row][menu->col] == 0) {
                D_800C4AD0.names[menu->row][menu->col] = ' ';
                D_800C4AD0.names[menu->row][menu->col + 1] = 0;
                func_8009723C(menu);
                func_8001EC20(list, menu->row + 5);
                func_80092B98();
            } else {
                func_8009723C(menu);
            }
        }
    }

    if (buttons & 0x8000) {
        func_800DF72C();
        if (menu->editing == 0) {
            menu->editing = 1;
            func_80016FF4(D_800892E0[0]);
            func_80016FF4(D_800892E0[1]);
            D_800C4AD0.used[menu->row] = 1;
            menu->icon[menu->row] = D_800C10C4;
            func_8001EC20(list, menu->row + 9);
            left->flags &= ~1;
            menu->col = 0;
            func_8009723C(menu);
            right->flags |= 1;
        } else {
            right->flags &= ~1;
            left->flags |= 1;
            menu->editing = 0;
            func_80016FE4(D_800892E0[0]);
            func_80016FE4(D_800892E0[1]);
        }
    }

    if (buttons & 0x1000) {
        func_800DD514(D_800BFE88);
        func_800DF72C();
        func_800973B8();
        anim.x04 = 240;
        anim.x06 = 2;
        anim.x07 = 10;
        anim.sprite = (void *)list;
        func_800DD7E8(&anim);
        anim.sprite = left;
        func_800DD7E8(&anim);
        anim.sprite = right;
        func_800DD7E8(&anim);
    }

    if (event == 17) {
        D_800C4AD0.state = 0;
        func_80024F5C();
        func_800DF72C();
        anim.x04 = 240;
        anim.x06 = 2;
        anim.x07 = 10;
        anim.sprite = (void *)list;
        func_800DD7E8(&anim);
        anim.sprite = left;
        func_800DD7E8(&anim);
        anim.sprite = right;
        func_800DD7E8(&anim);
    }
}
