#include "types.h"

/* Updates the menu cursor state: resets the cursor tracker when the selection changes or a
   button mask is held, derives the vertical offset from a clamped step, and records the inputs. */

extern s32 D_80080C10;
extern s16 D_800876DC;
extern u16 D_80087904;
extern u16 D_80087A60;
extern u16 D_80087AAC;
extern s16 D_80088AE4;
extern s8 D_80088AE8;
extern s16 D_80088AEA[];
extern s16 D_80088AEC;
extern u16 D_80088AEE;
extern s16 D_80088AF0;
extern u8 D_80088AF3;
extern s8 D_80088AF4;
extern s8 D_80088AF5;
extern s8 D_80088AF6;
extern s8 D_80088AF7;
extern u8 D_800892A4;
extern s16 D_80089320;
extern void menu_cursor_state_initialize(u8 *);

void menu_cursor_update(s8 arg0, s8 arg1, s8 arg2, s8 arg3)
{
    s8 step;
    u8 *cursor;
    s32 state;

    if (arg3 == 0) {
        step = 1;
    } else {
        step = arg3 & ~arg3 >> 31;
    }
    if (D_80089320 == 0) {
        return;
    }
    cursor = &D_800892A4;
    state = *cursor;
    if (state < 7) {
        if (state >= 4) {
            if (D_80088AE4 != D_80088AF3 || (D_80080C10 & 0x800001) != 0) {
                *cursor = 0;
            }
        }
    }
    switch ((u8)arg2) {
    case 8:
        menu_cursor_state_initialize(cursor);
        D_80088AEC = 0x320;
        D_80088AEA[0] = 0x320;
        D_80088AE8 = 1;
        break;
    case 5:
        if (D_80088AE4 != D_80088AF3 || (D_80080C10 & 0x800001) != 0) {
            D_800892A4 = 0;
            menu_cursor_state_initialize(cursor);
        }
        D_80088AEA[0] = 0x320 - ((s32)(step << 24) >> 20);
        D_80088AEE = D_80087904;
        if (D_80089320 != -1) {
            D_80088AE8 = 0;
        } else {
            D_80088AE8 = 1;
        }
        D_80088AEC = 0x320;
        break;
    case 7:
        break;
    default:
        D_80088AEC = 0x320;
        break;
    case 3:
    case 4:
    case 6:
    case 10:
    case 11:
    case 12:
        menu_cursor_state_initialize(cursor);
        D_80088AEA[0] = 0x320 - ((s32)(step << 24) >> 20);
        D_80088AEE = D_80087904;
        if (D_80089320 != -1) {
            D_80088AE8 = 0;
        } else {
            D_80088AE8 = 1;
        }
        D_80088AEC = 0x320;
        break;
    }
    if (D_80088AEA[0] >= 0x320) {
        D_80088AEA[0] = 0x320;
    }
    D_80088AF4 = arg0;
    D_80088AF5 = arg1;
    D_80088AF6 = arg2;
    D_80088AF7 = step;
    D_80088AF0 = D_80087A60 - D_80087AAC + (s16)D_80087A60 * (D_800876DC - 1);
    D_80088AF3 = D_80088AE4;
}
