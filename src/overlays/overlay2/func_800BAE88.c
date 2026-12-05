#include "types.h"

typedef struct {
    u8 pad00[0xD];
    u8 unk_0D;
    u8 pad0E[2];
    s16 slots[23];
    char name[0xD];
    u8 unk_4B;
    u8 unk_4C;
    u8 unk_4D;
    u8 unk_4E;
    u8 unk_4F;
    u8 unk_50[5];
    u8 unk_55[5];
    u8 unk_5A;
    u8 pad5B;
    u8 unk_5C[17];
} Tally;

typedef struct {
    char name[0xD];
    u8 unk_0D;
    u8 unk_0E;
    u8 ratings[17];
    u8 unk_20;
    u8 unk_21;
    u8 unk_22;
    u8 unk_23;
    u8 unk_24;
    u8 unk_25;
    u8 unk_26;
    u8 unk_27;
} PlayerCard;

extern Tally *D_800895EC;
extern u8 *D_800C3684[];
extern f64 *D_800C38C0[];
void func_8002E65C(char *destination, char *source);

void func_800BAE88(PlayerCard *card) {
    s16 total;
    u32 i;
    u32 level_index;
    u32 j;
    s32 value;
    u8 *dst;
    s16 level;

    func_8002E65C(card->name, D_800895EC->name);
    do {
        card->unk_0D = D_800895EC->unk_4C;
        card->unk_0E = D_800895EC->unk_4B;
        card->ratings[0] = D_800895EC->unk_4D;
    } while (0);
    card->ratings[1] = D_800895EC->unk_0D + 60;
    card->unk_21 = D_800895EC->unk_4F;
    card->unk_20 = D_800895EC->unk_4E;
    card->unk_25 = 0;
    card->unk_24 = 0;
    card->unk_27 = 0;
    card->unk_26 = 0;
    card->unk_23 = 0;
    dst = &card->ratings[2];
    for (i = 2; i < 17; i++, dst++) {
        value = D_800895EC->slots[i];
        if (value != -1) {
            *dst = ((value * 253) / 100) + 1;
        } else {
            j = D_800895EC->unk_5C[i];
            if (!(D_800C3684[D_800895EC->unk_4B][j * 2] & 0x80)) {
                value = D_800895EC->unk_50[j];
                *dst = ((value * 253) / 100) + 1;
            }
        }
    }

    total = 1;
    level_index = 0;
    while (level_index < 5) {
        if (!(D_800C3684[D_800895EC->unk_4B][level_index * 2] & 0x80)) {
            level = (s32)D_800895EC->unk_50[level_index] / (s32)(D_800895EC->unk_55[level_index] >> 2);
            if (level >= 4) {
                level = 3;
            }
            total = total + D_800C38C0[D_800895EC->unk_4B][level + 1];
        }
        level_index++;
    }

    card->unk_22 = total;
    D_800895EC->unk_5A = total;
}
