#include "types.h"

typedef struct Obj {
    u8 pad0[8];
    s32 f8;
    u8 padC[0x1C - 0xC];
    s32 f1C;
    s32 f20;
} Obj;

typedef struct Desc18 {
    s16 type;
    void *ptr;
    s32 f8;
    s32 fC;
    s16 f10;
    s16 f12;
    s32 f14;
} Desc18;

typedef struct Desc30 {
    s32 type;
    s16 f4;
    s16 f6;
    s16 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
} Desc30;

typedef struct Desc58 {
    Obj *obj;
    s16 a;
    s16 b;
    s32 c;
} Desc58;

typedef struct State {
    u16 a[9];
    u16 b[9];
    s16 *f24;
    Obj *f28;
    s32 f2C;
    s32 f30;
    Obj *f34;
    Obj *f38;
    Obj *f3C;
    Obj *f40;
    Obj *f44;
    Obj *f48;
    u8 f4C;
    s16 f4E;
    u16 f50;
} State;

typedef struct Slots {
    u8 pad0[8];
    Obj *f8[3];
    u8 pad14[0xC];
    Obj *f20[3];
    u8 pad2C[0x18];
    Obj *f44[3];
    Obj *f50[3];
    Obj *f5C[3];
} Slots;

typedef struct List {
    s32 count;
    void *items[181];
} List;

typedef struct Arg {
    u8 pad0[0x60];
    Obj *f60;
    State *f64;
    s32 f68;
    u8 pad6C[8];
    List f74;
} Arg;

typedef struct TeamEntry {
    u16 x[3][2];
    u16 y[3][2];
    u8 pad[0x214C - 0x18];
} TeamEntry;

extern Desc58 D_80001CC8;
extern s16 D_8006B548[];
extern s16 D_8006B558[];
extern u8 D_80072048[];
extern u8 D_8007A2BC;
extern s32 D_80080C8C;
extern TeamEntry D_80082D98[];
extern s8 D_80084FA8;
extern s32 D_800854A0;
extern u8 *D_80085BF0;
extern u8 *D_80085BF4;
extern s32 D_800879AC;
extern s32 D_80087AA8;
extern s32 D_80087AF8;
extern u16 D_8008809A;
extern s32 D_80089344;
extern s32 D_80089360;
extern s8 D_800E5E94;

void func_8000BE80(void);
void func_8000CDC0(void);
s32 func_8000D5BC(s32, s32, s32);
Obj *func_8000D740(s32, s32, void *);
void func_80016FC4(u16);
u16 func_80016FD4(void);
void func_80016FE4(Obj *);
void func_80016FF4(s32);
void *func_80032E00(s32, s32);
void func_800334B8(void);
void func_8003647C(u16, s32);
s32 func_8003E4B4(s32);
void func_800CBE8C(u16, s32, Obj *, Obj *, Obj *);
void func_800CBF78(u16, u16, u16, u16, Obj *, u8 *);
void func_800CC2D4(s16 *, State *, u8);
void func_800D6424(Obj *, s32, s32, s32);
Slots *func_800DD634(List *);

void func_800CAC58(Arg *arg0) {
    Desc18 d18;
    Desc30 d;
    Desc58 d58 = D_80001CC8;
    u16 i;
    Slots *slots;
    State *st;
    Obj *main;
    u16 sel;
    u16 saved;
    List *list;

    func_80016FF4(D_800879AC);
    func_80016FF4(D_800854A0);
    func_8000CDC0();
    func_800334B8();
    list = &arg0->f74;
    list->count = 181;
    for (i = 0; i < 180; i++) {
        list->items[i] = 0;
    }
    list->items[i] = 0;
    list->items[0] = D_80072048;
    slots = func_800DD634(list);
    st = func_80032E00(0, 0x54);
    arg0->f64 = st;
    st->f50 = 0;
    d18.type = 0x538;
    d18.ptr = &arg0->f74;
    d18.f8 = 0;
    d18.f10 = 7;
    main = func_8000D740(D_80087AA8, 1, &d18);
    arg0->f60 = main;
    for (i = 0; i < 6; i++) {
        st->a[i] = 0;
        st->b[i] = 0;
    }
    st->f4C = 0;
    if (D_8007A2BC == 2) {
        st->f24 = D_8006B558;
        st->f4E = 0;
        D_800E5E94 = 0;
    } else if (D_8007A2BC == 1) {
        st->f24 = D_8006B548;
        st->f4E = 1;
        D_800E5E94 = 124;
    }
    func_800CC2D4(st->f24 + 1, st, st->f4C);
    sel = D_8008809A;
    saved = func_80016FD4();
    func_80016FC4(sel);
    func_8003647C(sel, 39);
    func_8003647C(sel, 40);
    func_8003647C(sel, 41);
    for (i = 0; i < 3; i++) {
        st->b[i + 6] = D_80082D98[D_80084FA8].x[i][st->f4E];
        st->a[i + 6] = D_80082D98[D_80084FA8].y[i][st->f4E];
        if (st->b[i + 6] & 0x2000) {
            st->a[i + 6] |= 0x2000;
        }
    }
    st->f28 = func_8000D740(D_80087AA8, 3, 0);
    st->f2C = st->f28->f8;
    st->f30 = func_8000D5BC(0, 0, 0);
    d.f4 = 6;
    d.fC = 0x1010;
    d.f18 = 0;
    d.f6 = 0;
    d.f8 = 0;
    d.f10 = 0;
    d.type = 4;
    st->f34 = func_8000D740(st->f30, 0, &d);
    func_80016FE4(st->f34);
    st->f38 = func_8000D740(st->f30, 0, &d);
    func_80016FE4(st->f38);
    for (i = 0; i < 3; i++) {
        slots->f20[i] = st->f38;
        slots->f5C[i] = st->f34;
    }
    d.fC = 0x10;
    d.f4 = 5;
    d.f18 = 0;
    d.type = 8;
    slots->f8[0] = func_8000D740(st->f30, 0, &d);
    d.fC = 0x18;
    d.f18 = slots->f8[0]->f8;
    func_80016FE4(slots->f8[0]);
    for (i = 1; i < 3; i++) {
        slots->f8[i] = func_8000D740(st->f30, 0, &d);
        func_80016FE4(slots->f8[i]);
    }
    d.f18 = 0;
    d.fC = 0x10;
    slots->f50[0] = func_8000D740(st->f30, 0, &d);
    d.fC = 0x18;
    d.f18 = slots->f50[0]->f8;
    slots->f50[1] = func_8000D740(st->f30, 0, &d);
    slots->f50[2] = func_8000D740(st->f30, 0, &d);
    func_80016FE4(slots->f50[0]);
    func_80016FE4(slots->f50[1]);
    func_80016FE4(slots->f50[2]);
    d.f4 = 4;
    d.fC = 0x90;
    d.f18 = 0;
    d.type = 5;
    d.f24 = D_80089344;
    st->f3C = func_8000D740(st->f2C, 0, &d);
    func_8000BE80();
    func_800334B8();
    d.f18 = st->f3C->f8;
    d.fC = 0x18;
    d.type = 6;
    d.f24 = 0;
    st->f40 = func_8000D740(st->f2C, 0, &d);
    func_8000BE80();
    func_800334B8();
    d.type = 7;
    st->f44 = func_8000D740(st->f2C, 0, &d);
    d58.a = 8;
    d58.b = 8;
    d58.obj = st->f3C;
    func_8000D740(st->f2C, 2, &d58);
    st->f48 = func_8000D740(st->f30, 2, &d58);
    func_8000BE80();
    func_800334B8();
    D_80085BF0 = func_80032E00(0, 0x1B00);
    D_80085BF4 = func_80032E00(0, 0x1B00);
    switch (D_8007A2BC) {
    case 2:
        D_80080C8C = func_8003E4B4(D_80089360);
        break;
    case 1:
        D_80080C8C = func_8003E4B4(D_80087AF8);
        break;
    }
    func_800CBE8C(st->f4E, 0, st->f34, slots->f8[0], st->f48);
    func_800CBE8C(st->f4E, 2, st->f38, slots->f50[0], st->f48);
    for (i = 0; i < 3; i++) {
        func_800CBF78(st->b[i], st->a[i], st->f4E, st->f50, slots->f8[i], D_80085BF0 + i * 0x900);
    }
    for (i = 0; i < 3; i++) {
        func_800CBF78(st->b[i + 6], st->a[i + 6], st->f4E, 2, slots->f50[i], D_80085BF4 + i * 0x900);
    }
    d.f4 = 4;
    d.f18 = 0;
    d.fC = 0;
    d.type = 39;
    d.f24 = 0;
    slots->f44[0] = func_8000D740(st->f30, 0, &d);
    d.f18 = slots->f44[0]->f8;
    d.type = 40;
    slots->f44[1] = func_8000D740(st->f30, 0, &d);
    d.type = 41;
    slots->f44[2] = func_8000D740(st->f30, 0, &d);
    func_80016FE4(slots->f44[0]);
    func_80016FE4(slots->f44[1]);
    func_80016FE4(slots->f44[2]);
    st->f3C->f1C = 15;
    st->f40->f1C = 160;
    st->f44->f20 = 76;
    func_80016FC4(saved);
    main->f1C = 0;
    main->f20 = 404;
    func_800D6424(main, 0, 3, 10);
    arg0->f68 = 0;
}
