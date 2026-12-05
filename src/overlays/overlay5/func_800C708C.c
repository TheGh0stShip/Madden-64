#include "types.h"

typedef struct {
    u8 pad00[0xC];
    u16 ratings[2];
    u8 pad10[0x14];
    s32 penalties[2];
    u8 pad2C[8];
    s32 adjustments[2];
    u8 pad3C[8];
    s16 position;
    s16 timer;
    u8 pad48[8];
    u16 side;
    u16 other;
    u16 mode;
} ReactionObject;

u16 func_80031A1C(u16 range);
s32 func_80022538(u16 side, s32 mode, s32 selection, s16 flags);
u16 func_80022B3C(u16 side, u16 handle, s32 field);
void func_80025A4C(u16 side, u16 handle, s32 effect, s32 amount);
void func_800259E4(u16 side, s32 effect, s32 amount);
u16 func_80022188(u16 side, s32 mode, u16 selection);
s16 func_800C61B8(s16 mode);
s32 func_800C6700(ReactionObject *object, s32 side, s16 handle, s16 mode);
s32 func_800C6974(ReactionObject *object, s32 side, s32 first, s32 second);

s16 func_800C708C(ReactionObject *object) {
    s32 action;
    s16 adjustment;
    s16 score;
    s16 handle;
    s32 random;
    s32 selection;
    s32 target;
    u16 key;
    u16 threshold;

    u16 opening_roll;

    object->mode++;
    opening_roll = func_80031A1C(100);
    action = 0;
    selection = 0;
    if (opening_roll < 102 - (object->ratings[object->other] >> 3)) {
        target = func_80022538(object->side, 0, 0, 0);
        switch (func_80031A1C(26)) {
        case 0: case 1: case 2: case 3: case 4:
            action = func_80022538(object->side, 0, 3, 1);
            break;
        case 5: case 6: case 7: case 8: case 9: case 10: case 11: case 12:
            action = func_80022538(object->side, 0, 3, 0);
            break;
        case 13: case 14: case 15: case 16:
            action = func_80022538(object->side, 0, 4, 0);
            break;
        case 17: case 18: case 19: case 20:
            action = func_80022538(object->side, 0, 1, 0);
            break;
        case 21: case 22:
            action = func_80022538(object->side, 0, 2, 0);
            break;
        case 23: case 24: case 25:
            action = func_80022538(object->side, 19, 3, 2);
            break;
        }
        key = (u16)target;
        func_80025A4C(object->side, key, 3, 1);
        if (func_80031A1C(100) < 46 + func_80031A1C(func_80022B3C(object->side, key, 4) >> 4) * 2) {
            score = 32;
            func_80025A4C(object->side, key, 4, 1);
            func_80025A4C(object->side, key, 5, func_800C6974(object, (s16)object->side, (s16)action, (s16)target) & 0x7FFF);
            handle = func_800C61B8(1);
            if (handle & 0x8000) {
                handle = func_80022538(object->other, 3, handle & 0x7FFF, 1);
            } else {
                handle = func_80022538(object->other, 16, (s16)handle, 0);
            }
            switch (func_80031A1C(20)) {
            case 0: case 1: case 2: case 3:
                func_80025A4C(object->other, handle, 18, 1);
                break;
            case 10: case 11: case 12:
                func_80025A4C(object->other, handle, 19, 1);
                break;
            }
        } else {
            selection = 0;
            score = 10;
            threshold = func_80022B3C(object->side, key, 4);
            threshold = 10 - func_80031A1C(threshold >> 5);
            if (func_80031A1C(100) < threshold) {
                func_80025A4C(object->side, key, 7, 1);
                switch (func_80031A1C(9)) {
                case 0: case 1: case 2:
                    selection = 17;
                    break;
                case 3: case 4: case 5:
                    selection = 18;
                    break;
                case 6:
                    if (func_80031A1C(100) < 50) {
                        selection = 14;
                    } else {
                        selection = 13;
                    }
                    break;
                case 7:
                    selection = 20;
                    break;
                case 8:
                    selection = 19;
                    break;
                }
                handle = func_80022538(object->other, 3, selection, 0);
                score = 30;
                func_80025A4C(object->other, handle, 20, 1);
                func_800259E4(object->side, 3, 1);
                object->mode = 6;
                key = func_80031A1C(10);
                object->position += key;
                object->adjustments[object->other] += (s16)key;
            }
        }
    } else {
        score = 40;
        action = func_80022538(object->side, 0, 0, 0);
        if (func_80031A1C(100) < 25 + (u16)(func_80022B3C(object->side, action, 3) / 10)) {
            func_800C6700(object, (s16)object->side, action, 1);
            handle = func_800C61B8(1);
            if (handle & 0x8000) {
                handle = func_80022538(object->other, 3, handle & 0x7FFF, 1);
            } else {
                handle = func_80022538(object->other, 16, (s16)handle, 0);
            }
            func_80025A4C(object->other, handle, 18, 1);
        } else {
            func_80025A4C(object->side, action, 8, 1);
            key = -func_80031A1C(15);
            func_80025A4C(object->side, action, 5, (s16)key);
            object->penalties[object->side] += (s16)key;
            switch (func_80031A1C(15)) {
            case 0: case 1: case 2:
                selection = 10;
                break;
            case 3: case 4: case 5:
                selection = 11;
                break;
            case 6: case 7: case 8:
                selection = 12;
                break;
            case 9: case 10:
                selection = 13;
                break;
            case 11: case 12:
                selection = 16;
                break;
            case 13:
                selection = 15;
                break;
            case 14:
                selection = 14;
                break;
            }
            handle = func_80022538(object->other, 16, selection, 0);
            func_80025A4C(object->other, handle, 17, 1);
            func_80025A4C(object->other, handle, 16, 1);
            object->position += key;
            object->timer += key;
            if (func_80031A1C(100) < 4) {
                func_80025A4C(object->side, action, 12, 1);
                func_80025A4C(object->other, handle, 21, 1);
                random = func_80031A1C(7);
                handle = func_80022188(object->other, 3, random);
                func_80025A4C(object->other, handle, 22, 1);
                object->mode = 6;
            }
        }
    }
    return score;
}
