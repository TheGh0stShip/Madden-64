typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned int u32;

typedef struct Player {
    char pad0[0x24];
    int unk24;
} Player;

typedef struct Obj {
    char pad0[0x10];
    int unk10;
    int flags;
} Obj;

typedef struct Team {
    u8 pad0[2];
    u8 ratings[202][3];
    s16 depth[3958];
} Team;

extern s16 D_80085024;
extern Obj *D_80088490[];
extern s8 D_800879A4[];
extern s8 D_80087FE4[];
extern u32 D_80080C10;
extern s16 D_80086CF2;
extern u8 D_80074808;
extern void *D_8008775C;
extern void *D_800726F8[];
extern int D_800869C8;
extern s16 D_80088AE4;
extern Player *D_80085040[][22];
extern Team D_80081600[];
extern u8 D_8008A3FE;

extern void func_800BCB04(Obj *);
extern void *func_8000D740(void *, int, int);
extern void func_800980FC(void *, int);
extern void func_80098164(void *, void *);
extern void func_80098158(void *, int);
extern int func_80098088(int);
extern void func_80097D28(void *, int, int);

void func_800BC5C8(void) {
    s16 i;
    u32 v;
    Obj **p;
    void *t;

    for (i = 0; i < D_80085024; i++) {
        D_80088490[i]->unk10 = D_800879A4[i];
        p = &D_80088490[i];
        if (D_80087FE4[i] != 0 || (D_80080C10 & 0x800)) {
            (*p)->flags |= 1;
            func_800BCB04(*p);
        }
        if (D_80086CF2 == 6 && D_80074808 == 1) {
            t = func_8000D740(D_8008775C, 5, 0);
            D_800726F8[i] = t;
            if (i == 0) {
                func_800980FC(D_800726F8[0], D_800869C8 + 0x20);
            } else {
                func_80098164(D_800726F8[0], t);
            }
            func_80098158(D_800726F8[i], D_80085040[D_80088AE4][D_800879A4[i]]->unk24);
            v = 100 - D_80081600[D_80088AE4].ratings[D_80081600[D_80088AE4].depth[D_800879A4[i]]][0];
            if (v < 50) {
                v = 50;
            }
            func_80097D28(D_800726F8[i], func_80098088(v / 5 - 10), 6);
            D_8008A3FE = 1;
        }
    }
    if (D_80086CF2 == 6 && D_80074808 == 1) {
        if (D_800726F8[0] != 0) {
            t = func_8000D740(D_8008775C, 5, 0);
            D_800726F8[5] = t;
            func_80098164(D_800726F8[0], t);
            func_80098158(D_800726F8[5], D_80085040[D_80088AE4][0]->unk24);
            v = 100 - D_80081600[D_80088AE4].ratings[D_80081600[D_80088AE4].depth[0]][0];
            if (v < 50) {
                v = 50;
            }
            func_80097D28(D_800726F8[5], func_80098088(v / 5 - 10), 6);
        }
    }
    D_80080C10 |= 0x10;
}
