#include "script_motion.h"

typedef struct AudioVectorsObject {
    u8 pad00[0x24];
    void *vectors[9];
} AudioVectorsObject;

extern void func_80040A44(void *object, void *source, void *destination);

void audio_vectors_transform(AudioVectorsObject *object, u8 *destination, u8 *source)
{
    if (object->vectors[0]) func_80040A44(object->vectors[0], source, destination);
    if (object->vectors[1]) func_80040A44(object->vectors[1], source + 4, destination + 4);
    if (object->vectors[2]) func_80040A44(object->vectors[2], source + 8, destination + 8);
    if (object->vectors[3]) {
        func_80040C04(object->vectors[3], (u32 *)(source + 12), (ScriptMotion *)(destination + 12));
    }
    if (object->vectors[4]) {
        func_80040C04(object->vectors[4], (u32 *)(source + 16), (ScriptMotion *)(destination + 16));
    }
    if (object->vectors[5]) {
        func_80040C04(object->vectors[5], (u32 *)(source + 20), (ScriptMotion *)(destination + 20));
    }
    if (object->vectors[6]) {
        interface_runtime_prepare(object->vectors[6], (u32 *)(source + 24), (ScriptMotion *)(destination + 24));
    }
    if (object->vectors[7]) {
        interface_runtime_prepare(object->vectors[7], (u32 *)(source + 28), (ScriptMotion *)(destination + 28));
    }
    if (object->vectors[8]) {
        interface_runtime_prepare(object->vectors[8], (u32 *)(source + 32), (ScriptMotion *)(destination + 32));
    }
}
