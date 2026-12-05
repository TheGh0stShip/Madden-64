#include "types.h"

typedef struct {
    void *object;
    u8 pad04[0x14];
    s32 selection;
    s32 state;
    s32 duration;
    u8 pad24[0x18];
    u8 *chain;
} PlayerMenuObject;

typedef struct {
    u8 pad00[0x44];
    u8 *first;
    u8 *second;
    u8 *first_rows[3];
    u8 *third;
    u8 *fourth;
    u8 *second_rows[3];
} PlayerMenuRuntime;

typedef struct {
    s32 flags;
    s16 kind;
    s16 option;
    s16 value;
    u8 pad0A[2];
    s32 size;
    s32 extra;
    s32 reserved[4];
} PlayerMenuChainArgs;

extern u8 *D_80084F1C;
extern u8 *volatile D_80084F14;
extern u8 *volatile D_80082DD0;
extern u8 *volatile D_80082DC8;
extern volatile u16 D_80084EE2;
extern volatile u16 D_80082D96;
extern u8 D_80088098;
extern s8 D_80084FA8;
extern s32 D_800E6D0C[4];
extern s32 D_800E6D84[4];
extern void *D_800E6C7C[3];
extern void *D_800E6C6C[4];

extern PlayerMenuRuntime *func_800DD634(void);
extern void func_80017010(u8 *wrapper, u16 value);
extern void *menu_player_finalize(u32 index, u32 selection, u32 roster);
extern void func_8001F81C(u8 index, s8 value);
extern void *overlay5_runtime_object_construct(s32 value, PlayerMenuObject *object, void *config);
extern u8 *object_chain_create(s32 type, void *argument);
extern void func_80016FE4(u8 *wrapper);
extern s16 func_800B2230(void);
extern s32 func_8009EC0C(s16 team);
extern void func_800DFAF8(void *object, void *key, s16 value);

void func_800C8598(PlayerMenuObject *arg0) {
    PlayerMenuObject *object;
    volatile PlayerMenuRuntime *runtime;
    PlayerMenuChainArgs args;
    u8 *chain;
    s8 i;
    volatile u16 *count;
    u8 **first = &D_80084F1C;

    runtime = func_800DD634();
    object = arg0;
    runtime->first = *first;
    runtime->second = D_80084F14;
    runtime->third = D_80082DD0;
    runtime->fourth = D_80082DC8;
    func_80017010(D_80082DD0, 4);
    func_80017010(D_80082DC8, 4);
    func_80017010(*first, 4);
    func_80017010(D_80084F14, 4);

    menu_player_finalize(0, 0, 1);
    menu_player_finalize(1, 1, 0);
    func_8001F81C(0, 1);
    func_8001F81C(1, 0);

    object->duration = 250;
    object->state = 0;
    if (D_80088098 == 1) {
        object->selection = 1040;
        overlay5_runtime_object_construct(1032, object, D_800E6D0C);
    } else {
        object->selection = 1200;
        overlay5_runtime_object_construct(1192, object, D_800E6D84);
    }

    args.kind = 4;
    args.size = 16;
    args.option = 0;
    args.value = 0;
    args.extra = 0;
    args.flags = 129;
    chain = object_chain_create(0, &args);
    func_80016FE4(chain);
    object->chain = chain;

    count = &D_80084EE2;
    for (i = 0; i < *count; i++) {
        runtime->first_rows[i] = chain;
    }
    for (; i < 3; i++) {
        runtime->first_rows[i] = 0;
    }
    count = &D_80082D96;
    for (i = 0; i < *count; i++) {
        runtime->second_rows[i] = chain;
    }
    for (; i < 3; i++) {
        runtime->second_rows[i] = 0;
    }

    if (D_80088098 == 1) {
        if (func_800B2230() == 0) {
            func_800DFAF8(object->object, D_800E6C7C, 0);
        }
        if ((u16)func_8009EC0C(D_80084FA8) == 0) {
            func_800DFAF8(object->object, D_800E6C6C, 0);
        }
    }
}
