#include "types.h"

/*
 * func_8009000C: overlay-1 entry initialisation. Resets the game-mode globals, seeds the two
 * formation tables, clears the per-player state and starts the menu subsystems.
 */
#define NULL ((void*)0)
typedef unsigned long u32x;
s32 func_8000B2E0();                   /* extern */
s32 func_8000B6F8();                /* extern */
s32 func_8000BE80();                            /* extern */
s32 func_8000BF08();                            /* extern */
s32 func_8000C898();                    /* extern */
s32 func_8000C8A0();                        /* extern */
s32 func_8000C8AC();                         /* extern */
s32 func_8000C930(); /* extern */
s32 func_8000C940();       /* extern */
s32 func_8000C964();       /* extern */
s32 func_8000C9AC();                  /* extern */
s32 func_8000CA20();                  /* extern */
s32 func_8000CB78();      /* extern */
s32 func_8000CE10();       /* extern */
s32 func_8000D2C0();                   /* extern */
s32 func_8000D5BC();       /* extern */
void *func_8000D740();           /* extern */
void *func_8000D8DC();                /* extern */
s32 func_8000E430();                /* extern */
s32 func_8000F31C();                            /* extern */
s32 func_80015C80(); /* extern */
s16 func_80015D2C();                         /* extern */
s32 func_80016E80(); /* extern */
s32 func_80016FC4();                         /* extern */
s32 func_80016FD4();                                /* extern */
s32 func_80016FE4();                      /* extern */
s32 func_80016FF4();                      /* extern */
s32 func_8001AAD8();                /* extern */
s32 func_8001AD78();                     /* extern */
s32 func_8001B51C();          /* extern */
s32 func_8001FA20();                            /* extern */
s32 func_80021EE0();                     /* extern */
s32 func_80024EDC();                     /* extern */
s32 func_80025AB8();                            /* extern */
s32 func_8002FC68();                            /* extern */
s32 func_8002FE58();                            /* extern */
s32 func_8002FEA4(); /* extern */
s32 func_8003190C();                     /* extern */
u16 func_80031964();                                /* extern */
s32 func_80031A1C();                /* extern */
s32 func_80033484();                            /* extern */
s32 func_800334B8();                            /* extern */
s32 func_80033AA8();              /* extern */
s32 func_80033B10();                         /* extern */
u16 func_800356C4();              /* extern */
s32 func_80035A7C();                         /* extern */
s32 func_80036D28();                            /* extern */
s32 func_80036D30();                            /* extern */
s32 func_800373B4();                /* extern */
s32 func_80039428();                            /* extern */
s32 func_8003C1F0();                             /* extern */
s32 func_8003C7E4();            /* extern */
s32 func_8003C8E0(); /* extern */
s32 func_8003D158();                     /* extern */
s32 func_8003DBB0();                          /* extern */
u16 func_8003DDA4();                                /* extern */
s32 func_80041640();            /* extern */
s32 func_80041670();                            /* extern */
s32 func_800417C0();                            /* extern */
s32 func_80042094();                            /* extern */
s32 func_800448D8();  /* extern */
s32 func_8008FC1C();                            /* extern */
s32 func_800944BC();                            /* extern */
s32 func_80094328();                            /* extern */
s32 func_80094C08();                            /* extern */
s32 func_80096758();                     /* extern */
s32 func_8009B2C4();                         /* extern */
s32 func_8009BC40();                            /* extern */
s32 func_800A6590();               /* extern */
s32 func_800A2CD0();                      /* extern */
s32 func_800A6D18();                    /* extern */
s32 func_800A9F98();                         /* extern */
s32 func_800AF304();                            /* extern */
s32 func_800AF250();                            /* extern */
s32 func_800B7DD8(); /* extern */
s32 func_800BC038();                         /* extern */
s32 func_800B7B98();            /* extern */
s32 func_800B9578();                     /* extern */
s32 func_800BEE28();              /* extern */
s32 func_800BF044();                            /* extern */
s32 func_800BF278();                         /* extern */
s32 func_800BF6E8();                         /* extern */
s32 func_800BF6F0();                /* extern */
s32 func_800C5F50();                            /* extern */
s32 func_800C6028();                  /* extern */
s32 func_800C6130();              /* extern */
s32 func_800CC18C();                            /* extern */
s32 func_800DD1B0();                         /* extern */
s32 func_800E0B58();                            /* extern */
s32 func_800A2C98();                        /* extern */
s32 func_80095024();                    /* extern */
s32 func_80097194(); /* extern */
s32 func_800AF1D0();                /* extern */
s32 func_800BE128();                         /* extern */
extern s32 D_80000424;
extern s32 D_80000428;
extern s32 D_8000042C;
extern s32 D_80000548;
extern s16 D_80064A4A;
extern s16 D_80064A4C;
extern u16 D_80064A4E;
extern u16 D_80064A50;
extern s32 D_80069890;
extern s32 D_80069A30;
extern s32 D_80069AE8;
extern u16 D_80069BA8;
extern u16 D_80069BD4;
extern s16 D_80069BD6;
extern s16 D_80069BD8;
extern u16 D_80069BDC[];
extern s16 D_80069BDE;
extern s16 D_80069BE0;
extern u8 D_80069BE2;
extern u8 D_80069BE3;
extern u16 D_80069BE4[];
extern s8 D_80069BEB;
typedef struct Msg { s32 id; s16 a; s16 b; s16 c; s16 pad; s32 d; s32 e; s32 f; s32 g; void *ptr; u16 h; } Msg;
typedef struct Buf { s16 a, b, c, d; } Buf;
extern s32 D_80069C7C;
extern s32 D_8006AAD8;
extern s32 D_80072DF0;
extern u8 D_80073523[];
extern u8 D_80073524[];
extern u16 D_800782E8;
extern s32 D_80080C10;
extern u8 D_80080C90;
typedef struct Cfg { s16 v[12]; } __attribute__((aligned(4))) Cfg;
typedef struct Tbl { s16 a; s16 b; Cfg c; s16 d; } Tbl;
extern Tbl D_80082D94;
extern Tbl D_80084EE0;
extern u16 D_80082DD8;
extern u8 D_80082DDC;
extern u16 D_80084F24;
extern s32 D_80084F30;
extern s32 D_80084F34;
typedef struct Inner { u8 pad[0x1C]; s32 x; s32 y; } Inner;
typedef struct Obj { u8 pad[0x24]; Inner *inner; } Obj;
extern Obj *D_80085040[];
extern Obj *D_80085098[];
typedef struct S3 { s16 a, b, c; } S3;
extern S3 D_800850F0;
extern s32 D_80085128;
extern s32 D_80085298;
extern s16 D_800857F0;
extern s32 *D_80085A30;
extern s16 D_80085A40;
extern s32 D_80086178;
extern void *D_80086A28;
extern s16 D_80086BE2;
extern s32 D_80086C88;
extern s16 D_80086CB4;
typedef struct Rec { s16 a; s16 b; s16 c; s16 d; s16 e; s16 pad; s32 f; s32 g; s32 h; } Rec;
extern Rec D_80086CE8;
extern void *D_80086DD8;
extern u8 D_80086DDC[];
extern s16 D_8008712E;
extern s16 D_800876DC;
extern s32 *D_80087894;
extern s16 D_80087944;
extern s16 D_80087948;
extern u8 D_80087964;
extern void *D_8008798C;
extern s16 D_800879A0;
extern s32 D_80087A64;
extern s16 D_80087A68;
extern s32 D_80087AA4;
extern s32 D_80087AA8;
extern void *D_80087AC8;
extern s8 D_80087AF2;
extern s32 D_8008808C;
extern s32 D_80088090;
extern s32 *D_80088094;
extern s32 D_800880F0[];
extern u16 D_80088472;
extern s32 D_80088630;
extern s16 D_800886E0;
extern u16 D_800886FC;
extern s16 D_80088AE4;
extern s16 D_800892A0;
extern u16 D_800892B4;
extern u16 D_800892B6;
extern void *D_800892C0;
extern s16 D_800892C8;
typedef struct Res { u8 pad[8]; s32 v; } Res;
extern Res *D_80089300;
extern s16 D_80089320;
extern u8 D_800893A2;
extern s32 D_80089490[];
extern s16 D_800894FC;
extern s8 D_80089514;
extern s8 D_8008951A;
extern s16 D_800895D2;
extern s16 D_8008A3D8;
extern s32 D_8008A3DC;
extern void *D_8008A3E8[4];
extern s16 D_8008A5B0;
extern s32 D_8008A6C4;
extern s16 D_8008AF84;
extern s32 D_8008AF90;
extern s8 D_8008AFC6;
extern s32 *D_8008B374;
extern s32 D_8008B3D0;
extern s16 D_8008B670;
extern u16 D_8008B672;
extern s32 D_800C2EC8;
extern s32 D_800C4368;
extern s32 func_8000040C;
extern s32 func_80000410;
extern s32 func_80000414;
extern s32 func_8000041C;
extern s32 func_8008CA8C;
extern s32 func_8008D17C;
extern s32 func_800933BC;
extern s32 func_800A3164;


void func_8008B8E8(void) {
    s16 sp18[3];
    s32 sp20[3];
    Msg sp30;
    Buf sp58;
    Buf sp60;
    s32 mode;
    s32 count;
    s32 i;
    u16 idx;
    u16 flag;
    s32 savedcnt;
    s16 one;
    s16 sel;
    u16 selw;
    u8 tmp;
    u8 *pu;
    void *obj;
    Res *res;

    D_80087894 = &D_800C2EC8;
    D_80085A30 = &D_800C4368;
    D_80088094 = &D_80072DF0;
    D_80086C88 = 0;
    D_8008B374 = &D_8006AAD8;
    mode = 0;
    func_8002FC68();
    count = 5;
    func_80036D28();
    func_80041640(0, 0);
    func_8002FE58();
    func_8000D2C0(&D_80069890);
    D_80087A64 = func_8000D5BC(0, 0, 0);
    D_80087AA8 = func_8000D5BC(0, 0, 0);
    func_8000B2E0(&D_80069A30);
    D_80088090 = func_8000B6F8(4, 0xB);
    func_80033B10(D_80088090);
    func_8000C940(D_80088090, 0, 0);
    func_8000C964(D_80088090, 0x140, 0xF0);
    sp18[0] = 0x590;
    sp18[2] = 0;
    sp18[1] = 0;
    sp20[1] = 0;
    sp20[0] = 0;
    sp20[2] = 0xA70000;
    func_8000C9AC(D_80088090, sp18);
    func_8000CA20(D_80088090, sp20);
    D_80087AA4 = func_8000B6F8(0xA, 4);
    func_8000C940(D_80087AA4, 0, 0);
    func_8000C964(D_80087AA4, 0x140, 0xF0);
    func_8000C8AC(D_80087AA4);
    func_8000C898(D_80088090, D_80087A64);
    func_8000C898(D_80087AA4, D_80087AA8);
    func_8000CE10(D_80087AA4, 0, 6);
    func_800A2C98();
    func_80016E80(6, &D_80000424, 0x258);
    func_80015C80(D_80087AA8, 0, 2, &func_80000414, 0x18);
    D_800895D2 = func_80015D2C(0);
    D_8008B670 = D_800895D2;
    D_8008AF84 = func_80015D2C(1);
    func_800334B8();
    func_8003C8E0(&func_8000041C, 0xB1C, 0x42, 1);
    func_80042094();
    func_8003D158(0);
    func_800B7B98(0, 0);
    func_80041670();
    func_800334B8();
    D_800886FC = func_800356C4(&func_80000410, 0x2B8);
    func_800BF044();
    func_800334B8();
    func_8001B51C(D_800895D2, D_8008AF84, D_8008B670, D_8008AF84);
    func_8001AAD8(D_800886FC, 0x2C);
    func_8001AD78(0);
    func_800334B8();
    func_80096758(0x12);
    func_800B9578(0x21);
    D_800782E8 = func_800356C4(&func_8000040C, 0xBF4);
    D_80069BA8 = D_800782E8;
    func_80097194(D_800782E8, 4);
    func_800BF278(D_800782E8);
    flag = D_80073523[func_8003DDA4() * 16] & 1;
    func_80094C08();
    func_800334B8();
    D_800892C0 = NULL;
    if (flag) {
        D_80069BD4 = D_800886FC;
        switch (D_80087A68) {
        case 1:
            mode = 2;
            count = 6;
            D_80069BD6 = 0x15;
            D_80069BD8 = 0x16;
            break;
        case 3:
            mode = 3;
            count = 7;
            D_80069BD6 = 0x19;
            D_80069BD8 = 0x1A;
            break;
        case 2:
            mode = 1;
            D_80069BD6 = 0x17;
            D_80069BD8 = 0x18;
            D_80069BD6 = 0x19;
            D_80069BD8 = 0x1A;
            break;
        case 4:
            mode = 4;
            count = 8;
            D_80069BD6 = 0x1B;
            D_80069BD8 = 0x1C;
            D_80069BD6 = 0x15;
            D_80069BD8 = 0x16;
            break;
        default:
            mode = 1;
            count = 5;
            D_80069BD6 = 0x13;
            D_80069BD8 = 0x14;
            break;
        }
        D_800892C0 = func_8000D740(D_80087A64, 0xD, &D_80069BD4);
        func_800334B8();
    }
    if (!(D_80073523[func_8003DDA4() * 16] & 4)) {
        D_80064A4C = func_80031A1C(0xFFF) & 0xE00;
        D_80064A4E = func_80031A1C(0x180);
    } else {
        D_80064A4E = 0;
    }
    for (idx = 0; idx < 4; idx++) {
        D_8008A3E8[idx] = NULL;
    }
    D_80086CB4 = 0;
    switch (D_80087A68) {
    case 1:
        if (!(D_80073523[func_8003DDA4() * 16] & 8)) {
            s32 r1;
            D_80069BE2 = 1;
            D_80069BDE = 0x1D;
            D_80069BE0 = 0x1E;
            D_80069BDC[0] = D_800886FC;
            r1 = func_80031A1C(4);
            D_80069BE3 = r1 + (func_80031A1C(4) + 8);
            D_8008A3E8[0] = func_8000D740(D_80087A64, 0xD, D_80069BDC);
            D_80069BE3 = 5;
            D_80069BE2 = 0x81;
        }
        break;
    case 3:
        if (!(D_80073523[func_8003DDA4() * 16] & 8)) {
            D_80069BEB = 4;
            D_80069BE4[0] = D_800886FC;
            D_8008A3E8[0] = func_8000D740(D_80087A64, 0xD, D_80069BE4);
        }
        break;
    case 2:
        if (!(D_80073523[func_8003DDA4() * 16] & 4)) {
            D_80064A4E = func_80031A1C(0x100) + 0x200;
        }
        break;
    default:
        D_8008A3E8[0] = NULL;
        break;
    }
    switch (D_80087A68) {
    case 1:
        func_8000C930(&D_8008B3D0, 0x20, 0x20, 0x20);
        break;
    case 3:
        func_8000C930(&D_8008B3D0, 0xFF, 0xFF, 0xFF);
        break;
    case 4:
        func_8000C930(&D_8008B3D0, 8, 8, 8);
        break;
    case 2:
    default:
        func_8000C930(&D_8008B3D0, 0x68, 0x80, 0xD8);
        break;
    }
    if (D_80073523[func_8003DDA4() * 16] & 8) {
        func_8000C930(&D_8008B3D0, 0, 0, 0);
    }
    func_800334B8();
    D_80080C90 = D_800892B6;
    D_80082DDC = D_800892B4;
    if (func_8003C1F0(D_80080C90 & 0xFF) & 0xFF) {
        D_80082DD8 = 1;
        D_80084F24 = 0;
    } else {
        D_80082DD8 = 0;
        D_80084F24 = 1;
    }
    D_80087AF2 = 0;
    savedcnt = func_80016FD4();
    func_80016FC4(func_800356C4(&D_80000428, 0xF78));
    func_80039428();
    func_800334B8();
    func_800944BC();
    func_80035A7C(func_80016FD4() & 0xFFFF);
    func_80016FC4(savedcnt & 0xFFFF);
    func_800334B8();
    one = 1;
    func_8000F31C();
    D_800850F0.b = 0xDC;
    D_800850F0.c = 0;
    func_800C6028(D_80087A64, &D_800850F0);
    func_8000E430(D_80087A64, mode);
    sp58.c = 0x86;
    sp58.d = 0x86;
    sp60.c = 0;
    sp60.d = one;
    sp58.a = D_80080C90;
    sp58.b = D_80082DDC;
    sp60.a = D_80082DD8;
    sp60.b = D_80084F24;
    func_800448D8(D_800782E8, count, &sp58, &sp60);
    func_800334B8();
    func_800A9F98(D_80087A64);
    D_80088630 = func_80033AA8(0, &D_80069C7C);
    func_80095024();
    func_8003DBB0(D_80073524[func_8003DDA4() * 16]);
    res = func_8000D740(D_80087A64, 3, NULL);
    D_80089300 = res;
    D_80085298 = res->v;
    func_800BF6F0(0x16, D_80085298);
    func_800334B8();
    func_8009B2C4(D_80085298);
    func_800C6130(D_80087A64, &D_80069AE8);
    func_80094328();
    func_800334B8();
    func_800BC038(D_80087A64);
    sp30.id = 0x1F;
    sp30.d = 0;
    sp30.a = one;
    sp30.b = 0;
    sp30.c = 0x2D;
    D_8008798C = func_8000D8DC(0, &sp30);
    func_80016FE4(D_8008798C);
    for (idx = 0; idx < (D_8008B672 >> 1); idx++) {
        D_80085040[idx]->inner->x = 0xFE700000;
        D_80085040[idx]->inner->y = idx * 0x300000;
    }
    for (idx = 0; idx < (D_8008B672 >> 1); idx++) {
        D_80085098[idx]->inner->x = 0x01900000;
        D_80085098[idx]->inner->y = -(idx * 0x300000);
    }
    func_800373B4(0);
    func_800373B4(1);
    func_80021EE0(0);
    func_80021EE0(1);
    func_80025AB8();
    func_800BF6E8(D_80085298);
    D_80082D94.b = 3;
    D_80084EE0.b = 3;
    D_80082D94.c.v[6] = 3;
    D_80082D94.c.v[0] = 0x24;
    D_80082D94.c.v[8] = 0x11;
    D_80082D94.c.v[2] = 0x38;
    D_80082D94.c.v[10] = 0x12;
    D_80082D94.c.v[4] = 0x3C;
    D_80082D94.c.v[1] = 6;
    D_80082D94.c.v[3] = 7;
    D_80082D94.a = 0;
    D_80084EE0.a = 0;
    D_80082D94.d = 0;
    D_80084EE0.d = 0;
    D_80082D94.c.v[7] = 0;
    D_80082D94.c.v[9] = 0;
    D_80082D94.c.v[11] = 0;
    D_80082D94.c.v[5] = 4;
    D_80084EE0.c = D_80082D94.c;
    D_80089320 = -1;
    D_800876DC = 1;
    D_80089514 = 0;
    for (idx = 0; idx < 8; idx++) {
        D_800880F0[idx] = 0;
    }
    D_800886E0 = 1;
    D_8008A3DC = 0;
    D_80084F30 = 0;
    D_80084F34 = 0;
    D_800892C8 = 0;
    D_800894FC = 0;
    D_800892A0 = 0;
    D_800857F0 = 0;
    D_80088AE4 = 0;
    D_80080C10 = 0x10000;
    func_800BEE28();
    func_8009BC40();
    func_800C5F50();
    func_80024EDC(0);
    func_800CC18C();
    idx = 0;
    while (D_80089490[idx] != -1) {
        idx++;
    }
    if (idx != 1) {
        D_8008AFC6 = 0;
        D_8008951A = 0;
    }
    D_80086DDC[D_80088AE4] = 2;
    D_80086DDC[D_800886E0] = 2;
    D_80088472 = func_800356C4(&D_8000042C, 0x21C);
    func_800BE128();
    func_800A6D18(D_80087A64, D_800886FC);
    func_800DD1B0(D_800886FC);
    if (D_8008A5B0 == 4) {
        sp30.c = 0x10;
        sp30.ptr = &D_80000548;
        sp30.a = 0;
        sp30.e = 0;
        sp30.d = D_8008A5B0;
        sp30.b = 0x74;
        sp30.h = D_800895D2;
        obj = func_8000D740(func_8000C8A0(D_80088090), 0, &sp30);
        D_80087AC8 = obj;
        func_80016FE4(obj);
        D_800879A0 = 0;
        D_80087948 = 1;
        D_80064A4A = 0;
    } else {
        D_80087AC8 = NULL;
    }
    sp30.a = 1;
    sp30.b = 0x101;
    sp30.c = 0xB9;
    sp30.d = 0;
    sp30.id = 0x25;
    obj = func_8000D740(D_80087A64, 0, &sp30);
    D_80086A28 = obj;
    func_80016FF4(obj);
    func_800334B8();
    if (D_80085A40 == 0) {
        D_80086CE8.h = D_80088090;
        D_80086CE8.b = 0;
        D_80086CE8.c = 0;
        D_80086CE8.a = 0;
        D_80086CE8.e = 0;
        D_80086CE8.f = D_80086178;
        D_80086CE8.g = D_80086178;
        func_8000CB78(D_80088090, &func_800A3164, &D_80086CE8);
        func_800A2CD0(&D_80086CE8);
        if (D_8008A5B0 == 4) {
            s32 sh = func_80031A1C(8);
            sel = (func_80031964() >> sh) & 3;
            selw = sel;
            switch (selw) {
            case 0:
                sel = 5;
                break;
            case 3:
                sel = 7;
                break;
            case 1:
                sel = 2;
                break;
            case 2:
                sel = 3;
                break;
            }
            pu = &D_80087964;
            tmp = *pu;
            *pu = sel;
            D_800893A2 = tmp;
        }
        func_800A6590(&D_80086CE8, D_80087964);
        D_80086BE2 = 0;
        D_8008A3D8 = 0;
        func_8008FC1C();
    } else {
        func_8000CB78(D_80088090, NULL, NULL);
    }
    func_800417C0();
    func_8003190C(0x1000);
    func_800C5F50();
    func_800E0B58();
    func_800334B8();
    if (D_80085A40 != 1) {
        func_8003C7E4(1, 5);
        func_800AF1D0();
        func_800AF250();
        func_800AF304();
        func_8003C7E4(1, 4);
    }
    D_80087944 = 0;
    D_8008808C = 0;
    if (D_80085A40 == 0) {
        D_80086DD8 = &func_8008CA8C;
    } else {
        D_80086DD8 = &func_8008D17C;
    }
    func_8001FA20();
    func_800334B8();
    func_80036D30();
    D_8008A6C4 = 0;
    D_80085128 = 0;
    D_8008AF90 = 3;
    D_8008712E = 0;
    D_80064A50 = D_80064A4E;
    func_80033484();
    func_8000BE80();
    func_8000BF08();
    func_8000BE80();
    if (D_80085A40 != 1) {
        func_8002FEA4(&func_800933BC, 0xA, 1);
        func_800B7DD8(2, 0, 0, 0, 0);
    }
}
