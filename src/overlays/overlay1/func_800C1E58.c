#include "types.h"

typedef struct {
    u8 pad[0x1E];
    u8 unk1E;
} Player;

extern s32 D_80080C10;
extern Player *D_800880F0[];
extern s32 func_800BDAE8(u16 id);
extern s32 func_800BD854(s16 id, u8 arg1, s32 arg2);

void func_800BD734(s32 id) {
    if (func_800BDAE8(id) && (D_80080C10 & 4)) {
        func_800BD854(id, D_800880F0[(s16)id]->unk1E, 0x100000);
    }
}
