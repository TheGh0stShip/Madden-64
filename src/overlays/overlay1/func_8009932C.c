typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;
typedef unsigned int u32;

typedef struct {
    u16 unk0;
    u8 pad2[5];
    u8 flags;
    u8 pad8[8];
} TeamEntry; /* size 0x10 */

typedef struct {
    s16 unk0;
    u16 unk2;
} Unk850F0;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
    u8 padC[2];
    s16 unkE;
    u8 pad10[4];
    s16 unk14;
    s16 unk16;
} Unk69BBC;

typedef struct {
    u8 r, g, b, a;
} Color;

extern TeamEntry D_8007351C[];
extern u16 D_800886FC;
extern Unk850F0 D_800850F0;
extern Unk69BBC D_80069BBC;
extern s16 D_80087A68;
extern s32 D_80087B64;
extern s32 D_80087A64;
extern s32 D_80080A7C;
extern s32 D_80080C24;
extern s16 D_80064A48;
extern u8 D_80087A94;
extern u8 D_80069CE0[];
extern u8 D_80069CF4[];

extern void func_8000F31C(void);
extern u16 func_8003DDA4(void);
extern void func_800B7A60(void *, s32);
extern void func_80045714(void);
extern s32 func_8000D740(s32, s32, void *);
extern void func_800334B8(void);
extern u8 func_80031A1C(s32);
extern void func_80011228(s32);
extern void func_8000EB68(s32, s32, s32, Color *);

void func_80094C08(void) {
    Color color;
    s32 flag;
    u8 r;

    func_8000F31C();
    D_800850F0.unk2 = D_8007351C[func_8003DDA4()].unk0;
    D_80069BBC.unk6 = D_800886FC;
    if (D_8007351C[func_8003DDA4()].flags & 2) {
        D_80069BBC.unk8 = 1;
        D_80069BBC.unkA = 2;
    } else {
        D_80069BBC.unk8 = 3;
        D_80069BBC.unkA = 4;
    }
    D_80087B64 = 0x10000;
    switch (D_80087A68) {
        case 3:
            if (!(D_8007351C[func_8003DDA4()].flags & 8)) {
                if (D_8007351C[func_8003DDA4()].flags & 2) {
                    D_80069BBC.unk8 = 9;
                    D_80069BBC.unkA = 10;
                } else {
                    D_80069BBC.unk8 = 7;
                    D_80069BBC.unkA = 8;
                }
                D_80087B64 = 0xA000;
            }
            break;
        case 1:
            if (!(D_8007351C[func_8003DDA4()].flags & 8)) {
                if (D_8007351C[func_8003DDA4()].flags & 2) {
                    D_80069BBC.unk8 = 1;
                    D_80069BBC.unkA = 2;
                } else {
                    D_80069BBC.unk8 = 5;
                    D_80069BBC.unkA = 6;
                }
                D_80087B64 = 0xC000;
            }
            break;
    }
    switch (D_80069BBC.unk8) {
        case 1:
        case 9:
            func_800B7A60(D_80069CE0, 1);
            break;
        case 3:
        case 5:
        case 7:
            func_800B7A60(D_80069CF4, 5);
            break;
    }
    func_80045714();
    D_80069BBC.unk0 = 3;
    D_80069BBC.unk14 = 0x4000;
    D_80069BBC.unk16 = 0x5000;
    D_80069BBC.unk2 = 0xF00;
    D_80069BBC.unk4 = 0xF00;
    D_80069BBC.unkE = 0x1800;
    D_80080A7C = func_8000D740(D_80087A64, 12, &D_80069BBC);
    func_800334B8();
    D_80080C24 = func_8000D740(D_80087A64, 8, &D_800850F0);
    flag = D_8007351C[func_8003DDA4()].flags & 8;
    D_80064A48 = flag;
    if ((D_80087A68 == 3 || D_80087A68 == 1) && !flag) {
        if (D_80087A68 == 3) {
            r = func_80031A1C(100);
            if (r >= 80) {
                goto off;
            }
            r /= 20;
            func_80011228(r);
            color.r = 0xFF;
            color.g = 0xFF;
            color.b = 0xFF;
            color.a = 0;
        } else if (D_80087A68 == 1) {
            color.r = 0x1F;
            color.g = 0x1F;
            color.b = 0x1F;
            color.a = 0;
            func_80011228(0);
        }
        func_8000EB68(D_80080C24, 0x3DE, 0x3E5, &color);
        D_80087A94 = 1;
        return;
    }
off:
    func_80011228(-1);
    D_80087A94 = 0;
}
