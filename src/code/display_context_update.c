#include "types.h"
#include "../../include/fixmul.h"
/* original-inline-asm: FIXMUL expands to inline asm in fixmul.h. */

typedef struct Camera {
    u8 pad0[0x18];
    u16 x;
    u16 y;
    u16 z;
} Camera;

typedef struct DisplayState {
    u8 pad0[0x24];
    void *level;
    u8 pad28[4];
    u8 bounds[8];
    s32 depth;
    u8 pad38[0x19];
    u8 table;
} DisplayState;

typedef struct DisplayObject {
    u8 pad0[8];
    DisplayState *state;
} DisplayObject;

typedef struct Position {
    s16 x;
    s16 pad2;
    s16 y;
    s16 pad6;
    s16 z;
} Position;

extern s16 D_800748EC[];
extern u32 D_8007496C[][4];
extern s32 D_800749AC;
extern u32 D_8007A568[][4][14];
extern Camera *D_8008B654;
extern void func_80044108(DisplayObject *object, s32 mode, s32 *output, s16 *result, u16 alternate);
extern void gameplay_record_dispatch(s32 *words, void *output);
extern u8 rectangle_overlap_test(void *object, s16 *rectangle);

s32 display_context_update(DisplayObject *object, s32 *pos, u16 *visible, u16 alternate)
{
    s16 delta[4];
    s32 vec[3];
    DisplayState *state;
    u32 dist;
    u32 i;
    u8 table;

    state = object->state;
    func_80044108(object, 1, vec, delta, alternate);
    if (alternate != 0) {
        vec[0] = FIXMUL(vec[0], -0x4CCCC);
        vec[1] = FIXMUL(vec[1], -0x4CCCC);
    } else {
        vec[0] = FIXMUL(vec[0], 0x4CCCC);
        vec[1] = FIXMUL(vec[1], 0x4CCCC);
    }
    vec[2] = FIXMUL(vec[2], 0x4CCCC);
    gameplay_record_dispatch(vec, state->bounds);
    state->level = 0;
    if (state->depth > D_800749AC) {
        *visible = rectangle_overlap_test(state->bounds, D_800748EC);
        delta[0] = (pos[0] >> 16) - D_8008B654->x;
        delta[1] = (pos[1] >> 16) - D_8008B654->y;
        delta[2] = (pos[2] >> 16) - D_8008B654->z;
        dist = delta[0] * delta[0];
        dist += delta[1] * delta[1];
        dist += delta[2] * delta[2];
        table = state->table;
        for (i = 0; i < 4; i++) {
            if (D_8007496C[table][i] < dist) {
                state->level = D_8007A568[table][i];
                break;
            }
        }
    }
    return state->level == 0;
}
