#include "types.h"
#include "../../../include/fixmul.h"
/* original-inline-asm: FIXMUL expands to inline asm in fixmul.h. */

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec2i;

typedef struct {
    u8 pad0[0x1C];
    s32 x;
    s32 y;
    u8 pad24[0x8];
    s32 vx;
    s32 vy;
} Body;

typedef struct {
    u8 pad0[0x21];
    u8 unk_21;
    u8 pad22[0x2];
    Body *body;
    u8 pad28[0xE];
    s16 unk_36;
} Player;

typedef struct {
    u8 pad0[0x1C];
    s32 x;
    s32 y;
    u8 pad24[0x8];
    s32 dx;
    s32 dy;
} Cam;

void indexed_object_activate(Player *, u16);
extern s32 D_80080C10;
extern u8 D_80080C22;
extern Player *D_80085040[][22];
extern Cam *D_80086178;
extern s32 D_80087A70;
extern s32 D_80087A74;
extern u16 D_800886E0;
extern Player *D_80088714;
extern Player *D_8008A058;
extern u16 D_8008A5B2;
extern u16 D_8008B672;

void func_800C1F78(u16 arg0, u16 team, s32 arg2) {
    Vec2i pos;
    Player *bestObj;
    Player *p;
    s16 i;
    u32 best;
    s32 dx;
    s32 dy;
    u32 dist;
    s32 sx;
    s32 sy;

    if (D_8008A058 == 0) {
        sx = D_80087A70;
        if (sx != 0x7FFFFFFF) {
            sy = D_80087A74;
            pos.x = sx;
            pos.y = sy;
            if (D_8008A5B2 == 3) {
                if (D_80080C10 & 0x40000) {
                    pos.x = D_80086178->x + D_80086178->dx;
                    pos.y = D_80086178->y + D_80086178->dy;
                } else if (team == D_800886E0) {
                    if (D_80080C22 == 1) {
                        if (D_80088714 != 0) {
                            pos.x = D_80088714->body->x;
                            pos.y = D_80088714->body->y;
                        } else {
                            pos.x = sx;
                            pos.y = sy;
                        }
                        D_80080C22 = 0;
                    } else {
                        pos.x = sx;
                        pos.y = sy;
                    }
                } else if (D_80088714 != 0 && !(D_80088714->unk_21 & 0xC0)) {
                    indexed_object_activate(D_80088714, arg0);
                    return;
                }
            }
        } else {
            pos.x = D_80086178->x + D_80086178->dx;
            pos.y = D_80086178->y + D_80086178->dy;
        }
    } else {
        pos.x = D_8008A058->body->x + (D_8008A058->body->vx << 5) / 3;
        pos.y = D_8008A058->body->y + (D_8008A058->body->vy << 5) / 3;
    }
    best = -1;
    bestObj = 0;
    pos.y += arg2;
    for (i = 0; i < D_8008B672 >> 1; i++) {
        p = D_80085040[team][i];
        if ((p->unk_21 & 0xC0) != 0x40 && p->unk_36 != 0) {
            dx = (p->body->x - pos.x) >> 4;
            dist = FIXMUL8(dx, dx);
            dy = (p->body->y - pos.y) >> 4;
            dist += FIXMUL8(dy, dy);
            if (dist < best) {
                best = dist;
                bestObj = p;
            }
        }
    }
    if (bestObj != 0) {
        indexed_object_activate(bestObj, arg0);
    }
}
