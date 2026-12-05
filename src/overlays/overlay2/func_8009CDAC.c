#include "types.h"

typedef struct {
    u8 a;
    u8 b;
    u8 scoreA;
    u8 scoreB;
    u8 unk4;
    u8 unk5;
} Pairing;

typedef struct {
    s8 count;
    s8 state;
} SlotTable;

extern SlotTable D_800C4AD2;
extern s8 D_800C4AD3;
extern Pairing D_800C4E6C[];

#define WINNER(p) ((p).scoreA > (p).scoreB ? (p).a : (p).b)

void func_8009CDAC(void) {
    s32 wins[8];
    s32 order[8];
    s32 low[4];
    s32 high[4];
    s32 step;
    s32 n;
    s32 j;
    s32 k;
    s32 swapped;
    s32 t;
    s32 i;
    u8 seeds[3][4] = { { 0, 3, 1, 2 }, { 0, 1, 2, 3 }, { 0, 2, 1, 3 } };

    switch (D_800C4AD3) {
    case -1:
        step = 4;
        if (D_800C4AD2.count == 4) {
            step = 2;
        }
        for (i = 0; i < 19; i++) {
            D_800C4E6C[i].a = 0xFF;
            D_800C4E6C[i].b = 0xFF;
            D_800C4E6C[i].scoreA = 0;
            D_800C4E6C[i].scoreB = 0;
            D_800C4E6C[i].unk4 = 0;
            D_800C4E6C[i].unk5 = 0;
        }
        for (i = 0; i < 3; i++) {
            if (i == 2) {
                D_800C4E6C[step + step].a = seeds[2][0];
                D_800C4E6C[step + step].b = seeds[2][1];
                D_800C4E6C[step + step + 1].b = seeds[2][2];
                D_800C4E6C[step + step + 1].a = seeds[2][3];
            } else {
                D_800C4E6C[step * i].b = seeds[i][0];
                D_800C4E6C[step * i].a = seeds[i][1];
                D_800C4E6C[step * i + 1].a = seeds[i][2];
                D_800C4E6C[step * i + 1].b = seeds[i][3];
            }
        }
        if (D_800C4AD2.count == 8) {
            for (i = 0; i < 3; i++) {
                if (i == 2) {
                    D_800C4E6C[step * 2 + 2].a = seeds[2][0] + 4;
                    D_800C4E6C[step * 2 + 2].b = seeds[2][1] + 4;
                    D_800C4E6C[step * 2 + 3].b = seeds[2][2] + 4;
                    D_800C4E6C[step * 2 + 3].a = seeds[2][3] + 4;
                } else {
                    D_800C4E6C[step * i + 2].b = seeds[i][0] + 4;
                    D_800C4E6C[step * i + 2].a = seeds[i][1] + 4;
                    D_800C4E6C[step * i + 3].a = seeds[i][2] + 4;
                    D_800C4E6C[step * i + 3].b = seeds[i][3] + 4;
                }
            }
        }
        D_800C4AD3 = 0;
        break;
    case 0:
    case 1:
        D_800C4AD2.state++;
        break;
    case 2:
        for (i = 0; i < 8; i++) {
            wins[i] = 0;
            order[i] = i;
        }
        n = D_800C4AD2.count / 4 * 6;
        for (i = 0; i < n; i++) {
            if (D_800C4E6C[i].scoreA > D_800C4E6C[i].scoreB) {
                wins[D_800C4E6C[i].a]++;
            } else {
                wins[D_800C4E6C[i].b]++;
            }
        }
        do {
            swapped = 0;
            for (i = 0; i < 7; i++) {
                if (wins[i] < wins[i + 1]) {
                    t = wins[i];
                    wins[i] = wins[i + 1];
                    wins[i + 1] = t;
                    t = order[i];
                    order[i] = order[i + 1];
                    order[i + 1] = t;
                    swapped++;
                }
            }
        } while (swapped);
        j = 0;
        k = 0;
        for (i = 0; i < 8; i++) {
            if (order[i] < 4) {
                low[j++] = order[i];
            } else {
                high[k++] = order[i];
            }
        }
        j = 6;
        if (D_800C4AD2.count == 8) {
            j = 12;
        }
        D_800C4E6C[j].a = low[3];
        D_800C4E6C[j].b = low[0];
        D_800C4E6C[j].scoreA = 0;
        D_800C4E6C[j].scoreB = 0;
        D_800C4E6C[j].unk4 = 0;
        D_800C4E6C[j].unk5 = 0;
        j++;
        D_800C4E6C[j].a = low[2];
        D_800C4E6C[j].b = low[1];
        D_800C4E6C[j].scoreA = 0;
        D_800C4E6C[j].scoreB = 0;
        D_800C4E6C[j].unk4 = 0;
        D_800C4E6C[j].unk5 = 0;
        j++;
        if (D_800C4AD2.count == 8) {
            D_800C4E6C[j].a = high[3];
            D_800C4E6C[j].b = high[0];
            D_800C4E6C[j].scoreA = 0;
            D_800C4E6C[j].scoreB = 0;
            D_800C4E6C[j].unk4 = 0;
            D_800C4E6C[j].unk5 = 0;
            j++;
            D_800C4E6C[j].a = high[2];
            D_800C4E6C[j].b = high[1];
            D_800C4E6C[j].scoreA = 0;
            D_800C4E6C[j].scoreB = 0;
            D_800C4E6C[j].unk4 = 0;
            D_800C4E6C[j].unk5 = 0;
        }
        D_800C4AD3++;
        break;
    case 3:
        if (D_800C4AD2.count == 4) {
            n = WINNER(D_800C4E6C[6]);
            swapped = WINNER(D_800C4E6C[7]);
            D_800C4E6C[8].a = n;
            D_800C4E6C[8].b = swapped;
            D_800C4E6C[8].scoreA = 0;
            D_800C4E6C[8].scoreB = 0;
            D_800C4E6C[8].unk4 = 0;
            D_800C4E6C[8].unk5 = 0;
            D_800C4AD3++;
        } else {
            n = WINNER(D_800C4E6C[12]);
            swapped = WINNER(D_800C4E6C[13]);
            D_800C4E6C[16].a = n;
            D_800C4E6C[16].b = swapped;
            D_800C4E6C[16].scoreA = 0;
            D_800C4E6C[16].scoreB = 0;
            D_800C4E6C[16].unk4 = 0;
            D_800C4E6C[16].unk5 = 0;
            n = WINNER(D_800C4E6C[14]);
            swapped = WINNER(D_800C4E6C[15]);
            D_800C4E6C[17].a = n;
            D_800C4E6C[17].b = swapped;
            D_800C4E6C[17].scoreA = 0;
            D_800C4E6C[17].scoreB = 0;
            D_800C4E6C[17].unk4 = 0;
            D_800C4E6C[17].unk5 = 0;
            D_800C4AD3++;
        }
        break;
    case 4:
        if (D_800C4AD2.count == 4) {
            break;
        }
        n = WINNER(D_800C4E6C[16]);
        swapped = WINNER(D_800C4E6C[17]);
        D_800C4E6C[18].a = n;
        D_800C4E6C[18].b = swapped;
        D_800C4E6C[18].scoreA = 0;
        D_800C4E6C[18].scoreB = 0;
        D_800C4E6C[18].unk4 = 0;
        D_800C4E6C[18].unk5 = 0;
        D_800C4AD3++;
        break;
    case 5:
        break;
    }
}
