#include "overlay5_sort_tables.h"

typedef struct {
    s32 entries[100];
    s32 scores[100];
    s16 count;
} SortResult;

extern u32 memory_pool_range_take(s32 pool, u32 size);
extern s32 func_800D4994(s16 id, u32 flags);
extern s32 func_800D4D18(s16 index, s32 flags, s32 arg);

s32 func_800D416C(s32 flags, s16 count, s32 selector, s32 second,
                  s32 third, s32 fourth, s32 fifth) {
    SortDirectionTable directions = D_800020C4;
    SortEntryTable order = D_800020E8.records;
    SortResult *result;
    s16 *order_base;
    u32 index;
    s32 empty_score;

    result = (SortResult *)memory_pool_range_take(0, sizeof(*result));
    result->count = 0;
    if (flags & 0x02000000) {
        empty_score = directions.values[5 + ((u8 *)selector)[1]] == 0
                          ? (s32)0x80000001
                          : 0x7FFFFFFF;
    } else {
        empty_score = directions.values[selector] == 0
                          ? (s32)0x80000001
                          : 0x7FFFFFFF;
    }

    for (index = 0; index < count; index++) {
        result->scores[index] = empty_score;
    }
    order_base = order.values;
    for (index = count - 1; index != (u32)-1; index--) {
        u32 position;
        u32 shift;
        s32 score;

        if ((s16)func_800D4994(order_base[index], flags) == 0) {
            continue;
        }
        result->count++;
        score = func_800D4D18(order_base[index], flags, selector);
        if (empty_score == (s32)0x80000001) {
            for (position = 0; position < count; position++) {
                if (score >= result->scores[position]) {
                    for (shift = count - 1; position < shift; shift--) {
                        result->scores[shift] = result->scores[shift - 1];
                        result->entries[shift] = result->entries[shift - 1];
                    }
                    result->scores[position] = score;
                    result->entries[position] = (u16)order_base[index];
                    break;
                }
            }
        } else {
            for (position = 0; position < count; position++) {
                if (score <= result->scores[position]) {
                    for (shift = count - 1; position < shift; shift--) {
                        result->scores[shift] = result->scores[shift - 1];
                        result->entries[shift] = result->entries[shift - 1];
                    }
                    result->scores[position] = score;
                    result->entries[position] = (u16)order_base[index];
                    break;
                }
            }
        }
    }
    return (s32)result;
}
