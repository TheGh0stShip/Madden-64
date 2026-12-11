typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;

typedef struct {
    char pad0[0x1C];
    s32 unk1C;
} Pos;

typedef struct {
    char pad0[0x21];
    u8 unk21;
    char pad22[2];
    Pos *unk24;
} Player;

typedef struct {
    s16 unk0;
    s16 unk2;
} Depth;

typedef struct {
    char pad0[0x17];
    u8 unk17;
    char pad18[0x20B8 - 0x18];
    u16 unk20B8;
    char pad20BA[0x20C4 - 0x20BA];
    u16 unk20C4;
    char pad20C6[0x20D4 - 0x20C6];
    Depth *unk20D4;
    char pad20D8[0x20E0 - 0x20D8];
    s16 unk20E0;
    char pad20E2[0x214C - 0x20E2];
} TeamData;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} PlayDef;

typedef struct {
    s32 count;
    u8 *entries[1];
} PlayList;

extern u16 func_80031A1C(u16);
extern s16 func_8003BF54(u16);
extern s16 func_8008F318(s16, u8, s16);
extern void func_8008F624(void);
extern void func_80091E2C(s16);
extern void func_800920B8(s16, s32);
extern void func_80092978(s16, s32);
extern void func_80093F14(s16);
extern void func_800AE7F0(u16);
extern void func_800AE87C(u16);
extern void func_800BDD70(Player *, s32);
extern void func_800D6118(void);
extern void func_800D61A0(void);
extern void func_800D62A8(void);
extern void func_800DC5C0(Player *);
extern u16 func_800DD524(s32);

extern u16 D_8006B7AA[];
extern PlayDef *D_80072720[];
extern s32 D_80080C10;
extern TeamData D_80080CE0[];
extern s32 D_80084F30;
extern s8 D_80085026;
extern Player *D_80085040[][22];
extern s16 D_80085280;
extern s16 D_800869D0[];
extern s16 D_80086C24[];
extern s8 D_80086DDC[];
extern s8 D_800876B8;
extern s32 D_800878A8[];
extern s8 D_800885E8;
extern s16 D_800886E0;
extern s16 D_80088AE4;
extern s16 D_800892D0;
extern s16 D_80089320;
extern s32 D_80089380[];
extern s16 D_80089518;
extern PlayList *D_800895DC;
#include "frame_delta.h"
extern s8 D_8008B2A8[];
extern s32 D_8008B360[];
extern s8 D_8008B618;
extern u16 D_8008B672;

void func_8008E73C(void) {
    s16 i;
    s16 k;
    s32 bits;
    s32 mask;
    s32 changed;
    s32 done;
    s16 r;
    Player *p;
    s32 play;
    s32 f;

    if (!(D_80080C10 & 0x10000000) && D_80086DDC[D_800886E0] == 1 && (D_80080C10 & 0x800)) {
        if (D_80085280 != 0) {
            if (D_800869D0[D_800886E0] != 0) {
                s32 cur = D_800878A8[(s16)(D_80085280 & ~0xC0)];

                D_80089380[(s16)(D_80085280 & ~0xC0)] = cur;
                func_80092978(D_800886E0, cur & ~D_8008B360[D_800886E0]);
                if (D_800869D0[D_800886E0] != 0) {
                    D_80086C24[D_800886E0] -= D_8008A5B4;
                    if (D_80086C24[D_800886E0] < 0) {
                        func_800AE87C(D_800886E0);
                    }
                }
            } else {
                s16 idx = D_80085280 & ~0xC0;
                s32 avail = D_800878A8[idx] & ~D_80089380[idx];

                if (avail & D_80072720[D_8008B2A8[idx]]->unk0) {
                    D_800869D0[D_800886E0] = -1;
                    D_8008B360[D_800886E0] = D_800878A8[idx];
                    func_800AE7F0(D_800886E0);
                    D_80089380[(s16)(D_80085280 & ~0xC0)] = D_800878A8[(s16)(D_80085280 & ~0xC0)];
                    D_80086C24[D_800886E0] = 0xF0;
                } else if (avail & 0x10) {
                    D_80089380[idx] = D_800878A8[idx];
                    if (D_800876B8 == 1) {
                        func_800D61A0();
                    } else {
                        func_800D6118();
                    }
                }
            }
            D_8008B360[D_800886E0] = D_800878A8[(s16)(D_80085280 & ~0xC0)];
        } else {
            D_80086C24[D_800886E0] -= D_8008A5B4;
            if (D_80086C24[D_800886E0] < 0) {
                if (D_800869D0[D_800886E0] != 0) {
                    func_800AE87C(D_800886E0);
                    D_800892D0 = 0;
                    D_80086C24[D_800886E0] = 0x1E;
                } else {
                    done = 0;
                    if (D_80085026 == 1) {
                        changed = 0;
                        if (D_80089320 != -1 &&
                            (D_80080CE0[D_800886E0].unk17 + func_8003BF54(D_800886E0) * 30 > func_80031A1C(0x140) ||
                             D_80080CE0[D_800886E0].unk20E0 == 15)) {
                            r = func_800DD524(0);
                            if ((*D_800895DC->entries[r & 0x1FFF] & 0x1F) != D_80080CE0[D_800886E0].unk20E0) {
                                changed = 1;
                            }
                            D_80086C24[D_800886E0] = func_80031A1C((0xFF - D_80080CE0[D_800886E0].unk17) >> 3) + 0x14;
                            if (changed == 1) {
                                func_800AE7F0(D_800886E0);
                                D_80085026 = 0;
                                D_80086C24[D_800886E0] = 0x3C;
                                D_800869D0[D_800886E0] = -1;
                            }
                            i = D_8006B7AA[1];
                            D_8006B7AA[1] = r;
                            D_80080CE0[D_800886E0].unk20E0 = *D_800895DC->entries[r & 0x1FFF] & 0x1F;
                            done = 1;
                            func_80093F14(D_800886E0);
                            r = D_8006B7AA[1];
                            D_8006B7AA[1] = i;
                            D_80080CE0[D_800886E0].unk20B8 = r;
                            D_80080CE0[D_800886E0].unk20C4 = 0xFFFF;
                            func_800920B8(D_800886E0, 0);
                        }
                        D_80085026 = 0;
                    }
                    if (done == 0) {
                        r = func_800DD524(2);
                        if (r != 0) {
                            func_800AE7F0(D_800886E0);
                            D_80086C24[D_800886E0] = 0x3C;
                            i = D_8006B7AA[1];
                            play = r & 0x7FFF;
                            D_8006B7AA[1] = play;
                            D_80080CE0[D_800886E0].unk20E0 = *D_800895DC->entries[play & 0x1FFF] & 0x1F;
                            func_80093F14(D_800886E0);
                            r = D_8006B7AA[1];
                            D_8006B7AA[1] = i;
                            D_800869D0[D_800886E0] = -1;
                            D_80080CE0[D_800886E0].unk20B8 = r;
                            D_80080CE0[D_800886E0].unk20C4 = 0xFFFF;
                            func_800920B8(D_800886E0, 0);
                        } else {
                            D_80086C24[D_800886E0] = func_80031A1C((0xFF - D_80080CE0[D_800886E0].unk17) >> 3) + 0x14;
                        }
                    }
                }
            }
        }
    } else {
        D_8008B360[D_800886E0] = D_800878A8[(s16)(D_80085280 & ~0xC0)];
    }

    if (D_80089320 == -1) {
        if (D_80086DDC[D_800886E0] == 0) {
            func_80091E2C(D_800886E0);
        }
        for (i = 0; i < (D_8008B672 >> 1); i++) {
            f = D_80085040[D_800886E0][i]->unk21;
            if ((f & 0xC0) == 0x40) {
                if (i == D_80080CE0[D_800886E0].unk20D4->unk2) {
                    bits = D_800878A8[f & ~0xC0];
                    D_80089380[f & ~0xC0] = bits;
                    if (bits & D_80072720[D_8008B2A8[D_80085040[D_800886E0][i]->unk21 & ~0xC0]]->unk8) {
                        if (func_8008F318(D_800886E0, f, i)) {
                            if (D_800869D0[3] < 0) {
                                func_8008F624();
                            }
                            D_80089380[D_80085040[D_800886E0][i]->unk21 & ~0xC0] =
                                (bits | D_80072720[D_8008B2A8[D_80085040[D_800886E0][i]->unk21 & ~0xC0]]->unk8) & ~0xF00;
                            D_800878A8[D_80085040[D_800886E0][i]->unk21 & ~0xC0] = bits;
                        }
                    }
                } else {
                    k = f & ~0xC0;
                    bits = D_800878A8[k] & ~D_80089380[k];
                    mask = D_80072720[D_8008B2A8[k]]->unk8;
                    if (bits & mask) {
                        D_80089380[k] = bits | mask;
                        func_800BDD70(D_80085040[D_800886E0][i], D_80085040[D_800886E0][i]->unk21 & 0x3F);
                    }
                }
            }
        }
    } else {
        if (D_80086DDC[D_800886E0] == 0) {
            func_80091E2C(D_800886E0);
            func_800D62A8();
        }
        if (D_80086DDC[D_80088AE4] == 1 && D_80089518 != -1 && D_800885E8 == 1) {
            p = D_80085040[D_80088AE4][D_80089518];
            if (D_8008B618 == 0) {
                if (p->unk24->unk1C < D_80084F30 - 0x180000) {
                    D_8008B618 = 1;
                    func_800D62A8();
                }
            } else if (D_80084F30 + 0x180000 < p->unk24->unk1C) {
                D_8008B618 = 0;
                func_800D62A8();
            }
        }
        for (i = 0; i < (D_8008B672 >> 1); i++) {
            func_800DC5C0(D_80085040[D_800886E0][i]);
            if ((D_80085040[D_800886E0][i]->unk21 & 0xC0) == 0x40) {
                k = D_80085040[D_800886E0][i]->unk21 & 0x3F;
                bits = D_800878A8[k] & ~D_80089380[k];
                mask = D_80072720[D_8008B2A8[k]]->unk8;
                if (bits & mask) {
                    D_80089380[k] = D_800878A8[k] | mask;
                    func_800BDD70(D_80085040[D_800886E0][i], D_80085040[D_800886E0][i]->unk21 & 0x3F);
                }
            }
        }
    }
}
