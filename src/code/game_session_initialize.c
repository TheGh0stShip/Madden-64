typedef signed char s8; typedef unsigned char u8; typedef signed short s16; typedef unsigned short u16;
typedef signed int s32; typedef unsigned int u32; typedef signed long long s64;

typedef struct SessionCfg {
    s32 unk00;      /* 0x00 */
    s16 pad04;
    u16 unk06;      /* 0x06 */
    s32 unk08;      /* 0x08 */
    s32 unk0C;      /* 0x0C */
    s32 pad10;
    s32 unk14;      /* 0x14 */
    s32 unk18;      /* 0x18 */
    s16 unk1C;      /* 0x1C */
    u16 unk1E;      /* 0x1E */
    u16 unk20;      /* 0x20 */
    s8 pad22;
    s8 unk23;       /* 0x23 */
    s8 pad24;
    s8 unk25;       /* 0x25 */
    s16 pad26;
    s32 unk28;      /* 0x28 */
    u16 unk2C;      /* 0x2C */
    s16 pad2E;
} SessionCfg;

typedef struct SceneParams {
    s16 unk00;
    s16 unk02;
    s32 unk04;
    s16 unk08;
    s16 unk0A;
    void *unk0C;
    s32 unk10;
    s32 pad14;
    s32 unk18;
    u16 unk1C;
} SceneParams;

typedef struct Clock { u8 pad[0x16]; u16 unk16; } Clock;
typedef struct Scene { u8 pad[8]; Clock *clock; } Scene;
typedef struct Disp { u8 pad[0x206]; u16 flags; } Disp;

extern u16 func_8000BEF8(void);
extern void func_8000BEE8(s32);
extern void func_80031A78(void);
extern void func_8003C7E4(s32, s32);
extern s16 func_800356C4(void *, s32);
extern void func_8002FE58(void);
extern void func_8000B2E0(void *);
extern void func_8000C930(void *, s32, s32, s32);
extern Disp *func_8000B6F8(s32, s32);
extern void func_8000C940(void *, s32, s32);
extern void func_8000C964(void *, s32, s32);
extern void func_8000D2C0(void *);
extern s32 func_8000D5BC(s32, s32, s32);
extern void func_8000C898(void *, s32);
extern void func_8000CB78(void *, s32, s32);
extern void func_8000B7A4(void *, s32);
extern void func_800334B8(void);
extern Scene *func_8000D740(s32, s32, SceneParams *);
extern void func_8002CB18(s32 *);
extern void func_8003C8E0(void *, s32, s32, s32);
extern void func_8003D158(s32);
extern void func_8003D2D4(s32, s32);
extern void func_800457F8(s32);
extern void func_8000CE10(void *, s32, s32);
extern void func_8000BF08(void);
extern void func_80031A98(void);
extern void func_80030910(void);
extern void func_8004583C(void);
extern s32 func_80030DF0(void);
extern void func_80041620(Scene *, s32);
extern void func_800458F8(void);
extern void func_8003D78C(s32);
extern void func_8003CA4C(void);
extern void func_8000BE80(void);
extern void func_8000D998(s32, Scene *);
extern void func_80035A7C(u16);
extern void func_8000D4AC(void);
extern void func_8000B7E4(void *);
extern void func_8000B614(void);

extern u8 func_80000420[];
extern u8 func_8000041C[];
extern u8 D_80069A30[];
extern u8 D_8008B3D0[];
extern u8 D_800696F0[];
extern Disp *D_80088090;
extern s32 D_80087A64;
extern SessionCfg D_8006A520[];
extern s32 D_8008A6D0[];

#include "fixmul.h"

void game_session_initialize(s32 idx, s8 skip) {
    SceneParams p;
    u16 saved;
    s16 res;
    u16 end;
    Scene *scene;
    Clock *clock;
    s32 done1;
    s32 done2;

    saved = func_8000BEF8();
    func_8000BEE8(4);
    func_80031A78();
    func_8003C7E4(0, 3);
    res = func_800356C4(func_80000420, 0x648);
    func_8002FE58();
    func_8000B2E0(D_80069A30);
    func_8000C930(D_8008B3D0, 0, 0, 0);
    D_80088090 = func_8000B6F8(4, 5);
    func_8000C940(D_80088090, 0, 0);
    func_8000C964(D_80088090, 0x140, 0xF0);
    func_8000D2C0(D_800696F0);
    D_80087A64 = func_8000D5BC(0, 0, 0);
    func_8000C898(D_80088090, D_80087A64);
    func_8000CB78(D_80088090, 0, 0);
    func_8000B7A4(D_80088090, 0x12C);
    func_800334B8();
    p.unk0A = 2;
    p.unk0C = D_80088090;
    p.unk04 = D_8006A520[idx].unk08;
    p.unk08 = D_8006A520[idx].unk00;
    p.unk00 = res;
    p.unk02 = res;
    p.unk10 = D_8006A520[idx].unk0C;
    p.unk18 = D_8006A520[idx].unk28;
    p.unk1C = D_8006A520[idx].unk2C;
    end = D_8006A520[idx].unk06;
    scene = func_8000D740(D_80087A64, 0x10, &p);
    clock = scene->clock;
    func_8002CB18(D_8008A6D0);
    D_8008A6D0[0] = FIXMUL(D_8008A6D0[0], 0x1000);
    D_8008A6D0[1] = FIXMUL(D_8008A6D0[1], 0x1000);
    D_8008A6D0[2] = FIXMUL(D_8008A6D0[2], 0x1000);
    D_8008A6D0[3] = FIXMUL(D_8008A6D0[3], 0x1000);
    D_8008A6D0[4] = FIXMUL(D_8008A6D0[4], 0x1000);
    D_8008A6D0[5] = FIXMUL(D_8008A6D0[5], 0x1000);
    D_8008A6D0[6] = FIXMUL(D_8008A6D0[6], 0x1000);
    D_8008A6D0[7] = FIXMUL(D_8008A6D0[7], 0x1000);
    D_8008A6D0[8] = FIXMUL(D_8008A6D0[8], 0x1000);
    if (D_8006A520[idx].unk1C != 0) {
        func_8003C8E0(func_8000041C, 0xB1C, 0x42, 1);
        func_8003D158(D_8006A520[idx].unk1C);
    }
    if (D_8006A520[idx].unk14 != 0) {
        func_8003D2D4(D_8006A520[idx].unk14, 0);
    }
    if (D_8006A520[idx].unk18 != 0) {
        func_800457F8(D_8006A520[idx].unk18);
    }
    if (D_8006A520[idx].unk20 & 1) {
        func_8000CE10(D_80088090, 0, D_8006A520[idx].unk23);
    }
    done1 = 0;
    func_8000BF08();
    done2 = 0;
    func_8000BF08();
    func_8000BF08();
    func_80031A98();
    func_80030910();
    while (clock->unk16 < end && (((D_80088090->flags >> 3) & 1) & (done2 ^ 1))) {
            func_8004583C();
            func_8000BF08();
            func_80030910();
            if (D_8006A520[idx].unk20 & 2) {
                s32 ge = clock->unk16 >= D_8006A520[idx].unk1E;
                if (ge & (done1 ^ 1)) {
                    func_8000CE10(D_80088090, 0, D_8006A520[idx].unk25);
                    done1 = 1;
                }
            }
            if (skip != 0 && (func_80030DF0() & 0x1000)) {
                done2 = 1;
            }
    }
    func_80041620(scene, 0);
    func_8000BF08();
    func_8000BF08();
    func_8000BF08();
    if (D_8006A520[idx].unk18 != 0) {
        func_800458F8();
    }
    if (D_8006A520[idx].unk14 != 0) {
        func_8003D78C(D_8006A520[idx].unk14);
    }
    if (D_8006A520[idx].unk1C != 0) {
        func_8003CA4C();
    }
    func_8000BEE8(saved);
    func_8000BE80();
    func_8000D998(D_80087A64, scene);
    func_80035A7C(res);
    func_8000D4AC();
    func_8000B7E4(D_80088090);
    func_8000B614();
    func_800334B8();
}
