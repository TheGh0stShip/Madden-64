#include "types.h"
#include "fixmul.h"
/* original_inline_asm: FIXMUL8 (include/fixmul.h) x8, matching the retail sra $t6/$t7; mult; mflo; nop; nop blocks. */

typedef struct Body {
    u8 pad0[0x1C];
    s32 x;
    s32 y;
    s32 z;
    u8 pad28[4];
    s32 vx;
    s32 vy;
    s32 vz;
} Body;

typedef struct Actor {
    u8 pad0[0x11];
    u8 unk11;
    u8 unk12;
    u8 pad13[0x8];
    u8 unk1B;
    u8 pad1C[5];
    u8 unk21;
    u8 pad22[2];
    Body *body;
    u8 pad28[8];
    s16 unk30;
    u8 pad32[0x5A];
    s32 unk8C;
} Actor;

typedef struct Motion {
    s32 x;
    s32 y;
    s32 z;
    s32 pad0C;
    s32 vx;
    s32 vy;
    s32 pad18[2];
} Motion;

typedef struct Msg {
    u8 type;
    u8 pad1[7];
} Msg;

extern Body *D_80086178;
extern s16 D_80085A18;
extern s16 D_80080C08;
extern s32 D_80087A70[2];
extern Actor *D_80088714;
extern s32 D_80080C10;
extern s16 D_80064A4A;
extern Actor *D_80085284;
extern s16 D_8008B072;

extern void func_800C6330(s32 mode);
extern s16 func_8003CBB8(void);
extern void func_8003CEB8(s32, s32, s32, s32);
extern s32 func_80031A1C(u16 range);
extern s16 func_800C157C(Actor *actor);
extern void func_800B9274(s16 angle, Motion *out, s32 length);
extern void func_800C67CC(u16 a, u16 b);
extern void func_8002121C(Actor *actor);
extern void func_800E1A84(Actor *actor, Msg *msg);
extern s32 func_8002E99C(s32 value);
extern s32 func_8002E7A0(s32 a, s32 b);
extern void func_800C70C4(Motion *motion, s32 frames);

void func_800D3EB8(Actor *self, Actor *target)
{
    Motion m;
    Msg msg;
    s32 base;
    u16 sound;
    s32 frames;
    s32 dist;
    s32 limit;
    s32 spread;
    s32 pitch;

    D_80085A18 = self->unk21;
    D_80086178->x = self->body->x;
    D_80086178->y = self->body->y;
    func_800C6330(3);
    func_8003CEB8(9, 0x3C, (s16)((s16)func_8003CBB8() * 10 + 0x1B), 0x10);
    D_80080C08 = 0;
    base = func_80031A1C(0xFF - self->unk12) + self->unk30 * 3;
    func_800B9274(func_800C157C(self), &m, 0x100000);
    D_80086178->x = m.x + D_80086178->x;
    D_80086178->y = m.y + D_80086178->y;
    sound = base;
    if (target == 0) {
        D_80086178->z = 0x200000;
        D_80086178->vx = 0x40000;
        D_80086178->vy = 0x2AAAA;
        D_80086178->vz = 0x30000;
        D_80087A70[1] = self->body->y + 0x1400000;
        D_80087A70[0] = 0x1E00000;
        D_80088714 = 0;
        if (self->body->x < 0) {
            D_80086178->vx = -D_80086178->vx;
            D_80087A70[0] = 0xFE200000;
        }
        func_800C67CC(0xCC, sound);
        func_8002121C(self);
        return;
    }
    if (target == (Actor *)1) {
        D_80086178->z = 0x200000;
        D_80086178->vx = 0;
        D_80086178->vy = 0x10000;
        D_80086178->vz = -0x19999;
        D_80087A70[0] = self->body->x;
        D_80087A70[1] = self->body->y + 0x200000;
        D_80088714 = 0;
        func_800C67CC(0xCC, sound);
        return;
    }
    msg.type = 0xC;
    func_800E1A84(target, &msg);
    target->unk30 = 0;
    m.x = (target->body->x - D_80086178->x) >> 4;
    D_80088714 = target;
    m.y = (target->body->y - D_80086178->y) >> 4;
    frames = func_8002E99C(FIXMUL8(m.x, m.x) + FIXMUL8(m.y, m.y));
    frames += frames / 4;
    frames >>= 14;
    frames += frames / 24 * (30 - self->unk8C) / 3;
    m.x += (target->body->vx * frames) >> 4;
    m.y += (target->body->vy * frames) >> 4;
    frames = func_8002E99C(FIXMUL8(m.x, m.x) + FIXMUL8(m.y, m.y));
    frames += frames / 4;
    frames >>= 12;
    frames = frames * 60 / self->unk8C;
    frames >>= 4;
    m.vx = target->body->vx * frames;
    m.vy = target->body->vy * frames;
    m.x = m.vx + target->body->x;
    m.y = m.vy + target->body->y;
    m.x -= D_80086178->x;
    m.y -= D_80086178->y;
    dist = func_8002E99C(FIXMUL8(m.x >> 4, m.x >> 4) + FIXMUL8(m.y >> 4, m.y >> 4));
    limit = (self->unk11 >> 4) + 0x2D;
    if ((dist >> 16) > limit) {
        limit <<= 16;
        m.x = FIXMUL8(limit, func_8002E7A0(m.x, dist));
        sound = base + 0x44;
        m.y = FIXMUL8(limit, func_8002E7A0(m.y, dist));
        dist = limit;
    }
    dist = (dist >> 16) - (self->unk11 >> 5);
    if (dist > 0) {
        spread = (0xFF - self->unk12 * 2 / 3) / 4;
        spread = spread * dist / 8 + dist;
        spread /= 2;
        if (!(D_80080C10 & 2)) {
            switch (D_80064A4A) {
            case 0:
                spread = spread * 5 / 6;
                break;
            case 1:
                spread = spread * 3 / 4;
                break;
            case 2:
                spread /= 2;
                break;
            }
        }
        m.y += (spread / 2 - (u16)func_80031A1C(spread)) << 16;
        spread /= 2;
        m.x += (spread / 2 - (u16)func_80031A1C(spread)) << 16;
    }
    if (m.x + D_80086178->x < (s32)0xFE680000) {
        m.x = -((0x198 - (u16)func_80031A1C(0x18)) << 16);
        m.x -= D_80086178->x;
    }
    if (m.x + D_80086178->x > 0x1980000) {
        m.x = (0x198 - (u16)func_80031A1C(0x18)) << 16;
        m.x -= D_80086178->x;
    }
    if (m.y + D_80086178->y > 0x3C00000) {
        m.y = (0x3C0 - (u16)func_80031A1C(0x10)) << 16;
        m.y -= D_80086178->y;
    }
    if (m.y < 0) {
        D_80080C10 |= 0x400000;
        D_80085284 = D_80088714;
    }
    m.x += ((u16)func_80031A1C(self->unk30 * 2) - self->unk30) << 16;
    m.y += ((u16)func_80031A1C(self->unk30 * 2) - self->unk30) << 16;
    D_80086178->z = 0x200000;
    func_800C70C4(&m, self->unk8C);
    D_8008B072 = self->unk8C;
    pitch = target->unk11 + 0x66;
    if (self->unk1B == 0) {
        pitch = -pitch;
    }
    func_800C67CC(pitch, sound);
}
