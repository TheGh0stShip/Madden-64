#include "types.h"
#include "../../../include/fixmul.h"
/* original-inline-asm: FIXMUL expands to inline asm in fixmul.h. */

typedef struct {
    u32 flags;
    u8 pad04[8];
    u16 unk_0C;
    u16 unk_0E;
} Step;

typedef struct {
    u8 unk_00;
    u8 pad01[3];
    Step steps[10];
    u16 unk_A4;
    u16 unk_A6;
    u16 unk_A8;
    u16 padAA;
    void (*unk_AC)(void);
} Script;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} Rot;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
    s32 pad;
} Pos;

extern Script *D_80086A2C;
#include "frame_delta.h"
void func_8000C990(s32, Rot *);
void func_8000C9C8(s32, Pos *);
void func_8000CA20(s32, Pos *);
void func_8000C9AC(s32, Rot *);
s32 func_8002E7A0(s32, s32);

void func_80093ABC(s32 obj) {
    Rot rot;
    Pos pos;
    Step *step;
    s32 speed;
    u16 turn;

    step = &D_80086A2C->steps[D_80086A2C->unk_A6];
    if (step->flags != 0) {
        func_8000C990(obj, &rot);
        func_8000C9C8(obj, &pos);
        speed = FIXMUL8(step->unk_0E << 8, D_8008A5B4 << 16);
        if (D_80086A2C->unk_00 != 0) {
            speed = func_8002E7A0(speed, D_80086A2C->unk_00 << 16);
        }
        turn = (u32)speed >> 16;
        if (step->flags & 0x10000) {
            rot.z += turn;
        }
        if (step->flags & 0x80000) {
            rot.z -= turn;
        }
        if (step->flags & 0x20000) {
            rot.x -= turn;
        }
        if (step->flags & 0x100000) {
            rot.x += turn;
        }
        if (step->flags & 0x40000) {
            rot.y += turn;
        }
        if (step->flags & 0x200000) {
            rot.y -= turn;
        }
        if (step->flags & 0x400000) {
            pos.x += speed;
        }
        if (step->flags & 0x2000000) {
            pos.x -= speed;
        }
        if (step->flags & 0x800000) {
            pos.y += speed;
        }
        if (step->flags & 0x4000000) {
            pos.y -= speed;
        }
        if (step->flags & 0x1000000) {
            pos.z += speed;
        }
        if (step->flags & 0x8000000) {
            pos.z -= speed;
        }
        if (step->flags & 0x40000000) {
            if (pos.z > 0xA00000) {
                pos.z -= speed;
                if (pos.z < 0xA00000) {
                    pos.z = 0xA00000;
                }
            }
            if (pos.z < 0xA00000) {
                pos.z += speed;
                if (pos.z > 0xA00000) {
                    pos.z = 0xA00000;
                }
            }
            if (rot.x > 0x3FF) {
                rot.x -= turn;
                if (rot.x < 0x3FF) {
                    rot.x = 0x3FF;
                }
            }
            if (rot.x < 0x3FF) {
                rot.x += turn;
                if (rot.x > 0x3FF) {
                    rot.x = 0x3FF;
                }
            }
            if (rot.x != 0x3FF || pos.z != 0xA00000) {
                D_80086A2C->unk_A8 = 0;
            } else {
                D_80086A2C->unk_A8 = step->unk_0C;
            }
        }
        func_8000CA20(obj, &pos);
        func_8000C9AC(obj, &rot);
    }
    D_80086A2C->unk_A8 += D_8008A5B4;
    if (D_80086A2C->unk_A8 >= step->unk_0C) {
        D_80086A2C->unk_A8 = 0;
        D_80086A2C->unk_A6++;
        if (D_80086A2C->unk_A6 >= D_80086A2C->unk_A4) {
            D_80086A2C->unk_AC();
        }
    }
}
