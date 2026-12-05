#include "types.h"

/* Picks the controller that pressed start (button 0x1000) or lost its
 * connection among the active ports in D_80089490 (falling back to any port
 * when none is assigned), then either records it for the pending menu state
 * (state 2 -> 3) or opens the pause handling for it. */

extern s16 D_8008A5B0;
extern s16 D_800876DC;
extern u16 D_8006B7A8[];
extern s16 D_8006B7C0;
extern s32 D_80089490[];
extern u16 D_80089598[];
extern u8 D_80084FA8;
extern s16 D_80086DA8;
extern s32 D_80080C10;
extern u8 D_80088098;
s32 func_80030DF0(void);
s32 func_80030B54(s16);
s32 func_80030740(s16);
void func_800B0F38(s16);

void func_800B5434(void) {
    s16 i;
    s16 sel;
    s32 entry;
    s16 port;

    if (D_8008A5B0 == 4 && (func_80030DF0() & 0xFF3F)) {
        D_800876DC = 7;
    }
    if ((D_8006B7A8[0] == 0 || D_8006B7A8[0] == 2) && D_800876DC != 7) {
        sel = -1;
        for (i = 0; D_80089490[i] != -1; i++) {
            entry = D_80089490[i];
            port = entry;
            if ((func_80030B54(port) & 0x1000) || func_80030740(port) == 0) {
                sel = entry;
                D_80084FA8 = D_80089598[port];
            }
        }
        if (D_80089490[0] == -1 && sel == -1) {
            for (i = 0; i < D_80086DA8; i++) {
                if (func_80030B54(i) & 0x1000) {
                    sel = i;
                    D_80084FA8 = 0;
                }
            }
        }
        if (sel != -1 && !(D_80080C10 & 0x10000)) {
            if (D_8006B7A8[0] == 2) {
                D_8006B7C0 = sel;
                D_8006B7A8[0] = 3;
            } else {
                D_80088098 = 1;
                func_800B0F38(sel);
            }
        }
    }
}
