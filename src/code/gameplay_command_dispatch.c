#include "types.h"

extern void func_8000047C(void);
extern void func_80032B00(void *config);
extern void func_8002FE10(s32 size);
extern void func_80030258(void *config);
extern void func_80035428(s32 count);
extern void func_8003C780(s32 count);
extern void func_8003C7E4(s32 slot, s32 value);
extern void func_8002F594(void);
extern s16 func_80030620(void);
extern void func_8003190C(void *context);
extern void func_80030B9C(s16 index, s32 *flags);
extern u32 func_800E14D0(s32 index);
extern s32 func_800E1354(void);
extern void func_8002F038(void);
extern void func_8002EE7C(s32 operation, s32 state);
extern void global_runtime_state_initialize(void);
extern void func_80011B4C(void);
extern void func_800218D4(s32 index, s32 active);
extern void func_80030778(void);
extern u32 func_80030DF0(void);
extern void func_80030910(void);
extern void func_80030050(void);
extern void func_8008B8E8(void);
extern void func_800E49F0(void);
extern void func_800908B8(void);

extern u8 D_800696DC[];
extern u8 D_800696E8[];
extern u8 D_80089C18;
extern volatile s32 D_80088620;
extern s32 D_8000031C;
extern s16 D_80086DA8;
extern s8 D_80086DE4[];
extern s16 D_80084F6C;
extern void (*D_80086DD8)(void);

void gameplay_command_dispatch(void *argument)
{
    s32 flags;
    s32 i;
    s32 blocked;
    s32 next_mode;
    s8 *controller;
    void (*current)(void);

    func_8000047C();
    func_80032B00(D_800696DC);
    func_8002FE10(16);
    func_80030258(D_800696E8);
    func_80035428(32);
    func_8003C780(2);
    func_8003C7E4(0, 2);
    func_8003C7E4(1, 5);
    func_8002F594();
    flags = func_80030620();
    func_8003190C((void *)0x3030);

    D_80089C18 = 0;
    if (flags == 0) {
        goto mode_three;
    }
    func_80030B9C(0, &flags);
    if (flags != 0x1000) {
        goto check_mode_three;
    }
    next_mode = 2;
    goto write_mode;
scan_failed:
    blocked = 1;
    goto scan_complete;
check_mode_three:
    if (flags == 0x2130) {
        goto mode_three;
    }
    i = 0;
    blocked = 0;
    if (i < D_80086DA8) {
        controller = D_80086DE4;
        do {
            D_80084F6C = *controller;
            if (func_800E14D0(*controller) >= 123) {
                blocked = 1;
                break;
            }
            if (func_800E1354()) {
                goto scan_failed;
            }
            i++;
            controller++;
        } while (i < D_80086DA8);
    }
scan_complete:
    if (blocked) {
        goto mode_selected;
    }
    next_mode = 1;
    goto write_mode;
mode_three:
    next_mode = 3;
write_mode:
    D_80089C18 = next_mode;
mode_selected:
    if ((D_80089C18 == 3) | (D_80089C18 == 1)) {
        func_8002F038();
    }
    if (D_8000031C == 0) {
        D_80088620 = 0;
        func_8002EE7C(0x83, 1);
        while (D_80088620 < 120) {
        }
        D_80088620 = 0;
        func_8002EE7C(0x84, 0);
        while (D_80088620 < 150) {
        }
        D_8000031C = 1;
    }
    func_80035428(32);
    global_runtime_state_initialize();
    func_80011B4C();
    func_8003C7E4(0, 3);
    if (D_80089C18 == 0) {
        func_800218D4(0, 1);
        func_80030778();
        flags = func_80030DF0();
        if ((flags & 0x2030) == 0x2030) {
            func_800218D4(2, 1);
            func_800218D4(3, 1);
        }
    }

    for (;;) {
        func_80030910();
        current = D_80086DD8;
        if (current == func_8008B8E8 || current == func_800E49F0) {
            func_8003C7E4(0, 1);
            func_8003C7E4(1, 4);
            current = D_80086DD8;
        }
        if (current == func_800908B8) {
            func_8003C7E4(0, 2);
            func_8003C7E4(1, 5);
            func_80011B4C();
        }
        D_80086DD8();
        func_80030050();
    }
}
