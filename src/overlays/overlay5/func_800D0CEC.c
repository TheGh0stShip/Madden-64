#include "types.h"
#include "fixmul.h"

typedef struct ItemD0CEC {
    u8 pad00[0x14];
    s32 unk_14;
} ItemD0CEC;

typedef struct ObjectD0CEC {
    u8 pad000[0x123];
    u8 count;
    u8 unk_124;
    u8 unk_125;
    u8 unk_126;
    u8 kind;
    s8 value;
    u8 pad129[3];
    ItemD0CEC *items[30];
    s32 unk_1A4[30];
    s32 unk_21C[30];
} ObjectD0CEC;

typedef struct Vec3D0CEC {
    s32 x;
    s32 y;
    s32 z;
} Vec3D0CEC;

typedef struct RequestD0CEC {
    s32 unk_00;
    s32 *verts;
    u8 unk_08;
    u8 r;
    u8 g;
    u8 b;

} RequestD0CEC;

extern s32 D_80087A64;
extern s32 D_80088090;

s32 func_8000C8EC(s32 handle);
ItemD0CEC *func_8000D740(s32 handle, s32 kind, RequestD0CEC *request);
void func_80029954(u8 value, u8 *out);
s32 func_8002E7A0(s32 a, s32 b);
void *func_80032E00(s32 pool, s32 size);
void func_80032F3C(s32 pool, void *allocation);

void func_800D0CEC(ObjectD0CEC *object) {
    Vec3D0CEC a;
    Vec3D0CEC b;
    RequestD0CEC request;
    s32 sign;
    s32 step;
    s32 half;
    u32 i;
    s32 n;

    sign = func_8000C8EC(D_80088090) ? -0x10000 : 0x10000;
    step = FIXMUL8(0x190000, sign);
    i = 0;
    half = FIXMUL8(func_8002E7A0(0x100000, 0x20000), sign);
    func_8002E7A0(0x80000, 0x20000);
    a.z = 0;
    b.z = 0;
    request.verts = func_80032E00(0, 0x40);
    a.x = FIXMUL8(0xFEE00000, sign);
    a.y = (object->unk_124 - 0x32) << 20;
    a.y = FIXMUL8(a.y, sign);
    for (i = 0; i < object->count; i++) {
        func_80029954(i, &object->kind);
        b.x = a.x;
        b.y = a.y + FIXMUL8(object->value << 20, sign);
        object->unk_1A4[i] = func_8002E7A0(a.y + b.y, 0x20000);
        object->unk_21C[i] = 0;
        n = object->value;
        if (n > 30) {
            object->unk_21C[i] = ((n + 2) << 4) * 65536.0;
        } else if (n < -30) {
            object->unk_21C[i] = ((-n + 2) << 4) * 65536.0;
        } else if ((u8)(object->value + 4) < 9) {
            object->unk_21C[i] = 0x1000000;
        }
        request.verts[0] = a.x - half;
        request.verts[1] = a.y;
        request.verts[2] = 0;
        request.verts[4] = b.x;
        request.verts[5] = b.y;
        request.verts[6] = 0;
        request.verts[8] = a.x + half;
        request.verts[9] = a.y;
        request.verts[10] = 0;
        request.verts[12] = a.x;
        request.verts[13] = b.y;
        request.verts[14] = 0;
        if (object->value == 0) {
            request.verts[5] += 0x40000;
            request.verts[13] += 0x40000;
        }
        switch (object->kind & 0x7F) {
        case 1:
            request.r = 0xFF;
            request.g = 0xFF;
            request.b = 0;
            break;
        case 2:
            request.r = 0;
            request.g = 0;
            request.b = 0xFF;
            break;
        case 9:
            request.r = 0xFF;
            request.g = 0;
            request.b = 0;
            break;
        case 7:
        case 8:
            request.r = 0xFF;
            request.g = 0xFF;
            request.b = 0xFF;
            break;
        default:
            request.r = 0xE8;
            request.g = 0xA8;
            request.b = 0x50;
            break;
        }
        object->items[i] = func_8000D740(D_80087A64, 9, &request);
        a.y = b.y;
        a.x += step;
    }
    func_80032F3C(0, request.verts);
}
