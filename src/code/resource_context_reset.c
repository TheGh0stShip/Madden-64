#include "types.h"

typedef struct ResourceGlobals {
    u16 pending;
    u16 owner;
    void *index;
    u8 *base;
    void *table98;
    void *table9C;
} ResourceGlobals;

extern ResourceGlobals D_8006928C;
extern void func_80035F88(u16 id, void *resource);
extern void *audio_entry_resource_mark(u16 id, void *resource);

void resource_context_reset(u16 id, void *resource)
{
    ResourceGlobals *context = &D_8006928C;

    if (context->pending != 0) {
        func_80035F88(D_8006928C.owner, D_8006928C.index);
    }
    D_8006928C.base = audio_entry_resource_mark(id, resource);
    D_8006928C.owner = id;
    D_8006928C.index = resource;
    context->pending = 1;
    D_8006928C.table98 = 0;
    D_8006928C.table9C = 0;
}
