#include "types.h"

typedef struct {
    u16 slots[55];
    u8 remaining[0x214C - 55 * 2];
} RosterSlots;

extern s16 D_8006B9D8;
extern RosterSlots D_80080CFC[];
extern u32 frame_index_resolve(u32 index);
extern u8 func_80024B90(u16 frame);
extern u8 func_80024BD4(u16 frame);

u16 roster_state_process(u16 current)
{
    u32 next;
    u16 slot;
    RosterSlots *roster;
    RosterSlots *first;
    u32 table_end;
    RosterSlots *second;
    u16 value;
    u8 group;

    if (*(u16 *)&D_8006B9D8 == 0) {
        u32 key = (u16)current;
        slot = 0;
        if (key == 0xFFFF) {
            return D_80080CFC[0].slots[0];
        }
        roster = D_80080CFC;
        table_end = 0xFFFF;
        first = D_80080CFC;
        second = D_80080CFC + 1;
scan:
        do { if (slot < 55 && (value = roster->slots[slot]) != table_end) goto occupied; } while (0);
        next = 0xFFFF;
        if (roster != first) goto done;
        roster++;
do { slot = 0; } while (0);
        goto scan;
occupied:
slot++;
        if (value != key) goto scan;
        if ((u16)slot >= 55 || (value = roster->slots[(u16)slot]) == table_end) {
            if (roster == second) {
                next = 0xFFFF;
            } else {
                do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { next = second->slots[0]; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0);
            }
        } else {
            next = value;
        }
        goto done;
    }
    current = (u16)current;
    if (current == 0xFFFF) {
        next = 0;
    } else {
        next = frame_index_resolve(current);
    }
    if ((u16)next == 0xFFFF) goto done;
    {
        u16 frame;
        do {
            frame = (u16)next;
            do { do { do { do { do { do { group = func_80024B90(frame); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0);
            if (group != 0xFF) return next;
            if (func_80024BD4(frame) != group) return next;
            next = frame_index_resolve(frame);
        } while ((u16)next != 0xFFFF);
    }
done:
    return next;
}
