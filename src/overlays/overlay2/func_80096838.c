#include "types.h"
extern char D_80069DB0[];
extern char D_80069DB4[];
extern u8 D_8008796D;
u16 func_80031A1C(s32);
void func_80036CC4(char *);
void func_800B3700(s32, s32, s32, s32);
void func_80096838(void) {
    if (func_80031A1C(10) < 5) func_80036CC4(D_80069DB4); else func_80036CC4(D_80069DB0);
    func_800B3700(2, D_8008796D, 0, 0);
}
