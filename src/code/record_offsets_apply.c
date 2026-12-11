#include "types.h"

typedef struct OffsetRecords {
    u32 count;
    u32 values[1];
} OffsetRecords;

typedef struct OffsetRecordOwner {
    u8 pad[0x18];
    OffsetRecords* records;
    u32 offset;
} OffsetRecordOwner;

void func_800347B4(OffsetRecordOwner* owner) {
    u32 i;
    u32 offset = owner->offset;
    u32* value = owner->records->values;

    for (i = 0; i < owner->records->count; i++) {
        value[i] += offset;
    }
}
