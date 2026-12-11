#include "types.h"

typedef struct ArchiveResource {
    u8 pad0[0x8];
    void *data;                      /* 0x08 */
    u8 padC[0x30 - 0xC];
    s32 flags;                       /* 0x30 */
    struct ArchiveResource *link;    /* 0x34 */
} ArchiveResource;

typedef struct {
    u8 pad0[0x8];
    void *data;                      /* 0x08 */
} ArchiveSource;

typedef struct {
    u8 pad0[0x8];
    ArchiveResource *resource;       /* 0x08 */
    u8 padC[0x14 - 0xC];
    s32 active;                      /* 0x14 */
    s32 state18;                     /* 0x18 */
    s32 state1C;                     /* 0x1C */
    s32 state20;                     /* 0x20 */
    s32 state24;                     /* 0x24 */
    u8 pad28[0x2C - 0x28];
    s32 state2C;                     /* 0x2C */
    s32 state30;                     /* 0x30 */
    s32 state34;                     /* 0x34 */
} ArchiveState;

typedef struct {
    s32 data;                        /* 0x00 */
    s16 x;                           /* 0x04 */
    s16 y;                           /* 0x06 */
    s16 z;                           /* 0x08 */
    u8 padA[0xC - 0xA];
    union {
        s32 flags;                   /* 0x0C */
        struct {
            s16 high;
            s16 low;                 /* 0x0E */
        } half;
    } u;
    u8 pad10[0x14 - 0x10];
    ArchiveSource *source;           /* 0x14 */
    ArchiveSource *aux;              /* 0x18 */
    s32 param1C;                     /* 0x1C */
    s16 param20;                     /* 0x20 */
    u8 pad22[0x24 - 0x22];
    s32 param24;                     /* 0x24 */
} ArchiveRequest;

extern s32 func_80017000(ArchiveState *, s16, s16);
extern s32 func_80017030(ArchiveResource *, s32, s16, u16, s32, s32, s32, ArchiveSource *, s32, s32);
extern s32 func_80017504(ArchiveResource *, s16, s16, s16, s32, s32, s32);
extern s32 func_80017880(ArchiveResource *, s32, s16, s16, s32, s32, ArchiveSource *, s32);
extern s32 func_8002E17C(void *, void *, s32);
extern s32 func_80033308(s32, void *, s32, s32);

void resource_archive_finalize(ArchiveState *state, ArchiveRequest *request)
{
    ArchiveResource *resource;
    ArchiveResource *shared;
    s32 flags;
    s16 x;

    resource = state->resource;
    func_80033308(0, resource, 0x48, 0);
    state->active = 1;
    state->state18 = 0;
    state->state24 = 0;
    state->state20 = 0;
    state->state1C = 0;
    state->state34 = 0;
    state->state30 = 0;
    state->state2C = 0;
    resource->flags = request->u.flags;
    if (request->u.flags & 0x20) {
        shared = request->source->data;
        func_8002E17C(resource, shared, 0x48);
        shared->link = resource;
        resource->link = (ArchiveResource *)-1;
        resource->flags = request->u.flags;
        func_80017000(state, request->y, request->z);
        if (request->u.flags & 8) {
            resource->data = request->aux->data;
        }
        return;
    }
    resource->link = 0;
    flags = request->u.flags;
    if (flags & 4) {
        x = request->x;
        func_80017504(resource, x, request->y, request->z, x, request->param20, request->param1C);
    } else if (flags & 0x100) {
        state->state2C = 1;
        state->state30 = 1;
        func_80017880(resource, request->data, request->x, request->y, request->z,
                      request->u.half.low, request->aux, request->param24);
    } else {
        func_80017030(resource, request->data, request->x, (u16)request->y, (u16)request->z,
                      request->x, request->u.half.low, request->aux, request->param24,
                      request->param1C);
    }
}
