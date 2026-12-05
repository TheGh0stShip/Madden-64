#include "types.h"

typedef struct Inner {
    u8 pad[0x1E];
    u8 team;
} Inner;

typedef struct Event {
    u8 type;
    u8 arg;
    s16 x;
    s16 y;
    s16 pad6;
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } v;
    Inner *ptr;
} Event;

typedef struct TeamInfo {
    u8 b;
    u8 pad[0x214B];
} TeamInfo;

typedef struct CamState {
    s16 state;
    s32 x;
    s32 y;
    s32 pad[2];
    s16 flags;
    s16 count;
} CamState;

typedef struct Msg {
    u8 a;
    u8 b;
} Msg;

extern s16 D_80086BE8;
extern s16 D_80089320;
extern s32 D_80084F30;
extern s32 D_80084F34;
extern s32 D_800878E0[];
extern s32 D_800878E4;
extern s16 D_80088AE4;
extern s16 D_800876F6;
extern s16 D_80087AF0;
extern u8 D_80089356;
extern s32 D_80080C10;
extern s32 D_8008793C;
extern s16 D_8006B7AA;
extern TeamInfo D_80080C90[];
extern s32 D_8008A058;
extern u16 D_800894FC;
extern s16 D_8008616A;
extern s32 D_800893A8;
extern s32 D_800893AC;
extern CamState D_800880B0;
extern s32 D_800854A4;

extern u16 func_800C6000(void);
extern Event *func_800C6010(u16);
extern void func_80041E54(s32);
extern void func_8004192C(s32);
extern void func_80041DD4(s32, s32, s32);
extern void func_800A0F60(s32 *, u8, s16);
extern void func_800A1024(s32 *, u8, s32);
extern void func_800262D0(u16, s16);
extern void func_8009C900(s32, s32);
extern void func_8009C99C(void);
extern void func_8009C9E8(void);
extern s32 func_8009DF78(void);
extern void func_800A2BAC(s32);
extern void func_800B7DD8(s32, s32, s32, s32, s32);
extern void func_80025944(u16, s32, s32);
extern void func_800AD5D0(s32, s16, s32, s32);
extern void func_8009BD04(s32);
extern s16 func_8002098C(void);
extern void func_800E1A84(s32, Msg *);
extern void func_800E1BAC(s32, Msg *);
extern void func_80027C98(s16, s16);
extern s16 func_8001FD08(void);
extern u16 func_80031A1C(s32);
extern void func_800E2308(Inner *, u8);
extern void func_8009E0CC(void);
extern void func_800A29E8(void);

void func_8009D298(void) {
    Msg msg;
    u16 last;
    s16 done;
    s16 limit;
    Inner *cheer;
    Inner *boo;
    s32 *py;
    s32 *py2;
    s32 *py3;
    s32 *clamp;
    Event *p;
    u16 i;
    u16 count;
    s16 mode;
    u16 team;
    s16 flags;
    s16 timer;
    s16 state;

    mode = 1;
    team = 0;
    flags = 0;
    done = 0;
    limit = 0;
    cheer = 0;
    D_80086BE8 = 0;
    state = 0;
    count = func_800C6000();
    last = state ? limit : done;
    timer = D_80089320;
    boo = 0;
    D_800878E0[0] = D_80084F30;
    D_800878E4 = D_80084F34;
    for (i = 0; i < count; i++) {
        s32 *pos = D_800878E0;

        p = func_800C6010(i);
        last = i;
        switch (p->type) {
        case 3:
            mode = 9;
            done = 1;
            break;
        case 5:
            mode = 3;
            break;
        case 7:
            mode = 2;
            break;
        case 9:
            mode = 5;
            if (D_80089320 == -1) {
                team = p->ptr->team;
            }
            break;
        case 15:
            mode = 7;
            break;
        case 13:
            team = p->ptr->team;
            mode = 4;
            break;
        case 19:
            team = p->arg;
            limit = p->y;
            mode = 6;
            break;
        case 20:
            mode = 0;
            if (limit < p->y && team == D_80088AE4) {
                pos[0] = p->x * 0x10000;
                pos[1] = limit * 0x10000;
            } else {
                pos[0] = p->x * 0x10000;
                pos[1] = p->y * 0x10000;
            }
            break;
        case 6:
        case 8:
            cheer = p->ptr;
            goto clear;
        case 14:
            if (team == p->ptr->team) {
                pos[0] = (s32)((u32)(-p->x) << 16);
                pos[1] = (s32)((u32)(-p->y) << 16);
                i = count;
            }
        case 4:
        case 10:
        case 21:
        clear:
            mode = 0;
            break;
        case 17:
            if (D_80089320 == 0) {
                if (D_80088AE4 != 0) {
                    func_80041DD4(0x3A, 0xE, 0xF0);
                } else {
                    func_80041E54(0xC);
                }
            } else {
                if (D_80088AE4 != 0) {
                    func_8004192C(1);
                } else {
                    func_80041E54(0xC);
                }
            }
            break;
        case 16:
            if (D_80089320 == 0) {
                state = 1;
                if (D_80088AE4 != 0) {
                    func_8004192C(1);
                } else {
                    func_80041DD4(0x3A, 0xF, 0xF0);
                }
            } else {
                state = 3;
                if (D_80088AE4 == 0) {
                    func_80041DD4(0x3A, 0xF, 0xF0);
                }
            }
            break;
        case 24:
            if (mode == 3) {
                if (D_800876F6 == 0 && p->ptr != 0) {
                    pos[0] = p->x * 0x10000;
                    pos[1] = p->y * 0x10000;
                    func_800A0F60(pos, p->arg, p->v.h.lo);
                    i = count;
                }
            } else if (p->ptr != 0) {
                pos[0] = p->x * 0x10000;
                pos[1] = p->y * 0x10000;
                func_800A0F60(pos, p->arg, p->v.h.lo);
                i = count;
            } else {
                switch (mode) {
                case 2:
                    pos[0] = p->x * 0x10000;
                    pos[1] = p->y * 0x10000;
                    i = count;
                    break;
                case 6:
                    if (limit < p->y && team == D_80088AE4) {
                        pos[0] = p->x * 0x10000;
                        pos[1] = limit * 0x10000;
                    } else {
                        pos[0] = p->x * 0x10000;
                        pos[1] = p->y * 0x10000;
                    }
                    i = count;
                    break;
                case 4:
                    if (p->y < -800) {
                        pos[1] = -(960 << 16);
                        pos[0] = 0;
                        D_80087AF0 = 1;
                    } else {
                        pos[0] = 0;
                        D_80087AF0 = -1;
                        pos[1] = p->y * 0x10000;
                    }
                    i = count;
                    break;
                case 5:
                    if (p->y < -800) {
                        pos[1] = -(960 << 16);
                        pos[0] = 0;
                        D_80087AF0 = 1;
                    } else {
                        pos[0] = 0;
                        D_80087AF0 = -1;
                        pos[1] = p->y * 0x10000;
                    }
                    i = count;
                    break;
                }
            }
            break;
        case 30:
            if (p->arg != 0xFF) {
                pos[0] = p->x * 0x10000;
                pos[1] = p->y * 0x10000;
                func_800A1024(pos, p->arg, p->v.w);
                boo = p->ptr;
            }
            break;
        case 33:
            pos[0] = p->x * 0x10000;
            pos[1] = p->y * 0x10000;
            i = count;
            break;
        case 12:
            if (p->y < -800) {
                pos[1] = -(960 << 16);
                pos[0] = 0;
                D_80087AF0 = 1;
            } else {
                D_800878E4 = p->y * 0x10000;
                D_800878E0[0] = 0;
                D_80087AF0 = -1;
            }
            i = count;
            break;
        case 11:
            pos[0] = p->x * 0x10000;
            pos[1] = p->y * 0x10000;
            mode = 5;
            if (p->y < -800) {
                pos[1] = -(960 << 16);
                pos[0] = 0;
                D_80087AF0 = 1;
            }
            i = count;
            break;
        case 22:
            pos[0] = p->x * 0x10000;
            pos[1] = p->y * 0x10000;
            mode = 5;
            if (p->y < -800) {
                pos[1] = -(960 << 16);
                pos[0] = 0;
                D_80087AF0 = 1;
                func_8004192C(1);
            }
            i = count;
            break;
        case 23:
            i = count;
            break;
        case 25:
            if (p->ptr != 0 && p->y > 0) {
                pos[0] = p->x * 0x10000;
                pos[1] = 800 << 16;
                i = count;
            }
            break;
        }
    }

    D_80089356 = done;
    if (done == 1) {
        py = &D_800878E4;
        if (*py > (800 << 16)) {
            *py = 800 << 16;
        }
        py = &D_800878E4;
        if (*py < (-(800 << 16))) {
            *py = -(802 << 16);
        }
        func_800262D0(last, *py >> 16);
        func_8009C900(0x28, 1);
        func_8009C99C();
        if (timer > 0) {
            if (D_80080C10 & 1) {
                flags |= 8;
                timer = 1;
                func_8009C9E8();
                func_8009C900(0x19, 2);
            } else {
                if (mode == 7) {
                    if (state == 3) {
                        flags |= 0x10;
                        goto skip;
                    }
                    *py = D_80084F34 + (-(112 << 16));
                    if (*py > (480 << 16)) {
                        *py = 480 << 16;
                    }
                    if (*py < (-(784 << 16))) {
                        *py = -(784 << 16);
                    }
                    flags |= 4;
                }
            skip:
                if (D_800878E4 >= D_8008793C) {
                    if (D_800878E4 - D_8008793C < 0x80000) {
                        if (func_8009DF78()) {
                            func_800A2BAC(0x1500);
                            func_800B7DD8(2, 0xC, 0, 0, 0);
                        }
                    }
                    if (!(D_80080C10 & 1) && D_800878E4 < (800 << 16)) {
                        func_80025944(D_80088AE4, 0xC, 1);
                    }
                    flags |= 8;
                    timer = 1;
                } else if (!(flags & 4)) {
                    if (D_8008793C - D_800878E4 < 0x80000) {
                        if (func_8009DF78()) {
                            func_800A2BAC(0x1300);
                            func_800B7DD8(2, 0xC, 0, 0, 0);
                        }
                    }
                    timer++;
                    if (D_80089320 >= 4) {
                        timer = 1;
                        flags |= 4;
                    }
                }
            }
            if (D_80080C10 & 0x800000) {
                func_8009C9E8();
                flags |= 8;
                func_8009C900(0x19, 2);
            }
            if (D_800878E4 >= (800 << 16)) {
                state = 6;
            }
        } else {
            if (D_80089320 == 0) {
                if (mode != 7) {
                    func_80025944(D_80088AE4, 0xD, 1);
                }
                if (*py >= (800 << 16)) {
                    if (D_80088AE4 == 0) {
                        func_80041DD4(0x3A, 0xF, 0xF0);
                    }
                    state = 2;
                    func_800AD5D0(0xB, D_80088AE4, 0, 0);
                    func_80025944(D_80088AE4, 0xE, 1);
                } else if (D_8006B7AA == 0x12) {
                    func_800AD5D0(0x13, D_80088AE4, 0, 0);
                } else {
                    func_800AD5D0(0xC, D_80088AE4, 0, 0);
                    if (D_80088AE4 == 0) {
                        func_80041E54(0xC);
                    } else {
                        func_8004192C(1);
                    }
                }
                py2 = &D_800878E4;
                if (*py2 <= (-(800 << 16))) {
                    *py2 = 0;
                }
                flags |= 0x10;
            }
            if (D_80089320 == -1) {
                func_8004192C(1);
                if (D_800878E4 >= (800 << 16)) {
                    state = 6;
                }
                flags |= 8;
                timer = 1;
            }
        }
        if (state == 6) {
            if (D_80088AE4 == 0) {
                func_8004192C(1);
            } else {
                func_80041E54(0xC);
            }
            func_8009BD04(3);
            func_8009C9E8();
            timer = 0;
            func_8009C900(0x19, 2);
            D_800878E4 = 768 << 16;
            D_800878E0[0] = 0;
            if (func_8002098C() == 0) {
                func_800B7DD8(2, 0xF, D_80080C90[D_80088AE4].b, 0, 0);
                if (D_8008A058 != 0) {
                msg.a = 1;
                msg.b = 8;
                func_800E1A84(D_8008A058, &msg);
                msg.a = 0x25;
                msg.b = 0;
                func_800E1BAC(D_8008A058, &msg);
                D_800894FC += 0x3C;
                }
            }
        }
        py3 = &D_800878E4;
        if (*py3 < (-(800 << 16))) {
            if (D_80087AF0 < 0) {
                func_8004192C(1);
                func_8009BD04(3);
                flags |= 0x10;
                state = -2;
                D_80087AF0 = -1;
            } else {
                timer = 1;
                D_800878E0[0] = 0;
                *py3 = -(480 << 16);
                D_80087AF0 = timer;
                flags |= 8;
            }
        } else {
            D_80087AF0 = -1;
        }
        func_80027C98(timer, flags);
    } else if (D_8008616A == 1000) {
        if (!(D_80080C10 & 0x400)) {
            func_8009C900(0x28, 2);
        }
    }

    clamp = &D_800893A8;
    *clamp = D_800878E0[0];
    if (*clamp > (368 << 16)) {
        *clamp = 368 << 16;
    }
    if (*clamp < (-(368 << 16))) {
        *clamp = -(368 << 16);
    }
    D_800880B0.state = state;
    D_800880B0.x = D_800878E0[0];
    D_800880B0.flags = flags;
    D_800880B0.count = timer;
    D_800893AC = D_800878E4;
    D_800880B0.y = D_800878E4;
    if (func_8001FD08() != 0 || done != 1) {
        return;
    }
    if (!(D_80080C10 & 0x800001) && D_800880B0.state == 0 && D_80089320 != -1) {
        if (cheer != 0 && (D_800880B0.flags & 8) &&
            D_80084F34 + (192 << 16) < D_800880B0.y) {
            if (func_80031A1C(100) < 25) {
                func_800E2308(cheer, func_80031A1C(4) + 12);
            }
        }
        if (boo != 0 && D_800880B0.y < D_80084F34 + (-(80 << 16))) {
            if (func_80031A1C(100) < 60) {
                func_800E2308(boo, func_80031A1C(12));
            }
        }
    }
    if (D_800854A4 == 0) {
        func_8009E0CC();
    } else {
        func_8009C9E8();
        func_8009C900(0x19, 2);
    }
    func_800A29E8();
}
