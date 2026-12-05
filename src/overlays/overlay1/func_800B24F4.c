typedef struct {
    int unk0;
    int unk4;
    char *unk8;
    char *unkC;
    int unk10;
} Unk8006B98C;

typedef struct {
    int unk0;
    int unk4;
} Unk8006B948;

typedef struct {
    char pad0[0xC];
    int unkC;
} Unk8006B968;

typedef struct {
    char pad0[0x1E];
    unsigned char unk1E;
    unsigned char unk1F;
} UnkPlay;

typedef struct {
    unsigned short unk0;
    short pad2;
    UnkPlay *unk4;
    char pad8[0x8];
    short unk10;
} UnkCtx;

typedef struct {
    char pad0[0x27];
    unsigned char unk27;
} UnkPlayer;

typedef struct {
    UnkPlayer players[70];
    char padAF0[0x20];
    short lineup[(0x214C - 0xB10) / 2];
} UnkTeam;

typedef struct {
    int unk0;
    char pad4[0x8];
} Unk80069ED8;

typedef struct {
    char pad0[0x20];
    int unk20;
} Unk20;

typedef struct {
    Unk20 *unk0;
    int unk4;
} Unk80086DEC;

typedef struct {
    char pad0[0x21];
    unsigned char unk21;
} Unk21;

typedef struct {
    char pad0[4];
    signed char unk4;
} Unk37108;

extern short D_8006B9C6;
extern short D_8006B9C8;
extern Unk8006B98C D_8006B98C;
extern Unk8006B948 D_8006B948;
extern Unk8006B968 D_8006B968;
extern int D_8006B9D4;
extern char D_8006BDBC[];
extern char D_8006BDC4[];
extern char D_8006E164[];
extern char D_80085A58[];
extern char D_80085A80[];
extern UnkTeam D_80080D50[];
extern int D_80080C10;
extern short D_80088AE4;
extern short D_800895D2;
extern Unk80069ED8 D_80069ED8[];
extern short D_80087768;
extern unsigned short D_8008777C;
extern short D_8008777E;
extern short D_80089320;
extern int D_8008793C;
extern short D_800880B0;
extern short D_80087AAC;
extern short D_800876DC;
extern unsigned short D_80082D94;
extern unsigned short D_80084EE0;
extern short D_8008A5B0;
extern char D_80000F10[];
extern unsigned short D_800880C4;
extern short D_800880C6;
extern unsigned short D_80088472;
extern unsigned short D_80085280;
extern unsigned short D_800857B2;
extern Unk21 *D_800880F0[];
extern short D_80088088;
extern short D_8008B370;
extern int D_80089478;
extern short D_800878D8;
extern short D_8008580C;
extern Unk80086DEC D_80086DEC[];

extern char D_8006DEF0[];
extern char D_8006DF48[];
extern char D_8006DF5C[];
extern char D_8006DF38[];
extern char D_8006DF40[];
extern char D_8006DF24[];
extern char D_8006DED8[];
extern char D_8006DF18[];
extern char D_8006DEF8[];
extern char D_8006D420[];
extern char D_8006BFEC[];
extern char D_8006BFD4[];
extern char D_8006DA8C[];
extern char D_8006DF00[];

extern void func_800AD404(void);
extern void func_800AD49C(void);
extern void func_800AEA9C(int);
extern UnkCtx *func_800209AC(void);
extern void func_800167FC(short, char *);
extern int func_800AD124(UnkPlay *);
extern void func_8003DDF8(char *, Unk8006B98C *, Unk8006B948 *, int, int);
extern void func_8002E65C(char *, char *);
extern void func_8002E688(char *, char *);
extern int func_8004DF94(char *);
extern void func_800AB2D0(char *, int);
extern int func_800B932C(int, int);
extern void func_800AB074(char *, short, short, short, short);
extern Unk37108 *func_80037108(char *, int);
extern unsigned short func_80031A1C(int);
extern void func_800363F4(int, int, int);
extern int func_800AE680(void);
extern void func_8001AEA8(Unk8006B968 *);
extern short func_800AACE8(int, Unk8006B98C *, int);
extern void func_800DD6EC(void);
extern int func_80030B54(short);

void func_800ADDD0(int arg0, unsigned short arg1, unsigned short arg2, unsigned short arg3, unsigned short arg4) {
    UnkCtx *ctx;
    UnkPlay *play;
    int flag;
    short done;
    short v;
    unsigned short bits;

    if (D_8006B9C6 != -1) {
        return;
    }
    func_800AD404();
    func_800AD49C();
    func_800AEA9C(1);
    ctx = func_800209AC();
    D_8006B98C.unk0 = 4;
    D_8006B98C.unk10 = 0;
    D_8006B98C.unk4 = 0;
    D_8006B98C.unk8 = D_80085A58;
    play = ctx->unk4;
    func_800167FC(D_80080D50[play->unk1E].players[D_80080D50[play->unk1E].lineup[play->unk1F]].unk27, D_80085A58);
    flag = D_80080C10 & 1;
    if ((ctx->unk4->unk1E == D_80088AE4) ? (flag ^ 1) != 0 : flag != 0) {
        D_8006B98C.unkC = D_8006BDBC;
    } else {
        D_8006B98C.unkC = D_8006BDC4;
    }
    D_8006B98C.unk10 = func_800AD124(ctx->unk4);
    func_8003DDF8(D_8006E164, &D_8006B98C, &D_8006B948, 500, D_800895D2);
    D_8006B98C.unk4 = D_80069ED8[ctx->unk0].unk0;
    D_8006B98C.unk10 = D_8006B948.unk4;
    D_8006B98C.unk8 = D_80085A58;
    if (D_80087768 == -2) {
        func_8002E65C(D_80085A58, D_8006DEF0);
    } else if (D_8008777C & 4) {
        func_8002E65C(D_80085A58, D_8006DF48);
    } else if (D_8008777E == 0) {
        func_8002E65C(D_80085A58, D_8006DF5C);
    } else if (D_8008777C & 2) {
        if (D_80089320 > 0) {
            func_8002E65C(D_80085A58, D_8006DF38);
            func_800AB2D0(D_80085A58 + func_8004DF94(D_80085A58), D_80089320);
            func_8002E688(D_80085A58, D_8006DF40);
        } else {
            func_8002E65C(D_80085A58, D_8006DF24);
        }
    } else {
        if (D_8008777C & 8) {
            v = ((short)arg2 + 160 < 800) ? 10 : -1;
        } else if (D_8008793C != 0x3200000) {
            v = func_800B932C((short)arg2, D_8008793C >> 16);
        } else {
            v = -1;
        }
        func_800AB074(D_80085A58, arg1, v, arg2, ctx->unk10);
    }
    D_8006B98C.unkC = D_80085A80;
    switch (D_800880B0) {
    case 6:
        func_8002E65C(D_80085A80, D_8006DED8);
        break;
    case 2:
        func_8002E65C(D_80085A80, D_8006DF18);
        break;
    case 1:
        func_8002E65C(D_80085A80, D_8006DEF8);
        break;
    case -2:
        func_8002E65C(D_80085A80, D_8006DEF0);
        break;
    case 3:
        func_8002E65C(D_80085A80, D_8006D420);
        break;
    default:
        done = 0;
        if (D_80087AAC == 0) {
            switch (D_800876DC) {
            case 2:
                func_8002E65C(D_80085A80, D_8006BFEC);
                done = 1;
                break;
            case 4:
            case 5:
                if (D_80082D94 == D_80084EE0) {
                    func_8002E65C(D_80085A80, D_8006BFD4);
                    if (D_800876DC == 5) {
                        if (D_8008A5B0 == 1) {
                            if (func_80037108(D_80000F10, 1)->unk4 < 17) {
                                func_8002E65C(D_80085A80, D_8006DA8C);
                            }
                        }
                        if (D_8008A5B0 == 2) {
                            func_8002E65C(D_80085A80, D_8006DA8C);
                        }
                    }
                } else {
                    func_8002E65C(D_80085A80, D_8006DA8C);
                }
                done = 1;
                break;
            }
        }
        if (done) {
            break;
        }
        bits = D_800880C4;
        if (bits & 4) {
            func_8002E65C(D_80085A80, D_8006DF48);
        } else if (D_800880C6 == -1 || (bits & 0x10) || D_80089320 == 0) {
            func_8002E65C(D_80085A80, D_8006DF00);
        } else {
            if (bits & 8) {
                v = ((short)arg4 + 160 < 800) ? 10 : -1;
            } else if (D_8008793C != 0x3200000) {
                v = func_800B932C((short)arg4, D_8008793C >> 16);
            } else {
                v = -1;
            }
            func_800AB074(D_80085A80, arg3, v, arg4, D_80088AE4);
        }
        break;
    }
    func_800363F4(D_80088472, func_80031A1C(2) + 8, D_8006B9D4);
    D_8006B968.unkC = func_800AE680();
    func_8001AEA8(&D_8006B968);
    D_8006B9C6 = func_800AACE8(0xA0, &D_8006B98C, 3);
    D_8006B9C8 = func_800AACE8(0xA8, 0, 2);
    func_800DD6EC();
    if (ctx->unk4->unk1E == D_80088AE4) {
        bits = D_80085280;
    } else {
        bits = D_800857B2;
    }
    if ((bits & 0xC0) == 0x40) {
        D_800880F0[(short)(bits & 0xFF3F)]->unk21 = 0;
    }
    D_80088088 = 30;
    D_8008B370 = 0;
    D_80089478 = func_80030B54(bits & 0xFF3F);
    D_800878D8 = 0;
    D_8008580C = 0;
    D_80086DEC[D_8006B9C8].unk0->unk20 = 0;
}
