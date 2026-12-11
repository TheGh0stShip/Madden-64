#include "types.h"

typedef struct VertexInput {
    s16 value;
    u8 pad02[14];
} VertexInput;

typedef struct Vertex {
    s16 ob[3];
    u16 flag;
    s16 tc[2];
    u8 cn[4];
} Vertex;

typedef struct GfxWords {
    u32 w0;
    u32 w1;
} GfxWords;

extern u8 D_8007AB28;
extern GfxWords *D_8007AB24;
extern u32 D_80074A88;
extern Vertex *D_8007AB18;

u8 display_vertex_batch_append(VertexInput *vertices)
{
    u16 i;
    u8 previous;
    Vertex *vtx;

    if (D_8007AB28 == 32) {
        GfxWords *cmd = D_8007AB24++;
        D_8007AB28 = 0;
        cmd->w0 = D_80074A88;
        cmd->w1 = (u32)D_8007AB18;
    }
    previous = D_8007AB28;
    for (i = 0; i < 8; i++) {
        s32 x, y, z;

        vtx = D_8007AB18++;
        x = vertices[i].value;
        vtx->ob[0] = x;
        y = vertices[i].value;
        vtx->ob[1] = y;
        z = vertices[i].value;
        vtx->ob[2] = z;
        vtx->flag = 0;
    }
    D_8007AB28 += 8;
    return previous;
}
