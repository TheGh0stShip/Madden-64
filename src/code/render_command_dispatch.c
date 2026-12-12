#include "types.h"

typedef struct {
    s16 ob[3];
    u16 flag;
    s16 tc[2];
    u8 cn[4];
} Vtx_t;

typedef struct {
    s16 ob[3];
    u16 flag;
    s16 tc[2];
    s8 n[3];
    u8 a;
} Vtx_tn;

typedef union {
    Vtx_t v;
    Vtx_tn n;
} Vtx;

typedef struct {
    u32 w0;
    u32 w1;
} Gfx;

typedef struct {
    s32 m[16];
} Mtx;

extern s16 D_80065504;
extern s32 D_80065508;
extern u16 D_8006550E;
extern u16 D_80065510;
extern u16 D_80065512;
extern s32 D_80065514;
extern s32 D_80065518;
extern s32 D_8006551C;
extern s16 D_80065520;
extern Gfx *D_80084F5C;
extern s32 D_800854A8[64];
extern void *D_80086DD8;
extern s32 D_800876D8;
extern Mtx D_800879B8[];
extern volatile u16 D_8008A5B4;
extern u16 D_8008AFD4;
extern s32 D_8008B654;
extern Vtx *D_8008B7A0[64];
extern Vtx *D_8008B8A0;
extern s32 D_800908B8;

extern void func_80011488(void);
extern void func_8000C790(s32);
extern void func_8000A3C0(s32);
extern void func_80009E14(s32);
extern void func_8000B1D8(s32, s32, s32, s32, s32);
extern void func_8000A404(s32);
extern void func_8000AFA8(u32);
extern void func_8000A63C(u32, u32);
extern void func_8000A22C(s32);
extern void func_8000A8B8(s32);
extern void func_8000A984(s32);
extern void func_8000A874(s32);
extern void func_8000A8FC(s32);
extern void func_8000A830(s32);
extern void func_80009E58(s32);
extern void func_8002CBD4(void);
extern void func_8002DA14(s32 *);
extern void func_8002DEF4(Mtx *);
extern void func_8002CD44(s32);
extern void func_8002CF48(s32);
extern void func_8002D14C(s32);
extern void func_800094D0(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                          s32, s32);
extern void func_8000A940(s32);
extern void func_80009310(s32, s32);
extern void func_8000979C(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                          s32);
extern void func_8002CD28(void);

#define GFX2(word0, word1)           \
    {                                 \
        u32 first = (word0);          \
        u32 second = (word1);         \
        Gfx *g = D_80084F5C++;        \
        g->w0 = first;                \
        g->w1 = second;               \
    }

void render_command_dispatch(void) {
    s32 pos[3];
    s32 i;
    s32 index;
    s32 j;
    s32 y0;
    s32 y1;
    Vtx *v;
    Vtx *vl1;
    Vtx *vl2;
    Vtx *vb;
    s16 ya, yb;
    s32 speed;
    s32 c20, cA20, c7A0, c7F;
    s32 two;
    Vtx **tbl;
    Vtx **tb2;
    s32 k;
    s32 more;

    k = 0;
    D_80065508++;
    if (D_80065508 > 0x20) {
        func_80011488();
        D_80065504 = 0;
    }
    if (D_80065504 == 0) {
        return;
    }
    func_8000C790(D_8008B654);
    GFX2(0xE7000000, 0);
    func_8000A3C0(0);
    func_80009E14(0);
    func_8000B1D8(0x8000, 0x8000, 0, 0, 1);
    GFX2(0xFCFFFFFF, 0xFFFCF279);
    func_8000A404(0);
    func_8000AFA8(0x22205);
    func_8000A63C(0x0C084000, 0x03024000);
    func_8000A22C(0xC0);
    if (D_80086DD8 == &D_800908B8 && D_80065508 < 4) {
        func_8000A8B8(0);
    } else {
        func_8000A8B8(0x2000);
    }
    func_8000A984(0x80000);
    func_8000A874(0);
    func_8000A8FC(0);
    func_8000A830(0xC00);
    func_80009E58(0);

    speed = 500000;
    if (D_80065520 == 0) {
        D_8006550E += D_8008A5B4 * 15;
        D_80065510 -= D_8008A5B4 * 40;
        D_80065512 += D_8008A5B4 * 40;
        D_80065514 += D_8008A5B4 * speed;
        D_80065518 += D_8008A5B4 * speed;
    } else if (D_80065520 == 1) {
        D_8006550E -= D_8008A5B4 * 15;
        D_80065510 += D_8008A5B4 * 40;
        D_80065512 -= D_8008A5B4 * 40;
        D_80065514 -= D_8008A5B4 * speed;
        D_80065518 += D_8008A5B4 * speed;
    } else if (D_80065520 == 2) {
        D_8006550E += D_8008A5B4 * 16;
        D_80065510 += D_8008A5B4 * 34;
        D_80065512 -= D_8008A5B4 * 45;
        D_80065514 += D_8008A5B4 * speed;
        D_80065518 += D_8008A5B4 * speed;
    } else if (D_80065520 == 3) {
        D_8006550E += D_8008A5B4 * 16;
        D_80065510 += D_8008A5B4 * 14;
        D_80065512 -= D_8008A5B4 * 40;
        D_80065514 += (D_8008A5B4 << 1) * speed;
        D_80065518 -= D_8008A5B4 * speed;
    } else if (D_80065520 == 4) {
        D_8006550E -= D_8008A5B4 * 16;
        D_80065510 -= D_8008A5B4 * 34;
        D_80065512 -= D_8008A5B4 * 40;
        D_80065514 -= D_8008A5B4 * speed;
        D_80065518 += D_8008A5B4 * speed;
    }
    if (D_80065508 < 5) {
        D_8006550E = 0;
        D_80065510 = 0;
        D_80065512 = 0;
        D_80065514 = 0;
        D_80065518 = 0;
    }
    pos[0] = D_80065514;
    pos[1] = -D_80065518;
    pos[2] = 0x012C0000 - D_80065518;
    func_8002CBD4();
    func_8002DA14(pos);
    func_8002DEF4(&D_800879B8[D_8008AFD4]);
    func_8002CD44(-(s16)D_8006550E & 0xFFF);
    func_8002CF48(D_80065510 & 0xFFF);
    func_8002D14C(((s16)D_80065512 + 0x800) & 0xFFF);
    func_8002DEF4(&D_800879B8[D_8008AFD4]);
    GFX2(0x01060040, (u32)&D_800879B8[D_8008AFD4] + 0x80000000);

    c20 = 0x20;
    cA20 = 0xA20;
    c7A0 = 0x7A0;
    c7F = 0x7F;
    y1 = -90;
    y0 = -120;
    v = D_8008B8A0;
    i = 0;
outer1:
    j = 0;
    ya = y0;
    yb = y1;
loop1:
    {
        s32 x0;
        s32 x1;

        v = D_8008B7A0[i * 8 + j];
        do {
        do {
        do {
        do {
        do {
        do {
        do {
        do {
        do {
        do {
        do {
        do {
        x0 = j * 40 - 160;
        {s32 T = j + 1; x1 = T * 40 - 160; j = T;}
        } while (0);
        } while (0);
        } while (0);
        } while (0);
        } while (0);
        } while (0);
        } while (0);
        } while (0);
        } while (0);
        } while (0);
        } while (0);
        } while (0);
        v[0].n.ob[0] = x0;
        v[2].n.ob[0] = x0;
        v[1].n.ob[0] = x1;
        v[3].n.ob[0] = x1; tbl = D_8008B7A0 + ((u32)x1 >> 31 >> 1);
        do {
        more = j < 8;
        } while (0);
        v[0].n.ob[1] = ya;
        v[0].n.ob[2] = 0;
        do {
        do {
        do {
        v[0].n.tc[0] = c20;
        } while (0);
        } while (0);
        } while (0);
        v[0].n.tc[1] = c20;
        v[0].n.n[0] = 0;
        v[0].n.n[1] = 0;
        do {
        do {
        do {
        v[0].n.n[2] = c7F;
        } while (0);
        } while (0);
        } while (0);
        v[1].n.ob[1] = ya;
        v[1].n.ob[2] = 0;
        do {
        do {
        do {
        v[1].n.tc[0] = cA20;
        } while (0);
        } while (0);
        } while (0);
        v[1].n.tc[1] = c20;
        v[1].n.n[0] = 0;
        v[1].n.n[1] = 0;
        v[1].n.n[2] = c7F;
        v[2].n.ob[1] = yb;
        v[2].n.ob[2] = 0;
        v[2].n.tc[0] = c20;
        do {
        do {
        do {
        v[2].n.tc[1] = c7A0;
        } while (0);
        } while (0);
        } while (0);
        v[2].n.n[0] = 0;
        v[2].n.n[1] = 0;
        v[2].n.n[2] = c7F;
        v[3].n.ob[1] = yb;
        v[3].n.ob[2] = 0;
        v[3].n.tc[0] = cA20;
        v[3].n.tc[1] = c7A0;
        v[3].n.n[0] = 0;
        v[3].n.n[1] = 0;
        v[3].n.n[2] = c7F;
    }
    if (more) {
        if (more) {
            goto loop1;
        }
    }
    y1 += 30;
    y0 += 30;
    i++;
    if (i < 8) goto outer1;
    i = 0;
    tb2 = tbl;
    do { two = 2; } while (0);
    j = 0;
loop2:
    index = i * 8 + j;
    v = tb2[index];
    { s32 texture = D_800854A8[index];
    s32 nj = j + 1;
    func_800094D0(texture, 0, 2, 40, 30, 0, two, two, 0, 0, 0, 0); j = nj; }
    GFX2(0x0400103F, (u32)v);
    GFX2(0xB1000402, 0x00040602);
    if (j < 8) goto loop2;
    i++;
    if (i < 8) {
        j = 0;
        goto loop2;
    }
    func_8000A940(0x8000);
    func_80009310(0, D_800876D8);
    func_8000979C(D_8006551C, 0, 0x80, 0x20, 0, 2, 2, 0, 0, 0, 0);
    v = D_8008B8A0;
    more = ~k;
    v[0].n.ob[0] = -0xa0;
    v[0].n.ob[1] = -0x78;
    v[0].n.ob[2] = -0x1e;
    v[0].n.n[0] = -0x7f;
    v[0].n.n[1] = 0x0;
    v[0].n.n[2] = 0x0;
    v[0].n.tc[0] = 0x0;
    v[0].n.tc[1] = 0x20;
    v[1].n.ob[0] = -0xa0;
    v[1].n.ob[1] = -0x78;
    v[1].n.ob[2] = 0x0;
    v[1].n.n[0] = -0x7f;
    v[1].n.n[1] = 0x0;
    v[1].n.n[2] = 0x0;
    v[1].n.tc[0] = 0x0;
    v[1].n.tc[1] = 0x0;
    v[2].n.ob[0] = -0xa0;
    v[2].n.ob[1] = 0x78;
    v[2].n.ob[2] = -0x1e;
    v[2].n.n[0] = -0x7f;
    v[2].n.n[1] = 0x0;
    v[2].n.n[2] = 0x0;
    v[2].n.tc[0] = 0x80;
    v[2].n.tc[1] = 0x20;
    v[3].n.ob[0] = -0xa0;
    v[3].n.ob[1] = 0x78;
    v[3].n.ob[2] = 0x0;
    v[3].n.n[0] = -0x7f;
    v[3].n.n[1] = 0x0;
    v[3].n.n[2] = 0x0;
    v[3].n.tc[0] = 0x80;
    v[3].n.tc[1] = 0x0;
    if (((u32)more >> 31) > 1) { v[0].n.ob[1] = more; }
    v[4].n.ob[0] = 0xa0;
    v[4].n.ob[1] = -0x78;
    v[4].n.ob[2] = 0x0;
    v[4].n.n[0] = 0x7f;
    v[4].n.n[1] = 0x0;
    v[4].n.n[2] = 0x0;
    v[4].n.tc[0] = 0x80;
    v[4].n.tc[1] = 0x0;
    v[5].n.ob[0] = 0xa0;
    v[5].n.ob[1] = -0x78;
    v[5].n.ob[2] = -0x1e;
    v[5].n.n[0] = 0x7f;
    v[5].n.n[1] = 0x0;
    v[5].n.n[2] = 0x0;
    v[5].n.tc[0] = 0x80;
    v[5].n.tc[1] = 0x20;
    v[6].n.ob[0] = 0xa0;
    v[6].n.ob[1] = 0x78;
    v[6].n.ob[2] = 0x0;
    v[6].n.n[0] = 0x7f;
    v[6].n.n[1] = 0x0;
    v[6].n.n[2] = 0x0;
    v[6].n.tc[0] = 0x0;
    v[6].n.tc[1] = 0x0;
    v[7].n.ob[0] = 0xa0;
    v[7].n.ob[1] = 0x78;
    v[7].n.ob[2] = -0x1e;
    v[7].n.n[0] = 0x7f;
    v[7].n.n[1] = 0x0;
    v[7].n.n[2] = 0x0;
    v[7].n.tc[0] = 0x0;
    v[7].n.tc[1] = 0x20;
    v[8].n.ob[0] = -0xa0;
    v[8].n.ob[1] = -0x78;
    v[8].n.ob[2] = 0x0;
    v[8].n.n[0] = 0x0;
    v[8].n.n[1] = -0x7f;
    v[8].n.n[2] = 0x0;
    v[8].n.tc[0] = 0x0;
    v[8].n.tc[1] = 0x20;
    v[9].n.ob[0] = -0xa0;
    v[9].n.ob[1] = -0x78;
    v[9].n.ob[2] = -0x1e;
    v[9].n.n[0] = 0x0;
    v[9].n.n[1] = -0x7f;
    v[9].n.n[2] = 0x0;
    v[9].n.tc[0] = 0x0;
    v[9].n.tc[1] = 0x0;
    v[10].n.ob[0] = 0xa0;
    v[10].n.ob[1] = -0x78;
    v[10].n.ob[2] = 0x0;
    v[10].n.n[0] = 0x0;
    v[10].n.n[1] = -0x7f;
    v[10].n.n[2] = 0x0;
    v[10].n.tc[0] = 0x80;
    v[10].n.tc[1] = 0x20;
    v[11].n.ob[0] = 0xa0;
    v[11].n.ob[1] = -0x78;
    v[11].n.ob[2] = -0x1e;
    v[11].n.n[0] = 0x0;
    v[11].n.n[1] = -0x7f;
    v[11].n.n[2] = 0x0;
    v[11].n.tc[0] = 0x80;
    v[11].n.tc[1] = 0x0;
    v[12].n.ob[0] = -0xa0;
    v[12].n.ob[1] = 0x78;
    v[12].n.ob[2] = -0x1e;
    v[12].n.n[0] = 0x0;
    v[12].n.n[1] = -0x7f;
    v[12].n.n[2] = 0x0;
    v[12].n.tc[0] = 0x0;
    v[12].n.tc[1] = 0x20;
    v[13].n.ob[0] = -0xa0;
    v[13].n.ob[1] = 0x78;
    v[13].n.ob[2] = 0x0;
    v[13].n.n[0] = 0x0;
    v[13].n.n[1] = -0x7f;
    v[13].n.n[2] = 0x0;
    v[13].n.tc[0] = 0x0;
    v[13].n.tc[1] = 0x0;
    v[14].n.ob[0] = 0xa0;
    v[14].n.ob[1] = 0x78;
    v[14].n.ob[2] = -0x1e;
    v[14].n.n[0] = 0x0;
    v[14].n.n[1] = -0x7f;
    v[14].n.n[2] = 0x0;
    v[14].n.tc[0] = 0x80;
    v[14].n.tc[1] = 0x20;
    v[15].n.ob[0] = 0xa0;
    v[15].n.ob[1] = 0x78;
    v[15].n.ob[2] = 0x0;
    v[15].n.n[0] = 0x0;
    v[15].n.n[1] = -0x7f;
    v[15].n.n[2] = 0x0;
    v[15].n.tc[0] = 0x80;
    v[15].n.tc[1] = 0x0;
    v[16].n.ob[0] = 0xa0;
    v[16].n.ob[1] = -0x78;
    v[16].n.ob[2] = -0x1e;
    v[16].n.n[0] = 0x0;
    v[16].n.n[1] = 0x0;
    v[16].n.n[2] = -0x7f;
    v[16].n.tc[0] = 0x0;
    v[16].n.tc[1] = 0x0;
    v[17].n.ob[0] = -0xa0;
    v[17].n.ob[1] = -0x78;
    v[17].n.ob[2] = -0x1e;
    v[17].n.n[0] = 0x0;
    v[17].n.n[1] = 0x0;
    v[17].n.n[2] = -0x7f;
    v[17].n.tc[0] = 0x80;
    v[17].n.tc[1] = 0x0;
    v[18].n.ob[0] = 0xa0;
    v[18].n.ob[1] = 0x78;
    v[18].n.ob[2] = -0x1e;
    v[18].n.n[0] = 0x0;
    v[18].n.n[1] = 0x0;
    v[18].n.n[2] = -0x7f;
    v[18].n.tc[0] = 0x0;
    v[18].n.tc[1] = 0x20;
    v[19].n.ob[0] = -0xa0;
    v[19].n.ob[1] = 0x78;
    v[19].n.ob[2] = -0x1e;
    v[19].n.n[0] = 0x0;
    v[19].n.n[1] = 0x0;
    v[19].n.n[2] = -0x7f;
    v[19].n.tc[0] = 0x80;
    v[19].n.tc[1] = 0x20;
    for (i = 0; i < 20; i++) {
        v[i].n.tc[0] *= 64;
        v[i].n.tc[1] *= 64;
    }
    GFX2(0x0400513F, (u32)v);
    GFX2(0xB1000402, 0x00020406);
    GFX2(0xB1080C0A, 0x000A0C0E);
    GFX2(0xB1101412, 0x00121416);
    GFX2(0xB1181C1A, 0x001A1C1E);
    GFX2(0xB1202422, 0x00222426);
    GFX2(0xBD000000, 0);
    func_8002CD28();
}
