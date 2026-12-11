#include "types.h"

typedef struct MenuVector {
    s32 x;
    s32 y;
    u8 reserved[8];
} MenuVector;

typedef struct MenuPosition {
    u8 pad0[0x1C];
    s32 x;
    s32 y;
} MenuPosition;

/* The command record is four bytes. Tag 0x1A sets only the first byte. */
typedef union MenuMessage {
    u8 kind;
    u8 bytes[4];
} MenuMessage;

typedef struct MenuObject {
    u8 pad0[0x21];
    u8 flags21;
    u8 pad22[2];
    MenuPosition *pos;
    u16 flags28;
    u8 pad2A[6];
    s16 count;
    s16 unk32;
    u8 pad34[4];
    struct MenuObject *other;
    s16 heading;
    u8 pad3E[0x64 - 0x3E];
    u8 state;
} MenuObject;

extern s16 D_800894FC;
extern u32 D_80080C10;
extern s32 D_80084F34;
extern MenuObject *D_80088714;
extern u16 D_8008A5B2;
extern MenuObject *D_8008A058;
extern s32 D_80087A70;
extern s32 D_80087A74;
extern u16 D_80080C08;
#include "frame_delta.h"
extern MenuPosition *D_80086178;
extern s16 D_80086CB2;

s16 func_800B9208(MenuVector *vector);
s32 func_8001FA38(u16 index);
s32 menu_player_update(u16 player, void *object, void *position, void *reference);
void func_800E1A84(MenuObject *object, s32 argument);

static inline s32 planar_distance(const MenuVector *vector)
{
    s32 ax;
    s32 ay;

    ax = vector->x;
    if (ax < 0) {
        ax = (s32)(0U - (u32)ax);
    }
    ay = vector->y;
    if (ay < 0) {
        ay = (s32)(0U - (u32)ay);
    }
    if (ax < ay) {
        return (s32)((u32)ay + (u32)(ax / 2));
    }
    return (s32)((u32)ax + (u32)(ay / 2));
}

void menu_screen_update(MenuObject *self)
{
    MenuObject *other;
    MenuVector v;
    MenuMessage message;
    s32 distSelf;
    s32 distOther;
    s32 angle;
    s32 d;
    s32 lo;
    s32 hi;
    s32 selfY;
    s32 referenceY;

    if (D_800894FC == 0 && (D_80080C10 & 0x4000) && (s32)((u32)self->pos->y - (u32)D_80084F34) > 0x500000
        && self == D_80088714 && D_8008A5B2 == 3 && !(D_80080C10 & 0x40000)
        && D_8008A058 == 0 && D_80087A70 != 0x7FFFFFFF && self->unk32 != 0) {
        D_80080C08 += D_8008A5B4;
        other = self->other;
        v.x = (s32)((u32)(D_80087A70) - (u32)(self->pos->x));
        v.y = (s32)((u32)(D_80087A74) - (u32)(self->pos->y));
        distSelf = planar_distance(&v);
        angle = func_800B9208(&v);
        v.x = (s32)((u32)(D_80087A70) - (u32)(other->pos->x));
        v.y = (s32)((u32)(D_80087A74) - (u32)(other->pos->y));
        distOther = planar_distance(&v);
        func_800B9208(&v);
        if (distSelf < 0x180000) {
            referenceY = D_80086178->y;
            selfY = self->pos->y;
            if (referenceY < selfY) {
                if (other->state == 0x1F) {
                    menu_player_update(4, other, (void *)(u32)(other->pos->y), (void *)(u32)(referenceY));
                    if (self->count > 0) {
                        /* The tag-only message leaves the opaque payload bytes unspecified. */
                    message.kind = 0x1A;
                        func_800E1A84(self, (s32)(u32)&message);
                    }
                } else if (other->state == 5) {
                    if (D_80086CB2 >= 4) {
                        menu_player_update(4, other, (void *)(u32)(other->pos->y), (void *)(u32)(referenceY));
                    }
                } else if (self->state == 5) {
                    if (distOther < distSelf && D_80086CB2 >= 0xD) {
                        menu_player_update(5, self, (void *)(u32)(selfY), (void *)(u32)(referenceY));
                    }
                } else if (self->count >= 0x1F) {
                    d = (other->heading - self->heading) & 0xFFF;
                    if (d >= 0x800) {
                        d = 0xFFF - d;
                    }
                    if (d < 0x87) {
                        v.x = (s32)((u32)(self->pos->x) - (u32)(other->pos->x));
                        v.y = (s32)((u32)(self->pos->y) - (u32)(other->pos->y));
                        d = func_800B9208(&v);
                        d = (other->heading - d) & 0xFFF;
                        if (d >= 0x800) {
                            d = 0xFFF - d;
                        }
                        if (d >= 0x400) {
                            menu_player_update(5, self, (void *)(u32)(self->pos->y), (void *)(u32)(D_80086178->y));
                        } else {
                            menu_player_update(4, other, (void *)(u32)(other->pos->y), (void *)(u32)(D_80086178->y));
                        }
                    }
                }
            }
        } else {
            if ((other->state == 0x1F) | (other->state == 5)) {
                menu_player_update(4, other, (void *)(u32)(other->pos->y), (void *)(u32)(D_80086178->y));
                return;
            }
            if ((s16)D_80080C08 >= 6 - (s16)((s16)func_8001FA38(4) / 3)) {
                d = (self->heading - angle) & 0xFFF;
                if (d >= 0x800) {
                    d = 0xFFF - d;
                }
                if ((self->flags21 & 0x40) && (self->flags28 & 1)) {
                    lo = 0;
                    hi = 0x18E;
                } else {
                    lo = 0x31C;
                    hi = 0x38E;
                }
                if (d > hi) {
                    if (distSelf < distOther) {
                        menu_player_update(5, self, (void *)(u32)(self->pos->y), (void *)(u32)(D_80086178->y));
                    }
                } else {
                    d = (other->heading - angle) & 0xFFF;
                    if (d >= 0x800) {
                        d = 0xFFF - d;
                    }
                    if (d > lo) {
                        if (distOther < distSelf) {
                            menu_player_update(4, other, (void *)(u32)(other->pos->y), (void *)(u32)(D_80086178->y));
                        }
                    }
                }
                D_80080C08 = 0;
            }
        }
    }
}
