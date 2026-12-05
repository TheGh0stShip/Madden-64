#include "types.h"

typedef struct {
    u8 pad0[0x8];
    u16 unk_8;
} PlayInfo;

typedef struct {
    /* 0x00 */ u8 pad0[0x14];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 pad18[0x2C - 0x18];
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ u8 pad38[0x4C - 0x38];
    /* 0x4C */ s16 unk_4C;
    /* 0x4E */ s16 unk_4E;
    /* 0x50 */ u8 pad50[0x58 - 0x50];
    /* 0x58 */ s16 unk_58;
    /* 0x5A */ u8 pad5A[2];
    /* 0x5C */ s16 unk_5C;
    /* 0x5E */ s16 unk_5E;
    /* 0x60 */ u8 pad60[4];
    /* 0x64 */ s16 unk_64;
    /* 0x66 */ s16 unk_66;
    /* 0x68 */ s16 unk_68;
    /* 0x6A */ u8 pad6A[0x74 - 0x6A];
    /* 0x74 */ s16 unk_74;
    /* 0x76 */ s16 unk_76;
    /* 0x78 */ s16 unk_78;
    /* 0x7A */ u8 pad7A[2];
    /* 0x7C */ s16 unk_7C;
    /* 0x7E */ s16 unk_7E;
    /* 0x80 */ s16 unk_80;
    /* 0x82 */ u8 pad82[2];
    /* 0x84 */ s16 unk_84;
    /* 0x86 */ u8 pad86[0x98 - 0x86];
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ s32 unk_9C;
} Rec;

extern PlayInfo *D_800718E8;
extern u16 D_80087AC4;
extern s32 D_80088090;
extern Rec D_8008A5E0;
extern s32 D_8007A22C;
extern s32 D_8007A230;
extern s32 D_8007A234;
void func_800A3164(void);

void func_800B5028(u16);
void func_800BF1C8(void);
void func_8000CB78(u8 *, u32, u32);
struct Object;
/* Catalogue func_800A7634, linked at 0x800A2F10 in Overlay 1. */
void overlay1_object_set_state(struct Object *, s16, s16, s16);

void func_800B2FB4(void) {
    D_80087AC4 = D_800718E8->unk_8;
    func_800B5028(D_80087AC4);
    func_800BF1C8();
    D_8008A5E0.unk_4C = 3;
    D_8008A5E0.unk_4E = 3;
    D_8008A5E0.unk_58 = 3;
    D_8008A5E0.unk_7C = 3;
    D_8008A5E0.unk_7E = 3;
    D_8008A5E0.unk_74 = 4;
    D_8008A5E0.unk_80 = 3;
    D_8008A5E0.unk_76 = 4;
    D_8008A5E0.unk_78 = 4;
    D_8008A5E0.unk_84 = 0x400;
    D_8008A5E0.unk_64 = 0x500;
    D_8008A5E0.unk_5C = 0x400;
    D_8008A5E0.unk_5E = 0;
    D_8008A5E0.unk_66 = 0;
    D_8008A5E0.unk_68 = 0;
    D_8008A5E0.unk_98 = 0x800000;
    D_8008A5E0.unk_9C = 0;
    D_8007A22C = D_8008A5E0.unk_2C;
    D_8007A230 = D_8008A5E0.unk_30;
    D_8007A234 = D_8008A5E0.unk_34;
    func_8000CB78((u8 *)D_80088090, (u32)func_800A3164, (u32)&D_8008A5E0);
    D_8008A5E0.unk_14 = D_80088090;
    overlay1_object_set_state((struct Object *)&D_8008A5E0, 0, 7, 0);
}
