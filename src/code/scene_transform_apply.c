#include "types.h"
#include "fixmul.h"

typedef struct TransformSource {
    u8 pad0[0x12];
    s16 angle;
    u8 pad14[0x28];
    s32 distance;
} TransformSource;

typedef struct TransformObject {
    u8 pad0[8];
    TransformSource *source;
    u8 padC[0x10];
    u8 position[1];
} TransformObject;

typedef struct TransformWords {
    u32 w[4];
} TransformWords;

extern TransformWords D_8000300C;
extern void func_8002CAD0(void);
extern void func_8002DA14(void *value);
extern void func_8002CD44(s32 value);
extern void func_8002CF48(s32 value);
extern void func_8002D14C(s32 value);
extern void func_8002D8D0(s32 x, s32 y, s32 z);
extern void func_8002DBD0(TransformWords *words, void *output);
extern void func_8002CD28(void);

void func_80043E7C(TransformObject *object, void *output, u16 alternate)
{
    TransformWords local = D_8000300C;
    TransformSource *source = object->source;
    s32 angle;
    s32 scale;

    angle = source->angle;
    angle = -angle;
    if (alternate == 0) {
        angle += 0x800;
    }
    func_8002CAD0();
    func_8002DA14(object->position);
    func_8002CD44(0x400);
    func_8002CF48(angle);
    func_8002D14C(0);
    scale = FIXMUL(source->distance, 0x355555);
    func_8002D8D0(scale, scale, scale);
    func_8002DA14(output);
    func_8002DBD0(&local, output);
    func_8002CD28();
}
