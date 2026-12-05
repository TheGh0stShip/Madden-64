#include "types.h"

typedef struct Slot {
    u8 id;
    u8 link;
    u8 unk2;
    u8 unk3;
    u8 flags;
    s8 state;
} Slot;

typedef struct Seed {
    u8 team;
    u8 pad[2];
} Seed;

typedef struct Season {
    s8 week;
    u8 phase;
} Season;

extern Season D_800C509C;
extern Slot D_800C50DA[][15];
extern Seed D_800C5A3A[];
extern s16 D_800C5C34;

Slot *func_8008DC10(s16 group, s16 index);
s8 *func_8008DBEC(s16 index);
void func_8003F34C(void);
void func_8009083C(void);
void func_8008F9BC(void);
void func_8008EE88(void);
s16 func_8002A918(void);

void func_8008E6EC(void) {
    Slot *s;
    s16 a;
    s16 b;
    s8 *ea;
    s8 *eb;
    s16 i;
    s32 f;

    D_800C509C.week++;
    if (*(u16 *)&D_800C509C == 0x1600) {
        D_800C509C.week = 21;
        return;
    }
    if (*(u16 *)&D_800C509C == 0x1501) {
        D_800C509C.week = 20;
        return;
    }
    func_8003F34C();
    switch (D_800C509C.week) {
        case 17:
            func_8009083C();
            if (D_800C509C.phase < 2) {
                func_8008F9BC();
            }
            s = func_8008DC10(17, 0);
            s->id = D_800C5A3A[2].team;
            s->link = D_800C5A3A[5].team;
            s->flags = 0x90;
            s = func_8008DC10(17, 1);
            s->id = D_800C5A3A[3].team;
            s->link = D_800C5A3A[4].team;
            s->flags = 0xB0;
            s = func_8008DC10(17, 2);
            s->id = D_800C5A3A[8].team;
            s->link = D_800C5A3A[11].team;
            s->flags = 0xA0;
            s = func_8008DC10(17, 3);
            s->id = D_800C5A3A[9].team;
            s->link = D_800C5A3A[10].team;
            s->flags = 0xC0;
            break;
        case 18:
            func_8009083C();
            s = func_8008DC10(18, 0);            s->id = D_800C5A3A[0].team;

            s->flags = 0x90;
            s = func_8008DC10(18, 1);            s->id = D_800C5A3A[1].team;

            s->flags = 0xB0;
            s = func_8008DC10(17, 0);
            if (s->unk2 > s->unk3) {
                a = s->id;
            } else {
                a = s->link;
            }
            s = func_8008DC10(17, 1);
            if (s->unk2 > s->unk3) {
                b = s->id;
            } else {
                b = s->link;
            }
            if (a == D_800C5A3A[2].team) {
                func_8008DC10(18, 0)->link = a;
                func_8008DC10(18, 1)->link = b;
            } else {
                func_8008DC10(18, 1)->link = a;
                func_8008DC10(18, 0)->link = b;
            }
            s = func_8008DC10(18, 2);            s->id = D_800C5A3A[6].team;

            s->flags = 0xA0;
            s = func_8008DC10(18, 3);            s->id = D_800C5A3A[7].team;

            s->flags = 0xC0;
            s = func_8008DC10(17, 2);
            if (s->unk2 > s->unk3) {
                a = s->id;
            } else {
                a = s->link;
            }
            s = func_8008DC10(17, 3);
            if (s->unk2 > s->unk3) {
                b = s->id;
            } else {
                b = s->link;
            }
            if (a == D_800C5A3A[2].team) {
                func_8008DC10(18, 2)->link = a;
                func_8008DC10(18, 3)->link = b;
            } else {
                func_8008DC10(18, 3)->link = a;
                func_8008DC10(18, 2)->link = b;
            }
            break;
        case 19:
            func_8009083C();
            s = func_8008DC10(18, 0);
            if (s->unk2 > s->unk3) {
                a = s->id;
            } else {
                a = s->link;
            }
            s = func_8008DC10(18, 1);
            if (s->unk2 > s->unk3) {
                b = s->id;
            } else {
                b = s->link;
            }
            s = func_8008DC10(19, 0);
            s->flags = 0;
            if (a == D_800C5A3A[0].team ||
                (b != D_800C5A3A[1].team && a == D_800C5A3A[2].team)) {
                s->id = a;
                s->link = b;
            } else {
                s->id = b;
                s->link = a;
            }
            s = func_8008DC10(18, 2);
            if (s->unk2 > s->unk3) {
                a = s->id;
            } else {
                a = s->link;
            }
            s = func_8008DC10(18, 3);
            if (s->unk2 > s->unk3) {
                b = s->id;
            } else {
                b = s->link;
            }
            s = func_8008DC10(19, 1);
            s->flags = 0x20;
            if (a == D_800C5A3A[6].team ||
                (b != D_800C5A3A[7].team && a == D_800C5A3A[8].team)) {
                s->id = a;
                s->link = b;
            } else {
                s->id = b;
                s->link = a;
            }
            break;
        case 20:
            func_8009083C();
            s = func_8008DC10(19, 0);
            if (s->unk2 > s->unk3) {
                a = s->id;
            } else {
                a = s->link;
            }
            s = func_8008DC10(19, 1);
            if (s->unk2 > s->unk3) {
                b = s->id;
            } else {
                b = s->link;
            }
            ea = func_8008DBEC(a);
            eb = func_8008DBEC(b);
            s = func_8008DC10(20, 0);
            if (*ea > *eb) {
                s->id = a;
                s->link = b;
            } else {
                s->link = b;
                s->id = a;
            }
            f = 0x10;
            s->flags = f;
            break;
        case 21:
            for (i = 0; i < 15; i++) {
                D_800C50DA[D_800C509C.week][i].flags = 0;
                D_800C50DA[D_800C509C.week][i].state = 0;
                D_800C50DA[D_800C509C.week][i].id = 0xFF;
            }
            s = func_8008DC10(21, 0);
            s->id = 0x75;
            s->link = 0x74;
            s->flags = 0x10;
            break;
        default:
            for (i = 0; i < 15; i++) {
                D_800C50DA[D_800C509C.week][i].flags &= 0xF0;
                D_800C50DA[D_800C509C.week][i].flags &= 0xFF;
                D_800C50DA[D_800C509C.week][i].state = 0;
            }
            break;
    }
    func_8008EE88();
    if (D_800C509C.week == 20) {
        D_800C5C34 = func_8002A918();
    }
}
