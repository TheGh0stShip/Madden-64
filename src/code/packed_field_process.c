#include "types.h"

typedef struct PackedExtendedStats {
    u32 kind : 2;
    u32 stat30 : 15;
    u32 stat31 : 8;
    u32 stat25 : 7;
    u32 stat24 : 9;
    u32 stat26 : 8;
    u32 stat27 : 8;
    u32 peak40 : 7;
    u32 stat23 : 10;
    u32 stat29 : 10;
    u32 stat28 : 5;
    u32 stat32 : 7;
} PackedExtendedStats;

void packed_field_process(void *record_arg, s16 *delta_arg)
{
    s16 *delta = delta_arg;
    PackedExtendedStats *record = record_arg;
    s32 total;

    total = record->stat23 + delta[23];
    record->stat23 = total;
    if ((total & 0x3FF) != total) {
        record->stat23 = 0x3FF;
    }

    total = record->stat24 + delta[24];
    if ((record->stat24 = (s16)(delta[24] + record->stat24)) != (s16)total) {
        record->stat24 = 0x1FF;
    }

    if (record->peak40 < delta[40]) {
        if ((record->peak40 = delta[40]) != delta[40]) {
            record->peak40 = 0x7F;
        }
    }

    total = record->stat25 + delta[25];
    record->stat25 = total;
    if ((total & 0x7F) != total) {
        record->stat25 = 0x7F;
    }

    total = record->stat26 + delta[26];
    record->stat26 = total;
    if ((total & 0xFF) != total) {
        record->stat26 = 0xFF;
    }

    total = record->stat27 + delta[27];
    record->stat27 = total;
    if ((total & 0xFF) != total) {
        record->stat27 = 0xFF;
    }

    total = record->stat28 + delta[28];
    record->stat28 = total;
    if ((total & 0x1F) != total) {
        record->stat28 = 0x1F;
    }

    total = record->stat29 + delta[29];
    if ((record->stat29 = (u16)record->stat29 + delta[29]) != total) {
        record->stat29 = 0x3FF;
    }

    total = record->stat30 + delta[30];
    record->stat30 = total;
    if ((total & 0x7FFF) != total) {
        record->stat30 = 0x7FFF;
    }

    total = record->stat31 + delta[31];
    record->stat31 = total;
    if ((total & 0xFF) != total) {
        record->stat31 = 0xFF;
    }

    total = record->stat32 + delta[32];
    record->stat32 = total;
    if ((total & 0x7F) != total) {
        record->stat32 = 0x7F;
    }
}
