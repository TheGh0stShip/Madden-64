#include "types.h"

typedef struct {
    char pad0[0x24];
    int unk24;
} Unk800BDD70;

typedef struct {
    short *unk0;
    char pad4[0x2148];
} Unk80082DB4;

extern u16 D_8008B672;
extern void *D_80085040[][22];
extern short D_80088AE4;
extern int D_80086178;
extern char D_80086CE8[];
extern int D_80080C10;
extern int D_80089490[];
extern short D_80089598[];
extern unsigned char D_8008951A;
extern unsigned char D_8008AFC6;
extern short D_800886E0;
extern short D_80089320;
extern Unk80082DB4 D_80082DB4[];

extern void func_800BFF60(void *);
extern void func_800A2E4C(void *, int);
extern void func_800BDD70(Unk800BDD70 *, s32);

/* The nested single-iteration wrappers preserve the target live ranges. */
void func_800BDB28(int arg0) {
    short i;
    int *p;
    int idx;
    Unk800BDD70 *s0;

    for (i = 0; i < D_8008B672 / 2; i++) {
        func_800BFF60(D_80085040[arg0][i]);
    }
    if (arg0 == D_80088AE4) {
        func_800A2E4C(D_80086CE8, D_80086178);
    }
    p = D_80089490;
    if (D_80080C10 & 0x100) {
        D_8008951A = 0;
    }
    while (*p != -1) {
        idx = D_80089598[*p];
        if (idx == arg0) {
            if (D_8008AFC6 && D_80089598[D_80089490[0]] != D_800886E0 &&
                D_80089320 != -1 && D_8008951A) {
                do {
                    do {
                        s0 = D_80085040[idx][D_8008951A];
                        func_800A2E4C(D_80086CE8, s0->unk24);
                    } while (0);
                } while (0);
            } else {
                do {
                    s0 = D_80085040[idx][*D_80082DB4[idx].unk0];
                } while (0);
            }
            func_800BDD70(s0, (s16)*p);
        }
        p++;
    }
}
