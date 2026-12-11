#include "types.h"

typedef struct Pos {
    u8 pad0[0x1C];
    s32 x;
    s32 y;
    s32 unk24;
} Pos;

typedef struct Player {
    u8 pad0[0xF];
    u8 unkF;
    u8 pad10[0x10];
    u8 unk20;
    u8 pad21[3];
    Pos *pos;
    u16 unk28;
    u8 pad2A[0xA];
    s16 unk34;
    s16 unk36;
    u8 pad38[0x2C];
    u8 unk64;
} Player;

typedef struct Team {
    u8 pad0[0x16];
    u16 unk16;
} Team;

typedef struct Obj {
    u8 pad0[0x10];
    Player *player;
    u8 pad14[0x10];
    s32 unk24;
    u8 pad28[0x20];
    Team *team;
} Obj;

typedef struct Ball {
    u8 pad0[0x34];
    s32 unk34;
} Ball;

typedef struct Event {
    u8 type;
    u8 pad1;
    s16 x;
    s16 y;
    u8 pad6[6];
    Player *player;
} Event;

extern s32 D_8008A058;
extern u16 D_8008A5B2;
#include "frame_delta.h"
extern Ball *D_80086178;
extern s16 D_8006B7AA;
extern s32 D_80080C10;
extern Event D_80087AB0;
extern s32 D_8008A3DC;
extern s16 D_8008A71E;
extern s16 D_80084F6E;
extern s16 D_800886E0;
extern Player *D_80085040[][22];
extern s16 D_800878D2;

extern u16 func_80031A1C(s32);
extern u16 func_800C8F64(Player *);
extern u16 func_800C8EA0(Player *);
extern u16 func_800C8C88(Player *);
extern u16 func_800C8AEC(Player *);
extern void func_800C5F80(void);
extern void func_800C7590(Player *);
extern void func_800C78A4(void);
extern void func_800C872C(Player *);

s32 func_800C8374(Obj *a, Obj *b) {
    Obj *tmp;
    Player *p;
    Pos *pos;
    s32 diff;
    s32 dx;
    s32 dy;
    s32 dist;
    s32 count;
    u16 i;
    u16 range2;
    u16 range1;

    if (D_8008A058 != 0) {
        return 0;
    }
    if (a->team->unk16 != 1) {
        tmp = a;
        a = b;
        b = tmp;
    }
    p = b->player;
    if (p->unk64 == 6) {
        return 0;
    }
    diff = (a->unk24 - b->unk24) >> 16;
    if (diff > p->unk34) {
        return 0;
    }
    if (D_8008A5B2 == 1) {
        return 0;
    }
    if (D_8008A5B2 == 0) {
        return 0;
    }
    if (D_8008A5B2 == 4) {
        return func_800C8F64(p);
    }
    if (D_8008A5B2 == 7) {
        return func_800C8EA0(p);
    }
    if (D_8008A5B2 == 5) {
        return func_800C8C88(p);
    }
    if (D_8008A5B2 == 6) {
        return func_800C8AEC(p);
    }
    if (D_8008A5B2 == 2) {
        return 0;
    }
    if (diff < p->unk36) {
        return 0;
    }
    if (p->unk28 & 8) {
        if (p->unk20 >= 5) {
            return 0;
        }
        if (p->unk20 == 0 && D_80086178->unk34 > 0) {
            return 0;
        }
    }
    if (D_8006B7AA == 17) {
        return 0;
    }
    if (D_80086178->unk34 > 0) {
        if (p->unk28 & 8) {
            return 0;
        }
        if (func_80031A1C(100) >= 80) {
            return 0;
        }
        if (!(D_80080C10 & 0x40000)) {
            D_80087AB0.type = 31;
            D_80087AB0.player = p;
            D_80087AB0.x = p->pos->x >> 16;
            D_80087AB0.y = p->pos->y >> 16;
            D_80080C10 |= 0x40000;
            func_800C5F80();
            func_800C7590(b->player);
            func_800C78A4();
            return 1;
        }
    } else if (!(D_80080C10 & 0x40000)) {
        if (p->pos->unk24 != 0) {
            range1 = 28;
            range2 = 90;
        } else {
            range1 = 24;
            range2 = 120;
        }
        goto skip;
    }
    range1 = 1000;
    range2 = 500;
skip:
    if (D_8008A3DC != 0) {
        range1 = 6;
    }
    count = 0;
    if (!(p->unk28 & 8)) {
        if (D_8008A5B2 != 2) {
            if (!(D_80080C10 & 0x40000)) {
                range1 = 410 - D_8008A71E * 2;
                range2 = D_8008A71E + 28;
            } else {
                range1 = 1200;
                range2 = 500;
            }
        }
    }
    count = 0;
    if (p->unk28 & 8) {
        for (i = 0; i < 11; i++) {
            pos = D_80085040[D_800886E0][i]->pos;
            dx = pos->x - p->pos->x;
            if (dx < 0) {
                dx = -dx;
            }
            dy = pos->y - p->pos->y;
            if (dy < 0) {
                dy = -dy;
            }
            if (dx < dy) {
                dist = dy + dx / 2;
            } else {
                dist = dx + dy / 2;
            }
            count += dist < 0x380000;
        }
        range1 += count * 8;
    }
    if (D_800878D2 >= 16) {
        for (i = 0; i < D_8008A5B4; i++) {
            if (func_80031A1C(range1) <= (p->unkF >> 4) + 8) {
                D_80084F6E = 3;
                func_800C872C(p);
                return 0;
            }
            if ((s16)func_80031A1C(range2) - 8 < (s16)p->unkF / 16) {
                if (!(D_80080C10 & 0x40000)) {
                    D_80080C10 |= 0x40000;
                    func_800C7590(p);
                    func_800C78A4();
                    if (!(p->unk28 & 8)) {
                        D_80087AB0.type = 31;
                        D_80087AB0.player = p;
                        D_80087AB0.x = p->pos->x >> 16;
                        D_80087AB0.y = p->pos->y >> 16;
                        func_800C5F80();
                    }
                    return 1;
                }
            }
        }
    }
    return 0;
}
