#include "types.h"
#include "fixmul.h"

/* per-mode tuning: the 0x40 mode and the normal mode carry separate margins (both 50 in this build) */
#define DRAG_MARGIN_MODE40 50
#define DRAG_MARGIN_NORMAL 50

typedef struct Body {
    u8 pad0[0x1C];
    s32 x;
    s32 y;
    u8 pad24[0x8];
    s32 vx;
    s32 vy;
} Body;

typedef struct Link {
    u8 pad0[0x40];
    s32 unk40;
    u8 pad44[0x6];
    s16 unk4A;
} Link;

typedef struct Player {
    u8 pad0[0x8];
    u8 unk8;
    u8 pad9;
    u8 unkA;
    u8 padB[0x3];
    u8 unkE;
    u8 padF[0x4];
    u8 unk13;
    u8 unk14;
    u8 pad15[0x3];
    u8 unk18;
    u8 pad19[0x3];
    u8 unk1C;
    u8 pad1D[0x4];
    u8 unk21;
    u8 pad22[0x2];
    Body *body;
    u8 pad28[0x8];
    s16 unk30;
    s16 unk32;
    u8 pad34[0x2];
    s16 unk36;
    struct Player *unk38;
    u8 pad3C[0x2];
    s16 unk3E;
    struct Player *unk40;
    Link *unk44;
    u16 unk48;
    u8 pad4A[0x4];
    s16 unk4E;
    u8 pad50[0x14];
    u8 unk64;
} Player;

extern void func_800CB494(void);
extern void func_800CC698(Player *);
extern void func_800CC61C(Player *);
extern s32 func_800B9208(s32 *);
extern void func_800B9274(s16, s32 *, s32);
extern s32 func_800C157C(Player *);
extern void func_800C16A0(Player *, s16);
extern u16 func_80031A1C(u16);
extern s16 func_8003BF54(u16);

extern s32 D_80080C10;
#include "frame_delta.h"
extern u16 D_80088AE4;
extern s16 D_80089320;
extern s32 D_80084F30;
extern s8 D_800876D0;
extern Body *D_80086178;

void func_800CA7A8(Player *self) {
    s32 vec[3];
    s32 push[3];
    s32 split[3];
    Player *other;
    s16 b, c, a;
    s16 x1, y1;
    s16 ob, oc, oa;
    s16 x2, y2, z1, z2;
    s32 t;
    s32 dm;
    s32 dir;
    s16 s;
    s16 o18;
    s32 base;
    Body *bp;
    s32 m;
    s32 dx, dy, dist, strength, scale;
    s32 adv, dvel, step;
    s32 ax;
    s32 u;
    s32 w;

    other = self->unk40;
    if (other->unk44 != 0) {
        if (other->unk44->unk40 == 0) {
            func_800CB494();
            other->unk44->unk4A = 0;
            func_800CC698(other);
            return;
        }
        func_800CC698(other);
    }
    vec[0] = other->body->x - self->body->x;
    vec[1] = other->body->y - self->body->y;
    func_800B9208(vec);
    self->unk48 -= D_8008A5B4;
    if ((s16)self->unk48 <= 0) {
        self->unk48 = 1;
        func_800CC61C(self);
    }
    a = self->unkA >> 1;
    b = self->unkE;
    c = self->unk8;
    if (D_80080C10 & 0x140) {
        s = self->unk13;
        if (func_80031A1C(100) < 10 && s >= 11) {
            self->unk13 -= D_8008A5B4;
        }
    } else {
        s = self->unk14;
        if (func_80031A1C(100) < 20 && s >= 11) {
            self->unk14 -= D_8008A5B4;
        }
    }
    oa = other->unkA >> 1;
    ob = other->unkE;
    oc = other->unk8;
    o18 = other->unk18;
    x1 = func_80031A1C(200) + (c + s) / 3;
    base = o18;
    x2 = func_80031A1C(200) + (oc + base) / 3;
    y1 = func_80031A1C(300) + (s + a + b) / 4;
    y2 = func_80031A1C(300) + (base + oa + ob) / 4;
    z1 = func_80031A1C(200) + (c + s + a + b) / 3;
    z2 = func_80031A1C(200) + (oc + base + oa + ob) / 3;
    if (D_80080C10 & 0x40) {
        z2 += 30;
        if (other->unk64 == 0x16 || other->unk64 == 0x12) {
            x2 += 20;
        }
    } else {
        w = self->unk1C;
        if (w < 10) {
            if (w >= 5) {
                z1 += 10;
                x1 += 40;
            }
        }
        if (D_80080C10 & 0x100) {
            x1 += 40;
        }
        if (!(D_80080C10 & 2)) {
            if (!(D_80080C10 & 1)) {
                z1 += 40;
                y1 += 80;
            } else {
                y1 += 30;
            }
        }
    }
    if (func_8003BF54(D_80088AE4) == 0) {
        x2 -= 50;
        y2 -= 75;
        z2 -= 50;
    }
    if (func_8003BF54(D_80088AE4) == 2) {
        x2 += 80;
        y2 += 75;
        z2 += 50;
    }
    if ((other->unk21 & 0xC0) == 0x40) {
        x2 += 40;
        y2 += 65;
        z2 += 50;
    }
    x1 /= 2;
    y1 /= 2;
    x2 /= 2;
    y2 /= 2;
    adv = (x1 - x2) * D_8008A5B4;
    dvel = (y1 - y2) * D_8008A5B4;
    dm = func_800C157C(other);
    vec[0] = self->body->x - other->body->x;
    vec[1] = self->body->y - other->body->y;
    t = func_800B9208(vec) - dm;
    if ((s16)t >= 0) {
        dm = t;
    } else {
        dm = -t;
    }
    dm &= 0xFFF;
    step = adv;
    m = step;
    if (m < 0) {
        m = -m;
    }
    if (m < 35) {
        strength = 0x8000;
        scale = 0xAAAA;
    } else if (m < 70) {
        strength = 0xAAAA;
        scale = 0x8000;
    } else if (m < 110) {
        strength = 0x10000;
        scale = 0x4000;
    } else {
        strength = 0x20000;
        scale = 0x2AAA;
    }
    if (D_80080C10 & 0x40) {
        if (adv + DRAG_MARGIN_MODE40 > 0) {
            other->body->vx = FIXMUL8(other->body->vx, scale);
            other->body->vy = FIXMUL8(other->body->vy, scale);
        }
    } else {
        if (adv + DRAG_MARGIN_NORMAL > 0) {
            other->body->vx = FIXMUL8(other->body->vx, scale);
            other->body->vy = FIXMUL8(other->body->vy, scale);
        }
    }
    if (D_80080C10 & 0x08000000) {
        bp = other->body;
        bp->vy = 0;
        bp->vx = 0;
    }
    if (self->unk36 != 0 && other->unk36 != 0) {
        if (step < 0) {
            if (other->unk3E == -1) {
                other->unk3E = func_800C157C(other);
            }
            func_800B9274(other->unk3E, push, FIXMUL8(0x9249, strength));
        } else {
            if (!(D_80080C10 & 0x40)) {
                strength += strength / 2;
            }
            func_800B9274(dm, push, FIXMUL8(0x9249, strength));
        }
        self->body->x += push[0];
        self->body->y += push[1];
        other->body->x += push[0];
        other->body->y += push[1];
        if (z2 > z1) {
            if (func_80031A1C((z1 - z2) + (func_80031A1C(100) + (a + b + (c - oc)))) < 4) {
                self->unk30 = 40;
                self->unk32 = 40;
                self->unk4E = 1;
                self->unk38 = other;
                other->unk32 = 10;
                other->unk30 = 10;
                other->unk38 = self;
            }
        }
        if (z2 < z1) {
            if (func_80031A1C((z2 - z1) + (func_80031A1C(100) + (oa + ob + (oc - c)))) < 4) {
                other->unk30 = 40;
                other->unk32 = 40;
                other->unk4E = 1;
                other->unk38 = self;
                self->unk32 = 10;
                self->unk30 = 10;
                self->unk38 = other;
            }
        }
    }
    step = dvel;
    if ((D_80080C10 & 0x40) == 0) {
        step += 30;
    }
    if ((D_80080C10 & 0x100) && D_80089320 != -1) {
        step += 30;
    }
    dx = vec[0];
    if (dx < 0) {
        dx = -dx;
    }
    dy = vec[1];
    if (dy < 0) {
        dy = -dy;
    }
    if (dx < dy) {
        dist = dy + dx / 2;
    } else {
        dist = dx + dy / 2;
    }
    if ((D_80080C10 & 0x88) == 0x80) {
        u = (D_800876D0 - 5) * 0x1C0000 + 0x1C0000;
        vec[0] = D_80084F30 + u;
        vec[1] = self->body->y - 0x200000;
        vec[0] -= other->body->x;
        vec[1] -= other->body->y;
    } else {
        vec[0] = D_80086178->x - other->body->x;
        vec[1] = D_80086178->y - other->body->y;
    }
    m = (s16)func_800B9208(vec);
    dir = dm + 0x7FF;
    t = m - dir;
    if ((s16)t >= 0) {
        dm = t;
    } else {
        dm = -t;
    }
    strength = 0;
    if (step > 0 && adv >= -24 && (s16)dm < 0x400) {
        strength = 0x666;
        if (step >= 40) {
            if (step < 70) {
                strength = 0x888;
            } else {
                strength = 0x1000;
                if (step < 100) {
                    strength = 0xAAA;
                }
            }
        }
        strength = D_8008A5B4 * strength;
        if (!(D_80080C10 & 0x40)) {
            strength += strength / 4;
        }
        if (strength != 0) {
            func_800B9274(m, push, dist);
            push[0] += other->body->x;
            push[1] += other->body->y;
            push[0] -= self->body->x;
            push[1] -= self->body->y;
            push[0] = FIXMUL8(push[0], strength);
            push[1] = FIXMUL8(push[1], strength);
            self->body->x = push[0] + self->body->x;
            self->body->y = push[1] + self->body->y;
        }
    } else {
        if (step < -100) {
            strength = 22;
        } else if (step < -70) {
            strength = 21;
        } else if (step < -40) {
            strength = 20;
        } else if (step < 0) {
            strength = 19;
        }
        push[0] = other->body->x;
        push[1] = other->body->y;
        push[0] -= self->body->x;
        push[1] -= self->body->y;
        step = (s16)func_800B9208(push);
        if (other->unk3E == -1) {
            other->unk3E = func_800C157C(other);
        }
        if (((other->unk3E - step - 0x800) & 0xFFF) < 0x800) {
            step = (step - strength) & 0xFFF;
        } else {
            step = (step + strength) & 0xFFF;
        }
        push[0] /= 2;
        push[1] /= 2;
        ax = push[0];
        if (ax < 0) {
            ax = -ax;
        }
        t = push[1];
        if (t < 0) {
            t = -t;
        }
        if (ax < t) {
            ax = t + ax / 2;
        } else {
            ax = ax + t / 2;
        }
        push[0] += self->body->x;
        push[1] += self->body->y;
        func_800B9274(step, split, ax);
        other->body->x = push[0] + split[0];
        other->body->y = push[1] + split[1];
        self->body->x = push[0] - split[0];
        self->body->y = push[1] - split[1];
    }
    vec[0] = other->body->x - self->body->x;
    vec[1] = other->body->y - self->body->y;
    dm = func_800B9208(vec);
    func_800C16A0(self, dm);
    self->unk3E = dm;
}
