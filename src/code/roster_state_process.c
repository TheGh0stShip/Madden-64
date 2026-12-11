#include "types.h"

typedef struct {
    u16 slots[55];
    u8 remaining[0x214C - 55 * 2];
} RosterSlots;

extern u16 D_8006B9D8;
extern RosterSlots D_80080CFC[];
extern u32 frame_index_resolve(u32 index);
extern u8 func_80024B90(u16 frame);
extern u8 func_80024BD4(u16 frame);

u16 roster_state_process(u16 current)
{
    u32 next;
    u16 slot;
    RosterSlots *roster;
    u16 value;
    u8 group;

    if (D_8006B9D8 == 0) {
        if (current == 0xFFFF) {
            return D_80080CFC[0].slots[0];
        }
        slot = 0;
        roster = D_80080CFC;
        for (;;) {
            if (slot >= 55 || (value = roster->slots[slot]) == 0xFFFF) {
                if (roster == D_80080CFC) {
                    roster++;
                    slot = 0;
                    continue;
                }
                next = 0xFFFF;
                break;
            }
            slot++;
            if (value == current) {
                if (slot >= 55 || (value = roster->slots[slot]) == 0xFFFF) {
                    if (roster == &D_80080CFC[1]) {
                        next = 0xFFFF;
                    } else {
                        next = D_80080CFC[1].slots[0];
                    }
                } else {
                    next = value;
                }
                break;
            }
        }
    } else {
        if (current == 0xFFFF) {
            next = 0;
        } else {
            next = frame_index_resolve(current);
        }
        while ((u16)next != 0xFFFF) {
            group = func_80024B90(next);
            if (group != 0xFF) break;
            if (func_80024BD4(next) != group) break;
            next = frame_index_resolve((u16)next);
        }
    }
    return next;
}
