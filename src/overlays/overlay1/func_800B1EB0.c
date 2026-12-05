#include "types.h"

typedef struct {
    u8 type;
    u8 arg1;
    u8 arg2;
    u8 pad3;
    s32 value;
} Cell;

typedef struct {
    u16 pad0;
    u16 id;
    s32 base;
    Cell *cells[4];
} Row;

extern Row D_800C5A80[];
extern s32 D_8006B98C[];
extern char D_80085A58[];
extern u8 D_80080D6A[];
extern u8 D_80080D77[];
extern u16 D_80088472;
extern s32 D_8006B9D4;

void func_800167FC(s16, char *);
s16 func_80023C60(u16, u16, u8);
s32 func_80023D44(u16, u16, u8, u8);
s32 func_80023E58(u16, u16, u8, u8);
void func_800AB3EC(char *, s32);
void func_800AB48C(char *, s32);
u16 func_80031A1C(s32);
void func_800363F4(u16, s32, s32);
s32 func_800AE680(void);
s16 func_800AEFF8(s16, s16, void *, s32);

/* Builds the menu item table for one row (up to four text cells) and hands it to the display routine. */
s16 func_800B1EB0(u16 row, u16 team, u16 slot) {
    Row *r;
    s16 i;
    u16 id;
    Cell *c;
    s32 res;
    s32 so;
    s32 to;
    char *nm;

    r = &D_800C5A80[row];
    id = r->id;
    D_8006B98C[0] = 3;
    D_8006B98C[1] = (s32)D_80085A58;
    so = slot * 40;
    to = team * 0x214C;
    func_800167FC(D_80080D77[so + to], D_80085A58);
    nm = D_80080D6A + to;
    D_8006B98C[2] = (s32)nm + so;
    for (i = 0; i < 4; i++) {
        c = r->cells[i];
        if (c != 0) {
            D_8006B98C[3 + i * 2] = c->value;
            switch (c->type) {
            case 0:
                func_800167FC(func_80023C60(team, slot, c->arg1), &D_80085A58[0x28 + i * 40]);
                break;
            case 2:
                func_800AB3EC(&D_80085A58[0x28 + i * 40], func_80023E58(team, slot, c->arg1, c->arg2));
                break;
            case 1:
                func_800AB48C(&D_80085A58[0x28 + i * 40], (s16)func_80023D44(team, slot, c->arg1, c->arg2));
                break;
            }
            D_8006B98C[4 + i * 2] = (s32)(&D_80085A58[0x28 + i * 40]);
            D_8006B98C[0] += 2;
        }
    }
    res = func_80031A1C(5);
    func_800363F4(D_80088472, (u16)res + 2, D_8006B9D4);
    res = func_800AE680();
    D_8006B98C[D_8006B98C[0]] = r->base;
    return func_800AEFF8(id, team, D_8006B98C, res);
}
