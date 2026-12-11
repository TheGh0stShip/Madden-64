#include "types.h"

typedef struct RuntimeEntry {
    u8 unk0[0x0A];
    u16 result;
    u8 unkC;
    u8 key;
    u8 unkE[0x06];
} RuntimeEntry;

extern u8 D_800724DA;
extern RuntimeEntry *D_800724DC;

u32 runtime_entry_find(u32 value, s16 *index_out)
{
    u32 i;

    for (i = 0; i < D_800724DA; i++) {
        if (D_800724DC[i].key == ((value & 0xFF00) >> 8)) {
            *index_out = i;
            return D_800724DC[i].result;
        }
    }
    *index_out = -1;
    return 3;
}
