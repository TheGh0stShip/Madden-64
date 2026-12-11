#include "types.h"

typedef struct {
    void *unk_0;
    s16 unk_4;
    s16 unk_6;
    u8 *unk_8;
} Sub;

extern u8 *D_800869C8;
extern void *D_8007A16C;
extern Sub *D_8007A170;
extern void *D_8006B7F8[];
extern void *D_8007A0BC[];

void func_8000DBA4(void *node, void *context);

void func_800A9330(u16 arg0, u16 arg1) {
    u16 sel = arg1;
    u8 *p;

    if (arg1 != 0) {
        sel = 1;
    }
    p = D_800869C8;
    p += (u16)(arg0 ^ 1) << 6;
    p += sel << 5;
    D_8007A170->unk_4 = 0;
    D_8007A170->unk_6 = 0x10;
    D_8007A170->unk_0 = D_8006B7F8[arg0 * 9];
    D_8007A170->unk_8 = p;
    func_8000DBA4(D_8007A16C, 0);
    p = D_800869C8 + 0x80;
    p += arg0 * 0x180;
    D_8007A170->unk_6 = 0x40;
    D_8007A170->unk_0 = D_8007A0BC[arg0];
    p += arg1 * 0x80;
    D_8007A170->unk_8 = p;
    func_8000DBA4(D_8007A16C, 0);
    p = D_800869C8;
    p += 0x380;
    p += (u16)(arg0 ^ 1) << 6;
    p += sel << 5;
    D_8007A170->unk_4 = 0;
    D_8007A170->unk_6 = 0x10;
    D_8007A170->unk_0 = D_8006B7F8[arg0 * 9 + 3];
    D_8007A170->unk_8 = p;
    func_8000DBA4(D_8007A16C, 0);
}
