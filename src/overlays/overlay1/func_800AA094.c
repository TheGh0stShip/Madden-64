typedef int s32;
typedef long long s64;
s32 func_8000C8EC(s32);
typedef struct { char pad[0x14]; s32 x14; char pad2[4]; s32 x1C, x20; char pad3[8]; s32 x2C, x30; char pad4[8]; s32 x3C, x40; } Obj;

void func_800AA094(Obj *o) {
    /* Unused original local storage is required for the target stack frame. */
    s32 m[14];
    s32 a, b;
    s64 v;

    if (func_8000C8EC(o->x14)) {
        v = *(s64 *)&o->x1C;
        a = v >> 32;
        b = v;
        a = -a;
        b = -b;
        o->x1C = a;
        o->x20 = b;
    } else {
        a = o->x1C;
        b = o->x20;
        a = -a;
        b = -b;
        o->x1C = a;
        o->x20 = b;
    }
    o->x2C = -o->x2C;
    o->x30 = -o->x30;
    o->x3C = -o->x3C;
    o->x40 = -o->x40;
}
