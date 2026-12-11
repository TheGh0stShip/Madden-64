#include "types.h"
typedef void (*RuntimeCallback)(void *, s32, s32, s32, s32, s32, s32);

void func_8005B450(u8 *state, s32 first, s32 second, s32 third) {
    u8 *callbacks = *(u8 **)(state + 0x1AC);

    (*(RuntimeCallback *)(callbacks + 4))(state, 0, 0, 0, first, second, third);
}
