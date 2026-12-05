#include "types.h"

typedef struct {
    u8 unk_00[0x14];
    s32 unk_14;
    u8 unk_18[4];
    s32 unk_1C;
    s32 unk_20;
    u8 unk_24[8];
    s32 unk_2C;
    s32 unk_30;
} Pos;

typedef struct {
    u8 unk_00[0x1E];
    u8 unk_1E;
    u8 unk_1F;
    u8 unk_20;
    u8 unk_21[3];
    Pos *unk_24;
    u16 unk_28;
    u8 unk_2A[0x65 - 0x2A];
    u8 unk_65;
    u8 unk_66;
} Player;

/* Kind 9 uses three bytes of the four-byte queued message. */
typedef union {
    struct {
        u8 kind;
        u8 arg1;
        u8 arg2;
    } transition;
    u32 packed;
} Msg;

extern u32 D_80080C10;
extern Player *D_8008A058;
extern Player *D_80085040[][22];
u16 func_80031A1C(s32);
s32 func_800B9208(s32 *);
s32 func_800C157C(Player *);
u16 func_800C0BBC(Player *, s32);
void func_800C16A0(Player *, s16);
void func_800E1A84(Player *, s32);

u16 func_800D02D4(Player *arg0) {
    s32 vec[4];
    Msg msg;
    Player *other;
    u32 flags;
    s32 dx;
    s32 dz;
    s32 dist;
    s32 target;
    u32 angle;
    s32 diff;
    s32 anim;
    Pos *pos;
    u8 chance;

    flags = D_80080C10;
    D_80080C10 = flags & ~0x80;
    if (arg0 != D_8008A058) {
        return 1;
    }
    if (!(arg0->unk_28 & 1) && (chance = arg0->unk_66) != 0) {
        if (flags & 2) {
            return 1;
        }
        if (chance <= func_80031A1C(0xFF)) {
            return 1;
        }
    }
    other = D_80085040[arg0->unk_1E][arg0->unk_65 & 0x7F];
    vec[0] = (s32)((u32)other->unk_24->unk_1C - (u32)arg0->unk_24->unk_1C + (u32)other->unk_24->unk_2C * 22U);
    vec[1] = (s32)((u32)other->unk_24->unk_20 - (u32)arg0->unk_24->unk_20 + (u32)other->unk_24->unk_30 * 22U);
    dx = (s32)((u32)other->unk_24->unk_1C - (u32)arg0->unk_24->unk_1C);
    if (dx < 0) {
        dx = (s32)(0U - (u32)dx);
    }
    dz = (s32)((u32)other->unk_24->unk_20 - (u32)arg0->unk_24->unk_20);
    if (dz < 0) {
        dz = (s32)(0U - (u32)dz);
    }
    if (dx < dz) {
        dist = (s32)((u32)dz + (u32)(dx / 2));
    } else {
        dist = (s32)((u32)dx + (u32)(dz / 2));
    }
    if (dist > 0x700000 || (s32)((u32)other->unk_24->unk_20 - (u32)arg0->unk_24->unk_20) > 0) {
        msg.transition.kind = 9;
        msg.transition.arg1 = 0;
        msg.transition.arg2 = 0;
        func_800E1A84(arg0, (s32)(u32)&msg);
        return 0;
    }
    target = func_800B9208(vec);
    angle = func_800C157C(arg0);
    if (arg0->unk_20 == 0) {
        angle = (angle - 0x7FF) & 0xFFF;
    }
    diff = (angle - target) & 0xFFF;
    if (diff < 0x7FF) {
        if (diff < 0x555) {
            anim = 17;
            angle = (target + 0x7FF) & 0xFFF;
        } else {
            anim = 11;
            angle = (target + 0x8FF) & 0xFFF;
        }
    } else if (diff < 0xAAA) {
        anim = 12;
        angle = (target - 0x8FF) & 0xFFF;
    } else {
        anim = 18;
        angle = (target + 0x7FF) & 0xFFF;
    }
    func_800C0BBC(arg0, anim);
    arg0->unk_24->unk_14 |= 0x10000;
    func_800C16A0(arg0, angle);
    pos = arg0->unk_24;
    pos->unk_30 = 0;
    pos->unk_2C = 0;
    return 0;
}
