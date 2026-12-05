#include "types.h"

typedef struct {
    u8 data[5];
} Name5;

typedef struct {
    u8 data[40];
} Name40;

const Name5 D_8008BA78 = {"OAHU"};
const Name40 D_8008BA80 = {{
    '*', '+', '+', '*', '+', 0, 0, 0, '*', 0,
    0, 0, '+', '*', 0, '*', '+', 0, '*', 0,
    0, 0, 0, '+', '*', '*', 0, 0, '+', 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
}};
const u8 D_8008BAA8[] = ", ";
