#include "types.h"

#define STAT_PAYLOAD_MASK 0x01FFFFFFU
#define STAT_SLOT_MASK 0xFE000000U
#define STAT_SLOT_SHIFT 25

typedef struct SelectionRecord {
    u8 bytes[12];
} SelectionRecord;

typedef union SelectionWord {
    struct {
        u8 bytes[4];
    } storage;
    u32 value;
} SelectionWord;

extern u16 D_8006B9D8;
extern SelectionRecord *D_8006B9DC;

u16 func_8002C304(u16);
u8 func_80024B90(u16);
u8 func_80024BD4(u16);
u32 *func_8002C3FC(u16, s32);
u32 *team_record_pointer_find(u32, u32);

void gameplay_selection_process(u16 first, u16 second)
{
    union {
        SelectionRecord record;
        u32 word;
    } tmp;
    SelectionRecord *first_record;
    u16 groupA;
    s32 slotA;
    s32 slotB;
    s16 groupB;
    u16 groupB16;
    u32 *first_stat;
    u32 *second_stat;
    void *destination;

    if (D_8006B9D8 == 1) {
        /* Exchange the primary records before looking up their stat entries. */
        first_record = &D_8006B9DC[func_8002C304(first)];
        destination = &D_8006B9DC[func_8002C304(second)];
        tmp.record = *first_record;
        *first_record = *(SelectionRecord *)destination;
        *(SelectionRecord *)destination = tmp.record;
        groupA = (u8)func_80024B90(first);
        slotA = func_80024BD4(first) & 0xFF;
        groupB = (u8)func_80024B90(second);
        slotB = func_80024BD4(second) & 0xFF;
        groupB16 = groupB;
        if (groupA == groupB16) {
            /* Within one group, only the slot bits change. */
            first_stat = func_8002C3FC(first, 0x24);
            second_stat = func_8002C3FC(second, 0x24);
            if (first_stat != 0) {
                *first_stat = (*first_stat & STAT_PAYLOAD_MASK) | ((u32)slotB << STAT_SLOT_SHIFT);
            }
            if (second_stat != 0) {
                *second_stat = (*second_stat & STAT_PAYLOAD_MASK) | ((u32)slotA << STAT_SLOT_SHIFT);
            }
            first_stat = func_8002C3FC(first, 0x21);
            second_stat = func_8002C3FC(second, 0x21);
            if (first_stat != 0) {
                *first_stat = (*first_stat & STAT_PAYLOAD_MASK) | ((u32)slotB << STAT_SLOT_SHIFT);
            }
            if (second_stat != 0) {
                *second_stat = (*second_stat & STAT_PAYLOAD_MASK) | ((u32)slotA << STAT_SLOT_SHIFT);
            }
        } else {
            /* Between groups, transfer a stat entry or exchange an existing pair. */
            first_stat = func_8002C3FC(first, 0x24);
            second_stat = func_8002C3FC(second, 0x24);
            if (first_stat != 0 || second_stat != 0) {
                if (first_stat != 0 && second_stat != 0) {
                    tmp.word = *first_stat;
                    *first_stat = *second_stat;
                    *second_stat = tmp.word;
                    *first_stat = (*first_stat & STAT_PAYLOAD_MASK) | ((u32)slotA << STAT_SLOT_SHIFT);
                    *second_stat = (*second_stat & STAT_PAYLOAD_MASK) | ((u32)slotB << STAT_SLOT_SHIFT);
                } else if (first_stat != 0) {
                    if (groupB16 != 0xFF) {
                        destination = team_record_pointer_find(groupB16, 0x24);
                        if (destination != 0) {
                            ((SelectionWord *)destination)->storage = ((SelectionWord *)first_stat)->storage;
                            *(u32 *)destination = (*(u32 *)destination & STAT_PAYLOAD_MASK) | ((u32)slotB << STAT_SLOT_SHIFT);
                        }
                    }
                    *first_stat |= STAT_SLOT_MASK;
                } else {
                    if (groupA != 0xFF) {
                        destination = team_record_pointer_find(groupA, 0x24);
                        if (destination != 0) {
                            ((SelectionWord *)destination)->storage = ((SelectionWord *)second_stat)->storage;
                            *(u32 *)destination = (*(u32 *)destination & STAT_PAYLOAD_MASK) | ((u32)slotA << STAT_SLOT_SHIFT);
                        }
                    }
                    *second_stat |= STAT_SLOT_MASK;
                }
            }
            first_stat = func_8002C3FC(first, 0x21);
            second_stat = func_8002C3FC(second, 0x21);
            if (first_stat != 0 || second_stat != 0) {
                if (first_stat != 0 && second_stat != 0) {
                    tmp.word = *first_stat;
                    *first_stat = *second_stat;
                    *second_stat = tmp.word;
                    *first_stat = (*first_stat & STAT_PAYLOAD_MASK) | ((u32)slotA << STAT_SLOT_SHIFT);
                    *second_stat = (*second_stat & STAT_PAYLOAD_MASK) | ((u32)slotB << STAT_SLOT_SHIFT);
                } else if (first_stat != 0) {
                    if ((u16)groupB != 0xFF) {
                        destination = team_record_pointer_find((u16)groupB, 0x21);
                        if (destination != 0) {
                            ((SelectionWord *)destination)->storage = ((SelectionWord *)first_stat)->storage;
                            *(u32 *)destination = (*(u32 *)destination & STAT_PAYLOAD_MASK) | ((u32)slotB << STAT_SLOT_SHIFT);
                        }
                    }
                    *first_stat |= STAT_SLOT_MASK;
                } else {
                    if (groupA != 0xFF) {
                        destination = team_record_pointer_find(groupA, 0x21);
                        if (destination != 0) {
                            ((SelectionWord *)destination)->storage = ((SelectionWord *)second_stat)->storage;
                            *(u32 *)destination = (*(u32 *)destination & STAT_PAYLOAD_MASK) | ((u32)slotA << STAT_SLOT_SHIFT);
                        }
                    }
                    *second_stat |= STAT_SLOT_MASK;
                }
            }
        }
    }
}
