#include "types.h"

#define FIELD(ptr, type, offset) (*(type)((u8 *)(ptr) + (offset)))

typedef struct {
    u8 bytes[26];
} StatMap;
typedef struct {
    u8 bytes[5];
} ResetMap;
typedef struct {
    u8 bytes[256];
} Block256;

typedef struct {
    u8 names[8][11];
    u16 first[8];
    u16 second[8];
    u16 third[8];
    u16 links[8][2];
    u16 other_links[8][2];
    u16 table_a[8][8];
    u16 table_b[8][8];
    u16 table_c[8][8];
    u16 table_d[8][8];
    u16 table_e[8][8];
} PackedUserRecords;

typedef struct {
    u8 names[8][11];
    u16 first[8];
    u16 second[8];
    u16 third[8];
    s16 source_slot[8];
    u16 links[8][2];
    u16 other_links[8][2];
    u16 table_a[8][8];
    u16 table_b[8][8];
    u16 table_c[8][8];
    u16 table_d[8][8];
    u16 table_e[8][8];
} UserRecords;

typedef struct {
    u8 bytes[6];
} GridEntry;
typedef struct {
    u8 bytes[9];
    u8 pad;
    u16 value;
    u16 score;
} SeasonRecord;
typedef struct {
    SeasonRecord records[30];
    u8 record[37];
    u16 column_a[18];
    u16 table_a[18][5];
    u8 flags_a[18];
    u16 column_b[18];
    u16 table_b[18][5];
    u8 flags_b[18];
    u16 end;
} SeasonTail;
typedef struct {
    u16 first;
    u16 second;
    s8 selected_row;
    u8 flags;
    u8 active[30];
    u8 pairs[17][15][2];
    u8 entries[5][4][5];
    u8 selected_flags[15];
    SeasonTail tail;
} PackedSeason;
typedef struct {
    u16 first;
    u16 second;
    s8 selected_row;
    u8 flags;
    u8 active[30];
    u8 reserved[0x1E];
    GridEntry grid[22][15];
    SeasonTail tail;
} Season;

extern void *func_8002E58C(void *dst, u32 value, u32 size);
/* The named-record calls preserve the legacy zero mode argument. */
extern u8 *func_800E2124(const char *name, s32 mode);
extern void func_800E2220(const char *name, s32 mode);
extern s32 func_800E24A0(u8 *data, s32 size);
extern s16 overlay5_packed_bits_read(u8 *data, s16 offset, s16 count);
extern void *memory_move_overlap(void *dst, u8 *src, u32 size);

/* The loader copies the first 26 and 5 bytes of these two resident maps. */
extern const s32 D_80002F2C[7];
extern const s32 D_80002F78[2];
extern const char D_80002EE8[];
extern const char D_80002EF0[];
extern const char D_80002F48[];
extern const char D_80002F50[];
extern const char D_80002F58[];
extern const char D_80002F60[];
extern const char D_80002F68[];
extern const char D_80002F70[];
struct FourHalfwordEntry { u16 a, b, c, d; };
extern struct FourHalfwordEntry D_800BD8C8[192];

s16 func_800E3714(u8 *save_data) {
    u8 *save;
    PackedUserRecords *packed_user;
    UserRecords *user;
    Season *season;
    PackedSeason *packed_season;
    u8 *record;
    StatMap stat_map;
    ResetMap reset_map;
    u8 *entry_cursor;
    u8 *stat_base;
    s16 bit_offset;
    u16 *restored_ids;
    s32 checksum;
    s32 created_index;
    u16 i;
    u16 created_row;
    u16 j;
    u16 region;
    u8 *created_record;
    u8 *record_payload;
    u8 *user_payload;
    u8 *created_payload;
    u8 *packed_flags;
    u8 *restored_flags;
    u8 *packed_stats;
    u8 *output;
    const char *tag;

    stat_map = *(const StatMap *)D_80002F2C;
    reset_map = *(const ResetMap *)D_80002F78;
    save = save_data;
    if (FIELD(save, s32 *, 0) != 0x4D4E3634) {
        return 1;
    }
    user_payload = save + 0xC;
    if (FIELD(save, u16 *, 6) >= 4U) {
        return 2;
    }
    checksum = func_800E24A0(user_payload, 0x7ABB);
    if (FIELD(save, s32 *, 8) != checksum) {
        return 3;
    }
    if ((FIELD(save, s32 *, 8) ^ 0xA5A5A5A5) != FIELD(save, s32 *, 0x7AC8)) {
        return 3;
    }

    record = func_800E2124(D_80002F48, 0);
    if (record != 0) {
        user = (UserRecords *)record;
        packed_user = (PackedUserRecords *)user_payload;
        func_8002E58C(user, 0, 0x358);
        for (i = 0; i < 8; i++) {
            for (j = 0; j < 11; j++) {
                user->names[i][j] = packed_user->names[i][j];
            }
            user->first[i] = packed_user->first[i];
            user->second[i] = packed_user->second[i];
            user->third[i] = packed_user->third[i];
            user->source_slot[i] = -1;
            user->links[i][0] = packed_user->links[i][0];
            user->links[i][1] = packed_user->links[i][1];
            user->other_links[i][0] = packed_user->other_links[i][0];
            user->other_links[i][1] = packed_user->other_links[i][1];
            for (j = 0; j < 8; j++) {
                user->table_a[i][j] = packed_user->table_a[i][j];
                user->table_b[i][j] = packed_user->table_b[i][j];
                user->table_c[i][j] = packed_user->table_c[i][j];
                user->table_d[i][j] = packed_user->table_d[i][j];
                user->table_e[i][j] = packed_user->table_e[i][j];
            }
        }
        func_800E2220(D_80002F48, 0);
        record_payload = save + 0x354;
    } else {
        return 4;
    }

    tag = D_80002F50;
    output = func_800E2124(tag, 0);
    if (output == 0) {
        return 5;
    }
    memory_move_overlap(output, record_payload, 0x134);
    func_800E2220(tag, 0);

    record = func_800E2124(D_80002EE8, 0);
    created_payload = save + 0x488;
    if (record != 0) {
        created_row = 0;
        do {
            created_index = created_row & 0xFFFF;
            created_record = record + (created_index * 0x28);
            memory_move_overlap(created_record, created_payload + (created_index * 0x23), 0x23);
            created_row += 1;
            FIELD(created_record, s8 *, 0x23) = 0;
            FIELD(created_record, s8 *, 0x24) = 0;
            FIELD(created_record, s8 *, 0x25) = 0;
            FIELD(created_record, s8 *, 0x26) = 0;
        } while ((u32) (created_row & 0xFFFF) < 0x18U);
        func_800E2220(D_80002EE8, 0);
        packed_stats = save + 0x7D0;
    } else {
        return 6;
    }

    record = func_800E2124(D_80002F58, 0);
    stat_base = record;
    if (record != 0) {
        memory_move_overlap(record, packed_stats, 0x5358);
        record += 0x5A9C;
        memory_move_overlap(record, save + 0x5B28, 0x168);
        packed_stats = save + 0x5C90;
        record = stat_base + 0x5358;
        for (i = 0; i < 30; i++) {
            for (j = 0; j < 26; j++) {
                ((s16 *)record)[stat_map.bytes[j]] = FIELD(packed_stats, u16 *, j * 2);
            }
            for (j = 0; j < 5; j++) {
                ((s16 *)record)[reset_map.bytes[j]] = 0;
            }
            packed_stats += 0x34;
            ((s16 *)record)[0] = ((s16 *)record)[1] + ((s16 *)record)[2];
            ((s16 *)record)[0x17] = ((s16 *)record)[0x18] + ((s16 *)record)[0x19];
            record += 0x3E;
        }
        func_800E2220(D_80002F58, 0);
        record_payload = save + 0x62AC;
    } else {
        return 7;
    }

    tag = D_80002F60;
    output = func_800E2124(tag, 0);
    if (output == 0) {
        return 8;
    }
    memory_move_overlap(output, record_payload, 0x1E2);
    func_800E2220(tag, 0);

    season = (Season *)func_800E2124(D_80002F68, 0);
    packed_season = (PackedSeason *)(save + 0x648E);
    if (season != 0) {
        region = FIELD(save, u16 *, 6);
        switch (region) {
        case 1:
            season->first = packed_season->first;
            season->second = packed_season->second;
            season->selected_row = packed_season->selected_row;
            entry_cursor = (u8 *)D_800BD8C8;
            season->flags = packed_season->flags;
            for (i = 0; i < 30; i++) {
                season->active[i] = packed_season->active[i];
                season->tail.records[i].bytes[0] = packed_season->tail.records[i].bytes[0];
                season->tail.records[i].bytes[1] = packed_season->tail.records[i].bytes[1];
                season->tail.records[i].bytes[2] = packed_season->tail.records[i].bytes[2];
                season->tail.records[i].bytes[3] = packed_season->tail.records[i].bytes[3];
                season->tail.records[i].bytes[4] = packed_season->tail.records[i].bytes[4];
                season->tail.records[i].bytes[5] = packed_season->tail.records[i].bytes[5];
                season->tail.records[i].bytes[6] = packed_season->tail.records[i].bytes[6];
                season->tail.records[i].bytes[7] = packed_season->tail.records[i].bytes[7];
                season->tail.records[i].bytes[8] = packed_season->tail.records[i].bytes[8];
                season->tail.records[i].value = packed_season->tail.records[i].value;
                season->tail.records[i].score = packed_season->tail.records[i].score;
                season->reserved[i] = 0;
            }
            for (i = 0; i < 17; i++) {
                for (j = 0; j < 15; j++) {
                    season->grid[i][j].bytes[2] = packed_season->pairs[i][j][0];
                    season->grid[i][j].bytes[3] = packed_season->pairs[i][j][1];
                    season->grid[i][j].bytes[1] = FIELD(entry_cursor, u16 *, 0);
                    entry_cursor += 2;
                    season->grid[i][j].bytes[0] = FIELD(entry_cursor, u16 *, 0);
                    entry_cursor += 2;
                    season->grid[i][j].bytes[4] = entry_cursor[1] << 4;
                    season->grid[i][j].bytes[5] = 0;
                    entry_cursor += 2;
                }
            }
            for (i = 0; i < 5; i++) {
                for (j = 0; j < 15; j++) {
                    season->grid[i + 17][j].bytes[0] = 0xFF;
                    season->grid[i + 17][j].bytes[1] = 0xFF;
                    season->grid[i + 17][j].bytes[2] = 0;
                    season->grid[i + 17][j].bytes[3] = 0;
                    season->grid[i + 17][j].bytes[4] = 0;
                    season->grid[i + 17][j].bytes[5] = 0;
                }
            }
            for (i = 0; i < 5; i++) {
                for (j = 0; j < 4; j++) {
                    season->grid[i + 17][j].bytes[0] = packed_season->entries[i][j][0];
                    season->grid[i + 17][j].bytes[1] = packed_season->entries[i][j][1];
                    season->grid[i + 17][j].bytes[2] = packed_season->entries[i][j][2];
                    season->grid[i + 17][j].bytes[3] = packed_season->entries[i][j][3];
                    season->grid[i + 17][j].bytes[4] = packed_season->entries[i][j][4];
                    season->grid[i][j].bytes[5] = 0;
                }
            }
            i = 0;
            if (season->selected_row != 0) {
                do {
                    for (j = 0; j < 15; j++) {
                        season->grid[i][j].bytes[4] =
                            (season->grid[i][j].bytes[4] & 0xF0) | 8;
                    }
                    i++;
                } while ((i != season->selected_row) & (i != 17));
            }
            j = (u16)season->selected_row;
            if (j < 17) {
                for (i = 0; i < 15; i++) {
                    season->grid[j][i].bytes[4] = packed_season->selected_flags[i];
                }
            }
            season->tail.record[0] = packed_season->tail.record[0];
            season->tail.record[1] = packed_season->tail.record[1];
            season->tail.record[2] = packed_season->tail.record[2];
            season->tail.record[3] = packed_season->tail.record[3];
            season->tail.record[4] = packed_season->tail.record[4];
            season->tail.record[5] = packed_season->tail.record[5];
            season->tail.record[6] = packed_season->tail.record[6];
            season->tail.record[7] = packed_season->tail.record[7];
            season->tail.record[8] = packed_season->tail.record[8];
            season->tail.record[9] = packed_season->tail.record[9];
            season->tail.record[10] = packed_season->tail.record[10];
            season->tail.record[11] = packed_season->tail.record[11];
            season->tail.record[12] = packed_season->tail.record[12];
            season->tail.record[13] = packed_season->tail.record[13];
            season->tail.record[14] = packed_season->tail.record[14];
            season->tail.record[15] = packed_season->tail.record[15];
            season->tail.record[16] = packed_season->tail.record[16];
            season->tail.record[17] = packed_season->tail.record[17];
            season->tail.record[18] = packed_season->tail.record[18];
            season->tail.record[19] = packed_season->tail.record[19];
            season->tail.record[20] = packed_season->tail.record[20];
            season->tail.record[21] = packed_season->tail.record[21];
            season->tail.record[22] = packed_season->tail.record[22];
            season->tail.record[23] = packed_season->tail.record[23];
            season->tail.record[24] = packed_season->tail.record[24];
            season->tail.record[25] = packed_season->tail.record[25];
            season->tail.record[26] = packed_season->tail.record[26];
            season->tail.record[27] = packed_season->tail.record[27];
            season->tail.record[28] = packed_season->tail.record[28];
            season->tail.record[29] = packed_season->tail.record[29];
            season->tail.record[30] = packed_season->tail.record[30];
            season->tail.record[31] = packed_season->tail.record[31];
            season->tail.record[32] = packed_season->tail.record[32];
            season->tail.record[33] = packed_season->tail.record[33];
            season->tail.record[34] = packed_season->tail.record[34];
            season->tail.record[35] = packed_season->tail.record[35];
            season->tail.record[36] = packed_season->tail.record[36];
            for (i = 0; i < 18; i++) {
                season->tail.column_a[i] = packed_season->tail.column_a[i];
                season->tail.column_b[i] = packed_season->tail.column_b[i];
                season->tail.flags_a[i] = packed_season->tail.flags_a[i];
                season->tail.flags_b[i] = packed_season->tail.flags_b[i];
                for (j = 0; j < 5; j++) {
                    season->tail.table_a[i][j] = packed_season->tail.table_a[i][j];
                    season->tail.table_b[i][j] = packed_season->tail.table_b[i][j];
                }
            }
            season->tail.end = packed_season->tail.end;
            break;
        case 2:
            memory_move_overlap(season, (u8 *)packed_season, 0x410);
            break;
        case 3:
            memory_move_overlap(season, (u8 *)packed_season, 0x12E);
            break;
        }
        func_800E2220(D_80002F68, 0);
    } else {
        return 9;
    }

    record_payload = save + 0x6AC4;
    output = func_800E2124(D_80002EF0, 0);
    /* The resident fill runs before the missing-roster check. */
    func_8002E58C(output, 0, 0x1458);
    if (output != 0) {
        *(Block256 *)(output + 0xCE4) = *(Block256 *)record_payload;
        restored_ids = (u16 *)output;
        record_payload += 0x15A;
        for (bit_offset = 0, i = 0; i < 1650; i++) {
            u16 value = overlay5_packed_bits_read(record_payload, bit_offset, 13);
            bit_offset += 13;
            if (value == 0x1FFF) {
                value = 0xFFFF;
            } else if (value >= 0x1F40) {
                value += 0x60C0;
            }
            restored_ids[i] = value;
        }
        for (i = 0; i < 30; i++) {
            restored_flags = output + 0xDE4 + i * 55;
            packed_flags = save + 0x6BC4 + i * 3;
            for (j = 0; j < 55; j++) {
                u8 bits = overlay5_packed_bits_read(record_payload, bit_offset, 5);
                bit_offset += 5;
                if (bits == 31) {
                    bits = 0xFF;
                }
                if (packed_flags[0] == j) {
                    bits |= 0x40;
                }
                if (packed_flags[1] == j || packed_flags[2] == j) {
                    bits |= 0x80;
                }
                restored_flags[j] = bits;
            }
        }
        func_800E2220(D_80002EF0, 0);
        record_payload = save + 0x7A9F;
    } else {
        return 0xA;
    }

    tag = D_80002F70;
    output = func_800E2124(tag, 0);
    if (output != 0) {
        memory_move_overlap(output, record_payload, 0x28);
        func_800E2220(tag, 0);
    } else {
        return 0xB;
    }
    return 0;
}
