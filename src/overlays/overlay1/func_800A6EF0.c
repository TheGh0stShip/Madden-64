#include "types.h"

typedef struct {
    u8 pad_00[0x14];
    u32 flags;
} Object;

typedef struct {
    u8 pad_00[0x24];
    Object* object;
} ObjectHolder;

extern s32 D_80087FA4;
extern ObjectHolder* D_80087FA0;

void func_800A27CC(void) {
    if (D_80087FA4 != 8) {
        Object* object = D_80087FA0->object;
        object->flags &= ~1U;
    }
}
