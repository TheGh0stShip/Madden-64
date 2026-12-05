#include "types.h"

typedef struct {
    u8 pad0[0x1C];
    s32 x;
    s32 z;
} Pos;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad6;
    u8 pad8[4];
    u8 r, g, b, a;
} Vert;

typedef struct {
    Pos *from;
    Pos *to;
    s16 (*grid)[4];
    void *unkC;
    Vert *verts;
    Vert *verts2;
} Mesh;

typedef struct {
    u8 pad0[8];
    Mesh *mesh;
    u8 padC[8];
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
} Owner;

void *func_80032E00(s32, s32);
void func_8002E17C(void *, void *, u32);

/* Builds a 16-entry grid between two positions and the matching vertex strip (two vertices per entry). */
void func_8009EE8C(Owner *self, Pos **pair) {
    Mesh *m;
    s32 stepx, stepz;
    u32 i;
    Vert *v0, *v1;
    u8 *buf;

    m = self->mesh;
    m->from = pair[0];
    m->to = pair[1];
    stepx = (s32)((f32)(m->to->x - m->from->x) * 7.32421875e-05);
    stepz = (s32)((f32)(m->to->z - m->from->z) * 7.32421875e-05);
    m->grid = func_80032E00(0, 0x100);
    m->unkC = (u8 *)m->grid + 0x80;
    for (i = 0; i < 16; i++) {
        m->grid[i][0] = (s16)((f32)-m->from->x * 7.32421875e-05 + i * stepx / 15);
        m->grid[i][1] = (s16)((f32)-m->from->z * 7.32421875e-05 + i * stepz / 15);
    }
    buf = func_80032E00(0, 0x400);
    m->verts = (Vert *)buf;
    m->verts2 = (Vert *)(buf + 0x200);
    for (i = 0; i < 16; i++) {
        v0 = &((Vert *)buf)[i * 2];
        v1 = (Vert *)((i * 2 + 1) * 0x10 + (u32)buf);
        v0->a = 0xFF;
        v0->b = 0x80;
        v0->g = 0x80;
        v0->r = 0x80;
        v1->a = 0xFF;
        v1->b = 0x80;
        v1->g = 0x80;
        v1->r = 0x80;
        v0->pad6 = 0;
        v1->pad6 = 0;
        v0->z = 0;
        v1->z = -11;
        v1->x = v0->x = m->grid[i][0];
        v1->y = v0->y = m->grid[i][1];
    }
    func_8002E17C(m->verts2, m->verts, 0x200);
    self->unk14 = 1;
    self->unk18 = 0;
    self->unk24 = 0;
    self->unk20 = 0;
    self->unk1C = 0;
}
