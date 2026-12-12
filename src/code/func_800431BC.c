#include "types.h"
#include "../../include/fixmul.h"
/* original-inline-asm: FIXMUL expands to inline asm in fixmul.h. */

typedef struct ProjectVertex {
    s32 x;
    s32 y;
    s32 z;
    s32 pad0C;
} ProjectVertex;

typedef struct ProjectView {
    u8 pad0[4];
    u16 unk4;
} ProjectView;

extern ProjectView *D_8008B654;
extern s32 fixed_ratio_scale(s32 value, s32 ratio);

void func_800431BC(ProjectVertex *input, ProjectVertex *output, u16 count)
{
    u16 i;

    for (i = 0; i < count; i++) {
        ProjectVertex *src = (ProjectVertex *)((i << 4) + (u32)input);
        ProjectVertex *dst = (ProjectVertex *)((i << 4) + (u32)output);
        s32 scale = fixed_ratio_scale((s32)(D_8008B654->unk4 * 65536.0), src->z);

        dst->x = FIXMUL(scale, src->x) >> 16;
        dst->y = FIXMUL(scale, src->y) >> 16;
        dst->x += 160;
        dst->y += 120;
    }
}
