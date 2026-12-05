#include "overlay2_settings_record.h"

s32 func_800325C0(s8, s8, s8, s8);              /* extern */
s32 func_8003CB2C(u8);                          /* extern */
s32 func_8003FD70(u8, u8);                      /* extern */
s32 func_8003FD84(u8);                      /* extern */
s32 func_800B3558(s32, u8, s32, s32); /* extern */
s32 func_800B3700(s32, u8, s32, s32); /* extern */
extern s16 D_80073D68;
extern s16 D_80073D6A;
extern u16 D_80087962;
extern u16 D_80087A60;

void func_8009652C(void) {
    D_80087A60 = D_80087962;
    D_80073D68 = (s16) D_80087960.data[0xB];
    D_80073D6A = (s16) D_80087960.data[0xC];
    if (D_80087960.data[0x7] != 0) {
        func_8003FD70(D_80087960.data[0xC], D_80087960.data[0x7]);
    } else {
        func_8003FD84(D_80087960.data[0xC]);
    }
    func_800B3700(2, D_80087960.data[0xD], 0, 0);
    func_800B3558(2, D_80087960.data[0xE], 0, 0);
    func_8003CB2C(D_80087960.data[0xF]);
    func_800325C0((s8) D_80087960.data[0x10], (s8) D_80087960.data[0x11],
                 (s8) D_80087960.data[0x12], (s8) D_80087960.data[0x13]);
}
