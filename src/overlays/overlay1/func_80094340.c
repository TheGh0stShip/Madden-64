#include "types.h"

typedef struct {
    s16 unk0;
    s32 *unk4;
    s32 unk8;
    s32 unkC;
    s16 unk10;
} Params;

typedef struct {
    u8 type;
    u8 unk1;
    u8 unk2;
    u8 value;
} LightArg;

typedef struct {
    u8 pad0[3];
    s8 unk3;
    s8 unk4;
} SeasonInfo;

typedef struct {
    u8 pad0[3];
    u8 flags;
    u8 pad4[0xC];
} StadiumInfo;

typedef struct {
    u8 pad0[0x14];
    s32 unk14;
    u8 pad18[4];
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    u8 pad28[4];
    s32 unk2C;
    s32 unk30;
    s32 unk34;
} Camera;

typedef struct {
    u8 pad[0xB0];
} Light;

extern void func_8000BEE8(s32);
extern void func_8000BF08(void);
extern s32 func_8000D740(s32, s32, Params *, s32);
extern void func_800167FC(s16, char *);
extern s32 func_8001AEA8(s32 *);
extern void func_8002E65C(char *, char *);
extern void func_8002E688(char *, char *);
extern u16 func_80031A1C(s32);
extern void func_80034D30(s32, s32, s32);
extern s32 func_80035EF0(u16, s16);
extern SeasonInfo *func_80037108(char *, s32);
extern void func_80038150(s32);
extern u16 func_8003DDA4(void);
extern s16 func_8003E498(s16);
extern s32 func_8004DF94(char *);
extern void func_8008F924(void);
struct Object;
extern void overlay1_object_set_state(struct Object *, s16, s16, s16);
extern void func_800A64A0(void *, s32);
extern void func_800AA33C(void);
extern void func_800AD404(void);
extern void func_800AD49C(void);
extern void func_800AD4F8(void);
extern void func_800AEA9C(s32);
extern void func_800B1F30(void);
extern void func_800C6330(s32);
extern void func_800E1A84(Light *, LightArg *);
extern void func_800E1B00(Light *, LightArg *);
extern void func_800E1C98(Light *);
extern void func_800E1EF8(s32);

extern s16 D_80064A48;
extern u16 D_80064A4C;
extern u16 D_80064A4E;
extern s32 D_80064A54;
extern char D_8006BE90[];
extern char D_8006BEA4[];
extern char D_8006BEB8[];
extern char D_8006BEC8[];
extern char D_8006BEDC[];
extern char D_8006BF40[];
extern char D_8006C23C[];
extern char D_8006C248[];
extern char D_8006C258[];
extern char D_8006C268[];
extern char D_8006C270[];
extern char D_8006C274[];
extern char D_8006C278[];
extern char D_8006C27C[];
extern char D_8006C280[];
extern char D_8006C284[];
extern char D_8006C288[];
extern char D_8006C28C[];
extern char D_8006C290[];
extern char D_8006C294[];
extern char D_8006C29C[];
extern char D_8006C2A4[];
extern char D_8006C2AC[];
extern char D_8006C2B4[];
extern char D_8006C2BC[];
extern s32 D_80072C98;
extern s32 D_80072D1C;
extern s32 D_80072D44;
extern s32 D_80072DC8;
extern StadiumInfo D_80073520[];
extern s16 D_800782EC;
extern s32 D_80080C10;
extern s32 *D_80082DB4;
extern s32 *D_80082DB8;
extern s32 D_80082DC8;
extern u8 D_80082E3F;
extern u8 D_80082E42;
extern s32 *D_80084F00;
extern s32 *D_80084F04;
extern s32 D_80084F14;
extern s32 D_80084F30;
extern s32 D_80084F34;
extern Camera *D_80086178;
extern s32 D_80086CE8;
extern s8 D_80086DDC;
extern s8 D_80086DDD;
extern s32 D_80086E30;
extern s32 D_80086E34;
extern s32 D_80086E38;
extern Light D_80087138[];
extern s16 D_800876DC;
extern s32 D_80087780;
extern s32 *D_80087784;
extern char *D_80087788;
extern char *D_8008778C;
extern char *D_80087790;
extern char *D_80087794;
extern s32 D_80087990;
extern s32 D_80087A64;
extern s16 D_80087A68;
extern s16 D_80087A90;
extern s16 D_80087A92;
extern s16 D_800886E0;
extern u16 D_800886FC;
extern s16 D_80088AE4;
extern s32 D_800892C4;
extern s16 D_80089320;
extern char D_80089328[];
extern s16 D_8008A5B0;
extern char D_8008A6A8[];
extern char D_8008A6AD[];
extern char D_8008A708[];
extern char D_8008A728[];

void func_8008FC1C(void)
{
    LightArg light;
    Params params;
    char *dirs[8] = {
        D_8006C270, D_8006C274, D_8006C278, D_8006C27C,
        D_8006C280, D_8006C284, D_8006C288, D_8006C28C,
    };
    char speed[8];
    s16 temp;
    u8 r;
    Camera *cam;
    s32 seasonMode;

    if (D_800876DC == 5) {
        func_800B1F30();
        func_800AA33C();
    }
    func_80034D30(0x500, 2, 0);
    func_800AEA9C(1);
    D_800886E0 = 1;
    D_80089320 = -1;
    D_80086DDC = 2;
    D_80086DDD = 2;
    D_80088AE4 = 0;
    D_80080C10 = 0x10000;
    seasonMode = 1;
    if (D_800876DC != 5) {
        D_800892C4 = func_8001AEA8(&D_80086E30);
        params.unk0 = 0xF8;
        params.unk4 = &D_80087780;
        params.unk8 = 0;
        params.unk10 = 3;
        if (D_8008A5B0 == seasonMode) {
            SeasonInfo *season = func_80037108("SEAS", seasonMode);
            switch (season->unk4) {
            case 0x11:
                func_8002E65C(D_8008A6A8, D_8006BE90);
                break;
            case 0x12:
                func_8002E65C(D_8008A6A8, D_8006BEA4);
                break;
            case 0x13:
                func_8002E65C(D_8008A6A8, D_8006BEB8);
                break;
            case 0x14:
                func_8002E65C(D_8008A6A8, D_8006BEC8);
                break;
            case 0x15:
                func_8002E65C(D_8008A6A8, D_8006BEDC);
                break;
            default:
                func_8002E65C(D_8008A6A8, D_8006BF40);
                func_800167FC(season->unk4 + 1, D_8008A6A8 + 5);
                break;
            }
        } else if (D_8008A5B0 == 5) {
            func_8002E65C(D_8008A6A8, D_8006C258);
        } else if (D_8008A5B0 == 6) {
            SeasonInfo *season = func_80037108("SEAS", seasonMode);
            func_8002E65C(D_8008A6A8, D_8006BF40);
            func_800167FC(season->unk3 + 1, D_8008A6A8 + 5);
        } else {
            func_8002E65C(D_8008A6A8, D_8006C248);
        }

        temp = 0;
        func_8002E65C(D_80089328, D_8006C294);
        switch (D_80087A68) {
        case 0:
        case 2:
            r = D_80082E3F;
            r /= 20;
            temp = r + 0x44;
            break;
        case 4:
            temp = 0x44;
            break;
        case 1:
            func_8002E65C(D_80089328, D_8006C2A4);
            temp = 0x3C;
            break;
        case 3:
            func_8002E65C(D_80089328, D_8006C2AC);
            temp = 0x16;
            r = D_80082E42;
            r /= 20;
            temp -= r;
            break;
        }
        temp += func_80031A1C(0x15) - 10;
        if (func_8003E498(D_80087A92) == 0) {
            temp -= 10;
        }
        if (D_80087A92 == 0x16 || D_80087A92 == 0x1C || D_80087A92 == 0xE) {
            temp += 10;
        }
        if (D_80087A92 == 0x1E) {
            if (temp < 0x48) {
                temp = func_80031A1C(0x10) + 0x48;
            }
        }
        D_80064A48 = D_80073520[func_8003DDA4()].flags & 8;
        if (D_80073520[func_8003DDA4()].flags & 8) {
            temp = 0x44;
            D_80087A68 = 0;
        }
        func_800167FC(temp, D_8008A728);
        func_8002E688(D_8008A728, D_8006C23C);
        if (temp == 1 || temp == -1) {
            D_8008A728[func_8004DF94(D_8008A728) - 1] = 0;
        }
        if (D_80087A68 == 0 || D_80087A68 == 4) {
            if (temp >= 0x4E) {
                func_8002E65C(D_80089328, D_8006C290);
            } else if (temp >= 0x44) {
                func_8002E65C(D_80089328, D_8006C294);
            } else if (temp >= 0x29) {
                func_8002E65C(D_80089328, D_8006C29C);
            }
        }
        func_800167FC(D_80064A4E / 19, speed);
        if ((u16)(D_80064A4E / 19) != 0) {
            func_8002E65C(D_8008A708, dirs[((D_80064A4C + 0xFF) & 0xFFF) / 512]);
            func_8002E688(D_8008A708, speed);
            func_8002E688(D_8008A708, D_8006C268);
        } else {
            func_8002E65C(D_8008A708, D_8006C2BC);
        }
        if ((u16)(D_80064A4E / 19) >= 20 || D_80087A68 == 2) {
            func_8002E65C(D_80089328, D_8006C2B4);
        }
        D_80087780 = 5;
        D_80087784 = &D_80064A54;
        D_80087788 = D_8008A6A8;
        D_8008778C = D_8008A728;
        D_80087790 = D_8008A708;
        D_80087794 = D_80089328;
        D_80086E30 = 2;
        D_80086E34 = D_80084F14;
        D_80086E38 = D_80082DC8;
        D_80087990 = func_8000D740(D_80087A64, 1, &params, D_80082DC8);
        D_80087A90 = 0;
        if (D_80073520[func_8003DDA4()].flags & 0x20) {
            D_800782EC = 0x37;
        } else {
            D_800782EC = 0x36;
        }
        func_800A64A0(&D_80086CE8, func_80035EF0(D_800886FC, D_800782EC));
        overlay1_object_set_state((struct Object *)&D_80086CE8, 0, 4, 0);
        func_8000BEE8(2);
    } else {
        func_800AD404();
        func_800AD49C();
        func_800AD4F8();
        func_8000BF08();
        func_8000BF08();
        func_8000BF08();
        func_8000BF08();
        func_8008F924();
    }
    D_80082DB8 = &D_80072D44;
    D_80082DB4 = &D_80072DC8;
    D_80084F04 = &D_80072C98;
    D_80084F30 = 0;
    D_80084F34 = 0;
    D_80084F00 = &D_80072D1C;
    func_80038150(0);
    func_80038150(1);
    func_800E1EF8(0);
    func_800E1EF8(1);
    func_800C6330(0);
    cam = D_80086178;
    cam->unk1C = 0xFF660000;
    cam->unk20 = 0xFFE90000;
    cam->unk24 = 0;
    cam->unk2C = 0;
    cam->unk30 = 0;
    cam->unk34 = 0;
    cam->unk14 &= ~1;
    func_800E1C98(&D_80087138[0]);
    func_800E1C98(&D_80087138[1]);
    func_800E1C98(&D_80087138[2]);
    func_800E1C98(&D_80087138[3]);
    light.type = 2;
    light.unk1 = 0;
    light.unk2 = 0;
    light.value = 0xE0;
    func_800E1A84(&D_80087138[0], &light);
    light.unk1 = 1;
    light.unk2 = 0xE0;
    light.value = D_80086178->unk1C >> 18;
    func_800E1A84(&D_80087138[1], &light);
    light.unk1 = 0;
    light.unk2 = 0;
    light.value = 100;
    func_800E1A84(&D_80087138[2], &light);
    light.unk1 = 0;
    light.unk2 = 0;
    light.value = 0x9C;
    func_800E1A84(&D_80087138[3], &light);
    light.type = 4;
    light.unk1 = 0;
    light.unk2 = 0x41;
    light.value = 0x20;
    func_800E1B00(&D_80087138[0], &light);
    light.value = 0x40;
    func_800E1B00(&D_80087138[1], &light);
    light.value = 0x60;
    func_800E1B00(&D_80087138[2], &light);
    light.value = 0x20;
    func_800E1B00(&D_80087138[3], &light);
}
