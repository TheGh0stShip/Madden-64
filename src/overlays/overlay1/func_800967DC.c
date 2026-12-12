#include "types.h"

typedef struct {
    u16 a;
    u16 b;
} Pair;
typedef struct {
    Pair unk0[3];
    Pair unkC[6];
    s32 unk24;
    s16 unk28;
    u8 pad[0x214C - 0x2A];
} Team;
typedef struct {
    u8 pad[0x21];
    u8 unk21;
} Obj;
typedef struct {
    Obj *obj;
    u8 pad[0x54];
} TeamObj;
extern Team D_80082D98[];
extern TeamObj D_80085040[];
extern s16 D_80089320;
extern s16 D_80088AE4;
extern s32 *D_800895DC;
extern u32 D_80080C10;
extern u16 D_800857B2;
extern s32 D_800880F0[];
extern s16 D_8006B7AA[2];
extern s16 D_8006B7BC[2];
extern void func_800BEE28(void);
extern void func_800DD6EC(void);
extern void func_800BFF60(s32);
extern void func_800BFF9C(void *, u16);
extern void func_800BE784(void);
extern void func_80092830(s16);
/* The single-iteration wrapper preserves the original scheduler boundary. */
void func_800920B8(s16 team, u16 which) {
    s16 old;
    s32 idx;
    s32 sel;
    s16 j;
    s32 mask;
    Obj *obj;
    func_800BEE28();
    if (D_80089320 != (-1)) {
        if (D_80088AE4 == team) {
            D_8006B7AA[0] = D_80082D98[team].unk0[which].b;
            old = D_8006B7BC[0];
            D_80082D98[team].unk24 = D_800895DC[(0x1FFF & D_8006B7AA[0]) + 1];
            D_8006B7BC[0] = D_80082D98[team].unkC[which].b;
            if ((old == 1) && (D_80080C10 & 2)) {
                if (!(D_80085040[team].obj->unk21 & 0xC0)) {
                    func_800DD6EC();
                    idx = (s16) (D_800857B2 & (~0xC0));
                    func_800BFF60(D_800880F0[idx]);
                    func_800BFF9C(D_80085040[D_80088AE4].obj, idx & (~0xC0));
                } else {
                    func_800DD6EC();
                    do {
                        mask = ~0xC0;
                    } while (0);
                    obj = D_80085040[D_80088AE4].obj;
                    j = D_800857B2 & mask;
                    sel = D_800880F0[j];
                    idx = (s16) (mask & obj->unk21);
                    D_800880F0[idx] = 0;
                    D_800880F0[j] = 0;
                    func_800BFF9C((void *) sel, idx);
                    func_800BFF9C(obj, D_800857B2 & mask);
                }
            }
            func_800BE784();
        } else {
            D_8006B7AA[1] = D_80082D98[team].unk0[which].a;
            D_80082D98[team].unk24 = D_800895DC[(D_8006B7AA[1] & 0x1FFF) + 1];
            D_8006B7BC[1] = -1;
        }
    }
    else
        if (D_80088AE4 == team) {
        if (D_80080C10 & 2) {
            switch (which) {
                case 1:
                    D_8006B7AA[0] = 0x56;
                    D_8006B7BC[0] = 9;
                    break;

                case 0:

                case 2:
                    D_8006B7AA[0] = 0x59;
                    D_8006B7BC[0] = 0x27;
                    break;

            }

            D_80082D98[team].unk24 = D_800895DC[1 + (D_8006B7AA[0] & 0x1FFF)];
        } else {
            D_8006B7AA[0] = D_80082D98[team].unk0[which].b;
            D_80082D98[team].unk24 = D_800895DC[(0x1FFF & D_8006B7AA[0]) + 1];
            if (D_8006B7AA[0] == 0x59) {
                D_8006B7BC[0] = 0x27;
            } else {
                D_8006B7BC[0] = 9;
            }
        }
    } else {
        if (D_80080C10 & 4) {
            switch (which) {
                case 1:
                    D_8006B7AA[1] = 0x51;
                    D_8006B7BC[1] = 6;
                    break;

                case 0:

                case 2:
                    D_8006B7AA[1] = 0x55;
                    D_8006B7BC[1] = 0x24;
                    break;

            }

            D_80082D98[team].unk24 = D_800895DC[(D_8006B7AA[1] & 0x1FFF) + 1];
            D_80082D98[team].unk28 = D_8006B7BC[1];
        } else {
            D_8006B7AA[1] = D_80082D98[team].unk0[which].a;
            D_80082D98[team].unk24 = D_800895DC[(D_8006B7AA[1] & 0x1FFF) + 1];
            if (!(D_8006B7AA[1] == 0x55)) {
                D_8006B7BC[1] = 6;
            } else {
                D_8006B7BC[1] = 0x24;
            }
        }
    }
    func_80092830(team);
}
