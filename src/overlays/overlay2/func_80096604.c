#include "overlay2_settings_record.h"

extern s32 D_80001A70;
Overlay2SettingsRecord *func_80032E00(s32, s32);
void func_80032F3C(s32, Overlay2SettingsRecord *);
void func_800E2068(s32 *, Overlay2SettingsRecord *, s32);

void func_80096604(void) {
    Overlay2SettingsRecord *buf = func_80032E00(0, 0x28);

    func_800E2068(&D_80001A70, buf, 0);
    D_80087960 = *buf;
    func_80032F3C(0, buf);
}
