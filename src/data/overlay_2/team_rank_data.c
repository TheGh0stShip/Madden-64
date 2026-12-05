#include "types.h"

typedef struct {
    s32 v[2][3];
} TeamCodes;

typedef struct {
    s32 v[3];
} Targets;

TeamCodes D_8008C244 __attribute__((section(".rodata"))) = {
    {
        { 0x2000, 0x4000, 0x8000 },
        { 0x0200, 0x0400, 0x0800 },
    },
};

char D_8008C25C[] __attribute__((aligned(4), section(".rodata"))) = "ST";
char D_8008C260[] __attribute__((aligned(4), section(".rodata"))) = "ND";
char D_8008C264[] __attribute__((aligned(4), section(".rodata"))) = "RD";
char D_8008C268[] __attribute__((aligned(4), section(".rodata"))) = "TH";

Targets D_8008C26C __attribute__((section(".rodata"))) = {
    { 15, -215, -415 },
};
