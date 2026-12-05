#include "types.h"

/*
 * System start-up: creates the PI and VI managers, picks the video mode table entry from the
 * four mode flags of the config, carves the three frame buffers (and the depth buffer) out of
 * the arena, starts the controller, input and event threads and records the DP counters.
 */

typedef struct {
    s8 mode_a;
    s8 mode_b;
    s8 mode_d;
    s8 mode_c;
    void (*frame_callback)(void);
} SystemConfig;

extern u8 D_80072338[];
extern u32 D_80072348[];
extern u8 D_80074FD0[];
extern u8 D_800884B0[];
extern void *D_8008B37C;
extern u32 D_80089C40;
extern u32 D_80089C44;
extern u32 D_80089C48;
extern u32 D_8008A068;
extern u32 D_8008A06C;
extern u32 D_8008A070;
extern s16 D_80088634;
extern s16 D_80088704;
extern void *D_800886F0;
extern s32 D_80000300;
extern s32 D_80072320;
extern s32 D_80072324;
extern volatile s32 D_80088620;
extern void (*D_80086184)(void);
extern s8 D_80086C65;
extern s32 D_80087998;
extern u8 D_8008B268[];
extern u8 D_8008B678[];
extern u8 D_800855E0[];
extern u8 D_80085C50[];
extern u8 D_8008B288[];
extern u8 D_800895AC[];
extern u8 D_80085180[];
extern u8 D_80089368[];
extern u8 D_80086C90[];
extern u8 D_80085600[];
extern u8 D_800854A0[];
extern u8 D_80080A80[];
extern u8 D_80084F88[];
extern u8 D_8008A228[];
extern u8 D_80089C18[];
extern u8 D_80089278[];
extern u8 D_80087A9C[];
extern u8 D_8008A078[];
extern u8 D_80089818[];

extern void func_8004C048(s32, void *, void *, s32);
extern void func_80045B68(void *, void *, s32);
extern void func_8004E238(s32);
extern void func_8004EB78(void *);
extern void func_8004EBE8(s32);
extern void func_80031A78(void);
extern void func_8002E17C(void *, void *, s32);
extern void *func_800337CC(s16, u32, u32);
extern void func_80032A4C(void *, s32);
extern void func_8004F4B8(void *, void *, void *);
extern void func_80032ABC(void);
extern void func_80045B98(void *, s32, void (*)(void *), void *, void *, s32);
extern void func_8004DE18(void *);
extern void func_8004EB08(void *, s32, s32);
extern void func_8004D098(s32, void *, s32);
extern void func_800325C0(s32, s32, s32, s32);
extern void func_8000DD90(s32);
extern void func_80045DE8(u32 *);
extern void resource_pool_reset_wait(void *);
extern void runtime_input_process(void *);
extern void func_80032498(void *);

void func_80030258(SystemConfig *cfg) {
    u32 counters[4];
    s8 pad;
    s32 sel;
    s32 mode;
    u32 *size;
    u32 base;

    func_8004C048(0x96, D_8008B268, D_8008B678, 0x32);
    func_80045B68(D_800855E0, D_80085C50, 0x32);
    sel = cfg->mode_a << 3;
    sel |= cfg->mode_b << 2;
    sel |= cfg->mode_c << 1;
    sel |= cfg->mode_d;
    func_8004E238(0xFE);
    switch (D_80000300) {
    case 0:
        mode = 0xE;
        break;
    case 2:
        mode = 0x1C;
        break;
    default:
        mode = 0;
        break;
    }
    D_8008B37C = D_80074FD0 + (D_80072338[sel] + mode) * 0x50;
    func_8004EB78(D_8008B37C);
    func_8004EBE8(0xA);
    func_80031A78();
    func_8002E17C(D_800884B0, D_8008B37C, 0x50);
    size = &D_80072348[sel];
    base = (u32)func_800337CC(0, *size, 0x100000);
    D_80089C40 = base;
    D_8008A068 = base;
    base += *size / 3;
    D_80089C44 = base;
    D_8008A06C = base;
    base += *size / 3;
    D_80088634 = 0x140;
    D_80088704 = 0xF0;
    D_80089C48 = base;
    D_8008A070 = base;
    mode = 0x25800;
    if (sel & 8) {
        mode = 0x96000;
        D_80088634 = 0x280;
        D_80088704 = 0x1E0;
    }
    D_800886F0 = func_800337CC(0, mode, 0x100000);
    pad = 0;
    func_80045B68(D_8008B288, D_800895AC, 1);
    func_80032A4C(D_8008B288, 1);
    func_8004F4B8(D_8008B288, &pad, D_80085180);
    func_80045B68(D_80089368, D_80086C90, 4);
    D_80072320 = 3;
    D_80072324 = 1;
    func_80032ABC();
    func_80045B98(D_80085600, 0x46, resource_pool_reset_wait, 0, D_800854A0, 0x13);
    func_8004DE18(D_80085600);
    D_80088620 = 0;
    D_80086184 = cfg->frame_callback;
    func_80045B68(D_80080A80, D_80084F88, 8);
    func_80045B98(D_8008A228, 0x45, runtime_input_process, 0, D_80089C18, 0x14);
    func_8004EB08(D_80080A80, 0, 1);
    func_8004DE18(D_8008A228);
    func_80045B68(D_80089278, D_80087A9C, 1);
    func_8004D098(0xE, D_80089278, 0);
    func_80045B98(D_8008A078, 0x42, func_80032498, 0, D_80089818, 0x12);
    func_8004DE18(D_8008A078);
    func_800325C0(0, 0, -0x10, 0);
    func_8000DD90(0x80);
    func_80045DE8(counters);
    D_80086C65 = 0;
    D_80087998 = counters[0];
}
