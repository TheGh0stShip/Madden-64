#include "types.h"

typedef struct RangeEntry {
    u8 pad00[8];
    u32 value;
    u8 pad0C[4];
} RangeEntry;

typedef struct RangeTable {
    u8 pad00[0x18];
    u8 *data;
} RangeTable;

void func_80034768(RangeTable *table, u16 first, u16 count, u32 amount) {
    RangeEntry *entries = (RangeEntry *)(table->data + 4);
    u32 i = first;
    u32 last = first + count - 1;

    for (; i <= last; i++) {
        entries[i].value += amount;
    }
}
