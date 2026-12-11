#include "types.h"

typedef struct {
    u8 data[40];
} Palette;

typedef struct {
    u16 palette[108];
    s8 color[18];
} SideTable;

typedef struct {
    u8 pad000[0x14C];
    u8 index;
    u8 pad14D;
    u16 palette[2];
    u8 color[2];
    Palette *dest[2];
} Screen;

extern SideTable D_800C5A60[2];

Palette *func_8003AA28(u16);
void func_8001F25C(s32, s32, s32);
void func_8001F2B4(s32, Palette *);
void func_8001FA0C(void);

void func_800B9010(Screen *screen) {
    Palette *pal;

    screen->palette[0] = D_800C5A60[0].palette[screen->index];
    screen->palette[1] = D_800C5A60[1].palette[screen->index];
    pal = func_8003AA28(screen->palette[0]);
    *screen->dest[0] = *pal;
    func_8001F25C(0, D_800C5A60[0].color[screen->index], 0);
    func_8001F2B4(0, pal);
    pal = func_8003AA28(screen->palette[1]);
    *screen->dest[1] = *pal;
    func_8001F25C(1, D_800C5A60[1].color[screen->index], 0);
    func_8001F2B4(1, pal);
    func_8001FA0C();
    screen->color[0] = D_800C5A60[0].color[screen->index];
    screen->color[1] = D_800C5A60[1].color[screen->index];
}
