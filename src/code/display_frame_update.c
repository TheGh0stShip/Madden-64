#include "types.h"
#include "../../include/fixmul.h"
/* original-inline-asm: FIXMUL expands to inline asm in fixmul.h. */

typedef struct TransformSource {
    u8 pad0[0x12];
    s16 angle;
    u8 pad14[0x28];
    s32 distance;
} TransformSource;

typedef struct TransformObject {
    u8 pad0[8];
    TransformSource *source;
    u8 padC[0xC];
    u32 position;
    u8 pad1C[1];
} TransformObject;

typedef struct TransformWords {
    u32 word0;
    u32 word1;
    u32 word2;
    u32 word3;
} TransformWords;

typedef struct DisplayCommand {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
} DisplayCommand;

extern TransformWords D_8000300C;
#include "frame_delta.h"
extern u32 stream_position_resolve(void *stream, u32 **result, u32 *secondary, u32 position, u16 step);
extern void display_command_finalize(DisplayCommand *command, u32 *x, u32 y, u8 mode, u8 flags);
extern void func_8002CAD0(void);
extern void matrix_stack_transform_vector(void *value);
extern void gameplay_record_update_primary(s32 value);
extern void gameplay_record_update_secondary(s32 value);
extern void gameplay_record_update_tertiary(s32 value);
extern void matrix_stack_scale_fixed(s32 x, s32 y, s32 z);
extern void gameplay_record_dispatch(TransformWords *words, void *output);
extern void func_8002CD28(void);

s32 display_frame_update(TransformObject *object, u32 mode, s32 *output, s16 *result, u16 alternate)
{
    DisplayCommand command;
    TransformWords local;
    u32 *x;
    u32 y;
    TransformSource *source;
    s32 angle;
    u32 flags;
    s32 scale;

    local = D_8000300C;
    source = object->source;
    angle = source->angle;
    angle = -angle;
    if (alternate == 0) {
        angle += 0x800;
    }
    flags = (u8)stream_position_resolve(source, &x, &y, object->position, D_8008A5B4);
    func_8002CAD0();
    gameplay_record_update_primary(0x400);
    gameplay_record_update_secondary(angle);
    gameplay_record_update_tertiary(0);
    scale = FIXMUL(source->distance, 0x3555);
    matrix_stack_scale_fixed(scale, scale, scale);
    display_command_finalize(&command, x, y, mode, flags);
    if (mode < *x) {
        matrix_stack_transform_vector(&command);
        gameplay_record_dispatch(&local, output);
        result[0] = command.unkC;
        result[1] = command.unk10;
        result[2] = command.unk14;
        func_8002CD28();
        return 1;
    }
    output[0] = output[1] = output[2] = 0;
    result[0] = result[1] = result[2] = 0;
    return 0;
}
