#include "types.h"

typedef struct {
    u8 pad_00[4];
    u16 unk_04;
    u16 unk_06;
} Sprite;

typedef struct {
    u8 pad_00[8];
    Sprite* unk_08;
} Obj;

void func_80097590(void* arg0, u16 first, u16 second) {
    Obj* object = arg0;
    Sprite* sprite = object->unk_08;

    sprite->unk_04 = first;
    sprite->unk_06 = second;
}
