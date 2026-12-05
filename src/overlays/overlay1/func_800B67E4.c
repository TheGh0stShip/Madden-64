#include "types.h"

typedef struct {
    u8 pad0[8];
    u16 unk8;
    u16 unkA;
} Ticker;

extern Ticker *D_800718E8;
extern s16 D_800718E4;
extern s32 D_8008AFC0;
extern volatile u16 D_8008A5B4;
extern s16 D_8007A244;
void func_800B3548(u16);
void func_800B3A58(u16);
void func_800B3E78(u16);

void func_800B67E4(void) {
    Ticker *p;
    u16 v;
    u16 w;

    if (D_800718E8 != 0 && D_800718E4 == 1) {
        D_8008AFC0 += D_8008A5B4;
        if (D_8008AFC0 != 0) {
            D_8008AFC0 -= 2;
            if ((u32)D_8008AFC0 >= 2) {
                D_8008AFC0 = D_800718E4;
            }
            func_800B3548(D_800718E8->unkA);
            v = D_800718E8->unkA;
            if (v % 8 == 0) {
                w = v / 8;
                func_800B3A58(w);
            } else {
                w = v - v / 8 - 1;
                func_800B3E78(w);
            }
            p = D_800718E8;
            p->unkA++;
            if (p->unkA == 0x250) {
                p->unk8 = 8;
                p->unkA = 0;
            } else if (p->unkA == p->unk8) {
                p->unk8 += 8;
                if (p->unk8 >= 0x250) {
                    p->unk8 = 8;
                }
            }
            D_8007A244 = 0;
        } else {
            D_8007A244 = D_8008A5B4;
        }
    }
}
