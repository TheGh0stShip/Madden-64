#include "types.h"
#include "fixmul.h"

typedef struct {
    u8 pad0[0x1B];
    u8 unk_1B;
    u8 pad1C[0x5];
    u8 unk_21;
} Obj;

extern s32 func_80030E84(s16);
extern void func_80030EF4(s16, u8 *, u8 *);
extern s16 func_800B9208(s32 *);
extern s32 func_8000C8EC(s32);
extern s32 func_8002E99C(s32);
extern s16 func_800C157C(Obj *);
extern u8 func_800A6580(void);
extern s32 func_800BBAF4(Obj *);
extern void func_800C0018(Obj *, s16, s32);
extern void func_800C058C(Obj *, s16, s16, s32);
extern s16 func_800BBA64(Obj *);
extern s16 func_800BC004(Obj *);
extern s32 D_80086CFC;
extern u16 D_80086D48;
extern u32 D_800878A8[];
extern s32 D_80087B60;
extern Obj *D_8008A058;

s16 func_800BBB18(Obj *obj) {
    s32 vec[4];
    u8 sx;
    u8 sy;
    s16 cur;
    s16 target;
    s32 speed;
    s32 mode;
    s32 done;
    s32 id;
    s32 diff;
    s32 a;
    s32 q;

    done = 0;
    mode = 0;
    cur = -1;
    id = obj->unk_21 & 0xBF;
    if (func_80030E84(id) == 1) {
        func_80030EF4(id, &sx, &sy);
        if (!(D_800878A8[id] & 0x300)) {
            sx = 0x10;
        }
        if (!(D_800878A8[id] & 0xC00)) {
            sy = 0x10;
        }
        if (sx != 0x10 || sy != sx) {
            s16 ang;
            vec[0] = (sx - 0x10) << 16;
            vec[1] = -((sy - 0x10) << 16);
            ang = D_80086D48 + func_800B9208(vec);
            cur = ang;
            if (func_8000C8EC(D_80086CFC) != 0) {
                cur = ang - 0x7FF;
            }
            cur &= 0xFFF;
            speed = func_8002E99C(FIXMUL8(vec[0], vec[0]) + FIXMUL8(vec[1], vec[1])) >> 16;
            if (speed >= 0x10) {
                speed = 0xF;
            }
            speed++;
            speed = FIXMUL8(0x6667, speed << 12) + 0x9999;
            target = cur;
            if (speed <= 0xCCCC && obj != D_8008A058) {
                target = func_800C157C(obj);
            }
            if (func_800A6580() == 7) {
                if (func_800BBAF4(obj)) {
                    cur = func_800B9208(vec);
                    mode = 2;
                    if ((u16)(cur - 0x400) <= 0x800) {
                        mode = 1;
                    }
                    if (cur < 0x800) {
                        q = 0x400;
                        diff = q - cur;
                        if (diff < 0) {
                            diff = -diff;
                        }
                        target = (q - diff) / 2;
                    } else {
                        q = 0x400;
                        diff = 0xC00;
                        diff -= cur;
                        diff = diff > 0 ? diff : -diff;
                        target = 0xFFF - (q - diff) / 2;
                    }
                    if (target == cur) {
                        cur--;
                    }
                } else {
                    diff = (cur - func_800C157C(obj)) & 0xFFF;
                    if (diff > 0x800) {
                        diff = 0xFFF - diff;
                    }
                    if (diff >= 0x639) {
                        target = func_800C157C(obj);
                    }
                }
            }
            if (cur == target) {
                func_800C0018(obj, target, 0);
            } else {
                func_800C058C(obj, cur, target, speed);
                if (mode != 0) {
                    if (mode == 1) {
                        if (obj->unk_1B != 0) {
                            D_80087B60 = 0x18;
                        } else {
                            D_80087B60 = 0x19;
                        }
                    } else {
                        D_80087B60 = 0x60008;
                    }
                }
            }
            done = 1;
        }
    }
    if (!done) {
        cur = func_800BBA64(obj);
        target = cur;
        if (cur >= 0) {
            if (func_800A6580() == 7) {
                if (func_800BBAF4(obj)) {
                    cur = func_800BC004(obj);
                    mode = 2;
                    if ((u16)(cur - 0x400) <= 0x800) {
                        mode = 1;
                    }
                    if (cur < 0x800) {
                        q = 0x400;
                        diff = q - cur;
                        if (diff < 0) {
                            diff = -diff;
                        }
                        target = (q - diff) / 2;
                    } else {
                        q = 0x400;
                        diff = 0xC00;
                        diff -= cur;
                        diff = diff > 0 ? diff : -diff;
                        target = 0xFFF - (q - diff) / 2;
                    }
                    if (target == cur) {
                        cur--;
                    }
                } else {
                    diff = (cur - func_800C157C(obj)) & 0xFFF;
                    if (diff > 0x800) {
                        diff = 0xFFF - diff;
                    }
                    if (diff >= 0x639) {
                        target = func_800C157C(obj);
                    }
                }
            }
            if (cur == target) {
                func_800C0018(obj, target, 0);
            } else {
                func_800C058C(obj, cur, target, 0x10000);
                if (mode != 0) {
                    if (mode == 1) {
                        if (obj->unk_1B != 0) {
                            D_80087B60 = 0x18;
                        } else {
                            D_80087B60 = 0x19;
                        }
                    } else {
                        D_80087B60 = 0x60008;
                    }
                }
            }
        }
    }
    return cur;
}
