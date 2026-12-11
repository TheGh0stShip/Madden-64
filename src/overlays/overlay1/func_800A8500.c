#include "types.h"
#include "fixmul.h"

typedef struct Flagged {
    u8 pad0[0x14];
    s32 flags;
} Flagged;

typedef struct Model {
    u8 pad0[0x12];
    u16 unk12;
} Model;

typedef struct Actor {
    u8 pad0[0x8];
    Model *model;
    u8 pad0C[0x8];
    s32 flags;
    u8 pad18[0x3C];
    u16 unk54;
} Actor;

typedef struct Group {
    u8 pad0[0x1E];
    u8 team;
    u8 slot;
    u8 pad20[0x4];
    Actor *actor;
} Group;

typedef struct Obj {
    u8 pad0[0xA];
    s16 kind;
    Actor *actor;
    u8 pad10[0x4];
    s32 unk14;
    u8 pad18[0x4];
    s32 pos[3];
    u8 pad28[0x4];
    s32 cam[3];
    u8 pad38[0x14];
    s16 unk4C;
    s16 unk4E;
    s16 unk50;
    u8 pad52[0x2];
    s16 unk54;
    s16 unk56;
    s16 unk58;
    u8 pad5A[0x2];
    u16 unk5C;
    u16 unk5E;
    u8 pad60[0x14];
    s16 unk74;
    s16 unk76;
    s16 unk78;
    u8 pad7A[0x2];
    s16 unk7C;
    s16 unk7E;
    s16 unk80;
    u8 pad82[0x2];
    u16 unk84;
    u8 pad86[0x12];
    s32 unk98;
    s32 unk9C;
    s32 unkA0;
} Obj;

typedef struct Player {
    u8 pad0[0xD];
    u8 unkD;
    u8 unkE;
    u8 padF[0x19];
} Player;

typedef struct Team {
    Player players[70];
    u8 padAF0[0x6];
    s16 depth[1];
    u8 padAF8[0x214C - 0xAF8];
} Team;

typedef struct Layer {
    Flagged *node;
    s32 unk4;
} Layer;

typedef struct Scene {
    Player *player;
    s32 *value;
    s32 color;
} Scene;

extern void func_80016FF4(s32);
extern void func_80016FE4(s32);
extern s32 func_8000C8EC(s32);
extern void func_800A4484(Obj *);
extern void func_800A6A70(Obj *, s32, s32);
extern void func_800A2EB4(Obj *, s16 *);
extern void func_800A2E58(Obj *, s32 *);
extern void func_80044108(Actor *, s32, s32 *, s16 *, s32);
extern s32 func_8002E828(s16);
extern void func_800A5D6C(s32 *, s32 *, s32, s32, s32);
extern void func_8001EC20(Flagged *, s32);
extern void func_800167FC(u8, s32 *);

extern s16 D_8008B258;
extern Layer D_80086DEC[];
extern s32 D_8006B988;
extern s32 D_8007A088;
extern s32 D_8007A08C;
extern s32 D_8007A090[3];
extern s32 D_8007A0A0[3];
extern Actor *D_8006A9B4;
extern Group *D_800880F0[8];
extern Group *D_8008A058;
extern Actor *D_80086C88;
extern Actor *D_80086178;
extern Team D_80080D6A[];
extern Scene D_8006B8EC;
extern s32 D_8006D560[];

void func_800A8500(Obj *obj) {
    s32 pos[3];
    s16 rot[3];
    s16 ang[2];
    Group *group;
    Actor *actor;
    Player *player;
    u32 i;

    *(s32 *)((u8 *)D_80086DEC[D_8008B258].node + 0x14) &= ~1;
    func_80016FF4(D_8006B988);
    if (obj->kind != D_8007A088) {
        if (D_8007A088 == 6) {
            obj->cam[0] = D_8007A0A0[0];
            obj->cam[1] = D_8007A0A0[1];
            obj->cam[2] = D_8007A0A0[2];
        }
        D_8007A088 = obj->kind;
    }
    group = 0;
    if (D_8006A9B4 == 0) {
        for (i = 0; i < 8; i++) {
            if (D_800880F0[i] != 0) {
                group = D_800880F0[i];
                break;
            }
        }
        if (group == 0) {
            group = D_8008A058;
        }
        if (group != 0) {
            obj->actor = group->actor;
            actor = obj->actor;
        } else if (D_80086C88 != 0) {
            obj->actor = D_80086C88;
            actor = obj->actor;
        } else {
            obj->actor = D_80086178;
            actor = obj->actor;
        }
    } else {
        actor = D_8006A9B4;
    }
    obj->unk4C = 4;
    obj->unk4E = 4;
    obj->unk50 = 4;
    obj->unk54 = 7;
    obj->unk56 = 7;
    obj->unk58 = 7;
    obj->unk74 = 4;
    obj->unk76 = 4;
    obj->unk78 = 5;
    obj->unk7C = 5;
    obj->unk7E = 5;
    obj->unk80 = 6;
    if (actor == D_80086178) {
        rot[2] = 0;
        if (func_8000C8EC(obj->unk14) != 0) {
            rot[2] = 0x7FF;
        }
    } else {
        rot[2] = actor->model->unk12;
        if (func_8000C8EC(obj->unk14) != 0) {
            rot[2] += 0x7FF;
        }
    }
    if (D_8008A058 != 0 && actor == D_8008A058->actor) {
        func_80016FE4(D_8006B988);
    }
    rot[1] = 0;
    rot[0] = 0x400;
    obj->unk84 &= ~0x400;
    if (group == 0) {
        if (actor->unk54 != 7) {
            func_800A4484(obj);
            return;
        }
    } else if (actor->unk54 != 7) {
        return;
    }
    if (D_80086C88 != 0 && D_80086C88 != actor) {
        D_80086C88->flags |= 1;
    }
    D_80086C88 = actor;
    actor->flags &= ~1;
    obj->unk4C = 2;
    obj->unk4E = 2;
    obj->unk50 = 2;
    obj->unk54 = 3;
    obj->unk56 = 3;
    obj->unk58 = 3;
    if (group != 0) {
        D_80086DEC[D_8008B258].node->flags |= 1;
        player = D_80080D6A[group->team].players;
        if (&player[D_80080D6A[group->team].depth[group->slot]] != D_8006B8EC.player) {
            D_8006B8EC.player = &player[D_80080D6A[group->team].depth[group->slot]];
            func_8001EC20(D_80086DEC[D_8008B258].node, 1);
            D_8007A08C = 0;
            func_800167FC(D_80080D6A[group->team].players[D_80080D6A[group->team].depth[group->slot]].unkD, &D_8007A08C);
            D_8006B8EC.value = &D_8007A08C;
            func_8001EC20(D_80086DEC[D_8008B258].node, 2);
            D_8006B8EC.color = D_8006D560[D_80080D6A[group->team].players[D_80080D6A[group->team].depth[group->slot]].unkE & 0x3F];
            func_8001EC20(D_80086DEC[D_8008B258].node, 3);
        }
    }
    if (obj->kind == 6) {
        obj->unk78 = 2;
        obj->unk80 = 3;
        obj->cam[0] = obj->pos[0];
        obj->cam[1] = obj->pos[1];
        obj->cam[2] = obj->pos[2];
        rot[0] = obj->unk5C;
        rot[1] = obj->unk5E;
        if (func_8000C8EC(obj->unk14) != 0) {
            rot[2] = 0x7FF;
        } else {
            rot[2] = 0;
        }
        func_800A6A70(obj, 0x688, 0x11);
        if (obj->unk98 == 2) {
            obj->unk78 = 2;
            obj->unk80 = 2;
        }
        rot[2] += obj->unkA0;
        func_800A2EB4(obj, rot);
        D_80086DEC[D_8008B258].node->flags |= 1;
        return;
    }
    obj->unk84 |= 0x400;
    func_80044108(actor, 0, pos, ang, 0);
    ang[1] &= 0xFFF;
    if (ang[1] & 0x800) {
        ang[1] |= 0xF000;
    }
    if (ang[0] & 0x800) {
        ang[0] |= 0xF000;
    }
    rot[0] = 0x400 - (ang[1] >> 1);
    rot[1] = (ang[0] + 0x400) >> 4;
    obj->unk9C = 0;
    obj->unk98 = FIXMUL(func_8002E828(ang[1]), 0x100000);
    func_800A5D6C(&D_8007A0A0[0], &D_8007A090[0], pos[0], 2, 3);
    func_800A5D6C(&D_8007A0A0[1], &D_8007A090[1], pos[1], 2, 3);
    func_800A5D6C(&D_8007A0A0[2], &D_8007A090[2], pos[2], 2, 3);
    if (D_8007A0A0[2] < 0x100000) {
        D_8007A0A0[2] = 0x100000;
    }
    func_800A2E58(obj, D_8007A0A0);
    func_800A2EB4(obj, rot);
}
