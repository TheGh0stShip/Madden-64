#include "types.h"

extern u16 FLAGS;
void func_800DF72C(void);
void overlay5_runtime_stack_advance(void);

s32 overlay5_resource_flag_clear(void) {
    u16 *flags;

    func_800DF72C();
    flags = &FLAGS;
    *flags &= ~8;
    overlay5_runtime_stack_advance();
    return 25;
}
