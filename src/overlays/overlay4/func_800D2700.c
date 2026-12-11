#include "types.h"
#include "fixmul.h"

typedef struct Body {
    u8 pad0[0x1C];
    s32 x;
    s32 y;
    u8 pad24[8];
    s32 vx;
    s32 vy;
} Body;

typedef struct Player {
    u8 pad0[0xE];
    u8 unkE;
    u8 padF[0xF];
    u8 unk1E;
    u8 pad1F[5];
    Body *body;
    u16 flags;
    u8 pad2A[0x3A];
    u8 unk64;
    u8 pad65[0x27];
    s32 unk8C;
    u8 pad90[8];
    s32 unk98;
    s32 unk9C;
    s32 unkA0;
} Player;

extern u16 func_80031A1C(u16 n);
extern s16 func_800B9208(s32 *delta);
extern void func_800C0018(Player *p, s16 angle, s32 arg2);
extern void func_800C11EC(Player *p, s32 arg1);
extern s16 func_800C157C(Player *p);
extern void func_800C9090(Player *p);
extern void func_800E1A84(Player *p, u8 *ev);
extern void func_800E1C98(void);
extern void func_800E2178(u16 arg0, s8 *arg1);
extern s16 func_800E2248(void);

extern s8 D_80069630[8];
extern s8 D_80069638[8];
extern s8 D_80069640[8];
extern s8 D_80069648[8];
extern s8 D_80069650[8];
extern s8 D_80069658[8];
extern s32 D_80080C10;
typedef struct { s32 unk0; s32 unk4; } S84F30;
extern S84F30 D_80084F30;
extern u16 D_80085024;
extern Player *D_80085040[][22];
extern s16 D_80085112[8];
extern Body *D_80086178;
extern s8 D_800879A4[];
extern s8 D_80087FE4[];
extern s16 D_800886E0;
extern s16 D_800894FC;
extern s16 D_80089512;
extern Player *D_8008A058;
#include "frame_delta.h"

s32 func_800D2700(Player *p)
{
    u8 ev[8];
    s32 pos[3];
    s32 delta[3];
    s16 adj;
    s16 best;
    s16 k;
    Body *body;
    Player *mate;
    Player *q;
    s8 *tbl;
    s32 ax;
    s32 ay;
    s32 bx;
    s32 by;
    s32 cx;
    s32 cy;
    s32 ex;
    s32 ey;
    s32 fx;
    s32 fy;
    s32 dist;
    s32 d;
    s32 r;
    s32 near;
    s32 close;
    s32 open;
    s16 i;
    s16 a;
    s32 b;
    s16 n;
    s32 t;

    best = 0;
    if (!(p->flags & 1)) {
        if (D_800894FC != 0) {
            func_800E1C98();
            return 1;
        }
        if (p != D_8008A058) {
            return 0;
        }
        if (D_80080C10 & 8) {
            ev[0] = 9;
            ev[1] = 0;
            ev[2] = 0;
            func_800E1A84(p, ev);
            return 1;
        }
        p->unkA0 -= D_8008A5B4;
        if (p->unkA0 < 0) {
            p->unkA0 = (0xFF - p->unkE) >> 6;
            func_800C9090(p);
            body = p->body;
            adj = 0;
            p->unk9C = -1;
            if (D_80084F30.unk4 - body->y <= 0xFFFFF) {
                tbl = D_80069648;
                adj = 0x60;
            } else {
                if (D_80085112[0] + D_80085112[1] + D_80085112[2] + D_80085112[3] + D_80085112[4]
                    + D_80085112[5] + D_80085112[6] + D_80085112[7] >= -7) {
                    goto skip;
                }
                tbl = D_80069638;
                if (p->unk98 < 0) {
                    tbl = D_80069630;
                }
                if (body->y < (s32)0xFCC00000) {
                    adj = -0x14;
                    tbl = D_80069640;
                }
                if (body->y < (s32)0xFC600000) {
                    adj = -0x64;
                }
                if (body->x > 0x1400000 && body->vx > 0) {
                    tbl = D_80069650;
                } else if (p->body->x < (s32)0xFEC00000 && p->body->vx < 0) {
                    tbl = D_80069658;
                }
            }
            best = -0xA0;
            for (i = 7; i >= 0; i--) {
                if (D_80085112[i] < -4) {
                    adj -= 0x14;
                }
                a = tbl[i] + D_80085112[i];
                if (a > best) {
                    best = a;
                    p->unk9C = i;
                }
            }
        skip:
            if (p->unk98 < 0) {
                func_800E2178(D_80085024, D_80087FE4);
                k = D_800879A4[func_800E2248()];
                mate = D_80085040[p->unk1E][k];
                ax = p->body->x - mate->body->x;
                if (ax < 0) {
                    ax = -ax;
                }
                ay = p->body->y - mate->body->y;
                if (ay < 0) {
                    ay = -ay;
                }
                if (ax < ay) {
                    near = ay + ax / 2;
                } else {
                    near = ax + ay / 2;
                }
                if (near <= 0x7FFFFF) {
                    return 0;
                }
                {
                s32 ang;

                n = adj + p->unk8C + 0x60;
                if (n < 2) {
                    goto pass;
                }
                func_80031A1C(n);
                delta[0] = D_80086178->x - mate->body->x;
                delta[1] = D_80086178->y - mate->body->y;
                ang = func_800B9208(delta);
                bx = delta[0];
                if (bx < 0) {
                    bx = -bx;
                }
                by = delta[1];
                if (by < 0) {
                    by = -by;
                }
                if (bx < by) {
                    dist = by + bx / 2;
                } else {
                    dist = bx + by / 2;
                }
                pos[0] = FIXMUL8(mate->body->vx, dist >> 3);
                pos[1] = FIXMUL8(mate->body->vy, dist >> 3);
                open = 0;
                near = 0;
                close = 0;
                pos[0] = mate->body->x + pos[0];
                pos[1] = mate->body->y + pos[1];
                for (i = 0; i < 11; i++) {
                    q = D_80085040[D_800886E0][i];
                    delta[0] = q->body->x - mate->body->x;
                    delta[1] = q->body->y - mate->body->y;
                    cx = delta[0] >> 4;
                    if (cx < 0) {
                        cx = -cx;
                    }
                    cy = delta[1] >> 4;
                    if (cy < 0) {
                        cy = -cy;
                    }
                    if (cx < cy) {
                        d = cy + cx / 2;
                    } else {
                        d = cx + cy / 2;
                    }
                    switch (q->unk64) {
                    case 0x19:
                    case 0x2B:
                    case 0x2C:
                    case 0x2D:
                        b = func_800B9208(delta);
                        r = (func_800C157C(mate) - b) & 0xFFF;
                        if (r > 0x800) {
                            r = 0xFFF - r;
                        }
                        if (r >= 0x2AB) {
                            d *= 2;
                        }
                        r = (ang - b) & 0xFFF;
                        if (r > 0x800) {
                            r = 0xFFF - r;
                        }
                        if (r >= 0x239) {
                            d *= 2;
                        }
                        near += d <= 0x3FFFF;
                        open += d <= 0x6FFFF;
                        ex = (pos[0] - q->body->x) >> 4;
                        if (ex < 0) {
                            ex = -ex;
                        }
                        ey = (pos[1] - q->body->y) >> 4;
                        if (ey < 0) {
                            ey = -ey;
                        }
                        if (ex < ey) {
                            d = ey + ex / 2;
                        } else {
                            d = ex + ey / 2;
                        }
                        close += d < (dist >> 8) + 0x50000;
                        break;
                    }
                }
                fx = pos[0];
                fy = pos[1];
                close += (fx < 0 ? -fx : fx) > 0x1900000;
                close += (fy < 0 ? -fy : fy) > 0x3200000;
                if (open < close) {
                    open = close;
                }
                if (near > 0 || open >= 2) {
                    if (near == 0) {
                        if (open < 2) {
                            if (adj < -0x28) {
                                goto pass;
                            }
                        }
                    }
                    if (near < 2) {
                        if (func_80031A1C(100) < 5) {
                            if (adj < -0x28) {
                                if (open < 3) {
                                    goto pass;
                                }
                            }
                        }
                    }
                    if (best < -5) {
                        d = p->body->x;
                        if (d < 0) {
                            d = -d;
                        }
                        if (d >= 0x39) {
                            if (adj < -0x27) {
                                if (((p->unk9C + 0x3FF) & 0xFFF) >= 0x800) {
                                    ev[0] = 0xE;
                                    ev[1] = 0xFF;
                                    func_800E1A84(p, ev);
                                    return 1;
                                }
                            }
                        }
                    }
                    if (p->unk9C >= 0) {
                        func_800C0018(p, p->unk9C << 9, 0);
                    }
                    for (i = 0; i < 5; i++) {
                        if (D_800879A4[i] == D_800879A4[k]) {
                            if (D_80087FE4[i] < 0x7E && D_80087FE4[i] != 0) {
                                D_80087FE4[i]++;
                            }
                        } else {
                            if (D_80087FE4[i] >= 4) {
                                D_80087FE4[i] -= 3;
                            }
                        }
                    }
                    return 0;
                }
            pass:
                func_800C11EC(p, 0x14);
                i = (func_800C157C(mate) + 0x400) & 0xFFF;
                if (i < 0x800) {
                    if (i > 0x400) {
                        i = 0x800 - i;
                    }
                    if (i >= 0x356) {
                        D_80089512 = func_80031A1C(5) + 2;
                    } else if (i < 0x201) {
                        D_80089512 = func_80031A1C(3) + 8;
                    } else if ((t = D_80085040[p->unk1E][k]->body->y - 0xA00000) - D_80084F30.unk4 < 0) {
                        D_80089512 = func_80031A1C(3) + 7;
                    } else {
                        D_80089512 = func_80031A1C(3) + 3;
                    }
                } else {
                    D_80089512 = func_80031A1C(3) + 8;
                }
                if (func_80031A1C(6) == 0) {
                    D_80089512 = func_80031A1C(3) + 8;
                }
                if (best < -7 && func_80031A1C(100) < 0x32) {
                    D_80089512 = func_80031A1C(3) + 5;
                }
                ev[0] = 0xE;
                ev[1] = k;
                func_800E1A84(p, ev);
                return 1;
                }
            }
            p->unk98--;
        }
        if (p->unk9C >= 0) {
            func_800C0018(p, p->unk9C << 9, 0);
            return 0;
        }
    } else if (D_80080C10 & 8) {
        ev[0] = 9;
        func_800E1A84(p, ev);
        ev[1] = 0;
        ev[2] = 0;
        return 1;
    }
    return 0;
}
