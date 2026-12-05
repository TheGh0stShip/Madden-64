typedef signed char s8; typedef unsigned char u8; typedef signed short s16; typedef unsigned short u16;
typedef signed int s32; typedef unsigned int u32;

typedef struct {
    s16 state;
    s16 pad2;
    s32 unk4;
    s32 unk8;
    s32 padC[2];
    u16 flags;
    s16 unk16;
} MenuPlayerState;

typedef struct {
    void *handler;
    s32 arg0;
    void *arg1;
    s32 mode;
    s16 value;
} Task;

typedef struct {
    u8 flags;
    u8 pad[11];
} ModeEntry;

typedef struct {
    u8 pad[0x1E];
    u8 team;
} Player;

extern void func_8001FC68(void);
extern void func_800201B8(void);
extern void func_8002062C(void);
extern s32 func_8002E7A0(s32, s32);
extern void func_8009BD04(s32);
extern void func_8009C900(s32, s32);
extern void func_8009C9E8(void);
extern void func_800AE924(Task *);

extern ModeEntry D_80069ED6[];
extern s32 D_80080C10;
extern s32 D_80084F34;
extern s16 D_80087114;
extern MenuPlayerState D_80087768;
extern s16 D_80087A80;
extern s16 D_800880B0;
extern s32 D_800880B4;
extern s32 D_800880B8;
extern u16 D_800880C4;
extern u16 D_800880C6;
extern s16 D_80088AE4;
extern s16 D_80089320;
extern s16 D_800894F8;
extern s32 D_8008A720;
extern u16 D_8008A740;
extern Player *D_8008A744;
extern s32 D_8008A748;
extern s16 D_8008A750;
extern s8 D_8008AFB8;
extern u8 D_800AC5F8[];
extern u8 D_800AEDE8[];

s32 menu_player_state_update(void) {
    Task task;
    Task task2;
    s32 neg;
    u16 *mode;

    D_80087114 = 0;
    if (D_80087A80 <= 0) {
        return 0;
    }
    if (D_800894F8 != 0) {
        return 0;
    }
    D_800894F8 = 1;
    D_80087768.state = 0;
    D_80087768.unk4 = D_800880B4;
    D_80087768.unk8 = D_800880B8;
    D_80087768.flags = D_800880C4;
    D_80087768.unk16 = D_800880C6;
    D_80087768.flags &= 0xFFE3;
    if (D_8008A740 == 0x12) {
        s32 *limit = &D_80084F34;
        if (*limit - 0x1400000 < D_8008A748) {
            D_80087114 = 1;
            if (!((func_8002E7A0(*limit, 0x500000) >> 16) & 1)) {
                D_80087768.unk16 = -1;
                D_80087768.unk8 = *limit + 0x500000;
            } else {
                D_80087768.flags |= 8;
            }
        } else {
            D_80087768.unk8 = *limit - 0x1E00000;
            D_80087768.flags |= 8;
        }
    } else {
        if (D_8008A750 == D_80088AE4) {
            if (D_80080C10 & 1) {
                func_8001FC68();
            }
            if (D_8008A744->team == D_80088AE4) {
                if (D_80089320 == -1) {
                    func_8001FC68();
                }
                if (D_8008A748 < -0x3200000) {
                    D_80087768.state = -2;
                    D_80087768.flags |= 0x10;
                } else {
                    if (D_80084F34 < D_8008A748) {
                        if (D_80087768.unk8 >= D_8008A748) {
                            D_80087768.unk8 = D_8008A748;
                        } else if (D_80087768.unk8 < D_80084F34) {
                            D_80087768.unk8 = D_80084F34;
                        }
                    } else {
                        D_80087768.unk8 = D_80084F34;
                    }
                    if (D_80087768.unk8 <= -0x3200000) {
                        D_80087768.state = -2;
                        D_80087768.flags |= 0x10;
                    }
                }
            } else {
                if (D_80089320 == -1) {
                    if (D_800880B0 > 0) {
                        D_80087768.state = D_800880B0;
                    } else {
                        D_80087768.flags |= 8;
                    }
                    D_80089320 = 1;
                    D_80084F34 = D_8008A748;
                }
                D_80080C10 |= 0x100000;
            }
        } else if (D_8008A744->team != D_80088AE4) {
            D_80087768.flags |= 2;
        } else {
            D_80087114 = 1;
            neg = -D_80084F34;
            if (D_8008A748 < neg) {
                D_80087768.unk8 = D_80084F34;
            } else if (D_8008A720 < D_8008A748) {
                if (D_8008A720 < neg) {
                    D_80087768.unk8 = D_80084F34;
                } else {
                    D_80087768.unk8 = -D_8008A720;
                }
            } else {
                D_80087768.unk8 = -D_8008A748;
            }
            D_80087768.flags |= 2;
            D_80080C10 |= 0x100000;
        }
        func_800201B8();
    }
    func_8009C900(0x19, 2);
    if (D_80080C10 & 0x200) {
        D_8008AFB8 = 1;
    } else {
        D_8008AFB8 = 0;
    }
    func_8009BD04(3);
    func_8009C9E8();
    func_8009C900(0x19, 2);
    mode = &D_8008A740;
    if ((D_80069ED6[*mode].flags & 1) || D_80087114 == 1) {
        func_8002062C();
        task.handler = D_800AC5F8;
        task.mode = 2;
        task.value = 0xAF;
        task.arg0 = *mode;
        task.arg1 = D_8008A744;
        func_800AE924(&task);
    } else {
        task2.handler = D_800AC5F8;
        task2.arg0 = *mode;
        task2.mode = 3;
        task2.value = 0xAF;
        task2.arg1 = D_8008A744;
        func_800AE924(&task2);
        task2.handler = D_800AEDE8;
        task2.value = 0;
        func_800AE924(&task2);
    }
    return 1;
}
