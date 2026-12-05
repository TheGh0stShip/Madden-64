#include "types.h"

/*
 * resource_offsets_relocate: converts a loaded resource's file-relative offsets (section
 * pointers and every relocation-table entry) into absolute addresses.
 */

typedef struct RelocEntry {
    u32 offset;
    u32 size;
} RelocEntry;

typedef struct RelocTable {
    u32 count;
    u32 pad4;
    RelocEntry entries[1];
} RelocTable;

typedef struct Resource {
    u8 pad0[0xC];
    RelocTable *table;
    u8 *data;
    u8 *code;
    u8 *strings;
    u8 *extra;
} Resource;

Resource *resource_offsets_relocate(Resource *res)
{
    RelocTable *table;
    u32 i;

    res->table = (RelocTable *)((u32)res->table + (u32)res);
    res->data += (u32)res;
    res->code += (u32)res;
    res->strings += (u32)res;
    res->extra += (u32)res;
    table = res->table;
    i = 0;
    if (i < table->count) {
        RelocEntry *entry = table->entries;

        do {
            entry->offset += (u32)res;
            i++;
            entry++;
        } while (i < res->table->count);
    }
    return res;
}
