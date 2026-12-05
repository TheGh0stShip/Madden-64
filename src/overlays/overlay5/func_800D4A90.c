#include "types.h"

s16 func_800D4A90(s16 category, s16 selection) {
    u16 delta;
    u32 reject;

    switch (category & 0x3F) {
    case 0:
        reject = (u32)(u16)selection << 16;
        goto check_rejection;
    case 1:
    case 2:
        delta = selection - 1;
        goto check_pair;
    case 3:
    case 4:
        if (selection == 3 || selection == 4 || selection == 1) {
            return 1;
        }
        if (selection == 2 || selection == 17) {
            return 1;
        }
        if (selection == 18 || selection == 19 || selection == 20) {
            return 1;
        }
        if (selection == 0) {
            return 1;
        }
        break;
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        if (selection == 5 || selection == 6 || selection == 7) {
            return 1;
        }
        delta = selection - 8;
        goto check_pair;
    case 23:
    case 24:
        if (selection == 3 || selection == 1) {
            return 1;
        }
        if (selection == 2 || selection == 10) {
            return 1;
        }
        if (selection == 11 || selection == 19) {
            return 1;
        }
        if (selection == 17 || selection == 18 || selection == 20) {
            return 1;
        }
        if (selection == 19) {
            return 1;
        }
        break;
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
        if (selection == 10 || selection == 11 || selection == 12) {
            return 1;
        }
        if (selection == 13 || selection == 14 || selection == 16) {
            return 1;
        }
        if (selection == 15) {
            return 1;
        }
        break;
    case 17:
    case 18:
    case 19:
    case 20:
        if (selection == 17 || selection == 18 || selection == 20) {
            return 1;
        }
        if (selection == 19 || selection == 3) {
            return 1;
        }
        break;
    case 21:
    case 22:
        delta = selection - 21;
check_pair:
        if (delta >= 2) {
            goto reject_value;
        }
        goto accept;
    case 26:
        if (selection >= 0) {
            if (selection < 10) {
                return 1;
            }
            if (selection < 23) {
                if (selection >= 17) {
                    return 1;
                }
            }
        }
        break;
    case 27:
        if (selection >= 21) {
            break;
        }
        reject = selection < 10;
check_rejection:
        if (reject == 0) {
            return 1;
        }
        break;
    }
reject_value:
    return 0;
accept:
    return 1;
}
