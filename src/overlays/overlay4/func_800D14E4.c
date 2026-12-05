#include "types.h"

typedef struct Body {
    u8 pad[0x1C];
    s32 x;
    s32 y;
    u8 pad24[0x8];
    s32 off;
} Body;

typedef struct Obj {
    u8 pad[0x24];
    Body *body;
} Obj;

extern s16 D_800886E0;
extern Obj *D_80085040[][22];

s16 func_800D14E4(s32 *pos, s16 skip) {
    s32 score = 0;
    s16 i;
    s32 dx, dy, ax, ay, bx, by, dist;

    for (i = 0; i < 11; i++) {
        dx = D_80085040[D_800886E0][i]->body->x - pos[0];
        dy = D_80085040[D_800886E0][i]->body->y - pos[1];
        ax = dx;
        if (dx < 0) ax = -dx;
        ay = dy;
        if (dy < 0) ay = -dy;
        if (ax < ay) {
            dist = ay + ax / 2;
        } else {
            dist = ax + ay / 2;
        }
        if (dist <= 0x9FFFFF) {
            dist >>= 20;
            score += dist - 10;
        }
    }
    for (i = 1; i < 6; i++) {
        if (i == skip) continue;
        dx = D_80085040[D_800886E0][i]->body->x - pos[0] + (D_80085040[D_800886E0][i]->body->off << 5);
        dy = D_80085040[D_800886E0][i]->body->y - pos[1] + (D_80085040[D_800886E0][i]->body->off << 5);
        bx = dx < 0 ? -dx : dx;
        by = dy < 0 ? -dy : dy;
        if (bx < by) {
            dist = by + bx / 2;
        } else {
            dist = bx + by / 2;
        }
        if (dist <= 0x9FFFFF) {
            dist >>= 20;
            score += dist - 20;
        }
    }
    return score;
}
