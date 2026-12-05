typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

typedef struct {
    u8 pad0[5];
    u8 unk5;
    u8 pad6[0x14 - 6];
    s32 unk14;
    s32 unk18;
    u8 pad1C[0x28 - 0x1C];
} Rec;

extern void func_8001A998(s32, s32, u32);
extern void func_8001D088(s32, s32, u8 *, s32);
extern void func_8001D1E0(s32, s32, s32, u8);
extern void func_8001D6A8(s32, s32, u8 *, s32, s32);
extern void func_8001DA90(s32, s32, u8 *, u8 *, s32, s32);
extern void func_8001DF98(s32, s32, u8 *, u8 *, s32, s32);
extern void func_8001EC20(s32, s32);
extern void func_80033308(s32, s32, s32, s32);
extern s16 func_800393E0(u8);
extern void func_800A8FDC(u16);

extern s16 D_8006B7AE;
extern s32 D_8006B7E0;
extern s32 D_8006B7F8[];
extern s32 D_8006B804[];
extern s32 D_8006B810[];
extern s32 D_8007A100;
extern u16 *D_8007A120[];
extern u16 D_8007A128[];
extern u16 D_8007A154[];
extern s32 D_80080C8C;
extern s32 D_80084F80;
extern u16 D_800857B2;
extern s32 D_80085BF0[];
extern s32 D_800861C0;
extern u8 *D_800869EC;
extern Rec *D_80088094;
extern s32 D_800886D8[];
extern s32 D_80089290[];
extern s16 D_80089320;
extern u8 **D_8008AF8C;

void func_800A84E0(u32 arg0, u16 arg1) {
    u8 *gfx;
    u16 *list;
    u8 **ptrs;
    u32 i;
    s32 id;
    s32 buf;
    u32 row;

    gfx = D_800869EC;
    list = D_8007A120[arg1];
    ptrs = D_8008AF8C;
    func_80033308(0, D_80085BF0[arg1], 0x1B00, 0);
    func_80033308(0, D_80089290[arg1], 0x480, 0);
    func_80033308(0, D_800886D8[arg1], 0x480, 0);
    func_800A8FDC(arg1);

    for (i = 0; i < 3; i++) {
        id = list[arg0 * 3 + i + 1];
        buf = D_80085BF0[arg1] + i * 0x900;
        switch (D_8007A154[arg1]) {
        case 2:
            if (arg1 != 0) {
                if (D_8006B7AE != 0 && func_800393E0(D_8007A128[arg1]) != 0) {
                    func_8001DF98(D_8006B7F8[arg1 * 9 + i], buf, gfx + D_8007A128[arg1] * 25, ptrs[id], D_80080C8C, D_80084F80);
                } else {
                    func_8001DA90(D_8006B7F8[arg1 * 9 + i], buf, gfx + D_8007A128[arg1] * 25, ptrs[id], D_80080C8C, D_80084F80);
                }
                func_8001D1E0(D_8006B7F8[arg1 * 9 + i], buf, D_80084F80, D_80088094[D_8007A128[arg1]].unk5);
            } else {
                u8 *p = ptrs[id];
                u8 c = *p;

                if (D_80089320 == -1) {
                    if (id == 0x55) {
                        c = 7;
                    }
                    if (id == 0xB7) {
                        c = 6;
                    }
                }
                func_8001DA90(D_8006B7F8[arg1 * 9 + i], buf, gfx + c * 25, p, D_800861C0, D_80084F80);
                func_8001D1E0(D_8006B7F8[arg1 * 9 + i], buf, D_80084F80, D_80088094[*p].unk5);
            }
            break;
        case 1:
            func_8001D6A8(D_8006B7F8[arg1 * 9 + i], buf, gfx + id * 25, D_80084F80, D_80088094[id].unk18);
            break;
        case 0:
            if (arg1 != 0) {
                func_8001D6A8(D_8006B7F8[arg1 * 9 + i], buf, 0, D_80084F80, D_80088094[id].unk14);
                if ((D_800857B2 & 0xC0) == 0x40) {
                    D_8006B7E0 = 0;
                    func_8001EC20(D_8007A100, 6);
                }
            } else {
                func_8001D6A8(D_8006B7F8[i], buf, gfx + id * 25, D_80084F80, D_80088094[id].unk18);
            }
            break;
        }
        func_8001A998(D_80085BF0[arg1], D_8006B7F8[arg1 * 9 + i], i);
    }

    row = arg0 - 1;
    if (arg0 == 0) {
        row = list[0] - 1;
    }
    for (i = 0; i < 3; i++) {
        id = list[row * 3 + i + 1];
        buf = D_80089290[arg1] + i * 0x180;
        switch (D_8007A154[arg1]) {
        case 2:
            if (arg1 != 0) {
                func_8001D088(D_8006B804[arg1 * 9 + i], buf, ptrs[id], D_80084F80);
                func_8001D1E0(D_8006B804[arg1 * 9 + i], buf, D_80084F80, D_80088094[D_8007A128[arg1]].unk5);
            } else {
                u8 *p = ptrs[id];

                func_8001D088(D_8006B804[i], buf, p, D_80084F80);
                func_8001D1E0(D_8006B804[i], buf, D_80084F80, D_80088094[*p].unk5);
            }
            break;
        case 1:
            break;
        case 0:
            break;
        }
        func_8001A998(D_80089290[arg1], D_8006B804[arg1 * 9 + i], i);
    }

    row = 0;
    if (arg0 < (u32)(list[0] - 1)) {
        row = arg0 + 1;
    }
    for (i = 0; i < 3; i++) {
        id = list[row * 3 + i + 1];
        buf = D_800886D8[arg1] + i * 0x180;
        switch (D_8007A154[arg1]) {
        case 2:
            if (arg1 != 0) {
                func_8001D088(D_8006B810[arg1 * 9 + i], buf, ptrs[id], D_80084F80);
                func_8001D1E0(D_8006B810[arg1 * 9 + i], buf, D_80084F80, D_80088094[D_8007A128[arg1]].unk5);
            } else {
                u8 *p = ptrs[id];

                func_8001D088(D_8006B810[i], buf, p, D_80084F80);
                func_8001D1E0(D_8006B810[i], buf, D_80084F80, D_80088094[*p].unk5);
            }
            break;
        case 1:
            break;
        case 0:
            break;
        }
        func_8001A998(D_800886D8[arg1], D_8006B810[arg1 * 9 + i], i);
    }
}
