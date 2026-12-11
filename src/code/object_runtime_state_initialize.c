#include "types.h"

typedef struct ObjectEvent {
    void (*dispatch)(void *object);
    u8 pad04[0x10];
    s32 type;
    s32 expected;
    s32 actual;
} ObjectEvent;

typedef struct ObjectRuntime {
    ObjectEvent *event;
    void *memory;
    void *progress;
    s32 active;
    s32 state;
    void *source;
    u8 pad18[0xA4 - 0x18];
    void *tables[4];
    void *first_slots[4];
    void *second_slots[4];
    u8 padD4[0x1D0 - 0xD4];
} ObjectRuntime;

extern void func_8002E58C(void *pointer, s32 value, u32 size);
extern void func_800647F0(ObjectRuntime *object);
extern void func_80058CB0(ObjectRuntime *object);
extern void func_80056A08(ObjectRuntime *object);

void func_80054DB0(ObjectRuntime *object, s32 kind, s32 size)
{
    ObjectEvent *event;
    s32 i;

    object->memory = 0;
    if (kind != 0x3D) {
        object->event->type = 0xA;
        object->event->expected = 0x3D;
        object->event->actual = kind;
        object->event->dispatch(object);
    }
    if (size != 0x1D0) {
        object->event->type = 0x13;
        object->event->expected = 0x1D0;
        object->event->actual = size;
        object->event->dispatch(object);
    }
    event = object->event;
    func_8002E58C(object, 0, sizeof(ObjectRuntime));
    object->event = event;
    object->active = 1;
    func_800647F0(object);
    object->progress = 0;
    object->source = 0;
    for (i = 0; i < 4; i++) {
        object->tables[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        object->first_slots[i] = 0;
        object->second_slots[i] = 0;
    }
    func_80058CB0(object);
    func_80056A08(object);
    object->state = 0xC8;
}
