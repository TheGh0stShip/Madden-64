#include "types.h"

typedef struct { char b[32]; } Tbl32;

extern u8 func_80011AA8(u8);
extern void func_80011AF4(void);
extern void func_80011B3C(void);
extern void func_8002E17C(s32, s32, s32);
extern s32 func_80030B54(s16);
extern void func_80030C74(s32 *);
extern void func_800311D0(void);
extern void func_800313AC(void);
extern void func_800317D8(s16, s32, s32);
extern s32 func_800318E0(s16);
extern void func_8003CE88(s32, s32, s32);
extern void func_8003E460(void);
extern void func_80092AA0(void);
extern void func_80092B98(void);
extern void func_8009458C(void);
extern void func_800BEF20(void);
extern void func_800D6424(s32, s32, s32, s32);
extern void func_800D67EC(void *, s32);
extern s16 func_800D6A18(s16, s32);
extern s16 func_800D6AE4(s16, s32);
extern void func_800DD4B8(void);
extern void func_800DD514(void *);
extern s32 func_800DD634(void);
extern void func_800DF6EC(void);
extern void func_800DF72C(void);
extern Tbl32 D_80002200;
extern u8 D_8006CA40[];
extern u8 D_8006CB14[];
extern s16 D_800721F8;
extern s16 D_800721FA;
extern s32 D_80085C30[];
extern u16 D_80086DA8;
extern u8 D_800878C8[];
extern u8 D_80087928[];
extern s32 D_8008870C;
extern s16 D_80088DB8[];
extern s16 D_80089308[];
extern s32 D_80089490[];
extern s16 D_80089598[];
extern s16 D_8008A5B0;
#include "frame_delta.h"
extern s32 D_8008A758[];
extern void *D_8008AFA0;
extern u8 D_800BFE08[];
extern s8 D_800C509C;
extern s32 D_800E6C28;

#define FIELD(p, t, o) (*(t *)((u8 *)(p) + (o)))
typedef struct { u8 pad[0x20]; u8 a[8]; s16 b[8]; } State;
typedef struct { u8 pad[0x1C]; s32 v; } Obj;
typedef struct { u8 pad[0x3C]; s32 f3C; Obj *o[9]; State *st; s32 f68; } Self;
typedef struct { u8 pad[0x50]; Obj *o[8]; } List;

void func_800D785C(void *arg0, s32 arg1, s32 arg2) {
    s32 sp30;
    Self *self;
    u8 done;
    s32 sp4C;
    s32 mode;
    List *list;
    State *st;
    u16 i;
    s32 timer;
    void *p;
    s32 txt;

    done = 0;
    mode = 0;
    self = arg0;
    st = ((Self *)arg0)->st;
    timer = 0;
    sp30 = 0;
    for (i = 0; i < D_80086DA8; i++) {
        if (st->a[i] == 0) {
            D_800721F8 = i * 2;
            D_800721FA = D_80089308[i] * 16 + 0x21;
        } else if (st->a[i] == 2) {
            D_800721F8 = i * 2 + 1;
            D_800721FA = D_80089308[i] * 16 + 0x21;
        }
        if (st->a[i] != 1) {
            p = FIELD(D_80085C30[D_800721F8], void *, 8);
            D_8008870C = FIELD(p, s32, 8);
            D_8008AFA0 = p;
            func_8002E17C(D_8008870C + 2, D_8008870C + D_800721FA * 2, 0x1E);
        }
    }
    switch ((s16)arg2) {
    case 12:
        break;
    case 25:
        if (self->f68 == 1 && D_800E6C28 == self->f68) {
            if (D_8008A5B0 != D_800E6C28 || D_800C509C < 0x11 || D_800C509C == 0x15) {
                func_80011B3C();
                func_8009458C();
                return;
            }
            func_800DD514(D_800BFE08);
            return;
        }
        func_80011B3C();
        func_800DD4B8();
        return;
    case 13:
        sp4C = self->f3C;
        st = self->st;
        while (done == 0) {
            do {
                Tbl32 tbl = D_80002200;
                list = (List *)func_800DD634();
                switch (mode) {
                case 0:
                    timer -= D_8008A5B4;
                    if (timer < 0) {
                        s32 cnt = 0;
                        s32 j;
                        func_800311D0();
                        j = (s16)D_80086DA8;
                        mode = 1;
                        timer = 0x1F;
                        while (j--) {
                            if (func_800318E0(j) != 0) {
                                cnt++;
                                func_800317D8(j, 0x40, 0x14);
                            }
                        }
                        if (cnt != 0) {
                            func_8003CE88(0x41, 0x69, 0x10);
                        }
                    }
                    break;
                case 1:
                    timer--;
                    if (timer < 0) {
                        mode = 0;
                        timer = 0x78;
                    }
                    break;
                }
                if (D_800E6C28 == 2) {
                    func_8003E460();
                } else {
                    func_80092B98();
                }
                for (i = 0; i < D_80086DA8; i++) {
                    if (mode == 1) {
                        Obj *q = list->o[i];
                        if (func_800318E0(i) != 0) {
                            q->v = tbl.b[timer];
                        } else {
                            q->v = 0;
                        }
                    }
                    sp30 = func_80030B54(i) & 0xFF3F;
                    if ((sp30 & 0x200) && st->a[i] != 0 &&
                        ((D_80089308[i] != D_80088DB8[0] && D_80089308[i] != D_80088DB8[1] &&
                          D_80089308[i] != D_80088DB8[2] && D_80089308[i] != D_80088DB8[3]) ||
                         st->a[i] == 2)) {
                        func_800DF6EC();
                        { Obj **o = &self->o[i]; s16 v = st->b[--st->a[i]]; (*o)->v = v; }
                        if (st->a[i] == 0) {
                            s16 k;
                            D_800721F8 = i * 2;
                            D_800721FA = D_80089308[i] * 16 + 0x21;
                            D_80088DB8[i] = D_80089308[i];
                            for (k = 0; k < D_80086DA8; k++) {
                                if (D_80089308[k] == D_80088DB8[i] && i != k) {
                                    D_80089308[k] = func_800D6A18(D_80089308[k], 1);
                                }
                            }
                        } else {
                            D_800721F8 = i * 2 + 1;
                            D_800721FA = 0x11;
                            D_80088DB8[i] = -1;
                        }
                        txt = FIELD(FIELD(D_80085C30[D_800721F8], void *, 8), s32, 8);
                        D_8008AFA0 = FIELD(D_80085C30[D_800721F8], void *, 8);
                        D_8008870C = txt;
                        func_8002E17C(txt + 2, txt + D_800721FA * 2, 0x1E);
                    }
                    if ((sp30 & 0x100) && st->a[i] < 2 &&
                        ((D_80089308[i] != D_80088DB8[0] && D_80089308[i] != D_80088DB8[1] &&
                          D_80089308[i] != D_80088DB8[2] && D_80089308[i] != D_80088DB8[3]) ||
                         st->a[i] == 0)) {
                        func_800DF6EC();
                        { Obj **o = &self->o[i]; s16 v = st->b[++st->a[i]]; (*o)->v = v; }
                        if (st->a[i] == 2) {
                            s16 k;
                            D_800721F8 = i * 2 + 1;
                            D_800721FA = D_80089308[i] * 16 + 0x21;
                            D_80088DB8[i] = D_80089308[i];
                            for (k = 0; k < D_80086DA8; k++) {
                                if (D_80089308[k] == D_80088DB8[i] && i != k) {
                                    D_80089308[k] = func_800D6A18(D_80089308[k], 1);
                                }
                            }
                        } else {
                            D_800721F8 = i * 2;
                            D_800721FA = 0x11;
                            D_80088DB8[i] = -1;
                        }
                        txt = FIELD(FIELD(D_80085C30[D_800721F8], void *, 8), s32, 8);
                        D_8008AFA0 = FIELD(D_80085C30[D_800721F8], void *, 8);
                        D_8008870C = txt;
                        func_8002E17C(txt + 2, txt + D_800721FA * 2, 0x1E);
                    }
                    if ((sp30 & 0x800) && st->a[i] == 1) {
                        D_80089308[i] = func_800D6AE4(D_80089308[i], 1);
                    }
                    if ((sp30 & 0x400) && st->a[i] == 1) {
                        D_80089308[i] = func_800D6A18(D_80089308[i], 1);
                    }
                    if (sp30 & 2) {
                        if (D_800E6C28 == 2) {
                            func_800D67EC(D_8006CA40, 1);
                        } else {
                            func_800D67EC(D_8006CB14, D_800E6C28 == 2);
                        }
                    }
                    {
                        s32 range_start;
                        p = FIELD(((List *)func_800DD634())->o[i], void *, 8);
                        range_start = FIELD(p, s32, 8);
                        D_8008AFA0 = p;
                        func_8002E17C(range_start, D_8008A758[D_80089308[i]], 0x100);
                    }
                }
                func_80030C74(&sp30);
                if (sp30 & 0xD000) {
                    done = 1;
                }
                if (done == 0) {
                    break;
                }
                done = func_80011AA8(done);
            } while (done == 0);
        }
        func_80011AF4();
        func_800313AC();
        func_800311D0();
        func_800D6424(sp4C, 0x194, 2, 0xA);
        for (i = 0; i < D_80086DA8; i++) {
            func_800D6424((s32)self->o[i], st->b[st->a[i]] + 0x194, 0, 0xA);
        }
        func_800DF72C();
        if (sp30 & 0x4000) {
            self->f68 = 2;
            if (D_800E6C28 == 1 && D_8008A5B0 == D_800E6C28) {
                func_80092AA0();
            }
        } else {
            self->f68 = 1;
        }
        {
            s16 n = 0;
            if (D_800E6C28 == 2) {
                for (i = 0; i < D_80086DA8; i++) {
                    if (st->a[i] != 1) {
                        D_800878C8[n] = i;
                        n++;
                        if (st->a[i] == 0) {
                            D_80087928[i] = 1;
                        } else {
                            D_80087928[i] = 0;
                        }
                    }
                }
                D_800878C8[n] = 0xFF;
                func_800BEF20();
            } else if (D_800E6C28 == 1) {
                for (i = 0; i < D_80086DA8; i++) {
                    if (st->a[i] != 1) {
                        D_80089490[n] = i;
                        if (st->a[i] == 0) {
                            D_80089598[i] = 1;
                        } else {
                            D_80089598[i] = 0;
                        }
                        n++;
                    }
                }
                D_80089490[n] = -1;
            }
        }
        break;
    }
}
