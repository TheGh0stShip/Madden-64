#include "types.h"

typedef struct {
    u8 unk_00[0x14];
    s32 flags;
    u8 unk_18[0x4];
    s32 x;
    s32 y;
} Cam;

extern Cam *D_8008794C;
extern Cam *D_8008A5EC[];
extern u16 D_800718EC;

void func_800BAA9C(Cam *cam)
{
    Cam *active;

    active = D_8008794C;
    D_8008A5EC[0] = cam;
    active->x = cam->x;
    active->y = cam->y;
    D_800718EC = 20;
    active->flags &= ~1;
}
