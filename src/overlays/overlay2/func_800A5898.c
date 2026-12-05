#include "types.h"

typedef struct {
    u8 v[9];
} Bytes9;

typedef struct {
    u8 v[4];
} Bytes4;

typedef struct {
    s16 x;
    s16 y;
} Pair;

typedef struct {
    u8 names[8][11];
    s16 a[8];
    s16 b[8];
    s16 c[8];
    s16 owner[8];
    Pair e[8];
    Pair f[8];
    s16 g[8][8];
    s16 h[8][8];
    s16 k[8][8];
    s16 m[8][8];
    s16 n[8][8];
} TeamEdit;

typedef struct {
    u8 pad[0x20];
    s32 color;
} Sprite;

typedef struct {
    u8 pad[0xC];
    s8 unkC;
} Obj;

typedef struct {
    u16 unk0;
    u16 unk2;
} Entry4;

typedef struct {
    u8 pad0[0x3C];
    s32 unk3C;
    u8 pad40[0x20];
    Sprite **unk60;
    Sprite **unk64;
    s32 unk68;
    u8 pad6C[8];
    char *p[4][10];
} Screen;

extern s32 D_80071310;
extern TeamEdit D_80088118;
extern s32 D_80089490[];
extern s16 D_800895D2;
extern Bytes9 D_8008BAEC;
extern Bytes9 D_8008BAF8;
extern Bytes4 D_8008BB04;
extern Entry4 D_800BF28C[];
extern u8 D_800C03F8[];
extern u8 D_800C131C[];
extern s32 D_800C5CC8[];

void func_800167FC(s16, char *);
s8 func_80016B70(s16, u8);
void func_80017000(s32, u8, u8);
Obj *func_8001B02C(u16);
void func_8001EC20(s32, s32);
s32 func_8002E628(const u8 *, const u8 *);
s32 func_80030B54(s16);
s32 func_8004DF94(u8 *);
void func_80092B98(void);
u16 func_800A67F4(void);
s16 func_800A78F0(s32, s16, u8 *, s32, Sprite *, s16, Obj *, s32, s32);
void func_800D6424(s32, s32, s32, s32);
void func_800D67EC(u8 *, s32);
void func_800DD4B8(void);
void func_800DD514(s32);
void func_800DF6EC(void);
void func_800DF72C(void);

void func_800A5898(Screen *arg0, s32 arg1, s16 arg2) {
    u8 used[8];
    char bufA[8][5];
    char bufB[8][5];
    char bufC[8][5];
    Obj *objs[8];
    s16 slot[8];
    s16 state[8];
    s16 lens[9];
    Bytes9 colors;
    Bytes9 colors2;
    Bytes4 pads;
    Screen *scr;
    u16 count;
    u16 i;
    u16 j;
    u16 pid;
    s32 btn;
    s32 sp13C;
    Sprite **sp144;
    Sprite **sp14C;
    s8 s;
    char *(*tbl)[10];
    s16 done;

    done = 0;
    colors = D_8008BAEC;
    colors2 = D_8008BAF8;
    pads = D_8008BB04;
    scr = arg0;
    switch (arg2) {
    case 8:
        break;
    case 25:
        if (*(s16 *)((u8 *)arg0 + 0x6A) == 2) {
            func_800DD4B8();
        } else {
            func_800DD514(0);
        }
        break;
    case 13:
        sp13C = scr->unk3C;
        sp144 = scr->unk60;
        sp14C = scr->unk64;
        count = func_800A67F4();
        tbl = scr->p;
        if (count != 0) {
            for (i = 0; i < 8; i++) {
                used[i] = 0;
            }
            for (i = 0; i < 8; i++) {
                tbl[0][i + 1] = (char *)D_80088118.names[i];
                func_800167FC(D_80088118.a[i], bufA[i]);
                tbl[1][i + 1] = bufA[i];
                func_800167FC(D_80088118.b[i], bufB[i]);
                tbl[2][i + 1] = bufB[i];
                func_800167FC(D_80088118.c[i], bufC[i]);
                tbl[3][i + 1] = bufC[i];
                j = 0;
                while (D_80088118.names[i][j] != 0) {
                    j++;
                }
                if (j != 0) {
                    j--;
                }
                lens[i + 1] = j;
                if (func_8002E628(D_800C03F8, D_80088118.names[i]) == 0) {
                    D_80071310 = 1;
                }
            }
            for (i = 0; i < 8; i++) {
                objs[i] = func_8001B02C((&D_800BF28C[i])->unk2);
                objs[i]->unkC = func_80016B70(D_800895D2, D_80088118.names[i][0]);
            }
            for (i = 0; i < 8; i++) {
                slot[i] = 0;
                state[i] = 0;
            }
            while (done == 0) {
                func_80092B98();
                for (i = 0; i < count; i++) {
                    pid = D_80089490[i];
                    btn = func_80030B54(pid) & 0xFF3F;
                    if (state[pid] == 1 && slot[pid] != 0) {
                        lens[slot[pid]] = func_800A78F0(btn, lens[slot[pid]],
                                                        D_80088118.names[slot[pid] - 1], sp13C,
                                                        sp14C[pid], slot[pid] - 1, objs[pid], 0x7A, 1);
                    }
                    if ((btn & 0x800) && state[pid] == 0) {
                        func_800DF6EC();
                        s = slot[pid];
                    retry1:
                        if (s != 0) {
                            s--;
                        } else {
                            s = 8;
                        }
                        if (s != 0) {
                            for (j = 0; j < count; j++) {
                                if (slot[D_80089490[j]] == s) {
                                    goto retry1;
                                }
                            }
                            slot[pid] = s;
                            sp144[pid]->color = colors.v[s];
                            func_80017000(D_800C5CC8[pid], pads.v[pid], colors2.v[s]);
                        } else {
                            slot[pid] = 0;
                            sp144[pid]->color = colors.v[0];
                            func_80017000(D_800C5CC8[pid], pads.v[pid], colors2.v[0]);
                        }
                    }
                    if ((btn & 0x400) && state[pid] == 0) {
                        func_800DF6EC();
                        s = slot[pid];
                    retry2:
                        s = (s + 1) % 9;
                        for (j = 0; j < count; j++) {
                            if (slot[D_80089490[j]] == s && s != 0) {
                                goto retry2;
                            }
                        }
                        slot[pid] = s;
                        sp144[pid]->color = colors.v[s];
                        func_80017000(D_800C5CC8[pid], pads.v[pid], colors2.v[s]);
                    }
                    if ((btn & 0x4000) && state[pid] == 0) {
                        func_800DF72C();
                        done = 2;
                    }
                    if ((btn & 0xC000) && state[pid] == 1) {
                        func_800DF72C();
                        if (btn & 0x8000) {
                            state[pid] = 2;
                            used[slot[pid]] = 1;
                        } else {
                            state[pid] = 0;
                            used[slot[pid]] = 0;
                        }
                        sp14C[pid]->color = 0xFA;
                        j = func_8004DF94(D_80088118.names[slot[pid] - 1]) - 1;
                        while (D_80088118.names[slot[pid] - 1][j] == ' ') {
                            if (j == 0) {
                                break;
                            }
                            D_80088118.names[slot[pid] - 1][j] = 0;
                            j--;
                        }
                        done = 1;
                        for (j = 0; j < count; j++) {
                            if (state[D_80089490[j]] != 2) {
                                done = 0;
                            }
                        }
                    }
                    if ((btn & 0x8000) && state[pid] == 0 && slot[pid] != 0) {
                        func_800DF72C();
                        state[pid] = 1;
                        sp14C[pid]->color = colors.v[slot[pid]] + 0x14;
                        lens[slot[pid]] = 0;
                    }
                    if ((btn & 0x9000) && slot[pid] == 0 && state[pid] == 0) {
                        state[pid] = 2;
                        func_800DF72C();
                        done = 1;
                        for (j = 0; j < count; j++) {
                            if (state[D_80089490[j]] != 2) {
                                done = 0;
                            }
                        }
                    }
                    if ((btn & 0x4000) && slot[pid] == 0 && state[pid] == 2) {
                        func_800DF72C();
                        state[pid] = 0;
                    }
                    if ((btn & 4) && slot[pid] != 0 && state[pid] == 1) {
                        func_800DF72C();
                        D_80088118.names[slot[pid] - 1][0] = ' ';
                        D_80088118.names[slot[pid] - 1][1] = 0;
                        D_80088118.a[slot[pid] - 1] = 0;
                        D_80088118.b[slot[pid] - 1] = 0;
                        D_80088118.c[slot[pid] - 1] = 0;
                        D_80088118.e[slot[pid] - 1].x = 0;
                        D_80088118.e[slot[pid] - 1].y = 0;
                        D_80088118.f[slot[pid] - 1].x = 0;
                        D_80088118.f[slot[pid] - 1].y = 0;
                        for (j = 0; j < 8; j++) {
                            D_80088118.g[slot[pid] - 1][j] = 0;
                            D_80088118.h[slot[pid] - 1][j] = 0;
                            D_80088118.k[slot[pid] - 1][j] = 0;
                            D_80088118.m[slot[pid] - 1][j] = 0;
                            D_80088118.n[slot[pid] - 1][j] = 0;
                        }
                        lens[slot[pid]] = 0;
                        func_800167FC(D_80088118.a[slot[pid] - 1], bufA[slot[pid] - 1]);
                        func_800167FC(D_80088118.b[slot[pid] - 1], bufB[slot[pid] - 1]);
                        func_800167FC(D_80088118.c[slot[pid] - 1], bufC[slot[pid] - 1]);
                        func_8001EC20(sp13C, slot[pid]);
                        func_8001EC20(sp13C, slot[pid] + 10);
                        func_8001EC20(sp13C, slot[pid] + 20);
                        func_8001EC20(sp13C, slot[pid] + 30);
                        state[pid] = 0;
                        sp14C[pid]->color = 0xFA;
                    }
                    if (btn & 2) {
                        func_800D67EC(D_800C131C, 0);
                    }
                }
            }
            for (i = 0; i < 8; i++) {
                D_80088118.owner[i] = -1;
            }
            if (done == 1) {
                for (i = 0; D_80089490[i] != -1; i++) {
                    if (state[D_80089490[i]] == 2 && slot[D_80089490[i]] != 0) {
                        D_80088118.owner[slot[D_80089490[i]] - 1] = D_80089490[i];
                    }
                }
            }
        }
        scr->unk68 = (s16)done;
        func_800D6424(sp13C, 0x14A, 2, 10);
        for (i = 0; i < count; i++) {
            func_800D6424((s32)sp144[D_80089490[i]], 0x14A, 0, 10);
        }
        break;
    }
}
