#include "types.h"

typedef struct DisplayNode {
    struct DisplayNode *next;
    u8 pad04[0x206 - 0x4];
    u16 flags;
    u32 *start[2];
    u32 length[2];
    u8 pad218[0x238 - 0x218];
    u8 *callback_owner;
    u32 *callback_args;
} DisplayNode;

extern volatile u32 D_80085294;
extern u16 D_8008AFD4;
extern s32 D_80080A78;
extern DisplayNode D_8008B3D0;
extern DisplayNode *D_8008B654;
extern u32 *D_80084F5C;
extern u32 *D_80089474;
extern volatile u32 D_80086170[];
extern volatile u32 D_80087908[];
extern volatile s32 D_80088620;
extern volatile u32 D_8008B638;
extern volatile u16 D_8008A5B4;
extern volatile u16 D_8007130C;
typedef struct ObjectChainNode ObjectChainNode;
typedef struct ObjectChildList ObjectChildList;
extern ObjectChildList *D_8008931C;

void func_80008FA0(void);
void func_8000B184(u32 index, u32 value);
void display_frame_build(DisplayNode *);
void func_80008F20(void);
void func_80008E6C(u32 *array);
void node_callbacks_apply(u8 *owner, void *argument);
void func_80008EA0(u32 *array);
void object_active_children_update(u8 *object);
void display_page_activate(u32 page);
void object_chain_release(ObjectChainNode *node);
void func_80033484(void);
ObjectChildList *object_children_create(u32 count, u32 type, void *argument);

extern u32 *D_8008B350[];
extern u32 *D_80087A88[];
extern u32 D_800855D8[];
extern u32 D_8008A068[];

void display_frame_context_initialize(void)
{
    DisplayNode *node;
    u32 *gfx;
    u32 *next;
    u32 now;
    u32 pending;
    u32 idx;

    D_80085294++;
    D_8008AFD4 ^= 1;
    if (D_80085294 >= 3) {
        D_80085294 = 0;
    }
    D_80084F5C = D_8008B350[D_8008AFD4];
    node = &D_8008B3D0;
    D_8008B654 = node;
    D_80089474 = (u32 *)((u32)D_80084F5C + (u32)D_80080A78);
    func_80008FA0();
    func_8000B184(0, 0);
    while (node != 0) {
        if (node->flags & 8) {
            node->start[D_8008AFD4] = D_80084F5C;
            display_frame_build(node);
            if (node->callback_owner != 0) {
                func_80008F20();
                func_80008E6C(node->callback_args);
                node_callbacks_apply(node->callback_owner, node->callback_args);
                func_80008EA0(node->callback_args);
            }
            if (node->flags & 0x400) {
                object_active_children_update((u8 *)node);
            }
            node->length[D_8008AFD4] = (u32)D_80084F5C - (u32)node->start[D_8008AFD4];
        }
        node = node->next;
        D_8008B654 = node;
    }
    gfx = D_80084F5C;
    next = gfx + 4;
    idx = D_8008AFD4;
    gfx[0] = 0xE9000000;
    gfx[1] = 0;
    gfx[2] = 0xB8000000;
    gfx[3] = 0;
    D_80084F5C = gfx + 2;
    D_80087A88[idx] = next;
    D_80084F5C = next;
    while (D_80086170[idx] != 0) {
    }
    {
        u32 counter = D_80085294;
        u32 page = D_8008AFD4;
        D_800855D8[page] = D_8008A068[counter];
        display_page_activate(page);
    }
    /* Wait until the other page has neither a fence nor pending work. */
    {
        u32 other = D_8008AFD4 ^ 1;
        pending = D_80087908[other];
        if (D_80086170[other] == 1) {
            goto poll;
        }
    }

check_pending:
    if (pending == 0) {
        goto poll_done;
    }
    while (1) {
poll:
        {
            u32 other = D_8008AFD4 ^ 1;
            pending = D_80087908[other];
            if (D_80086170[other] != 1) {
                goto check_pending;
            }
        }
    }
poll_done:
    do {
        now = (u32)D_80088620;
        D_8008A5B4 = (u16)(now - D_8008B638);
    } while (D_8008A5B4 < D_8007130C);
    D_8008B638 = now;
    if (D_8008A5B4 >= 16) {
        D_8008A5B4 = 15;
    }
    if (D_8008A5B4 == 0) {
        D_8008A5B4 = 1;
    }
    object_chain_release((ObjectChainNode *)D_8008931C);
    func_80033484();
    D_8008931C = object_children_create(0, 0, 0);
}
