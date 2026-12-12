#include "types.h"
#include "../../include/fixmul.h"
/* original-inline-asm: FIXMUL expands to inline asm in fixmul.h. */

typedef struct DisplayContext {
    u8 pad0[0x3C];
    s32 scale;
} DisplayContext;

typedef struct DisplayCommand {
    s32 x;
    s32 y;
    s32 z;
    s32 angleX;
    s32 angleY;
    s32 angleZ;
} DisplayCommand;

typedef struct Mtx {
    u32 m[16];
} Mtx;

extern Mtx *D_8007A560;
extern Mtx *D_8007A9B4;
extern void matrix_stack_duplicate(void);
extern void gameplay_record_update_primary(s32 value);
extern void gameplay_record_update_secondary(s32 value);
extern void gameplay_record_update_tertiary(s32 value);
extern void display_command_finalize(DisplayCommand *command, u32 x, u32 y, u8 mode, u8 flags);
extern void matrix_stack_transform_vector(void *value);
extern void matrix_stack_scale_fixed(s32 x, s32 y, s32 z);
extern void func_8002D350(void);
extern void func_8002D398(void);
extern void func_8002D3E0(void);
extern void matrix_stack_export_fixed(Mtx *output);
extern void func_8002CD28(void);

void display_context_process(DisplayContext *context, DisplayCommand *command, u32 x, u32 y,
                             s32 flags, u16 angle)
{
    Mtx *mtx;

    matrix_stack_duplicate();
    gameplay_record_update_primary(0x400);
    gameplay_record_update_secondary(angle);
    gameplay_record_update_tertiary(0);
    display_command_finalize(command, x, y, 0xE, flags);
    command->x = FIXMUL(context->scale, command->x);
    command->y = FIXMUL(context->scale, command->y);
    command->z = FIXMUL(context->scale, command->z);
    matrix_stack_transform_vector(command);
    matrix_stack_scale_fixed(0x28F, 0x28F, 0x28F);
    gameplay_record_update_tertiary(command->angleZ);
    gameplay_record_update_secondary(command->angleY);
    gameplay_record_update_primary(command->angleX);
    func_8002D350();
    func_8002D398();
    func_8002D3E0();
    mtx = D_8007A560++;
    matrix_stack_export_fixed(mtx);
    D_8007A9B4 = mtx;
    func_8002CD28();
}
