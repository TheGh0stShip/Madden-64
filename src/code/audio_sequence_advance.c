#include "types.h"

/*
 * audio_sequence_advance: chance roll (owner level penalty + base) gating a weighted random pick
 * from the sequence table, which is then started for the owner's team slot.
 */

typedef struct SeqOwner {
    u8 pad00[0x1A];
    u8 level;
    u8 pad1B[3];
    u8 team;
    u8 slot;
    u8 kind;
    u8 pad21[0xF];
    u16 base;
} SeqOwner;

typedef struct TeamIds {
    u16 ids[0x10A6];
} TeamIds;

extern TeamIds D_80081860[];
extern s16 D_800740CC;
extern s16 D_800740CA;
extern s16 D_8006B7AA;
extern u16 D_8008A5B0;
extern u8 D_800740BC[];
extern u8 D_800740BD;
typedef struct {
    u8 lo;
    u8 hi;
    u8 pad[2];
} Range;
extern Range D_800740A4[];
extern s16 func_8003FE94(u16 value);
extern u16 func_80031A1C(s32 value);
extern void func_8003F060(s32 first, s32 second, s32 third);
extern void func_80022738(s32 first, s32 second);

s32 audio_sequence_advance(SeqOwner *owner)
{
    s16 team = owner->team;
    u16 id = D_80081860[team].ids[owner->slot];
    s16 v;
    s16 i;

    if (D_800740CC == 1) {
        return 0;
    }
    if (D_800740CA == 0) {
        return 0;
    }
    if (func_8003FE94(team) == -1) {
        return 0;
    }
    v = owner->level;
    if (v == 0xFF) {
        return 0;
    }
    v = -v / 8;
    if (owner->kind == 0x15 || owner->kind == 0x16) {
        return 0;
    }
    v += 200;
    v += owner->base;
    if ((u16)func_80031A1C((u16)v) < 242) {
        return 0;
    }
    if (D_8008A5B0 != 5 && D_8008A5B0 != 6) {
        v = func_80031A1C(99);
        i = 6;
    } else {
        v = func_80031A1C((u16)(D_800740BC[0] + D_800740BC[1]));
        i = 2;
    }
    while ((s16)v >= 0) {
        i--;
        v -= D_800740BC[(s16)i];
    }
    v = i;
    func_8003F060(team, id,
                  (u16)(D_800740A4[v].lo + func_80031A1C((u16)(D_800740A4[v].hi - D_800740A4[v].lo))));
    func_80022738(owner->team, D_80081860[owner->team].ids[owner->slot]);
    D_8006B7AA = -1;
    D_800740CC = 1;
    return 1;
}
