typedef struct {
    char unk0[0x20B4];
    unsigned short score;
    char unk20B6[0x214C - 0x20B6];
} TeamData;

typedef struct {
    void *ptr;
    int unk4[3];
    short unk10;
    short pad12;
    int unk14;
} Msg;

typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    unsigned short unk10;
} Obj;

extern void func_800AE924();
extern void func_8003F6AC();
extern void func_800AD77C();
extern void func_80029494();
extern void func_80029858();
extern void func_800418F8();
extern void func_800293CC();
extern void func_800299B8();
extern void func_80029AD0();
extern void func_80090B14();
extern void func_8009BD04();
extern void func_8009E958();
extern void func_8009C9E8();
extern void func_8009C900();
extern short func_8002098C();
extern short func_8002099C();
extern Obj *func_800209AC();
extern void func_80028144();
extern void func_8002B454();
extern void func_80025B10();
extern void func_800C5F70();
extern void func_80092FDC();

extern short D_8006B7AA;
extern short D_8006B7AC;
extern char D_8006DEC0[];
extern char D_8006DECC[];
extern char D_8006DEE4[];
extern char D_8006E268[];
extern unsigned char D_800718F8;
extern int D_80080C10;
extern TeamData D_80080CE0[];
extern unsigned short D_80082D94;
extern unsigned short D_80084EE0;
extern int D_80084F30[2];
extern short D_800857C0;
extern short D_800857C4;
extern short D_800876DC;
extern int D_8008793C;
extern short D_80087AAC;
extern short D_80087AF0;
extern short D_80088074;
typedef struct {
    char unk0[0x18];
    short unk18; /* 0x800880B0 */
    short pad1A;
    int unk1C;   /* 0x800880B4 */
    int unk20;   /* 0x800880B8 */
    char unk24[0x8];
    unsigned short unk2C; /* 0x800880C4 */
    short unk2E;          /* 0x800880C6 */
} PlayState;
extern PlayState D_80088098;
extern short D_800886E0;
extern short D_80088AE4;
extern char D_80088AF6;
extern short D_80089320;
extern char D_8008B060;
extern char D_8008B061;
extern unsigned char D_8008B062;
extern unsigned char D_8008B063;
extern short D_8008B064;
extern short D_8008B066;
extern char D_8008B068;
extern char D_8008B069;
extern char D_8008B06A;
extern char D_8008B06B;
extern char D_800AD074[];
extern char D_800AD0B8[];
extern char D_800AEDC8[];

void func_8009E0CC(void) {
    Msg msg;
    Msg msg2;
    Msg msg3;
    short prev;
    int oldY;
    int f;
    Obj *obj;
    unsigned short flags;

    msg.ptr = D_800AEDC8;
    msg.unk10 = 0xAF;
    func_800AE924(&msg);
    func_8003F6AC();
    func_800AD77C(0);
    oldY = D_80084F30[1];
    D_80084F30[0] = D_80088098.unk1C;
    D_80084F30[1] = D_80088098.unk20;
    prev = D_80089320;
    D_80089320 = D_80088098.unk2E;
    if (D_80089320 != -1) {
        D_80080C10 &= ~0x10000000;
    }
    if (D_80088098.unk1C > 0x380000) {
        D_80084F30[0] = 0x380000;
    }
    if (D_80084F30[0] < -0x380000) {
        D_80084F30[0] = -0x380000;
    }
    if (prev > 0) {
        func_80029494(oldY);
        func_80029858();
    }
    if (D_80088098.unk18 != 0) {
        if (D_80088098.unk18 > 0) {
            if (D_80088098.unk18 == 6) {
                func_800418F8();
            }
            D_80080CE0[D_80088AE4].score += D_80088098.unk18;
            if (D_80080CE0[D_80088AE4].score >= 0x100) {
                D_80080CE0[D_80088AE4].score = 0xFF;
            }
        } else {
            D_80080CE0[D_800886E0].score -= D_80088098.unk18;
            if (D_80080CE0[D_800886E0].score >= 0x100) {
                D_80080CE0[D_800886E0].score = 0xFF;
            }
        }
        if (D_80088098.unk18 == -2) {
            func_800293CC();
            D_8008B060 = 8;
            D_8008B062 = 0xFF;
            D_8008B063 = 0xFF;
            D_8008B061 = 0;
            D_8008B066 = 0;
            D_8008B068 = 0;
            D_8008B069 = 0;
            D_8008B064 = D_80087AAC | (D_800876DC << 13);
            D_8008B06A = D_80082D94;
            D_8008B06B = D_80084EE0;
            func_800299B8();
        }
        if (D_800876DC == 4 && D_80087AAC == 0 && D_80089320 == 0) {
            if (D_80080CE0[D_80088AE4].score > D_80080CE0[D_800886E0].score) {
                if (D_80088098.unk18 != -2) {
                    func_80029AD0();
                    msg2.ptr = D_800AD074;
                    msg2.unk10 = 0;
                    func_800AE924(&msg2);
                }
                msg2.ptr = D_800AD0B8;
                msg2.unk10 = 0xF;
                func_800AE924(&msg2);
                D_800876DC = 6;
                D_80088098.unk2C &= ~0x10;
            }
        }
        if (D_800876DC == 5) {
            if (D_80088098.unk18 != -2) {
                func_80029AD0();
                msg3.ptr = D_800AD074;
                msg3.unk10 = 0;
                func_800AE924(&msg3);
            }
            msg3.ptr = D_800AD0B8;
            msg3.unk10 = 0xF;
            func_800AE924(&msg3);
            D_800876DC = 6;
            D_80088098.unk2C &= ~0x10;
        }
    }
    flags = D_80088098.unk2C;
    if (flags & 0x10) {
        D_80089320 = -1;
        D_80088098.unk2C = flags | 4;
        if (D_80088098.unk18 == -2) {
            D_80088AF6 = 0;
        }
        func_80090B14();
        func_8009BD04(3);
        if (D_80088098.unk18 == -2) {
            D_8006B7AC = 0xB7;
            D_80084F30[1] = 0xFE200000;
            D_80080C10 |= 0x10000000;
        }
    }
    if ((D_80088098.unk2C & 6) != 6) {
        if (D_80088098.unk2C & 2) {
            func_8009E958();
            func_8009C9E8();
            func_8009C900(0x19, 2);
            if (func_8002098C() != 0 && func_8002099C() == 0) {
                obj = func_800209AC();
                obj->unk10 ^= 1;
                obj->unk8 = -obj->unk8;
                obj->unkC = -obj->unkC;
            }
            D_80080C10 &= ~0x800000;
        }
        if (D_80088098.unk2C & 4) {
            func_8009E958();
            func_8009BD04(3);
            func_8009C9E8();
            func_8009C900(0x19, 2);
            if (func_8002098C() != 0 && func_8002099C() == 0) {
                obj = func_800209AC();
                obj->unk10 ^= 1;
                obj->unk8 = -obj->unk8;
                obj->unkC = -obj->unkC;
            }
            D_80080C10 |= 1;
            D_80088098.unk2C |= 8;
        }
    }
    f = D_80080C10;
    if (f & 1 & (prev > 0)) {
        if (D_80088098.unk18 == 0) {
            func_80028144();
        }
    }
    if (prev == -1 && D_80088098.unk18 == 0) {
        func_80028144();
    }
    if (!(D_80088098.unk2C & 6) && (D_80080C10 & 0x800000) && D_80088098.unk18 == 0) {
        func_800293CC();
    }
    if (D_80087AF0 != -1) {
        func_800AD77C(D_8006DECC);
    }
    flags = D_80088098.unk2C;
    if ((flags & 8) && D_80089320 > 0) {
        D_80089320 = 1;
        D_8008793C = D_80084F30[1] + 0xA00000;
        if (D_8008793C > 0x3200000) {
            D_8008793C = 0x3200000;
        }
        if (prev > 0 && (!(D_80080C10 & 1) || (flags & 2))) {
            func_800AD77C(D_8006E268);
        }
    }
    switch (D_80088098.unk18) {
    case 6:
        func_800AD77C(D_8006DEC0);
        break;
    case -2:
        func_800AD77C(D_8006DEE4);
        break;
    }
    if (D_800718F8 == 1) {
        func_8002B454();
    }
    func_80025B10();
    func_800C5F70();
    if (D_800857C4 == D_800886E0 && (D_80080C10 & 1)) {
        D_800857C0 = 0;
    }
    {
        int mask = ~0x800009;
        f = D_80080C10;
        f &= mask;
        D_80080C10 = f;
    }
    if (D_80089320 == 0) {
        D_8008793C = 0x3200000;
        D_8006B7AA = -1;
    }
    D_80088074 = 0;
    func_80092FDC(D_80089320);
}
