#include "types.h"

extern s16 D_80084F6C;
extern u8 D_80085860[];

void overlay5_runtime_system_initialize(void);
void *func_8004B998(void *record);
void overlay5_runtime_result_translate(void *record);
void func_800E2480(void);

void overlay5_runtime_selected_record_load(void) {
    void *record;

    overlay5_runtime_system_initialize();
    record = func_8004B998(D_80085860 + D_80084F6C * 0x68);
    overlay5_runtime_result_translate(record);
    func_800E2480();
}
