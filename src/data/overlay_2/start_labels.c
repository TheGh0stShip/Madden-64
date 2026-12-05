#include "types.h"

typedef struct {
    s16 v[8];
} Offsets;

typedef struct {
    s8 x;
    s8 y;
} Pos;

const char D_8008B8E8[] = "PRESS START BUTTON";
const char D_8008B8FC[] = "PLAYER ";
const Offsets D_8008B904 = {{0, 15, 29, 44, 0, 15, 29, 44}};
const Pos D_8008B914 = {32, 0};
