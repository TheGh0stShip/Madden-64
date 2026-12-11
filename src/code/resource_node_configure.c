#include "types.h"

typedef struct ResourceGlobals {
    u16 pending;
    u16 owner;
    void *index;
    u8 *base;
    void *table98;
    void *table9C;
} ResourceGlobals;

typedef struct ResourceState {
    u8 pad00[8];
    u16 descriptor;
    u8 pad0A[6];
    u32 data;
} ResourceState;

typedef struct ResourceNode {
    u8 pad00[8];
    ResourceState *state;
} ResourceNode;

extern ResourceGlobals D_8006928C;
extern void func_8000BE80(void);
extern void func_8001B410(ResourceNode *node, ResourceState *state);
extern void func_8001B098(ResourceNode *node, ResourceState *state);
extern void func_8001B314(ResourceNode *node);

void resource_node_configure(ResourceNode *node, s32 descriptor)
{
    ResourceState *state = node->state;

    func_8000BE80();
    state->data = *(u32 *)((descriptor & 0xFFFC) + (u32)D_8006928C.base) + (u32)D_8006928C.base;
    func_8001B410(node, state);
    func_8001B098(node, state);
    state->descriptor = descriptor;
    func_8001B314(node);
}
