#include "types.h"
#include "fixmul.h"
/* original-inline-asm: FIXMUL expands to inline asm in fixmul.h. */

typedef struct {
    u32 w0;
    u32 w1;
} Gfx;

struct UnkObj;

#define GFX(a, b) { Gfx *_g = D_80084F5C++; _g->w0 = (a); _g->w1 = (b); }

typedef struct UnkSprite {
    char pad0[0x12];
    s16 angle;
    char pad14[0x1C - 0x14];
    u16 *frames;
    char pad20[0x24 - 0x20];
    s16 offX;
    s16 offY;
    char pad28[0x48 - 0x28];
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
    char pad68[2];
    s16 scrX;
    s16 scrY;
    char pad6E[2];
    struct UnkObj *link;
    char pad74[0x78 - 0x74];
    s16 scaleX;
    s16 scaleY;
} UnkSprite;

typedef struct UnkObj {
    char pad0[8];
    struct UnkSprite *sprite;
    char pad0C[0x18 - 0x0C];
    s32 frame;
    s32 x;
    s32 y;
    s32 z;
} UnkObj;

typedef struct {
    char pad0[4];
    u16 unk4;
    char pad6[0x14 - 0x6];
    u16 angle;
    char pad16[0x206 - 0x16];
    u16 flags;
} UnkState;

extern UnkState *D_8008B654;
extern Gfx *D_80084F5C;
extern s32 D_80078450;
extern s32 D_80078454;

extern void func_800954E0(UnkObj *);
extern s32 func_800956B0(f32 *, f32 *);
extern s32 func_8002E7A0(s32, s32);
extern void func_80009E14(s32);
extern void func_8000A3C0(s32);
extern void func_8000A404(s32);
extern void func_8000A5D4(s32, s32);
extern void func_8000A984(s32);
extern void func_8000A874(s32);
extern void func_8000A8FC(s32);
extern void func_8000A8B8(s32);
extern void func_80009310(s32, s32);
extern void func_800093F4(s32);
extern void func_8000979C(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_800094D0(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_8000A940(s32);
extern void func_8000A63C(s32, s32);
extern void func_80009E58(s32);

void func_80099FD8(UnkObj *obj) {
    UnkSprite *spr = obj->sprite;
    u32 dir;
    s32 pos[3];
    s32 px, py;
    s32 scr[4];
    f32 out[4];
    f32 in[3];
    s32 flip;
    s32 offX, offY;
    s32 a, k, sx, sy, mw, mh;
    s32 x0, y0, x1, y1;
    s32 s, t;
    s32 frame;

    if (spr->link != 0) {
        spr->angle = spr->link->sprite->angle;
        obj->frame = spr->link->frame;
    }
    dir = D_8008B654->angle - spr->angle;
    dir += 0x100;
    dir >>= 9;
    dir = -dir;
    if (D_8008B654->flags & 0x100) {
        px = -FIXMUL(obj->x, 0x4CCCC);
        py = -FIXMUL(obj->y, 0x4CCCC);
        dir -= 4;
    } else {
        px = FIXMUL(obj->x, 0x4CCCC);
        py = FIXMUL(obj->y, 0x4CCCC);
    }
    pos[0] = px;
    pos[1] = py;
    dir &= 7;
    frame = spr->frames[obj->frame * 8 + dir];
    pos[2] = FIXMUL(obj->z, 0x4CCCC);
    if ((frame & ~0xC000) != (spr->curFrame & ~0xC000)) {
        spr->curFrame = frame;
        spr->bank ^= 1;
        spr->tex = spr->texBank[spr->bank];
        func_800954E0(obj);
    }
    flip = 0;
    if (spr->curFrame & 0x4000) {
        flip = 1;
        offX = -(spr->width + spr->offX) << 16;
    } else {
        offX = spr->offX << 16;
    }
    offY = spr->offY << 16;
    in[0] = -((f32)pos[0] * 1.52587890625e-05);
    in[1] = -((f32)pos[1] * 1.52587890625e-05);
    in[2] = -((f32)pos[2] * 1.52587890625e-05);
    scr[3] = func_800956B0(out, in);
    scr[0] = out[0];
    scr[1] = out[1];
    scr[2] = a = out[2];
    if (a > 200 && scr[3] == 0) {
        a &= 0xFFFF;
        a <<= 9;
        a |= 1;
        a = func_8002E7A0(0x88000, a);
        k = FIXMUL(a, D_8008B654->unk4 * 218);
        sx = k * spr->scaleX;
        sy = k * spr->scaleY;
        sx >>= 8;
        mw = spr->width * sx;
        x0 = ((scr[0] << 16) + FIXMUL(offX, sx)) >> 16;
        sy >>= 8;
        y0 = ((scr[1] << 16) + FIXMUL(offY, sy)) >> 16;
        spr->scrX = x0;
        spr->scrY = y0;
        mh = spr->height * sy;
        x1 = mw >> 16;
        y1 = mh >> 16;
        x1 += x0;
        y1 += y0;
        if ((x1 >= 0) & (y1 >= 0)) {
            if ((x0 < 320) & (y0 < 240)) {
                sx = func_8002E7A0(0x10000, sx);
                sy = func_8002E7A0(0x10000, sy);
                s = 0;
                t = 0;
                if (x0 < 0) {
                    s = -x0;
                    s *= sx;
                    x0 = 0;
                    s >>= 11;
                }
                x0 <<= 2;
                if (y0 < 0) {
                    t = -y0;
                    t *= sy;
                    y0 = 0;
                    t >>= 11;
                }
                y0 <<= 2;
                x1 <<= 2;
                y1 <<= 2;
                sx >>= 6;
                sy >>= 6;
                if (flip) {
                    sx = -sx;
                    s = (spr->width << 5) - s;
                }
                GFX(0xE7000000, 0);
                func_8000A3C0(0);
                func_80009E14(0x800000);
                func_8000A404(4);
                func_8000A63C(0x443078, 0x443078);
                func_8000A5D4((u16)(u32)out[3], 0);
                GFX(0xFCFFFFFF, 0xFFFCF279);
                func_8000A984(0);
                func_8000A8B8(0x2000);
                func_8000A874(0);
                func_8000A8FC(0);
                func_80009E58(1);
                func_8000A940(0x8000);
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
                GFX(0xE4000000 | ((x1 & 0xFFF) << 12) | (y1 & 0xFFF), ((x0 & 0xFFF) << 12) | (y0 & 0xFFF));
                GFX(0xB4000000, (s << 16) | (t & 0xFFFF));
                GFX(0xB3000000, (sx << 16) | (sy & 0xFFFF));
            }
        }
    }
}
