#ifndef OVERLAY5_SORT_TABLES_H
#define OVERLAY5_SORT_TABLES_H

#include "types.h"

typedef struct {
    s8 values[36];
} SortDirectionTable;

typedef struct {
    s16 values[30];
} SortEntryTable;

typedef struct {
    SortEntryTable records;
    s16 padding[2];
} SortEntryData;

extern const SortDirectionTable D_800020C4;
extern const SortEntryData D_800020E8;

#endif
