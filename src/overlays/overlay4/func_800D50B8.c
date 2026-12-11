#include "types.h"
#include "fixmul.h"

typedef struct {
    u8 unk_00[0x1C];
    s32 unk_1C;
    s32 unk_20;
    s32 unk_24;
    s32 unk_28;
    s32 unk_2C;
    s32 unk_30;
    s32 unk_34;
    u8 unk_38[8];
    s32 unk_40;
} Ball;

typedef struct {
    u8 unk_00[0x1C];
    s32 unk_1C;
    s32 unk_20;
    u8 unk_24[8];
    s32 unk_2C;
    s32 unk_30;
} Body;

typedef struct {
    u8 unk_00[0xC];
    u16 unk_0C;
    u8 unk_0E[0x16];
    Body *unk_24;
} Player;

extern Ball *D_80086178;
extern s32 D_8008A058;
typedef struct {
    u8 unk_00;
    u8 unk_01;
    s16 unk_02;
    s16 unk_04;
    u8 unk_06[6];
    s32 unk_0C;
} Pass;

extern Pass D_80087AB0;
extern s32 D_80087A70[2];
extern s32 D_80088714;
extern s16 D_800878D2;
extern s16 D_80086CB2;
extern u16 D_8008A5B2;
extern Player *D_8008A3DC;
extern u8 D_8008799E;

s32 func_8002E99C(s32);
void func_800C61E8(Player *);
void func_800C0DD4(Player *);
void func_800C5F80(void);
void func_800C67CC(s32, s32);

void func_800D3818(Player *player) {
    s32 vec[3];
    s32 dist;
    s32 speed;

    D_80086178->unk_20 -= 0x100000;
    vec[0] = player->unk_24->unk_1C - D_80086178->unk_1C;
    vec[1] = player->unk_24->unk_20 - D_80086178->unk_20;
    dist = func_8002E99C(FIXMUL8(vec[0] >> 4, vec[0] >> 4) + FIXMUL8(vec[1] >> 4, vec[1] >> 4)) >> 14;
    if (dist < 8) {
        func_800C61E8(player);
        func_800C0DD4(player);
        D_80087AB0.unk_00 = 4;
        D_80087AB0.unk_0C = D_8008A058;
        D_80087AB0.unk_02 = D_80086178->unk_1C >> 16;
        D_80087AB0.unk_04 = D_80086178->unk_20 >> 16;
        func_800C5F80();
        return;
    }
    dist = dist * 5 / 6;
    vec[0] += player->unk_24->unk_2C * dist;
    vec[1] += player->unk_24->unk_30 * dist;
    D_80087A70[0] = vec[0] + D_80086178->unk_1C;
    D_80087A70[1] = vec[1] + D_80086178->unk_20;
    D_80086178->unk_24 = 0x50000;
    D_80086178->unk_2C = vec[0] / dist;
    speed = dist * D_80086178->unk_40;
    D_80086178->unk_30 = vec[1] / dist;
    D_80088714 = 0;
    D_800878D2 = 0;
    D_80086CB2 = dist;
    D_8008A5B2 = 9;
    D_80086178->unk_34 = speed / 2 + 0x8888;
    func_800C67CC(0xCC, 0);
    D_8008A3DC = player;
    D_8008799E = player->unk_0C;
}
