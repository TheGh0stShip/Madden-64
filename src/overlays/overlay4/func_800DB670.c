#include "types.h"

typedef struct {
    u8 unk_00[0x14];
    s32 unk_14;
    u8 unk_18[0x8];
    s32 unk_20;
    u8 unk_24[0x8];
    s32 unk_2C;
    s32 unk_30;
} Body;

typedef struct {
    u8 unk_00[0x15];
    u8 unk_15;
    u8 unk_16[0x8];
    u8 unk_1E;
    u8 unk_1F[0x5];
    Body *unk_24;
    u8 unk_28[0x3D];
    u8 unk_65;
    u8 unk_66[0x26];
    s32 unk_8C;
    s32 unk_90;
    s32 unk_94;
    s32 unk_98;
} Player;

typedef struct {
    u8 unk_00[0x1C];
    s32 x;
    s32 y;
    s32 unk_24;
} Camera;

typedef struct {
    u8 unk0;
    s16 unk2;
    s16 unk4;
    u8 unk6[0x6];
    Player *unkC;
} Event;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Point;

u16 func_80031A1C(s32);
void func_8003CF78(s32, s32);
void func_8004192C(s32);
void func_800B8F9C(u16);
void func_800BE784(s32);
void func_800C0018(Player *, s32, s32);
u16 func_800C0BBC(Player *, s32);
void func_800C1400(s16);
void func_800C5F80(void);
void func_800C6330(s32);
void func_800C6920(void);
void func_800C70C4(Point *, s32);
void func_800DC24C(s32);
extern s16 D_8006B7AC;
extern u32 D_80080C10;
extern Camera *D_80086178;
extern u16 D_80086CB2;
extern s16 D_800876DC;
extern s16 D_80087904;
extern u16 D_80087A60;
extern u16 D_80087AAC;
extern Event D_80087AB0;
extern s16 D_80088AE4;

s32 func_800DB670(Player *player) {
    Point pt;
    s32 y;
    s32 x;
    s32 r;
    s32 t;
    u16 state;

    if (player->unk_90 == 0) {
        y = player->unk_24->unk_20 - player->unk_8C;
        if (y >= 0) {
            y >>= 16;
            y -= y >> 2;
            if (player->unk_98 >= 0) {
                y -= 8;
                if (y < 0) {
                    y = -y;
                    y *= 4;
                }
                y = -y;
                y += 0x30;
                player->unk_98 = y;
            }
            func_800C0018(player, 0x900, 0);
            return 0;
        }
        state = func_800C0BBC(player, 0x20300);
        if (state == 2 || state == 3) {
            func_800C0BBC(player, 0x35);
            player->unk_24->unk_14 |= 0x40000;
        }
        player->unk_24->unk_2C = 0;
        player->unk_24->unk_30 = 0;
        player->unk_90 = -0xF;
        return 0;
    }
    r = player->unk_24->unk_14;
    if ((r & 0x20000) == 0) {
        return 0;
    }
    if (r & 0x40000) {
        func_8003CF78(0x16, 0xA);
        D_80086178->unk_24 = 0x100000;
        func_800C6330(4);
        func_8004192C(0);
        D_80080C10 = (D_80080C10 & ~0x01000080) | 9;
        D_80087904 = D_80087A60 - D_80087AAC + (s16)D_80087A60 * (D_800876DC - 1);
        if (D_80080C10 & 0x2000) {
            y = player->unk_98 & 0x7FFF;
            y = -y * 20;
            y += 0xA0;
            if (y >= -0xE0) {
                y = -0xE0;
            }
            if (y >= -0x140) {
                D_80086178->unk_24 = 2;
                y -= func_80031A1C(0x80);
            } else {
                y -= func_80031A1C(0x60);
                y -= 0x100;
                y -= (player->unk_15 + (player->unk_15 >> 1)) << 16;
            }
            x = player->unk_94 * 3 / 2;
            pt.y = y << 16;
            pt.x = x << 16;
            func_800BE784(x);
        } else {
            if (player->unk_65 == 0) {
                y = func_80031A1C(0x50) - 0x380;
                t = func_80031A1C(0x85);
                y -= player->unk_15;
                x = t - 0x42;
                if (D_8006B7AC == 0x51) {
                    x = t + 0xBE;
                } else if (D_8006B7AC == 0x52) {
                    x = t - 0x142;
                }
            } else {
                y = func_80031A1C(0x40) - 0xC0;
                x = func_80031A1C(0x64) + 0x78;
                if (player->unk_65 == 0xFF) {
                    x = -x;
                }
            }
            pt.x = x << 16;
            pt.y = y << 16;
        }
        D_80080C10 |= 0x08000008;
        func_800C70C4(&pt, 0x19);
        func_800B8F9C(D_80086CB2);
        func_800C6920();
        D_80087AB0.unk0 = 0xD;
        D_80087AB0.unk2 = D_80086178->x >> 16;
        D_80087AB0.unk4 = D_80086178->y >> 16;
        D_80087AB0.unkC = player;
        func_800C5F80();
        func_800C1400(D_80088AE4);
        D_80080C10 |= 8;
        func_800DC24C(player->unk_1E ^ 1);
        return 1;
    }
    return 0;
}
