#include "types.h"

typedef struct {
    u8 pad00[0xB4];
    s32 unk_B4;
    s32 unk_B8;
    s32 unk_BC;
    s32 unk_C0;
} State;

typedef struct {
    s16 unk_00;
    s16 pad02;
    s32 *unk_04;
    s32 *unk_08;
    s32 pad0C;
    s16 unk_10;
} Desc;

typedef struct {
    s32 kind;
    s16 a;
    s16 b;
    s16 c;
    s16 pad;
    s32 d;
    s32 e;
    s32 pad14;
    s32 f;
    s32 pad1C[3];
} Spec;

typedef struct {
    u8 pad00[0x14];
    s32 flags;
} Obj;

s32 func_8000C8A0(s32);
Obj *func_8000D740(s32, s32, Desc *);
s32 func_8000D8DC(s32, Spec *);
void func_800167FC(s16, s32);
void func_80016FE4(s32);
s32 func_8001AEA8(s32 *);
s32 func_80032E00(s32, s32);
extern s16 D_80082D94;
extern s32 D_80082DC8;
extern s16 D_80084EE0[];
extern s32 D_80084F14;
extern State *D_80086A2C;
extern s32 D_80086E30[];
typedef struct { s32 a; s32 b; s32 c; } Trio;
extern Trio D_80086E74;
extern s32 D_80087780[];
extern s32 D_80088090;

void func_8009386C(void) {
    Desc desc;
    Spec spec;
    u32 i;
    s32 base;
    Obj *obj;
    s32 x;
    s32 y;

    D_80086A2C->unk_C0 = func_8001AEA8(D_80086E30);
    D_80086E30[0] = 25;
    for (i = 0; i < 25; i++) {
        D_80086E30[i + 1] = 0;
    }
    D_80087780[0] = 5;
    for (i = 0; i < 5; i++) {
        D_80087780[i + 1] = 0;
    }
    base = func_80032E00(0, 20);
    D_80086A2C->unk_BC = base;
    desc.unk_00 = 0x20;
    desc.unk_04 = D_80087780;
    desc.unk_08 = D_80086E30;
    desc.unk_10 = 7;
    obj = func_8000D740(func_8000C8A0(D_80088090), 1, &desc);
    D_80086A2C->unk_B4 = (s32)obj;
    obj->flags |= 1;
    D_80087780[1] = base;
    D_80087780[2] = base + 10;
    func_800167FC(D_80084EE0[0], D_80087780[1]);
    func_800167FC(D_80082D94, D_80087780[2]);
    x = D_80084F14;
    y = D_80082DC8;
    /* Keeping both equivalent arms reproduces the original block structure. */
    if (D_80082D94 != 0) {
        spec.a = 6;
        spec.f = 0;
        spec.b = 0;
        spec.c = 0;
        spec.e = 0;
        spec.d = 0;
        spec.kind = 0x2B;
        D_80086E74.b = x;
        D_80086E74.c = y;
        D_80086E74.a = D_80086A2C->unk_B8 = func_8000D8DC(0, &spec);
        func_80016FE4(D_80086A2C->unk_B8);
    } else {
        spec.a = 6;
        spec.f = 0;
        spec.b = 0;
        spec.c = 0;
        spec.e = 0;
        spec.d = 0;
        spec.kind = 0x2B;
        D_80086E74.b = x;
        D_80086E74.c = y;
        D_80086E74.a = D_80086A2C->unk_B8 = func_8000D8DC(0, &spec);
        func_80016FE4(D_80086A2C->unk_B8);
    }
}
