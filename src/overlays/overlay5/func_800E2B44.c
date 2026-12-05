#include "types.h"
#ifndef NULL
#define NULL 0
#endif

typedef struct { u8 b[26]; } Tbl26;
typedef struct { u8 b[256]; } Blk256;
typedef struct { u8 b[37]; } Blk37;

extern Tbl26 D_80002F2C;
extern char D_80002EE8[];
extern char D_80002EF0[];
extern char D_80002F48[];
extern char D_80002F50[];
extern char D_80002F58[];
extern char D_80002F60[];
extern char D_80002F68[];
extern char D_80002F70[];
extern u16 D_800C4AD0;
extern u16 D_800C4EE8;
extern u16 D_800C5098;

extern void func_8002E17C(void *dst, void *src, s32 size);
extern void func_8002E58C(void *dst, s32 val, s32 size);
extern u8 *func_800E2124(char *name, s32 arg1);
extern s32 func_800E24A0(void *data, s32 size);
extern void func_800E2AC4(u8 *buf, s16 bitpos, s32 nbits, s32 value);

typedef struct {
    u8 a[8][11];
    u16 b[8];
    u16 c[8];
    u16 d[8];
    u8 pad88[16];
    u16 e[8][2];
    u16 f[8][2];
    u16 g[8][8];
    u16 h[8][8];
    u16 k[8][8];
    u16 l[8][8];
    u16 m[8][8];
} BlkA;

typedef struct { u8 b[6]; } E6;
typedef struct { u8 b[9]; u8 pad; u16 h0; u16 h1; } E14;
typedef struct {
    E14 s[30];
    u8 t[37];
    u16 u[18];
    u16 v[18][5];
    u8 w[18];
    u16 x[18];
    u16 y[18][5];
    u8 z[18];
    u16 end;
} T6;
typedef struct {
    u16 a0;
    u16 a2;
    s8 a4;
    u8 a5;
    u8 x6[30];
    u8 p[17][15][2];
    u8 q[5][4][5];
    u8 r[15];
    T6 tail;
} D6;
typedef struct {
    u16 a0;
    u16 a2;
    s8 a4;
    u8 a5;
    u8 x6[30];
    u8 pad[0x1E];
    E6 g[22][15];
    T6 tail;
} S6;

#define B(p, o) (*(u8 *)((u8 *)(p) + (o)))
#define H(p, o) (*(u16 *)((u8 *)(p) + (o)))

s32 func_800E2B44(u8 *arg0) {
    Tbl26 tbl;
    u8 *save;
    u16 region;
    u8 *src;
    u8 *dst;
    u16 i;
    u16 j;
    s16 bitpos;
    u16 val;
    u16 cnt1;
    u16 cnt2;
    u8 bval;
    u8 *row;
    u8 *out;
    s8 sel;
    s32 sum;
    u8 *p, *q, *r, *t;
    u8 *o4;
    u8 *d3;
    u8 *w;
    S6 *s6;
    D6 *d6;
    BlkA *srcA;
    BlkA *dstA;

    tbl = D_80002F2C;
    func_8002E58C(arg0, 0, 0x7ACC);
    save = arg0;
    save[0] = 'M';
    save[1] = 'N';
    save[2] = '6';
    save[3] = '4';
    H(save, 4) = 0x704;
    region = 0;
    if (D_800C5098 == 0xA55A) {
        region = 1;
    } else if (D_800C4AD0 == 0xA5A5) {
        region = 2;
    } else if (D_800C4EE8 == 0x5AA5) {
        region = 3;
    }
    H(save, 6) = region;

    srcA = (BlkA *)func_800E2124(D_80002F48, 0);
    dstA = (BlkA *)(save + 0xC);
    if (srcA != NULL) {
        for (i = 0; i < 8; i++) {
            for (j = 0; j < 11; j++) {
                dstA->a[i][j] = srcA->a[i][j];
            }
            dstA->b[i] = srcA->b[i];
            dstA->c[i] = srcA->c[i];
            dstA->d[i] = srcA->d[i];
            dstA->e[i][0] = srcA->e[i][0];
            dstA->e[i][1] = srcA->e[i][1];
            dstA->f[i][0] = srcA->f[i][0];
            dstA->f[i][1] = srcA->f[i][1];
            for (j = 0; j < 8; j++) {
                dstA->g[i][j] = srcA->g[i][j];
                dstA->h[i][j] = srcA->h[i][j];
                dstA->k[i][j] = srcA->k[i][j];
                dstA->l[i][j] = srcA->l[i][j];
                dstA->m[i][j] = srcA->m[i][j];
            }
        }
    } else {
        return 1;
    }

    p = func_800E2124(D_80002F50, 0);
    q = save + 0x354;
    if (p == NULL) {
        return 2;
    }
    func_8002E17C(q, p, 0x134);

    r = func_800E2124(D_80002EE8, 0);
    d3 = save + 0x488;
    if (r != NULL) {
        for (i = 0; i < 24; i++) {
            func_8002E17C(d3 + i * 0x23, r + i * 0x28, 0x23);
        }
    } else {
        return 3;
    }

    r = func_800E2124(D_80002F58, 0);
    t = r;
    dst = save + 0x7D0;
    if (r != NULL) {
        func_8002E17C(dst, r, 0x5358);
        r += 0x5A9C;
        func_8002E17C(save + 0x5B28, r, 0x168);
        o4 = save + 0x5C90;
        r = t + 0x5358;
        for (i = 0; i < 30; i++) {
            for (j = 0; j < 26; j++) {
                H(o4, j * 2) = H(r, tbl.b[j] * 2);
            }
            r += 0x3E;
            o4 += 0x34;
        }
    } else {
        return 4;
    }

    p = func_800E2124(D_80002F60, 0);
    q = save + 0x62AC;
    if (p == NULL) {
        return 5;
    }
    func_8002E17C(q, p, 0x1E2);

    s6 = (S6 *)func_800E2124(D_80002F68, 0);
    d6 = (D6 *)(save + 0x648E);
    if (s6 != NULL) {
        switch (region) {
        case 1:
            H(save, 0x648E) = s6->a0;
            H(save, 0x6490) = s6->a2;
            B(save, 0x6492) = s6->a4;
            B(save, 0x6493) = s6->a5;
            for (i = 0; i < 30; i++) {
                d6->x6[i] = s6->x6[i];
                d6->tail.s[i].b[0] = s6->tail.s[i].b[0];
                d6->tail.s[i].b[1] = s6->tail.s[i].b[1];
                d6->tail.s[i].b[2] = s6->tail.s[i].b[2];
                d6->tail.s[i].b[3] = s6->tail.s[i].b[3];
                d6->tail.s[i].b[4] = s6->tail.s[i].b[4];
                d6->tail.s[i].b[5] = s6->tail.s[i].b[5];
                d6->tail.s[i].b[6] = s6->tail.s[i].b[6];
                d6->tail.s[i].b[7] = s6->tail.s[i].b[7];
                d6->tail.s[i].b[8] = s6->tail.s[i].b[8];
                d6->tail.s[i].h0 = s6->tail.s[i].h0;
                d6->tail.s[i].h1 = s6->tail.s[i].h1;
            }
            for (i = 0; i < 17; i++) {
                for (j = 0; j < 15; j++) {
                    d6->p[i][j][0] = s6->g[i][j].b[2];
                    d6->p[i][j][1] = s6->g[i][j].b[3];
                }
            }
            for (i = 0; i < 5; i++) {
                for (j = 0; j < 4; j++) {
                    d6->q[i][j][0] = s6->g[i + 17][j].b[0];
                    d6->q[i][j][1] = s6->g[i + 17][j].b[1];
                    d6->q[i][j][2] = s6->g[i + 17][j].b[2];
                    d6->q[i][j][3] = s6->g[i + 17][j].b[3];
                    d6->q[i][j][4] = s6->g[i + 17][j].b[4];
                }
            }
            j = s6->a4;
            if (j < 17) {
                for (i = 0; i < 15; i++) {
                    d6->r[i] = s6->g[j][i].b[4];
                }
            }
            d6->tail.t[0] = s6->tail.t[0];
            d6->tail.t[1] = s6->tail.t[1];
            d6->tail.t[2] = s6->tail.t[2];
            d6->tail.t[3] = s6->tail.t[3];
            d6->tail.t[4] = s6->tail.t[4];
            d6->tail.t[5] = s6->tail.t[5];
            d6->tail.t[6] = s6->tail.t[6];
            d6->tail.t[7] = s6->tail.t[7];
            d6->tail.t[8] = s6->tail.t[8];
            d6->tail.t[9] = s6->tail.t[9];
            d6->tail.t[10] = s6->tail.t[10];
            d6->tail.t[11] = s6->tail.t[11];
            d6->tail.t[12] = s6->tail.t[12];
            d6->tail.t[13] = s6->tail.t[13];
            d6->tail.t[14] = s6->tail.t[14];
            d6->tail.t[15] = s6->tail.t[15];
            d6->tail.t[16] = s6->tail.t[16];
            d6->tail.t[17] = s6->tail.t[17];
            d6->tail.t[18] = s6->tail.t[18];
            d6->tail.t[19] = s6->tail.t[19];
            d6->tail.t[20] = s6->tail.t[20];
            d6->tail.t[21] = s6->tail.t[21];
            d6->tail.t[22] = s6->tail.t[22];
            d6->tail.t[23] = s6->tail.t[23];
            d6->tail.t[24] = s6->tail.t[24];
            d6->tail.t[25] = s6->tail.t[25];
            d6->tail.t[26] = s6->tail.t[26];
            d6->tail.t[27] = s6->tail.t[27];
            d6->tail.t[28] = s6->tail.t[28];
            d6->tail.t[29] = s6->tail.t[29];
            d6->tail.t[30] = s6->tail.t[30];
            d6->tail.t[31] = s6->tail.t[31];
            d6->tail.t[32] = s6->tail.t[32];
            d6->tail.t[33] = s6->tail.t[33];
            d6->tail.t[34] = s6->tail.t[34];
            d6->tail.t[35] = s6->tail.t[35];
            d6->tail.t[36] = s6->tail.t[36];
            for (i = 0; i < 18; i++) {
                d6->tail.u[i] = s6->tail.u[i];
                d6->tail.x[i] = s6->tail.x[i];
                d6->tail.w[i] = s6->tail.w[i];
                d6->tail.z[i] = s6->tail.z[i];
                for (j = 0; j < 5; j++) {
                    d6->tail.v[i][j] = s6->tail.v[i][j];
                    d6->tail.y[i][j] = s6->tail.y[i][j];
                }
            }
            d6->tail.end = s6->tail.end;
            break;
        case 2:
            func_8002E17C(d6, s6, 0x410);
            break;
        case 3:
            func_8002E17C(d6, s6, 0x12E);
            break;
        }
    } else {
        return 6;
    }

    p = func_800E2124(D_80002EF0, 0);
    q = save + 0x6AC4;
    if (p != NULL) {
        *(Blk256 *)q = *(Blk256 *)(p + 0xCE4);
        w = p;
        q += 0x15A;
        bitpos = 0;
        for (i = 0; i < 1650; i++) {
            val = H(w, i * 2);
            if (val == 0xFFFF) {
                val = 0x1FFF;
            } else if (val & 0x8000) {
                val += 0x9F40;
            }
            func_800E2AC4(q, bitpos, 13, val);
            bitpos += 13;
        }
        for (i = 0; i < 30; i++) {
            cnt1 = 0;
            cnt2 = 0;
            row = p + 0xDE4 + i * 55;
            out = save + 0x6BC4 + i * 3;
            for (j = 0; j < 55; j++) {
                bval = row[j];
                if (bval == 0xFF) {
                    bval = 0x1F;
                }
                if ((bval & 0x40) && cnt1 == 0) {
                    out[0] = j;
                    cnt1++;
                }
                if ((bval & 0x80) && cnt2 < 2) {
                    out[cnt2 + 1] = j;
                    cnt2++;
                }
                func_800E2AC4(q, bitpos, 5, bval & 0x3F);
                bitpos += 5;
            }
        }
    } else {
        return 7;
    }

    p = func_800E2124(D_80002F70, 0);
    q = save + 0x7A9F;
    if (p != NULL) {
        func_8002E17C(q, p, 0x28);
        sum = func_800E24A0(save + 0xC, 0x7ABB);
        *(s32 *)(save + 8) = sum;
        *(s32 *)(save + 0x7AC8) = sum ^ 0xA5A5A5A5;
        return 0;
    }
    return 8;
}
