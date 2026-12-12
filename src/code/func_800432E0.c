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
extern void gameplay_record_dispatch(s32 *input, s32 *output);

void func_800432E0(ProjectVertex *input, ProjectVertex *output, u16 count)
{
    s32 point[3];
    u16 i;

    for (i = 0; i < count; i++) {
        ProjectVertex *dst;
        s32 scale;

        gameplay_record_dispatch(&input[i].x, point);
        dst = (ProjectVertex *)((i << 4) + (u32)output);
        scale = fixed_ratio_scale((s32)(D_8008B654->unk4 * 65536.0), point[2]);
        dst->x = FIXMUL(scale, point[0]) >> 16;
        dst->y = FIXMUL(scale, point[1]) >> 16;
        dst->x += 160;
        dst->y += 120;
    }
}
