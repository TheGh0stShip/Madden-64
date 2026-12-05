#include "types.h"

typedef struct {
    u32 kind : 2;
    u32 reserved : 30;
    u32 payload[2];
} FrameRecord;

typedef struct {
    u32 index : 7;
    u32 attributes : 25;
} FrameSlot;

typedef struct {
    u8 pad[14];
    u8 secondary : 1;
    u8 primary : 1;
    u8 kind : 6;
} LookupRecord;

extern FrameRecord *D_8006B9DC;
extern u16 D_8006B9D8;
extern u16 D_80080CFC[];
extern void func_80024694(void);
extern void func_80024E9C(void);
extern void func_8003A8CC(u16 identifier, u16 *entries);
extern LookupRecord *func_8003AA28(u16 identifier);
extern u16 func_8003A21C(u16 index);

void frame_identifier_resolve(u16 count, u16 *identifiers)
{
    u8 *storage = (u8 *)D_8006B9DC;
    FrameSlot *secondary = (FrameSlot *)(storage + 0x5A9C);
    FrameSlot *primary = (FrameSlot *)(storage + 0x5B8C);
    FrameRecord *frame = (FrameRecord *)storage;
    u16 group;
    u16 index;
    u16 primary_count;
    u16 secondary_count;
    u16 identifier;
    u32 kind;
    FrameRecord *record;
    LookupRecord *lookup;
    u8 enabled;
    u8 available;

    func_80024694();
    group = 0;
    if (count != 0) {
        do {
            primary_count = 0;
            secondary_count = 0;
            func_8003A8CC(identifiers[group], D_80080CFC);
            index = 0;
            do {
                identifier = D_80080CFC[index];
                if (identifier != 0xFFFF) {
                    record = frame;
                    lookup = func_8003AA28(identifier);
                    kind = lookup->kind;
                    if (kind < 10) {
                        if (kind == 0) {
                            record->kind = 0;
                        } else {
                            record->kind = 1;
                        }
                    } else if (kind < 21) {
                        record->kind = 2;
                    } else {
                        record->kind = 3;
                    }
                    enabled = lookup->primary;
                    available = primary_count == 0;
                    if (enabled & available) {
                        primary->index = index;
                        primary_count++;
                        primary++;
                    }
                    enabled = lookup->secondary;
                    available = secondary_count < 2;
                    if (enabled & available) {
                        secondary->index = index;
                        secondary_count++;
                        secondary++;
                    }
                }
                frame++;
                index++;
            } while (index < 55);
            while (primary_count == 0) {
                primary->index = 0x7F;
                primary_count++;
                primary++;
            }
            while (secondary_count < 2) {
                secondary->index = 0x7F;
                secondary_count++;
                secondary++;
            }
            group++;
        } while (group < count);
    }
    if (D_8006B9D8 == 1) {
        index = 0;
        record = frame;
        for (;;) {
            if (func_8003A21C(index) == 0xFFFF) {
                break;
            }
            lookup = func_8003AA28(func_8003A21C(index));
            kind = lookup->kind;
            if (kind < 10) {
                if (kind == 0) {
                    record->kind = 0;
                } else {
                    record->kind = 1;
                }
            } else if (kind < 21) {
                record->kind = 2;
            } else {
                record->kind = 3;
            }
            index++;
            record++;
        }
    }
    func_80024E9C();
}
