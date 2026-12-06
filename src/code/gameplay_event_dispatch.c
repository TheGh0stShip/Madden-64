#include "types.h"

typedef struct Rec {
    u8 pad[0x1E];
    u8 team;
    u8 slot;
} Rec;

typedef struct Event {
    u8 type;
    u8 b1;
    u8 pad2[2];
    s16 pos;
    u8 pad6[2];
    s32 kind;
    Rec *rec;
} Event;

extern s32 func_80022078(s32, u8);
extern void func_80025794(u8, u8, s32, s16);
extern void func_80025944(s32, s32, s16);
extern s16 func_800278D8(s16, s16);
extern void func_80027908(Rec *, s16);
extern void func_80027994(Rec *, s16);
extern void func_80027A58(Rec *, s16);
extern void func_80027C3C(Rec *, s16);
extern void interface_command_group_primary(Rec *, s16);
extern void interface_command_group_secondary(Rec *, s16);
extern void func_8002950C(u8, u8, s32, s8);
extern u8 func_800297FC(Rec *);
extern void func_80041DD4(s32, s32, s32);
extern void func_80041E54(s32);
extern void func_800AD5D0(s32, s32, Rec *, Rec *);
extern void func_800AD77C(s32);
extern s32 func_800B932C(s16, s16);
extern Event *func_800C6010(u16);

extern s32 D_80080C10;
typedef struct { u16 players[11]; u8 pad[0x214C - 22]; } TeamData;
extern TeamData D_80081860[];
extern s16 D_80082DC0[][0x214C / 2];
extern Rec *D_80085040[][22];
extern s16 D_80085E5C;
extern s16 D_80087AF0;
extern s16 D_800886E0;
extern s16 D_80088AE4;
extern u8 D_800892A4[4];
extern s16 D_80089320;

#define ID(r) ((u8)D_80081860[(r)->team].players[(r)->slot])

void gameplay_event_dispatch(u16 count, s32 end) {
    Rec *prev = 0;
    Rec *cur = 0;
    s32 state = 0;
    s16 start = 0;
    u16 i;
    u16 base = end;
    Rec *sp2C = 0;
    Rec *sp34 = 0;
    u16 mode = 0;
    Rec *sp44 = 0;
    Event *ev;
    s32 team;
    s16 d;
    s32 v;
    s32 r;
    u8 ct;

    func_800AD77C(0);
    D_800892A4[0] = 0;
    for (i = 0; i <= count; i++) {
        ev = func_800C6010(i);
        switch (ev->type) {
        case 32:
            start = -start;
            base = -(s16)base;
            break;
        case 3:
            start = ev->pos;
            state = 0;
            cur = 0;
            sp34 = ev->rec;
            base = start;
            break;
        case 5:
            cur = ev->rec;
            prev = cur;
            func_80025794(cur->team, cur->slot, 3, 1);
            state = 5;
            break;
        case 9:
            cur = ev->rec;
            func_80025794(cur->team, cur->slot, 0x1D, 1);
            if (D_80089320 != -1) {
                D_800892A4[0] = 4;
                D_800892A4[1] = 0;
                D_800892A4[2] = func_800297FC(cur);
                D_800892A4[3] = 0xFF;
            }
            do { do { do { state = 0x1E; } while (0); } while (0); } while (0);
            break;
        case 15:
            cur = ev->rec;
            if (D_80089320 == 0) {
                func_80025794(cur->team, cur->slot, 0x1A, 1);
                state = 0x28;
            } else {
                func_80025794(cur->team, cur->slot, 0x17, 1);
                state = 0x28;
            }
            start = ev->pos;
            break;
        case 13:
            cur = ev->rec;
            start = ev->pos;
            do { do { do { state = 0; } while (0); } while (0); } while (0);
            break;
        case 19:
            if (cur != 0) {
                switch ((u16)state) {
                case 0x8000:
                case 0xA:
                    func_80027A58(cur, func_800278D8(start, ev->pos));
                    break;
                case 0xE:
                    func_80027908(prev, func_800278D8(start, ev->pos));
                    func_80027994(cur, func_800278D8(start, ev->pos));
                    break;
                case 0x25:
                    interface_command_group_primary(cur, func_800278D8(start, ev->pos));
                    break;
                case 0x22:
                    interface_command_group_secondary(cur, func_800278D8(start, ev->pos));
                    break;
                }
                func_80025794(cur->team, cur->slot, 0xC, 1);
            }
            do { do { do { state = 0x7FFF; } while (0); } while (0); } while (0);
            start = ev->pos;
            mode = 1;
            sp44 = 0;
            D_800892A4[0] = 5;
            D_800892A4[1] = 0;
            D_800892A4[2] = 0xFF;
            D_800892A4[3] = 0xFF;
            break;
        case 21:
            func_80025794(cur->team, cur->slot, 7, 1);
            func_80025944(cur->team, 3, 1);
            cur = ev->rec;
            do { do { do { state = 0x30; } while (0); } while (0); } while (0);
            func_80025794(cur->team, cur->slot, 0x14, 1);
            func_800AD5D0(4, 0, cur, prev);
            start = ev->pos;
            mode = 2;
            D_800892A4[0] = 6;
            D_800892A4[1] = 0;
            D_800892A4[2] = 0xFF;
            D_800892A4[3] = 0xFF;
            break;
        case 20:
            if (cur != 0) {
                if (cur->team != ev->rec->team) {
                    func_80025944(cur->team, 3, 1);
                }
            } else if (D_80080C10 & 1) {
                func_80025944((u16)D_800886E0, 3, 1);
            }
            start = ev->pos;
            if (cur != 0) {
                func_800AD5D0(0x12, 0, cur, ev->rec);
            } else {
                s32 t;
                Rec *next;
                if (D_80080C10 & 1) {
                    t = D_800886E0;
                } else {
                    t = D_80088AE4;
                }
                next = *(Rec * volatile *)&ev->rec;
                func_800AD5D0(0x12, 0, D_80085040[t][0], next);
            }
            do { do { do { state = 0x16; } while (0); } while (0); } while (0);
            cur = ev->rec;
            func_80025794(cur->team, cur->slot, 0x16, 1);
            if (sp44 != 0) {
                func_80025794(sp44->team, sp44->slot, 0x15, 1);
            }
            break;
        case 4:
            cur = ev->rec;
            do { do { do { state = 0x8000; } while (0); } while (0); } while (0);
            break;
        case 6:
            func_80025794(cur->team, cur->slot, 4, 1);
            state = 0xE;
            cur = ev->rec;
            break;
        case 8:
            cur = ev->rec;
            if ((u16)state == 0x8000) {
                do { do { do { state = 0xA; } while (0); } while (0); } while (0);
            }
            break;
        case 10:
            func_80027C3C(cur, func_800278D8(ev->pos, start));
            if ((u16)(ev->pos + 0x31F) < 0x13F) {
                func_80025794(cur->team, cur->slot, 0x1F, 1);
            }
            {
                Rec *old = cur;
                cur = ev->rec;
                state = 0x25;
                func_800AD5D0(0xD, func_800278D8(ev->pos, start), old, cur);
            }
            start = ev->pos;
            break;
        case 14:
            {
                Rec *old;
                if ((u16)state == 0x1E) {
                    func_80027C3C(cur, func_800278D8(ev->pos, start));
                    if ((u16)(ev->pos + 0x31F) < 0x13F) {
                        func_80025794(cur->team, cur->slot, 0x1F, 1);
                    }
                }
                old = cur;
                cur = ev->rec;
                if (old->team != cur->team) {
                    func_800AD5D0(0xE, func_800278D8(ev->pos, start), old, cur);
                    state = 0x22;
                    start = ev->pos;
                } else {
                    if ((s16)base - 0x140 < ev->pos) {
                        func_800AD5D0(0x14, 0, cur, 0);
                    } else {
                        func_800AD5D0(0x15, 0, cur, 0);
                    }
                    do { do { do { state = 0x32; } while (0); } while (0); } while (0);
                    mode = 3;
                }
            }
            break;
        case 23:
            do { do { do { state = 0; } while (0); } while (0); } while (0);
            func_800AD5D0(9, 0, prev, 0);
            D_800892A4[0] = 2;
            D_800892A4[1] = 0;
            D_800892A4[2] = func_800297FC(prev);
            D_800892A4[3] = 0xFF;
            break;
        case 17:
            if (D_80089320 == 0) {
                func_800AD5D0(6, 0, cur, 0);
            } else {
                s32 v = func_800278D8(start, D_80085E5C);
                func_800AD5D0(8, v, cur, 0);
                D_800892A4[0] = 7;
                D_800892A4[1] = v;
                D_800892A4[2] = func_800297FC(cur);
                D_800892A4[3] = 0;
            }
            break;
        case 16:
            do { do { do { state = 0; } while (0); } while (0); } while (0);
            if (D_80089320 == 0) {
                func_80025794(cur->team, cur->slot, 0x1B, 1);
                func_800AD5D0(5, 0, cur, 0);
            } else {
                s32 v = func_800278D8(start, D_80085E5C);
                func_80025794(cur->team, cur->slot, 0x18, 1);
                do { do { func_80025794(cur->team, cur->slot, 0x28, v); } while (0); } while (0);
                do { do { func_800AD5D0(7, v, cur, 0); } while (0); } while (0);
                { s16 r; do { r = func_800278D8(start, D_80085E5C); } while (0); func_8002950C(ID(cur), 0xFF, 7, r); }
                D_800892A4[0] = 7;
                D_800892A4[1] = v;
                D_800892A4[2] = func_800297FC(cur);
                D_800892A4[3] = 1;
            }
            break;
        case 33:
            func_800AD5D0(0x11, 0, ev->rec, 0);
            state = 0;
            func_80027A58(cur, func_800278D8(start, ev->pos));
            break;
        case 30:
            if (ev->b1 != 0xFF) {
                if (ev->rec != 0) {
                    func_80025794(ev->rec->team, ev->rec->slot, 0x10, 1);
                    sp2C = ev->rec;
                }
                if (cur != 0 && D_80089320 != -1 && state == 0x8000 && (D_80080C10 & 0x40)
                    && func_800278D8((s16)base, ev->pos) < 0
                    && !(u16)func_80022078((u16)D_80082DC0[cur->team][0], cur->slot)) {
                    func_80025794(ev->rec->team, ev->rec->slot, 0x11, 1);
                    func_80025794(cur->team, cur->slot, 8, 1);
                    func_800AD5D0(3, 0, ev->rec, cur);
                    d = end - base;
                    r = func_800B932C(0, d);
                    v = (s16)r;
                    func_80025944(cur->team, 1, v);
                    func_80025944(cur->team, 0, v);
                    func_80025944(cur->team, 0xA, v);
                    func_80025794(cur->team, cur->slot, 5, v);
                    func_800AD5D0(1, d, cur, 0);
                    D_800892A4[0] = 2;
                    state = r;
                    D_800892A4[1] = state;
                    D_800892A4[2] = func_800297FC(cur);
                    state = 0x7FFF;
                    D_800892A4[3] = func_800297FC(ev->rec);
                }
                if ((u16)state == 0x25 && ev->pos < -0x320 && D_80087AF0 >= 0) {
                    func_800AD5D0(0xD, 0x7FFF, 0, 0);
                    do { do { do { state = 0x7FFF; } while (0); } while (0); } while (0);
                }
                if ((u16)state == 0x22 && ev->pos < -0x320 && D_80087AF0 >= 0) {
                    func_800AD5D0(0xE, 0x7FFF, 0, 0);
                    do { do { do { state = 0x7FFF; } while (0); } while (0); } while (0);
                }
            } else if (ev->kind != 3) {
                sp44 = ev->rec;
            } else {
                func_800AD5D0(0xA, 0, ev->rec, prev);
            }
            break;
        case 12:
            if (ev->rec != 0) {
                func_800AD5D0(0xE, 0x7FFF, cur, 0);
                do { do { do { state = 0x7FFF; } while (0); } while (0); } while (0);
            } else {
                func_800AD5D0(0xE, func_800278D8(ev->pos, start), cur, 0);
                state = 0x7FFF;
            }
            break;
        case 11:
        case 22:
            if ((u16)state == 0x30 && mode == 2) {
                func_800AD5D0(4, 0x7FFF, cur, prev);
            } else if ((u16)state == 0x16 && mode == 1) {
            } else {
                do { do { do { state = 0; } while (0); } while (0); } while (0);
                if (ev->rec != 0) {
                    func_800AD5D0(0xD, 0x7FFF, 0, 0);
                    do { do { do { state = 0x7FFF; } while (0); } while (0); } while (0);
                } else {
                    if (start < ev->pos) {
                        func_80027C3C(cur, func_800278D8(start, ev->pos));
                        func_800AD5D0(0xD, func_800278D8(start, ev->pos), cur, 0);
                    } else {
                        func_80027C3C(cur, func_800278D8(ev->pos, start));
                        func_800AD5D0(0xD, func_800278D8(ev->pos, start), cur, 0);
                    }
                    func_800AD5D0(0xD, 0x7FFF, 0, 0);
                    if ((u16)(ev->pos + 0x31F) < 0x13F) {
                        func_80025794(cur->team, cur->slot, 0x1F, 1);
                    }
                }
            }
            break;
        case 24:
            if ((u16)state == 5 && ev->rec == 0) {
                func_800AD5D0(9, 0, prev, 0);
                D_800892A4[0] = 2;
                D_800892A4[1] = 0;
                D_800892A4[2] = func_800297FC(prev);
                D_800892A4[3] = 0xFF;
            }
            if ((u16)state == 0x1E && ev->rec == 0) {
                if (start < ev->pos) {
                    func_80027C3C(cur, func_800278D8(start, ev->pos));
                    func_800AD5D0(0xD, func_800278D8(start, ev->pos), cur, 0);
                } else {
                    func_80027C3C(cur, func_800278D8(ev->pos, start));
                    func_800AD5D0(0xD, func_800278D8(ev->pos, start), cur, 0);
                }
                func_800AD5D0(0xD, 0x7FFE, 0, 0);
                if ((u16)(ev->pos + 0x31F) < 0x13F) {
                    func_80025794(cur->team, cur->slot, 0x1F, 1);
                }
            }
            if (((u16)state == 0x7FFF || (u16)state == 0x16) && mode == 1 && ev->rec == 0) {
                if (cur != 0) {
                    func_800AD5D0(0x12, 0, cur, 0);
                } else {
                    func_800AD5D0(0x12, 0, sp34, 0);
                }
            }
            if ((u16)state == 0x25 && ev->pos < -0x320 && D_80087AF0 >= 0) {
                func_800AD5D0(0xD, 0x7FFF, 0, 0);
                do { do { do { state = 0x7FFF; } while (0); } while (0); } while (0);
            }
            if ((u16)state == 0x22 && ev->pos < -0x320 && D_80087AF0 >= 0) {
                func_800AD5D0(0xE, 0x7FFF, 0, 0);
                do { do { do { state = 0x7FFF; } while (0); } while (0); } while (0);
            }
            break;
        case 31:
            switch ((u16)state) {
            case 5:
                func_80025794(ev->rec->team, ev->rec->slot, 0x27, 1);
                func_800AD5D0(0xA, 0, ev->rec, prev);
                break;
            case 0x1E:
                func_80025794(cur->team, cur->slot, 0x20, 1);
                state = 0;
                cur = 0;
                break;
            }
            break;
        case 18:
            if (D_80089320 == 0) {
                func_80025794(cur->team, cur->slot, 0x1C, 1);
                func_800AD5D0(0x13, cur->team, 0, 0);
            } else {
                func_80025794(cur->team, cur->slot, 0x19, 1);
                if (D_80088AE4 == 0) {
                    func_80041E54(0xC);
                } else {
                    func_80041DD4(0x3A, 0xE, 0xB4);
                }
            }
            do { do { do { state = 0; } while (0); } while (0); } while (0);
            cur = 0;
            break;
        case 2:
            i = count + 1;
            break;
        }
    }

    switch ((u16)state) {
    case 0xA:
    case 0x8000:
        func_80027A58(cur, func_800278D8(start, (s16)end));
        if ((s16)end >= 0x320) {
            func_80025794(cur->team, cur->slot, 0xB, 1);
            switch (mode) {
            case 1:
                { s16 r; do { r = func_800278D8(start, (s16)end); } while (0); func_8002950C(ID(cur), 0xFF, 5, r); }
                break;
            case 2:
                { s16 r; do { r = func_800278D8(start, (s16)end); } while (0); func_8002950C(ID(cur), 0xFF, 6, r); }
                break;
            default:
                { s16 r; do { r = func_800278D8(start, (s16)end); } while (0); func_8002950C(ID(cur), 0xFF, 1, r); }
                break;
            }
        }
        func_800AD5D0(1, (s16)(end - start), cur, sp2C);
        break;
    case 0x30:
        if ((s16)end >= 0x320) {
            { s16 r; do { r = func_800278D8(start, (s16)end); } while (0); func_8002950C(ID(cur), 0xFF, 6, r); }
        }
        func_800AD5D0(1, (s16)(end - start), cur, 0);
        break;
    case 0x16:
        if (D_80080C10 & 1) {
            team = D_800886E0;
        } else {
            team = D_80088AE4;
        }
        if (mode == 0) {
            if (D_80082DC0[team][0] == 2) {
                func_800AD5D0(0x16, 0, cur, 0);
            } else {
                func_800AD5D0(0x17, 0, cur, 0);
            }
        }
        if ((s16)end >= 0x320) {
            if (mode != 0) {
                { s16 r; do { r = func_800278D8(start, (s16)end); } while (0); func_8002950C(ID(cur), 0xFF, 5, r); }
            } else if (D_80082DC0[team][0] == 2) {
                { s16 r; do { r = func_800278D8(start, (s16)end); } while (0); func_8002950C(ID(cur), 0xFF, 0xA, r); }
            } else {
                { s16 r; do { r = func_800278D8(start, (s16)end); } while (0); func_8002950C(ID(cur), 0xFF, 0xB, r); }
            }
        }
        break;
    case 0xE:
        func_80027908(prev, func_800278D8(start, (s16)end));
        func_80027994(cur, func_800278D8(start, (s16)end));
        func_800AD5D0(2, (s16)(end - start), prev, cur);
        if ((s16)end >= 0x320) {
            func_80025794(cur->team, cur->slot, 0xF, 1);
            func_80025794(prev->team, prev->slot, 6, 1);
            func_8002950C(ID(cur), ((u8)D_80081860[prev->team].players[prev->slot]), 2, func_800278D8(start, (s16)end));
        }
        break;
    case 0x25:
        interface_command_group_primary(cur, func_800278D8(start, (s16)end));
        func_800AD5D0(0xD, (s16)(end - start), 0, cur);
        if ((s16)end >= 0x320) {
            func_80025794(cur->team, cur->slot, 0x26, 1);
            { s16 r; do { r = func_800278D8(start, (s16)end); } while (0); func_8002950C(ID(cur), 0xFF, 4, r); }
        }
        break;
    case 0x22:
        interface_command_group_secondary(cur, func_800278D8(start, (s16)end));
        func_800AD5D0(0xE, (s16)(end - start), 0, cur);
        if ((s16)end >= 0x320) {
            func_80025794(cur->team, cur->slot, 0x23, 1);
            { s16 r; do { r = func_800278D8(start, (s16)end); } while (0); func_8002950C(ID(cur), 0xFF, 3, r); }
        }
        break;
    case 0x32:
        if ((s16)end >= 0x320) {
            func_8002950C(ID(cur), 0xFF, 0xC, -1);
        }
        break;
    case 0x7FFF:
        break;
    }
}
