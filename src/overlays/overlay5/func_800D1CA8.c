#include "types.h"
#include "fixmul.h"

extern u16 D_80082D94;
extern u16 D_80084EE0;

s16 func_800241A0(u32 team, u32 stat);
s32 func_8002E7A0(s32 a, s32 b);

s32 func_800D1CA8(s32 stat) {
    s32 result;
    u32 other;
    s32 mine;
    u32 side;
    s32 theirs;
    s32 sum;
    s32 total;
    u32 opp;

    result = 0;
    other = D_80082D94 > D_80084EE0;
    side = other ^ 1;
    mine = func_800241A0(side, (u16)stat);
    theirs = func_800241A0(other, (u16)stat);
    if (stat != 3) {
        if (theirs == 0) {
            theirs = 1;
        }
    }
    mine <<= 16;
    theirs <<= 16;
    switch (stat) {
    case 3:
        result = theirs - mine;
        break;
    case 11:
        result = func_8002E7A0(mine, theirs) - 0x10000;
        result = FIXMUL8(0x20000, result);
        break;
    case 1:
        if (func_800241A0(side, 1) < 101) {
            break;
        }
        if (theirs < 0) {
            theirs = 0x10000;
        }
        result = func_8002E7A0(mine, theirs) - 0x10000;
        result = FIXMUL8(0x20000, result);
        break;
    case 2:
        if (func_800241A0(side, 2) < 51) {
            break;
        }
        if (theirs < 0) {
            theirs = 0x10000;
        }
        result = func_8002E7A0(mine, theirs) - 0x10000;
        result = FIXMUL8(0x20000, result);
        break;
    case 0:
        if (func_800241A0((u16)side, 1) < 101) {
            break;
        }
        if (func_800241A0((u16)side, 2) < 51) {
            break;
        }
        if (theirs < 0) {
            theirs = 0x10000;
        }
        result = func_8002E7A0(mine, theirs) - 0x10000;
        result = FIXMUL8(0x20000, result);
        break;
    case 9:
        if (mine > 0x90000) {
            result = func_8002E7A0(theirs, mine) - 0x40000;
        } else if (theirs > 0x31FFFF) {
            result = 0x30000;
        }
        break;
    case 12:
        result = func_8002E7A0(mine, theirs) - 0x10000;
        result = FIXMUL8(0x20000, result);
        break;
    case 5:
        mine = func_800241A0(side, 12) << 16;
        opp = side ^ 1;
        theirs = func_800241A0(opp, 12) << 16;
        if (theirs == 0) {
            theirs = 0x10000;
        }
        result = func_8002E7A0(mine, theirs) - 0x10000;
        result = FIXMUL8(0x20000, result);
        total = (func_800241A0(opp, 4) + func_800241A0(opp, 6)) << 16;
        sum = (func_800241A0(opp, 5) + func_800241A0(opp, 7)) << 16;
        if (total != 0 && ((func_8002E7A0(sum, total) < 0x3001) & (total > 0x7FFFF))) {
            result += 0x4000;
        } else {
            result = 0;
        }
        break;
    }
    return result;
}
