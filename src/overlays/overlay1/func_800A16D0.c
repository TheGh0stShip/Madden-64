#include "types.h"

typedef struct {
    char pad0[0x6A];
    s16 unk6A;
} Unk8;

typedef struct {
    char pad0[0x8];
    Unk8 *unk8;
    char padC[0x24 - 0xC];
    s32 unk24;
    char pad28[0x2C - 0x28];
    char unk2C[4];
} Unk24;

typedef struct {
    char pad0[0x1C];
    s32 x;
    s32 y;
} Unk6178;

typedef struct {
    char pad0[0x1E];
    u8 unk1E;
    char pad1F[0x24 - 0x1F];
    Unk24 *unk24;
    char pad28[0x2C - 0x28];
    s32 unk2C;
    s16 unk30;
} Player;

extern void func_8003CEB8(s32, s32, s32, s32);
extern void func_8004192C(s32);
extern void func_8009BD04(s32);
extern s32 func_800A29C0(Player *);
extern s16 func_800B9208(void *);
extern void func_800C5F80(void);

extern s32 D_80080C10;
extern s32 D_80084F50;
extern s32 D_800857EC;
extern s32 D_800857F4;
extern Unk6178 *D_80086178;
typedef struct {
    u8 unk0;
    u8 unk1;
    s16 unk2;
    s16 unk4;
    s32 unk8;
    void *unkC;
} SfxReq;
extern SfxReq D_80087AB0;
extern s16 D_800894FC;
extern Player *D_8008A058;
extern u16 D_8008A5B2;

void func_8009CFAC(void *arg0) {
    s16 vol;
    s16 angle;

    if (D_800894FC != 0) {
        return;
    }
    /* The calls below use a fixed volume even though this calculation runs first. */
    if (D_8008A058 != 0) {
        vol = (s32)D_8008A058->unk24->unk8->unk6A / 10;
    } else {
        vol = 16;
    }
    if (vol < 1) {
        vol = 1;
    } else if (vol > 16) {
        vol = 16;
    }
    if (D_8008A058 != 0) {
        if (D_8008A058->unk30 > 40) {
            func_8003CEB8(0x15, 0x3C, 0x7F, 0x10);
        } else {
            func_8003CEB8(0x14, 0x3C, 0x7F, 0x10);
        }
        if (D_8008A058->unk1E == 0) {
            func_8004192C(1);
        }
    } else {
        func_8003CEB8(0x12, 0x3C, 0x7F, 0x10);
    }
    D_80087AB0.unk0 = 0x1E;
    D_80087AB0.unk2 = (D_80086178->x >> 16);
    D_80087AB0.unk4 = (D_80086178->y >> 16);
    D_80087AB0.unkC = arg0;
    if (D_8008A058 != 0) {
        if (D_80080C10 & 0x02000000) {
            D_80087AB0.unk0 = 0x19;
            D_80087AB0.unk2 = (D_80086178->x >> 16);
            D_80087AB0.unk4 = 800;
            D_80087AB0.unkC = D_8008A058;
            func_800C5F80();
            func_8009BD04(3);
            return;
        }
        if (func_800A29C0(D_8008A058) < D_80084F50 && D_80084F50 != 0x80000000) {
            D_80087AB0.unk4 = D_80084F50 >> 16;
            angle = D_800857F4;
            D_80087AB0.unk1 = (u16)(angle >> 5);
            if (D_800857EC != 0xB0006) {
                if (((angle + 0x3FF) & 0xFFF) < 0x7FF) {
                    D_80087AB0.unk8 = D_8008A058->unk24->unk24 + 0xC0000;
                } else {
                    D_80087AB0.unk8 = 0x50000;
                }
            } else {
                D_80087AB0.unk8 = 0;
            }
        } else if (D_8008A058->unk2C != 0xB0006) {
            angle = func_800B9208(D_8008A058->unk24->unk2C);
            D_80087AB0.unk1 = (u16)(angle >> 5);
            if (((angle + 0x3FF) & 0xFFF) < 0x7FF) {
                D_80087AB0.unk8 = D_8008A058->unk24->unk24 + 0xE0000;
            } else {
                D_80087AB0.unk8 = 0x50000;
            }
        } else {
            D_80087AB0.unk1 = 0;
            D_80087AB0.unk8 = 0;
            D_80087AB0.unk4 = func_800A29C0(D_8008A058) >> 16;
        }
    } else {
        D_80087AB0.unk1 = 0xFF;
        D_80087AB0.unk8 = D_8008A5B2;
    }
    func_800C5F80();
}
