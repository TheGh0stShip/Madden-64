#include "types.h"

typedef struct {
    s8 bytes[3];
} Bytes3;

typedef struct {
    s8 bytes[6];
} Bytes6;

const Bytes3 D_8008BDF4 = {{'V', 'S', 0}};
const Bytes3 D_8008BDF8 = {{'A', 'T', 0}};
const Bytes6 D_8008BDFC = {{'(', 'B', 'Y', 'E', ')', 0}};
