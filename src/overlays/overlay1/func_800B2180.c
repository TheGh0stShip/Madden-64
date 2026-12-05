#include "types.h"

typedef struct {
    u8 data[0x28];
} RosterPlayer;

typedef struct {
    u16 slot[55];
    RosterPlayer players[55];
    u8 pad[0x214C - 0x6E - 55 * 0x28];
} RosterTeam;

typedef struct {
    u8 kind;
    u8 arg1;
    u8 arg2;
    s32 value;
} MenuField;

typedef struct {
    u16 pad0;
    u16 id;
    s32 cursor;
    MenuField *field[4];
} MenuDef;

extern s32 D_8006B98C[];
extern u8 *D_8006B990;
extern RosterPlayer *D_8006B994;
extern s32 D_8006B9D4;
extern RosterTeam D_80080CFC[];
extern u16 D_800857C4, D_800857C6, D_800857C8;
extern u16 D_80088472;
extern MenuDef D_800C5EE8, D_800C5F00, D_800C5F18, D_800C5F30;

s16 func_8002C5E4(u32, u32, s32);
s32 func_8002C760(u32, u32, s32, s32);
s32 func_8002C874(u32, u32, s32, s32);
s32 func_8002C9B0(u32, u32);
void func_800167FC(s32, u8 *);
extern u8 D_80085A58[][0x28];
s32 func_80031A1C(s32);
void func_800363F4(u16, s32, s32);
s32 func_800AD78C(u16, u16, u16);
void func_800AB3EC(u8 *, s32);
void func_800AB48C(u8 *, s32);
s32 func_800AE680(void);
s32 func_800AEFF8(s16, s16, s32 *, s32);

s32 func_800B2180(u16 id, s16 team, s16 player) {
    MenuDef *def;
    MenuField *f;
    u16 title;
    s32 sel;
    s16 i;

    if (id < 9) {
        def = &D_800C5EE8;
        sel = 1;
    } else if (id < 13) {
        def = &D_800C5F00;
        sel = 1;
    } else if (id < 16) {
        sel = 0;
        def = &D_800C5F18;
    } else {
        sel = 0;
        def = &D_800C5F30;
    }
    if (func_8002C5E4((u16)team, (u16)player, def->field[sel]->arg1) != 0) {
        title = def->id;
        D_8006B98C[0] = 3;
        D_8006B98C[1] = (s32)D_80085A58[0];
        func_800167FC(D_80080CFC[(u16)team].players[(u16)player].data[0xD], D_80085A58[0]);
        D_8006B994 = &D_80080CFC[(u16)team].players[(u16)player];
        for (i = 0; i < 4; i++) {
            f = def->field[i];
            if (f != 0) {
                D_8006B98C[3 + i * 2] = f->value;
                switch (f->kind) {
                case 0:
                    func_800167FC(func_8002C5E4((u16)team, (u16)player, f->arg1), D_80085A58[1 + i]);
                    break;
                case 2:
                    func_800AB3EC(D_80085A58[1 + i], func_8002C874((u16)team, (u16)player, f->arg1, f->arg2));
                    break;
                case 1:
                    func_800AB48C(D_80085A58[1 + i], (s16)func_8002C760((u16)team, (u16)player, f->arg1, f->arg2));
                    break;
                case 3:
                    func_800AB3EC(D_80085A58[1 + i], func_8002C9B0((u16)team, (u16)player));
                    break;
                }
                D_8006B98C[4 + i * 2] = (s32)D_80085A58[1 + i];
                D_8006B98C[0] += 2;
            }
        }
        func_800363F4(D_80088472, (u16)func_80031A1C(5) + 2, D_8006B9D4);
        {
            s32 v = func_800AE680();
            D_8006B98C[D_8006B98C[0]] = def->cursor;
            return (s16)func_800AEFF8((s16)title, team, D_8006B98C, v);
        }
    }
    return (s16)func_800AD78C(D_800857C8, D_800857C4, D_800857C6);
}
