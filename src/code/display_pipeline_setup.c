#include "types.h"

typedef struct GfxWords {
    u32 w0;
    u32 w1;
} GfxWords;

typedef struct DisplayObject {
    u8 pad0[0xC];
    u32 segment;
} DisplayObject;

extern GfxWords *D_80084F5C;
extern void func_800427C8(void *argument, u32 value);

void display_pipeline_setup(DisplayObject *object, u32 segment_address, void *argument)
{
    GfxWords *g;

    g = D_80084F5C++;
    g->w0 = 0x01060040;
    g->w1 = segment_address - 0x80000000;
    g = D_80084F5C++;
    g->w0 = 0xBC000406;
    g->w1 = object->segment;
    func_800427C8(argument, object->segment);
    g = D_80084F5C++;
    g->w0 = 0xBD000000;
    g->w1 = 0;
    g = D_80084F5C++;
    g->w0 = 0xB900031D;
    g->w1 = 0x00552078;
    g = D_80084F5C++;
    g->w0 = 0xFC60FEC1;
    g->w1 = 0x55FE793C;
}
