#include "types.h"

typedef struct {
    u8 pad00[13];
    u8 value;
    u8 label;
} MenuRecord;

typedef struct {
    char *number[3];
    MenuRecord *records[3];
    void *labels[3];
    u32 details[3];
    char *suffix[3];
} MenuSlotData;

extern MenuSlotData D_80087784;
extern char D_800E76E0[][40];
extern char D_800E7AA0[][20];
extern void *D_800E6B78[];
extern void *D_8006E458[];
extern void *D_80073DA0[];
extern char D_8006E43C[];
extern char D_8006E908[];
extern char D_8006E914[];
extern char D_8006E91C[];

extern s32 func_8003FA40(u16 group, u16 index, u16 attribute);
extern MenuRecord *func_8003ACA0(u16 player, u16 index);
extern MenuRecord *func_8003AA28(u16 index);
extern void func_800167FC(s16 value, char *buffer);
extern void func_8002E65C(void *destination, const void *source);
extern void func_8002E688(void *destination, const void *source);
extern s32 func_8004DF94(void *string);

void func_800D5918(u16 group, s16 slot, s16 variant, u16 offset, u16 player) {
    MenuRecord *record;
    u16 index;
    s32 code;

    index = func_8003FA40(group, slot + offset, 2);
    if (variant == 0) {
        record = func_8003ACA0(player, index);
    } else {
        record = func_8003AA28(index);
    }

    func_800167FC(record->value, D_800E76E0[slot]);
    D_80087784.number[slot] = D_800E76E0[slot];
    D_80087784.records[slot] = record;
    D_80087784.labels[slot] = D_800E6B78[record->label & 0x3F];
    D_80087784.details[slot] = func_8003FA40(group, slot + offset, 1);

    code = func_8003FA40(group, slot + offset, 3);
    switch (code & 0xE0) {
    case 0xE0:
        func_8002E65C(D_800E76E0[15 - slot], D_8006E458[func_8003FA40(group, slot + offset, 4)]);
        func_8002E688(D_800E76E0[15 - slot], D_80073DA0[func_8003FA40(group, slot + offset, 0)]);
        D_80087784.details[slot] = (u32)D_800E76E0[15 - slot];
        D_80087784.suffix[slot] = D_8006E43C;
        break;
    case 0x20:
        code &= 0x1F;
        func_800167FC(code, D_800E7AA0[slot]);
        func_8002E65C(&D_800E7AA0[slot][func_8004DF94(D_800E7AA0[slot])], D_8006E908);
        D_80087784.suffix[slot] = D_800E7AA0[slot];
        if (code == 1) {
            D_800E7AA0[slot][func_8004DF94(D_800E7AA0[slot]) - 1] = 0;
        }
        break;
    case 0x40:
        code &= 0x1F;
        func_800167FC(code, D_800E7AA0[slot]);
        func_8002E65C(&D_800E7AA0[slot][func_8004DF94(D_800E7AA0[slot])], D_8006E914);
        if (code == 1) {
            D_800E7AA0[slot][func_8004DF94(D_800E7AA0[slot]) - 1] = 0;
        }
        D_80087784.suffix[slot] = D_800E7AA0[slot];
        break;
    case 0x60:
        D_80087784.suffix[slot] = D_8006E91C;
        break;
    }
}
