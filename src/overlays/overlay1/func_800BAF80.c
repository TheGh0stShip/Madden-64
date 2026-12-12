#include "types.h"
#include "../../../include/fixmul.h"
/* original-inline-asm: FIXMUL expands to inline asm in fixmul.h. */

#define ABS(x) ((x) < 0 ? -(x) : (x))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

typedef struct {
    u8 unk_00[0x8];
    s32 unk_08;
    s32 unk_0C;
} Obj;

typedef struct {
    u8 unk_00[0x1C];
    s32 x;
    s32 y;
} Cam;

void func_80016FF4(s32);
void func_80030EF4(s16, s8 *, s8 *);
void func_800B5E80(u32, s8, s8, u8);
void indexed_resource_release(Obj *, s32);
void resource_quad_release(Obj *);
extern void (*D_80071904[])(void);
extern s32 D_8007A24C;
extern Cam *D_8008794C;
extern s16 D_80087B5C;
#include "frame_delta.h"
extern s16 D_8008A644;
extern u16 D_8008A648;
extern u16 D_8008A664[];
extern s32 D_8008A678[];
extern s16 D_8008AF80;
extern s16 D_8008AFD2;

u16 func_800B685C(Obj *arg0, u16 arg1, u32 flags, s32 press, s32 held) {
    s32 v[4];
    s8 stick[2];
    u16 active;
    u8 zoom;
    s32 dist;

    active = (D_8008A664[0] & 0x20) ? arg1 : 0;
    func_80030EF4(D_80087B5C, &stick[0], &stick[1]);
    stick[0] -= 16;
    stick[1] -= 16;
    if (!(D_8008A664[0] & 0x20) || active != 1) {
        if (!(flags & 0x2000)) {
            if (stick[0] != 0) {
                stick[0] = D_8008A5B4 * stick[0];
                D_8008A648 = (D_8008A648 + stick[0]) & 0xFFF;
            }
            if (stick[1] != 0) {
                stick[1] = D_8008A5B4 * stick[1];
                D_8008A644 = (D_8008A644 - stick[1]) & 0xFFF;
                D_8008A644 = MAX(D_8008A644, 0x400);
                D_8008A644 = MIN(D_8008A644, 0x800);
            }
            zoom = 0;
        } else {
            zoom = 1;
        }
        if (D_8008AF80 != 2) {
            if (zoom) {
                indexed_resource_release(arg0, 3);
                func_80016FF4(arg0->unk_08);
            } else {
                indexed_resource_release(arg0, 2);
                func_80016FF4(arg0->unk_0C);
            }
        } else {
            resource_quad_release(arg0);
        }
        if (flags & 0x4000) {
            D_8007A24C = D_8008A678[0] - 0x200000;
        } else if (flags & 0x8000) {
            D_8007A24C = D_8008A678[0] + 0x200000;
        }
        dist = 0x3200000;
        v[0] = ABS(D_8008794C->x) - 0xA00000;
        v[1] = ABS(D_8008794C->y) - 0x1E00000;
        v[0] = MAX(v[0], 0);
        v[0] = MIN(v[0], 0x1000000);
        v[1] = MAX(v[1], 0);
        v[1] = MIN(v[1], 0x1000000);
        dist -= FIXMUL8(v[0], 0x18000);
        dist -= FIXMUL8(v[1], 0x20000);
        dist = MAX(dist, 0x1200000);
        dist = MIN(dist, 0x3200000);
        D_8008A678[0] = D_8007A24C;
        D_8008A678[0] = MAX(D_8008A678[0], 0x300000);
        D_8008A678[0] = MIN(D_8008A678[0], dist);
        if (press & 1) {
            D_8008AF80 = 3;
            D_8008AFD2 = 0;
        } else if (held & 1) {
            D_8008AF80 = 1;
        }
        if (press & 2) {
            D_8008AF80 = 4;
            D_8008AFD2 = 0;
        } else if (held & 2) {
            D_8008AF80 = 1;
        }
        if (press & 4) {
            resource_quad_release(arg0);
            D_8008AF80 = 2;
            D_8008AFD2 = 0;
        }
        if (press & 8) {
            if (D_8008AF80 == 1) {
                D_8008AF80 = 5;
            } else {
                D_8008AF80 = 1;
            }
        } else if (held & 8) {
            D_8008AF80 = 1;
        }
        if (active == 0) {
            D_80071904[D_8008AF80]();
        }
        func_800B5E80(flags, stick[0], stick[1], zoom);
    }
    return active;
}
