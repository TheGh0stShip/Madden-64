typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef int s32;

typedef struct {
    char pad0[0x1C];
    s32 unk1C;
    s32 unk20;
} Unk24;

typedef struct {
    char pad0[0x10];
    s32 unk10;
    s32 unk14;
    char pad18[0xC];
    Unk24 *unk24;
} Player;

typedef struct {
    char pad0[0x14];
    s32 flags;
    char pad18[4];
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    char pad28[0x14];
    s16 unk3C;
} Obj;

typedef struct {
    char pad0[0xD];
    u8 unkD;
    u8 unkE;
    char padF[0x28 - 0xF];
} RosterRec;

typedef struct {
    char pad0[0x8A];
    RosterRec recs[70];
    char padB7A[6];
    s16 order[(0x214C - 0xB80) / 2];
} TeamData;

extern void func_800167FC(s32, void *);
extern void func_80097D28(Obj *, void *, s32);
extern void func_80098158(Obj *, Unk24 *);
extern void *D_8006D560[];
extern TeamData D_80080CE0[];
extern Player *D_80085040[][22];
extern Obj *D_80085D48[];
extern s8 D_80085E50[];
extern Obj *D_80086C40[];
extern s16 D_80087AC2;
extern Player *D_8008846C[];
extern s16 D_80088AE4;

void func_800BCFBC(void) {
    char buf[8];
    Obj *obj;
    Player *p;
    s16 i;
    s16 j;
    s16 idx;
    s16 team;
    s16 found;

    for (i = 0; i < 9; i++) {
        obj = D_80086C40[i];
        obj->flags &= ~1;
        if (D_80085E50[i] != -1) {
            idx = D_80085E50[i];
            team = 0;
            if (idx >= 11) {
                idx -= 11;
                team = 1;
            }
            obj->unk1C = D_80085040[team][idx]->unk24->unk1C;
            obj->unk20 = D_80085040[team][idx]->unk24->unk20;
            obj->unk24 = 0;
            obj->flags |= 1;
        }
    }

    for (i = 0; i < 9; i++) {
        obj = D_80085D48[i];
        obj->flags &= ~1;
        if (D_80085E50[i] != -1) {
            team = 0;
            idx = D_80085E50[i];
            if (idx >= 11) {
                idx -= 11;
                team = 1;
            }
            obj->flags |= 1;
            if ((u8)obj->unk3C != (u8)D_80085E50[i]) {
                func_80098158(obj, D_80085040[team][idx]->unk24);
                switch (D_80087AC2) {
                    case 0:
                        func_80097D28(obj, &D_80080CE0[team].recs[D_80080CE0[team].order[idx]], 0);
                        break;
                    case 1:
                        func_800167FC(D_80080CE0[team].recs[D_80080CE0[team].order[idx]].unkD, buf);
                        func_80097D28(obj, buf, 0);
                        break;
                    case 3:
                        func_80097D28(obj, D_8006D560[D_80080CE0[team].recs[D_80080CE0[team].order[idx]].unkE & 0x3F], 0);
                        break;
                    default:
                        obj->flags &= ~1;
                        break;
                }
                obj->unk3C = D_80085E50[i];
            }
        }
    }

    team = D_80088AE4 ? 11 : 0;
    for (; i < 14; i++) {
        obj = D_80085D48[i];
        obj->flags &= ~1;
        p = D_8008846C[i];
        if (p->unk14 & 1) {
            found = 0;
            idx = team + p->unk10;
            for (j = 0; j < 9; j++) {
                if (idx == D_80085E50[j]) {
                    found = 1;
                }
            }
            if (!found) {
                obj->flags |= 1;
                if ((u8)obj->unk3C != (u8)idx) {
                    func_80098158(obj, D_80085040[D_80088AE4][D_8008846C[i]->unk10]->unk24);
                    switch (D_80087AC2) {
                        case 0:
                            func_80097D28(obj, &D_80080CE0[D_80088AE4].recs[D_80080CE0[D_80088AE4].order[D_8008846C[i]->unk10]], 0);
                            break;
                        case 1:
                            func_800167FC(D_80080CE0[D_80088AE4].recs[D_80080CE0[D_80088AE4].order[D_8008846C[i]->unk10]].unkD, buf);
                            func_80097D28(obj, buf, 0);
                            break;
                        case 3:
                            func_80097D28(obj, D_8006D560[D_80080CE0[D_80088AE4].recs[D_80080CE0[D_80088AE4].order[D_8008846C[i]->unk10]].unkE & 0x3F], 0);
                            break;
                        default:
                            obj->flags &= ~1;
                            break;
                    }
                    obj->unk3C = idx;
                }
            }
        }
    }
}
