#include "types.h"
#include "penalty_rule.h"

/*
 * menu_player_update: refreshes the three player meters, rolls whether the player can queue another
 * menu action and, if so, records it in the pending-action queue.
 */

typedef struct MenuQueueEntry {
    s16 player;
    u16 pad2;
    void *first;
    void *second;
    void *third;
    u16 value;
    u16 pad12;
} MenuQueueEntry;

extern s16 func_8001FA38(s32 index);
extern void func_8001FA50(s32 index, s16 value);
extern u16 func_80031A1C(u16 maximum);
extern void func_800A18B4(void *object);
extern void func_800293CC(void);
extern void *D_80069E88[];
extern s16 D_80087A80;
extern u32 D_80080C10;
extern MenuQueueEntry D_8008A740[];
extern s16 D_80088AE4;
extern u8 D_80088AF3;
extern s16 D_80089320;
extern s16 D_800894F8;

s32 menu_player_update(player_arg, first, second, third)
    u16 player_arg;
    void *first;
    void *second;
    void *third;
{
    u32 player;
    s16 remaining;
    s16 slot;
    s16 next;
    s32 value;
    void *object;

    func_8001FA50(0xD, func_8001FA38(3));
    func_8001FA50(0xE, func_8001FA38(2));
    func_8001FA50(0xF, func_8001FA38(1));
    player = player_arg;
    remaining = 8 - func_8001FA38(player);
    if (remaining == 8) {
        return 0;
    }
    value = (s16)func_8001FA38(player);
    value = func_80031A1C((100 - value * 3) * remaining);
    if (remaining * D_80069ED4[player].chance < (u16)value) {
        return 0;
    }
    slot = D_80087A80;
    if (slot <= 0) {
        next = slot + 1;
        D_8008A740[slot].first = first;
        D_8008A740[slot].second = second;
        D_8008A740[slot].third = third;
        D_8008A740[slot].value = D_80088AE4;
        object = D_80069E88[player];
        D_8008A740[slot].player = player_arg;
        D_80087A80 = next;
        func_800A18B4(object);
        if ((D_80080C10 & 1) == 0 && D_80088AF3 != D_80088AE4 && D_80089320 != -1) {
            func_800293CC();
        }
        D_800894F8 = 0;
        return 1;
    }
    return 0;
}
