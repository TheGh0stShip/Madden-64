typedef struct {
    char pad0[0x1C];
    int x;
    int y;
} Pos;

typedef struct {
    char pad0[0x24];
    Pos *pos;
} Player;

typedef struct {
    Player *players[11];
    char pad2C[0x58 - 0x2C];
} Team;

typedef struct {
    char pad0[0x28];
    unsigned short flags;
} Unk8008B330;

extern short func_8003CBC8(void);
extern void func_8004192C(int);
extern void func_80041BDC(int, int);
extern void func_8009BD04(int);
extern void func_8009CA5C(int, int);
extern void func_800C5F80(void);
extern int D_80080C10;
extern Player *D_80085040[][22];
extern Pos *D_80086178;
typedef struct {
    char unk0;
    short unk2;
    short unk4;
} Unk80087AB0;

extern Unk80087AB0 D_80087AB0;
extern short D_800886E0;
extern Player *D_80088714;
extern short D_80088AE4;
extern int D_8008A058;
extern Unk8008B330 *D_8008B330;

#define ABS(x) ((x) < 0 ? -(x) : (x))

void func_8009CCD4(void) {
    unsigned int dist;
    int i;
    int ok;

    D_80087AB0.unk0 = 0x17;
    D_80087AB0.unk2 = D_80086178->x >> 16;
    D_80087AB0.unk4 = D_80086178->y >> 16;
    func_800C5F80();
    if (func_8003CBC8() == 0 && D_80088AE4 == 0) {
        func_8004192C(3);
    }
    func_8009BD04(3);
    func_8009CA5C(0x2D, 0xD2);
    if ((D_80080C10 & 0x800000) || (D_80080C10 & 1)) {
        return;
    }
    if (D_80086178->x < -0x1C00000 || D_80086178->x > 0x1C00000) {
        if (!(D_80080C10 & 0x40000) && D_8008A058 == 0) {
            func_80041BDC(0x11, 0x19);
        }
    } else if (D_80080C10 & 0x40000) {
        if (D_8008B330 != 0 && D_8008A058 == 0 && D_80088714 != 0) {
            if (D_8008B330->flags & 8) {
                int d[3];
                int ax;
                int ay;
                ok = 1;
                for (i = 0; i < 11; i++) {
                    d[0] = D_80085040[D_800886E0][i]->pos->x - D_80088714->pos->x;
                    d[1] = D_80085040[D_800886E0][i]->pos->y - D_80088714->pos->y;
                    ax = ABS(d[0]);
                    ay = ABS(d[1]);
                    if (ax < ay) {
                        dist = ay + ax / 2;
                    } else {
                        dist = ax + ay / 2;
                    }
                    if (dist <= 0x300000) {
                        ok = 0;
                        break;
                    }
                }
                if (ok == 1) {
                    func_80041BDC(0x12, 0x1E);
                }
            } else {
                func_80041BDC(0x10, 0x1E);
            }
        }
    } else if (D_80088714 != 0 && D_8008A058 == 0) {
        int d[3];
        int ax;
        int ay;
        d[0] = D_80086178->x - D_80088714->pos->x;
        d[1] = D_80086178->y - D_80088714->pos->y;
        ax = ABS(d[0]);
        ay = ABS(d[1]);
        if (ax < ay) {
            dist = ay + ax / 2;
        } else {
            dist = ax + ay / 2;
        }
        if (dist > 0x4FFFFF) {
            func_80041BDC(0xF, 0x1E);
        }
    }
}
