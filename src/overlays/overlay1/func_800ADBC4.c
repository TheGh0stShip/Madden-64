#include "types.h"

/* Overlay start-up: creates the display-list and resource objects, fills the
 * per-team slot tables for the two sides and allocates the shared buffers. */

typedef struct {
    u8 pad00[8];
    s32 x08;
} Hd;

typedef struct {
    u8 pad00[8];
    u16 *x08;
    u8 pad0C[0x10];
    s32 x1C;
    s32 x20;
} Node;

typedef struct {
    void *x00;
    s16 x04;
    s16 x06;
    void *x08;
} Rect;

extern Hd *func_8000D8DC(s32, s32);
extern void *func_8000D740(s32, s32, void *);
extern s32 func_8000D5BC(s32, s32, s32);
extern void func_8000BE80(void);
extern void func_800334B8(void);
extern void func_80016FE4(void *);
extern void func_80016FF4(void *);
extern s32 func_80032E00(s32, s32);
extern s32 func_8003E4B4(s32);
extern void func_800A8408(s32);

extern s32 D_8006B538, D_8006B558, D_8006B4C0, D_8006B4D0, D_8006B4D8;
extern u16 D_8006B7A8[];
extern s16 D_8006B7AE, D_8006B7B0, D_8006B7B2, D_8006B7B4, D_8006B7B6, D_8006B7C2;
extern s8 D_8006B7C4;
extern void *D_8006B7F8[30];
extern s16 D_8006B870[];
extern s32 D_8006B888;
extern Hd *D_8006B88C;
extern s16 D_8006B890, D_8006B8A0;
extern Rect D_8006B8B8;
typedef struct {
    s32 kind;
    s16 x04;
    s16 x06;
    u16 x08;
    s16 pad0A;
    s32 x0C;
    s32 x10;
    s32 x14;
    s32 x18;
    s32 pad1C[2];
    s32 x24;
} Req;
extern Req D_8007A0D4;
extern void *D_8007A0BC, *D_8007A0C0;
extern s32 D_8007A0CC;
extern Node *D_8007A0FC, *D_8007A100, *D_8007A104;
extern void *D_8007A108[2];
extern void *D_8007A114[];
extern s16 D_8007A118[];
extern u16 D_8007A11C, D_8007A11E;
extern s32 *D_8007A120[];
extern s32 *D_8007A124;
extern s16 D_8007A128[];
extern s32 D_8007A134[];
extern s32 *D_8007A13C[];
extern u16 D_8007A144[];
extern s16 D_8007A148[], D_8007A150[], D_8007A154[];
extern u16 D_8007A158, D_8007A15A;
extern s16 D_8007A15E, D_8007A160;
extern Hd *D_8007A16C;
extern s32 D_8007A170;
extern s32 D_80080C10, D_80080C8C, D_80085BF0, D_80085BF4, D_800861C0, D_80087AF8;
extern s32 D_800886D8, D_800886DC, D_80089290, D_80089294, D_80089344, D_80089360;
extern s16 D_80089320;
extern u16 D_80085280, D_800857B2;

void func_800ADBC4(void) {
    s32 i;
    void *p;
    Node *node;
    u16 *a;
    u16 *b;
    s16 *c;
    s16 one;

    D_8006B88C = func_8000D8DC(3, 0);
    D_8006B888 = D_8006B88C->x08;
    D_8007A0CC = func_8000D5BC(0, 0, 0);
    D_8006B870[0] = 0x38;
    if (D_8006B7A8[0] == 3 && D_8007A11C == D_8006B7A8[0]) {
        D_8006B870[0] = 0x50;
    }
    D_8007A0FC = func_8000D740(D_8006B888, 1, D_8006B870);
    D_8007A0FC->x1C = 0;
    D_8007A0FC->x20 = -0x8C;
    D_8006B870[0] = 0x48;
    node = func_8000D740(D_8006B888, 1, D_8006B870);
    node->x20 = 0;
    node->x1C = 0x140;
    D_8007A104 = node;
    D_8006B870[0] = 0x40;
    if (D_8006B7A8[0] == 3 && D_8007A11E == D_8006B7A8[0]) {
        D_8006B870[0] = 0x58;
    }
    D_8007A100 = func_8000D740(D_8006B888, 1, D_8006B870);
    D_8007A100->x1C = 0;
    D_8007A100->x20 = 0x8C;
    D_8007A0D4.x18 = 0;
    D_8007A0D4.x0C = 0x10;
    D_8007A0D4.x04 = 1;
    D_8007A0D4.x06 = 0;
    D_8007A0D4.x08 = 0;
    D_8007A0D4.x10 = 0;
    D_8007A0D4.kind = 1;
    func_80016FE4(D_8006B7F8[26] = func_8000D740(D_8007A0CC, 0, &D_8007A0D4));
    D_8007A0D4.kind = 2;
    func_80016FE4(D_8006B7F8[27] = func_8000D740(D_8007A0CC, 0, &D_8007A0D4));
    D_8007A0D4.kind = 0xA;
    func_80016FE4(D_8006B7F8[24] = func_8000D740(D_8007A0CC, 0, &D_8007A0D4));
    D_8007A0D4.x04 = 2;
    D_8007A0D4.x0C = 0x1010;
    D_8007A0D4.kind = 4;
    D_8006B7F8[25] = D_8006B7F8[24];
    func_80016FE4(D_8006B7F8[18] = D_8007A0BC = func_8000D740(D_8007A0CC, 0, &D_8007A0D4));
    func_8000BE80();
    func_800334B8();
    D_8007A0D4.kind = 4;
    D_8006B7F8[19] = D_8007A0C0 = func_8000D740(D_8007A0CC, 0, &D_8007A0D4);
    func_8000BE80();
    func_800334B8();
    func_80016FE4(D_8007A0C0);
    D_8007A0D4.x04 = 1;
    D_8007A0D4.x18 = 0;
    D_8007A0D4.x0C = 0x10;
    D_8007A0D4.kind = 8;
    D_8006B7F8[0] = func_8000D740(D_8007A0CC, 0, &D_8007A0D4);
    D_8007A0D4.x0C = 0x18;
    D_8007A0D4.x18 = *(s32 *)((u8 *)D_8006B7F8[0] + 8);
    i = 1;
    do {
        if (i == 3) {
            D_8007A0D4.kind = 9;
            D_8007A0D4.x0C = 0x10;
        }
        if (i == 4) {
            D_8007A0D4.x0C = 0x18;
            D_8007A0D4.x18 = *(s32 *)((u8 *)D_8006B7F8[3] + 8);
        }
        D_8006B7F8[i] = func_8000D740(D_8007A0CC, 0, &D_8007A0D4);
        func_8000BE80();
        i++;
        func_800334B8();
    } while ((u32)i < 9);
    D_8007A0D4.x18 = 0;
    D_8007A0D4.x0C = 0x10;
    D_8007A0D4.kind = 8;
    D_8006B7F8[9] = func_8000D740(D_8007A0CC, 0, &D_8007A0D4);
    i = 1;
    D_8007A0D4.x0C = 0x18;
    D_8007A0D4.x18 = *(s32 *)((u8 *)D_8006B7F8[9] + 8);
    do {
        if (i == 3) {
            D_8007A0D4.kind = 9;
            D_8007A0D4.x0C = 0x10;
        }
        if (i == 4) {
            D_8007A0D4.x0C = 0x18;
            D_8007A0D4.x18 = *(s32 *)((u8 *)D_8006B7F8[12] + 8);
        }
        D_8006B7F8[9 + i] = func_8000D740(D_8007A0CC, 0, &D_8007A0D4);
        func_8000BE80();
        i++;
        func_800334B8();
    } while ((u32)i < 9);
    for (i = 0; (u32)i < 9; i++) {
        func_80016FE4(D_8006B7F8[i]);
        func_80016FE4(D_8006B7F8[9 + i]);
    }
    D_8007A0D4.x08 = 0xFF10;
    D_8007A0D4.x18 = 0;
    D_8007A0D4.x0C = 0x90;
    D_8007A0D4.kind = 5;
    D_8007A0D4.x14 = 0;
    D_8007A0D4.x24 = D_80089344;
    p = func_8000D740(D_8006B888, 0, &D_8007A0D4);
    D_8006B7F8[20] = p;
    D_8007A108[0] = p;
    func_8000BE80();
    func_800334B8();
    D_8007A0D4.x0C = 0x10;
    D_8007A0D4.kind = 6;
    D_8007A0D4.x24 = 0;
    p = func_8000D740(D_8006B888, 0, &D_8007A0D4);
    D_8006B7F8[29] = p;
    D_8007A114[0] = p;
    func_8000BE80();
    func_800334B8();
    D_8007A0D4.x0C = 0x28;
    D_8007A0D4.kind = 5;
    D_8007A0D4.x14 = (s32)D_8007A108[0];
    D_8007A0D4.x18 = *(s32 *)((u8 *)D_8006B7F8[29] + 8);
    p = func_8000D740(D_8006B888, 0, &D_8007A0D4);
    D_8006B7F8[28] = p;
    D_8007A108[1] = p;
    D_8007A0D4.x18 = *(s32 *)((u8 *)D_8006B7F8[20] + 8);
    D_8007A0D4.x0C = 0x28;
    D_8007A0D4.kind = 6;
    D_8007A0D4.x14 = (s32)D_8007A114[0];
    p = func_8000D740(D_8006B888, 0, &D_8007A0D4);
    D_8006B7F8[21] = p;
    D_8007A114[-1] = p;
    D_8007A0D4.x08 = 0;
    if ((D_80085280 & 0xC0) == 0x40) {
        func_80016FE4(D_8007A108[0]);
        func_80016FE4(D_8007A114[-1]);
    }
    if ((D_800857B2 & 0xC0) == 0x40) {
        func_80016FE4(D_8007A108[1]);
        func_80016FE4(D_8007A114[0]);
    }
    D_8006B8B8.x04 = 8;
    D_8006B8B8.x06 = 8;
    D_8006B8B8.x08 = &D_8006B890;
    D_8006B8B8.x00 = D_8007A108[0];
    func_8000D740(D_8006B888, 2, &D_8006B8B8);
    D_8006B8B8.x08 = &D_8006B8A0;
    D_8006B8B8.x00 = D_8007A114[0];
    func_8000D740(D_8006B888, 2, &D_8006B8B8);
    func_800A8408(0);
    func_800A8408(1);
    D_8007A16C = func_8000D740(D_8007A0CC, 2, &D_8006B8B8);
    D_8007A170 = D_8007A16C->x08;
    D_8007A0D4.x04 = 1;
    D_8007A0D4.kind = 3;
    D_8007A0D4.x0C = 0x10;
    func_80016FE4(D_8006B7F8[23] = func_8000D740(D_8007A0CC, 0, &D_8007A0D4));
    D_80080C8C = func_8003E4B4(D_80087AF8);
    D_800861C0 = func_8003E4B4(D_80089360);
    D_80085BF0 = func_80032E00(0, 0x1B00);
    D_80085BF4 = func_80032E00(0, 0x1B00);
    D_80089290 = func_80032E00(0, 0x480);
    D_80089294 = func_80032E00(0, 0x480);
    D_800886D8 = func_80032E00(0, 0x480);
    D_800886DC = func_80032E00(0, 0x480);
    if (D_8006B7A8[0] != 3) {
        D_8007A134[1] = 0;
        D_8007A134[0] = 0;
        D_8007A150[1] = 0;
        D_8007A150[0] = 0;
        D_8007A118[1] = 0;
        D_8007A118[0] = 0;
        D_8007A13C[0] = &D_8006B558;
        D_8007A120[0] = &D_8006B558;
        D_8007A13C[1] = &D_8006B538;
        D_8007A124 = &D_8006B538;
        D_8006B7C4 = 0x35;
        D_8007A160 = 0x5A;
        D_8007A148[1] = 0;
        D_8007A148[0] = 0;
        D_8007A154[1] = 0;
        D_8007A154[0] = 0;
        D_8006B7AE = 0;
        D_8006B7B0 = 0;
        D_8006B7B2 = 0;
        D_8006B7B4 = 0;
        D_8006B7B6 = 1;
        D_8006B7C2 = 0;
        D_8007A144[0] = D_8007A144[0];
        D_8007A11C = D_8007A158;
        D_8007A11E = D_8007A15A;
        if (D_80089320 == -1) {
            D_8006B7B6 = 0;
            if (!(D_80080C10 & 0x10000000)) {
                D_8007A120[0] = &D_8006B4C0;
            } else {
                D_8007A120[0] = &D_8006B4D0;
            }
            D_8007A128[0] = 6;
            D_8007A154[0] = 2;
            D_8007A128[1] = 9;
            D_8007A124 = &D_8006B4D8;
            D_8007A154[1] = 2;
            D_8006B7C4 = 0x2D;
        }
        i = 1;
    } else {
        if (D_8007A100->x08[4] == 0x58) {
            func_80016FF4(D_8007A108[1]);
            func_80016FF4(D_8007A114[0]);
        }
        i = 1;
        if (D_8007A0FC->x08[4] == 0x50) {
            func_80016FF4(D_8007A108[0]);
            func_80016FF4(D_8007A114[-1]);
        }
    }
    one = 1;
    c = &D_8007A15E;
    b = &D_8007A11E;
    a = &D_8007A15A;
    do {
        if (*b < 2) {
            *b = *a;
        }
        *c = one;
        c--;
        b--;
        a--;
    } while (i-- != 0);
}
