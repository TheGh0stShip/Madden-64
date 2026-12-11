#include "types.h"
#include "fixmul.h"

#include "frame_delta.h"
extern u16 func_80030B54(s16 pad);
extern void func_8000C990(void *obj, s16 *rot);
extern void func_8000C9C8(void *obj, s32 *pos);
extern void func_8000C9AC(void *obj, s16 *rot);
extern void func_8000CA20(void *obj, s32 *pos);
extern s32 func_8002E828();
extern s32 func_8002E848();
extern void func_8008D1EC(void);

void func_80095CF0(void *obj, s16 pad)
{
    s32 move[3];
    s32 delta[3];
    s16 rot[3];
    s32 pos[3];
    u16 buttons;
    s32 dt;
    s32 step;

    dt = D_8008A5B4;
    buttons = func_80030B54(pad);
    step = dt * 8;
    if (buttons & 0xFF3F) {
        move[0] = 0;
        move[1] = 0;
        func_8000C990(obj, rot);
        func_8000C9C8(obj, pos);
        if (buttons & 0x8) {
            rot[0] -= step;
        }
        if (buttons & 0x4) {
            rot[0] += step;
        }
        if (buttons & 0x2) {
            rot[2] -= step;
        }
        if (buttons & 0x1) {
            rot[2] += step;
        }
        if (buttons & 0x10) {
            rot[1] += step;
        }
        if (buttons & 0x20) {
            rot[1] -= step;
        }
        if (buttons & 0x100) {
            move[0] = step << 16;
        }
        if (buttons & 0x200) {
            move[0] = -step << 16;
        }
        if (buttons & 0x800) {
            move[1] = step << 16;
        }
        if (buttons & 0x400) {
            move[1] = -step << 16;
        }
        if (buttons & 0x4000) {
            pos[2] += step << 16;
        }
        if (buttons & 0x8000) {
            pos[2] -= step << 16;
        }
        delta[0] = FIXMUL8(func_8002E828(-rot[2]), move[0]);
        delta[1] = FIXMUL8(func_8002E848(-rot[2]), move[0]);
        delta[0] += FIXMUL8(func_8002E828(-rot[2] + 0x400), move[1]);
        delta[1] += FIXMUL8(func_8002E848(-rot[2] + 0x400), move[1]);
        pos[0] += delta[0];
        pos[1] += delta[1];
        pos[2] = (pos[2] >= 0x140000) ? pos[2] : 0x140000;
        func_8000C9AC(obj, rot);
        func_8000CA20(obj, pos);
        if (buttons & 0x1000) {
            func_8008D1EC();
        }
    }
}
