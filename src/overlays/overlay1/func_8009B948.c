#include "types.h"

typedef struct {
    u32 w0;
    u32 w1;
} GfxCommand;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    u8 unk_00[0x1C];
    s32 unk_1C;
    s32 unk_20;
} Body;

typedef struct {
    u8 unk_00[0x4];
    u16 unk_04;
    u16 unk_06;
    Body *unk_08;
    s32 unk_0C;
} Marker;

typedef struct {
    u8 unk_00[0x8];
    Marker *unk_08;
} Holder;

typedef struct {
    u8 unk_000[0x206];
    u16 unk_206;
    u8 unk_208[0x28];
    f32 unk_230;
    f32 unk_234;
} Camera;

s16 func_800956B0(Vec3f *, Vec3f *);
s32 func_800975A0(s16, s16, s16);
void func_80009310(s32, s32);
void func_8000979C(u32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_80009E14(s32);
void func_80009E58(s32);
void func_8000A3C0(s32);
void func_8000A63C(s32, s32);
void func_8000A874(s32);
void func_8000A8B8(s32);
void func_8000A8FC(s32);
void func_8000A940(s32);
void func_8000A984(s32);
extern Camera *D_8008B654;
extern GfxCommand *D_80084F5C;
extern u32 D_80078460[];
extern s16 D_80078480;
extern s16 D_80078484;
extern s16 D_80078488;
extern s16 D_8007848C;

void func_80097224(Holder *arg0) {
    Marker *marker = arg0->unk_08;
    Body *body;
    GfxCommand *cmd;
    Vec3f vec;
    Vec3f pos;
    s16 depth;
    f32 x;
    f32 y;
    s32 frame;

    body = marker->unk_08;
    if (body == 0) {
        return;
    }
    if (D_8008B654->unk_206 & 0x100) {
        x = (f32)body->unk_1C * 0.0000732421875;
        y = (f32)body->unk_20 * 0.0000732421875;
    } else {
        x = -((f32)body->unk_1C * 0.0000732421875);
        y = -((f32)body->unk_20 * 0.0000732421875);
    }
    vec.x = x;
    vec.y = y;
    vec.z = 0;
    depth = func_800956B0(&pos, &vec);
    D_80078480 = marker->unk_04;
    D_80078484 = marker->unk_06;
    pos.x -= D_8008B654->unk_230;
    pos.y -= D_8008B654->unk_234;
    frame = func_800975A0(pos.x, pos.y, depth);
    if (frame == 8) {
        return;
    }
    D_80078488 = D_80078488 + D_8008B654->unk_230;
    D_8007848C = D_8007848C + D_8008B654->unk_234;
    cmd = D_80084F5C++;
    cmd->w0 = 0xE7000000;
    cmd->w1 = 0;
    D_80078488 -= 0x10;
    D_8007848C -= 0x10;
    D_80078488 <<= 2;
    D_8007848C <<= 2;
    func_8000A3C0(0x200000);
    func_80009E14(0x800000);
    func_8000A984(0);
    func_8000A8B8(0);
    func_8000A874(0);
    func_8000A8FC(0);
    func_80009E58(1);
    func_8000A63C(0, 0);
    cmd = D_80084F5C++;
    cmd->w0 = 0xFCFFFFFF;
    cmd->w1 = 0xFFFCF279;
    func_8000A940(0x8000);
    func_80009310(0, marker->unk_0C);
    func_8000979C(D_80078460[frame], 2, 0x20, 0x20, 0, 2, 2, 0, 0, 0, 0);
    cmd = D_80084F5C++;
    cmd->w0 = 0xE4000000 | (((D_80078488 + 0x7C) & 0xFFF) << 12) | ((D_8007848C + 0x7C) & 0xFFF);
    cmd->w1 = ((D_80078488 & 0xFFF) << 12) | (D_8007848C & 0xFFF);
    cmd = D_80084F5C++;
    cmd->w0 = 0xB4000000;
    cmd->w1 = 0;
    cmd = D_80084F5C++;
    cmd->w0 = 0xB3000000;
    cmd->w1 = 0x10000400;
}
