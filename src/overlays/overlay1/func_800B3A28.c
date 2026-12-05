typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct {
    u8 a;
    u8 b;
    u8 c;
    u8 d;
} Slot;

typedef struct {
    Slot slots[18];
} TeamInfo; /* 0x48 */

typedef struct {
    u8 pad0[8];
    Slot slots[2][18];     /* 0x08 */
    u8 pad98[0x1C];
    s32 unkB4[2][2];       /* 0xB4 */
    u8 unkC4[2][2];        /* 0xC4 */
    u8 unkC8[2][2];        /* 0xC8 */
    u8 padCC[2];
    char names[12][0x46];  /* 0xCE */
    u8 pad416[2];
    s32 nameList[13];      /* 0x418 */
    s32 unk44C[16];        /* 0x44C */
} Game;

typedef struct {
    char name[0x28];
} Player;

typedef struct {
    u8 pad0;
    char name[0xD9];       /* 0x001 */
    Player players[206];   /* 0x0DA */
    u8 pad210A[0x32];
    s32 unk213C;
    s32 unk2140;
    u8 pad2144[8];
} Team; /* 0x214C */

typedef struct {
    s32 count;
    char *strs[10];
} StrArgs;

typedef struct {
    s32 count;
    char *strs[5];
} StrOut;

typedef struct {
    s32 a;
    s16 b;
    s16 c;
    s16 d;
    s32 e;
    s32 f;
    s32 g;
    s32 h;
    s32 i;
    s32 j;
} Req;

extern Game *D_8006EA74;
extern char func_80000404[];
extern char D_8006BFA0[];
extern Team D_80080C90[2];
extern s32 D_80087760;
extern s32 D_8008AFA8[2][2];

extern void func_800B0690(void);
extern void func_800B0870(void);
extern void func_8002E65C(char *, char *);
extern void func_8003DDF8(s32, StrArgs *, StrOut *, s32, s32);
extern void func_8003E23C(StrOut *);
extern u16 func_800356C4(char *, s32);
extern u16 func_80016FD4(void);
extern void func_80016FC4(u16);
extern void func_80016FE4(s32);
extern s32 func_8000D8DC(s32, Req *);
extern void func_80035A7C(u16);

void func_800AF304(void) {
    u8 order[2][2] = { { 4, 5 }, { 6, 7 } };
    StrArgs args;
    StrOut out;
    Req req;
    u32 i;
    u32 j;
    u32 k;
    u16 h;
    u16 prev;
    char *s;
    s32 id;
    u8 idx;
    u8 pc;
    u8 pd;

    func_800B0690();
    func_800B0870();
    D_8006EA74->nameList[0] = 12;
    for (i = 0; i < 12; i++) {
        func_8002E65C(D_8006EA74->names[i], D_8006BFA0);
        D_8006EA74->nameList[i + 1] = (s32)D_8006EA74->names[i];
    }

    args.count = 10;
    out.count = 4;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            id = D_8006EA74->unkB4[i][j];
            args.strs[0] = D_80080C90[i].name;
            idx = D_8006EA74->unkC4[i][j];
            pc = D_8006EA74->slots[i][idx].c;
            pd = D_8006EA74->slots[i][idx].d;
            args.strs[1] = D_80080C90[i].players[pc].name;
            args.strs[2] = D_80080C90[i].players[pd].name;
            idx = D_8006EA74->unkC8[i][j];
            pc = D_8006EA74->slots[i ^ 1][idx].c;
            pd = D_8006EA74->slots[i ^ 1][idx].d;
            args.strs[5] = D_80080C90[i ^ 1].players[pc].name;
            args.strs[6] = D_80080C90[i ^ 1].players[pd].name;
            args.strs[3] = D_80080C90[i].players[D_8006EA74->slots[i][17].c].name;
            args.strs[4] = D_80080C90[(i + 1) & 1].name;
            args.strs[7] = D_80080C90[(i + 1) & 1].players[D_8006EA74->slots[(i + 1) & 1][17].c].name;
            args.strs[8] = D_80080C90[i].players[D_8006EA74->slots[i][16].c].name;
            args.strs[9] = D_80080C90[(i + 1) & 1].players[D_8006EA74->slots[(i + 1) & 1][16].c].name;
            func_8003DDF8(id, &args, &out, 0xAA, 0);
            for (k = 0; k < 3; k++) {
                s = *(out.strs + k);
                if (s == 0) {
                    break;
                }
                func_8002E65C(D_8006EA74->names[i * 6 + j * 3 + k], s);
            }
            func_8003E23C(&out);
        }
    }

    D_8006EA74->unk44C[0] = 15;
    for (i = 0; i < 15; i++) {
        D_8006EA74->unk44C[i + 1] = 0;
    }

    h = func_800356C4(func_80000404, 0x720);
    prev = func_80016FD4();
    func_80016FC4(h);
    req.b = 2;
    req.e = 0x10;
    req.c = 0;
    req.d = 0;
    req.f = 0;
    req.a = 0x81;
    D_80087760 = func_8000D8DC(0, &req);
    func_80016FE4(D_80087760);
    func_80035A7C(h);
    func_80016FC4(prev);

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            D_8006EA74->unk44C[order[i][j]] = D_8008AFA8[i][j];
            if (D_8008AFA8[i][j] != 0) {
                func_80016FE4(D_8008AFA8[i][j]);
            }
        }
        if (D_8008AFA8[i][0] == 0 && D_8008AFA8[i][1] == 0) {
            D_8006EA74->unk44C[13 + i] = D_80080C90[i].unk2140;
        }
    }

    D_8006EA74->unk44C[8] = D_80087760;
    D_8006EA74->unk44C[9] = D_80087760;
    D_8006EA74->unk44C[11] = D_80087760;
    D_8006EA74->unk44C[12] = D_80087760;
    D_8006EA74->unk44C[2] = D_80080C90[0].unk213C;
    D_8006EA74->unk44C[3] = D_80080C90[1].unk213C;
}
