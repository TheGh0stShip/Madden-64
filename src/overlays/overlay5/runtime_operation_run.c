#include "types.h"

void overlay5_runtime_system_initialize(void);
s16 overlay5_runtime_selected_record_process(void);
void func_800E2480(void);

s32 overlay5_runtime_operation_run(void) {
    s32 result;

    overlay5_runtime_system_initialize();
    result = (s16)overlay5_runtime_selected_record_process();
    func_800E2480();
    return result;
}
