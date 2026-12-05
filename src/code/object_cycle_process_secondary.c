#include "types.h"

/*
 * func_80058D78: validates the object's pending cycle selections (resetting any invalid entry
 * through the owner callbacks), applies each entry to its cycle slots, and clears the cycle state.
 */

struct CycleObject;

typedef struct ObjectCallbacks {
    void (*reset)(struct CycleObject *object);
    void (*set_enabled)(struct CycleObject *object, s32 enabled);
    u8 pad08[0x0C];
    s32 mode;
    s32 argument;
} ObjectCallbacks;

typedef struct CycleEntry {
    u8 pad00[0x14];
    u32 first;
    u32 second;
} CycleEntry;

typedef struct Cycle {
    u8 pad00[0x08];
    s32 field08;
    s32 field0C;
    s32 field10;
    s32 pending[4];
    s32 field24;
    s32 firsts[4];
    s32 seconds[4];
} Cycle;

typedef struct CycleObject {
    ObjectCallbacks *callbacks;
    u8 pad04[0xB0];
    void *firsts[4];
    void *seconds[4];
    u8 pad[0x114 - 0xD4];
    s32 field114;
    u8 pad118[0x144 - 0x118];
    s32 count;
    CycleEntry *entries[0x10];
    u8 pad188[0x4];
    s32 flag18C;
    s32 flag190;
    s32 flag194;
    s32 flag198;
    u8 pad19C[0x1C];
    Cycle *cycle;
} CycleObject;

extern void func_80058F2C(CycleObject *object, void *value, s32 *slot);

void func_80058D78(object)
    CycleObject *object;
{
    Cycle *cycle = object->cycle;
    s32 i;

    if (object->flag18C != 0 || object->flag190 != 0x3F || object->flag194 != 0 ||
        object->flag198 != 0) {
        object->callbacks->mode = 0x76;
        object->callbacks->set_enabled(object, -1);
    }
    for (i = 0; i < object->count; i++) {
        CycleEntry *entry = object->entries[i];
        u32 first = entry->first;
        u32 second = entry->second;

        if (first >= 4 || object->firsts[first] == 0) {
            object->callbacks->mode = 0x31;
            object->callbacks->argument = first;
            object->callbacks->reset(object);
        }
        if (second >= 4 || object->seconds[second] == 0) {
            object->callbacks->mode = 0x31;
            object->callbacks->argument = second;
            object->callbacks->reset(object);
        }
        func_80058F2C(object, object->firsts[first], &cycle->firsts[first]);
        func_80058F2C(object, object->seconds[second], &cycle->seconds[second]);
        cycle->pending[i] = 0;
    }
    cycle->field0C = 0;
    cycle->field08 = 0;
    cycle->field10 = 0;
    cycle->field24 = object->field114;
}
