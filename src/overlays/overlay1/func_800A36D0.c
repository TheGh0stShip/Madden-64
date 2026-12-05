#include "types.h"

typedef struct Body {
    u8 pad0[0x1C];
    s32 x;
    s32 y;
    u8 pad24[0x2C - 0x24];
    s32 vx;
    s32 vy;
} Body;

typedef struct Node {
    struct Node* next;
    u8 pad4[0x24 - 0x4];
    Body* body;
} Node;

typedef struct Sectors {
    u16 total;
    u16 weight[8];
} Sectors;

extern Sectors D_80085110;
extern Node* D_800855F8;

s32 func_800B92FC(s32* vec);

int abs(int x);

void func_8009EFAC(Node* self) {
    u32 i;
    Node* node;
    Body* me;
    u16* weight;
    s32 dy, dx, adx, ady, dist, t, u;
    s32 vec[3];

    for (i = 0; i < 8; i++) {
        D_80085110.weight[i] = 0;
    }
    node = D_800855F8;
    D_80085110.total = 0;
    me = self->body;
    weight = D_80085110.weight;
    for (; node != 0; node = node->next) {
        dx = (node->body->x - me->x) >> 16;
        adx = abs(dx);
        dy = (node->body->y - me->y) >> 16;
        ady = abs(dy);
        if (ady < adx) {
            adx += ady >> 1;
        } else {
            adx = ady + (adx >> 1);
        }
        t = ((node->body->vx - me->vx) >> 16) * adx >> 16;
        dx += t;
        dx += t;
        u = ((node->body->vy - me->vy) >> 16) * adx >> 16;
        dy += u;
        dy += u;
        adx = dx;
        ady = dy;
        if (dx < 0) {
            adx = -dx;
        }
        if (dy < 0) {
            ady = -dy;
        }
        if (ady < adx) {
            dist = adx + (ady >> 1);
        } else {
            dist = ady + (adx >> 1);
        }
        dist >>= 4;
        dist -= 10;
        if (dist < 0) {
            vec[0] = dx << 16;
            vec[1] = dy << 16;
            i = (s16)func_800B92FC(vec);
            weight[i] += dist;
            dist += 2;
            if (dist < 0) {
                weight[(i + 1) & 7] += dist;
                weight[(i - 1) & 7] += dist;
                dist += 2;
                if (dist < 0) {
                    weight[(i + 2) & 7] += dist;
                    weight[(i - 2) & 7] += dist;
                }
            }
        }
    }
}
