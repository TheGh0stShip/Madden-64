typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

typedef struct {
    u32 w0;
    u32 w1;
} Gfx;

typedef struct {
    s16 x, y, z;
    u16 flag;
    s16 s, t;
    u8 c[4];
} Vtx;

typedef struct {
    char pad0[0x18];
    s32 frame;
} UnkLink;

typedef struct {
    char pad0[0x12];
    s16 angle;
    char pad14[0x1C - 0x14];
    u16 *frames;
    char pad20[0x24 - 0x20];
    s16 offX;
    s16 offY;
    s32 scale;
    char pad2C[0x48 - 0x2C];
    u16 bank;
    char pad4A[2];
    s32 texBank[2];
    s32 tex;
    u16 ci;
    u16 tileW;
    u16 width;
    u16 height;
    u16 curFrame;
    char pad62[2];
    s32 tlut;
    u16 flags;
    char pad6A[0x70 - 0x6A];
    UnkLink *link;
    char pad74[0x7C - 0x74];
    Vtx *vtx[2];
} UnkSprite;

typedef struct {
    char pad0[8];
    UnkSprite *sprite;
    char pad0C[0x18 - 0x0C];
    s32 frame;
    s32 x;
    s32 y;
} UnkObj;

typedef struct {
    char pad0[0x14];
    s16 angle;
    char pad16[0x206 - 0x16];
    u16 flags;
} UnkState;

extern UnkState *D_8008B654;
extern Gfx *D_80084F5C;
extern u16 D_8008AFD4;
extern s32 D_80078450;
extern s32 D_80078454;

extern void func_800954E0(UnkObj *);
extern s32 func_8002E848(s32);
extern s32 func_8002E828(s32);
extern void func_80009E14(s32);
extern void func_8000A3C0(s32);
extern void func_8000A984(s32);
extern void func_8000A830(s32);
extern void func_8000A874(s32);
extern void func_8000A8FC(s32);
extern void func_8000A8B8(s32);
extern void func_8000A22C(s32);
extern void func_80009E9C(s32);
extern void func_8000A13C(s32, s32, s32, s32);
extern void func_8000B008(s32);
extern void func_8000B1D8(s32, s32, s32, s32, s32);
extern void func_80009310(s32, s32);
extern void func_800093F4(s32);
extern void func_8000979C(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_800094D0(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_8000A940(s32);
extern void func_80009EE0(s32, s32, s32, s32, s32, s32);
extern void func_8000AFA8(s32);
extern void func_8000A63C(s32, s32);
extern void func_80009E58(s32);

void func_8009603C(UnkObj *obj) {
    UnkSprite *spr = obj->sprite;
    u32 dir;
    f32 x, y;
    s32 frame;
    f32 scale;
    s32 angle;
    s32 w, h;
    f32 right, left, bottom, top;
    f32 c, s;
    f32 ax, bx, ay, by;
    f32 x0, x1, y2, x2, x3, x0y, y0y, x1y, y1y;
    Vtx *v;
    Gfx *g, *gv, *gt;
    s32 a;
    u32 w0, w1;

    if (spr->link != 0) {
        obj->frame = spr->link->frame;
    }
    dir = (u16)D_8008B654->angle - spr->angle;
    dir += 0x100;
    dir >>= 9;
    dir = -dir;
    if (D_8008B654->flags & 0x100) {
        x = (f32)obj->x * 7.32421875e-05;
        y = (f32)obj->y * 7.32421875e-05;
        dir -= 4;
    } else {
        x = -((f32)obj->x * 7.32421875e-05);
        y = -((f32)obj->y * 7.32421875e-05);
    }
    dir &= 7;
    frame = spr->frames[obj->frame * 8 + dir];
    if ((frame & ~0xC000) != (spr->curFrame & ~0xC000)) {
        spr->curFrame = frame;
        spr->bank ^= 1;
        spr->tex = spr->texBank[spr->bank];
        func_800954E0(obj);
    }
    scale = (f32)spr->scale * 0.00390625;
    scale = scale * 1.2;
    if (spr->flags & 1) {
        angle = -D_8008B654->angle;
    } else {
        angle = spr->angle;
    }
    w = spr->width;
    right = w + spr->offX;
    left = (f32)w - right;
    right *= scale;
    h = spr->height;
    bottom = h + spr->offY;
    top = (f32)h - bottom;
    bottom *= scale;
    left *= scale;
    top *= scale;

    c = (f32)func_8002E848(angle) * 1.52587890625e-05;
    s = (f32)func_8002E828(angle) * 1.52587890625e-05;
    ax = s * left;
    bx = s * right;
    angle += 0x400;
    ay = c * left;
    by = c * right;
    c = (f32)func_8002E848(angle) * 1.52587890625e-05;
    s = (f32)func_8002E828(angle) * 1.52587890625e-05;

    x0 = x - ax;
    x0y = x0 - s * top;
    y0y = (y - ay) - c * top;
    x1 = x + bx;
    x1y = x1 - s * top;
    y1y = (y + by) - c * top;
    y2 = y + c * bottom;
    x3 = x1 + s * bottom;
    g = D_80084F5C++;
    v = spr->vtx[D_8008AFD4];
    v[0].y = y0y;
    v[1].y = y1y;
    x2 = x0 + s * bottom;
    v[2].y = y2 - ay;
    v[3].y = y2 + by;
    v[0].x = x0y;
    v[1].x = x1y;
    v[2].x = x2;
    v[3].x = x3;
    g->w0 = 0xE7000000;
    g->w1 = 0;
    func_80009E14(0);
    func_8000A3C0(0);
    func_8000A984(0x80000);
    func_8000A830(0xC00);
    func_8000A874(0);
    func_8000A8FC(0);
    func_8000A8B8(0x2000);
    func_8000A22C(0xC0);
    func_80009E9C(0x30);
    func_8000A13C(0, 0, 0, 0x80);
    func_8000B008(0xE3205);
    func_8000B1D8(0x8000, 0x8000, 0, 0, 1);
    if (spr->ci != 0) {
        if (D_80078454 != spr->tlut) {
            func_80009310(0, spr->tlut);
            D_80078454 = spr->tlut;
        }
        if (D_80078450 != spr->tex) {
            func_8000979C(spr->tex, 2, spr->width, spr->height, 0, 2, 2, 0, 0, 0, 0);
            D_80078450 = spr->tex;
        }
    } else {
        if (D_80078454 != spr->tlut) {
            func_800093F4(spr->tlut);
            D_80078454 = spr->tlut;
        }
        if (D_80078450 != spr->tex) {
            func_800094D0(spr->tex, 2, 1, spr->tileW, spr->height, 0, 2, 2, 0, 0, 0, 0);
            D_80078450 = spr->tex;
        }
    }
    if (!(spr->flags & 0x10)) {
        func_8000A940(0x8000);
    } else {
        func_8000A940(0xC000);
    }
    if (spr->flags & 4) {
        if (spr->flags & 0x10) {
            func_80009EE0(0, 0, 0, 0, 0, 0x80);
            {
                Gfx *gc = D_80084F5C++;
                gc->w0 = 0xFC119623;
                gc->w1 = 0xFF2FFFFF;
            }
        } else {
            func_8000AFA8(0x204);
            {
                Gfx *gc = D_80084F5C++;
                gc->w0 = 0xFC121824;
                gc->w1 = 0xFF33FFFF;
            }
        }
        func_8000A63C(0x404340, 0x104340);
        a = 0;
    } else {
        {
            Gfx *gc = D_80084F5C++;
            gc->w0 = 0xFCFFFFFF;
            gc->w1 = 0xFFFCF279;
        }
        func_8000A63C(0x443048, 0x113048);
        a = 1;
    }
    func_80009E58(a);
    v[2].s = 0;
    v[0].s = 0;
    v[1].t = 0;
    v[0].t = 0;
    v[1].s = v[3].s = spr->width << 6;
    gv = D_80084F5C++;
    v[2].t = v[3].t = spr->height << 6;
    gv->w0 = 0x0400103F;
    gv->w1 = (u32)v;
    gt = D_80084F5C++;
    gt->w0 = 0xB1000206;
    gt->w1 = 0x604;
}
