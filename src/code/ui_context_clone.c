#include "types.h"

typedef struct UiContext {
    void *data;
    u32 first;
    u32 second;
    u32 third;
} UiContext;

typedef struct UiData {
    u32 words[32];
} UiData;

typedef struct UiResources {
    u32 texts;
    u32 models;
} UiResources;

extern UiData D_8007947C;
extern UiResources D_80069298;
extern u32 D_800692AC;
extern void *func_80032E00(s32 pool, u32 size);

UiContext *ui_context_clone(void)
{
    UiContext *context;
    UiData *data;

    context = func_80032E00(0, sizeof(UiContext));
    data = func_80032E00(0, sizeof(UiData));
    context->data = data;
    *data = D_8007947C;
    context->first = D_800692AC;
    context->second = D_80069298.texts;
    context->third = D_80069298.models;
    D_800692AC = 0;
    return context;
}
