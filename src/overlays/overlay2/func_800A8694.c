#include "types.h"

#ifndef NULL
#define NULL 0
#endif

typedef struct UiNode UiNode;
struct UiNode {
    UiNode *root;
    UiNode *link;
    UiNode *target;
    UiNode *next;
    UiNode *runtime;
    s32 flags;
    u8 pad18[8];
    s32 event;
    u8 pad24[5];
    u8 kind;
};

extern s16 D_800C5C36;

void func_800D5E0C(UiNode *, UiNode *, u8, UiNode *);
void func_800D5DA0(UiNode *);
void func_800DF72C(void);
void func_8003A600(s32, s32);

void func_800A8694(UiNode *item, s32 unused, s16 event)
{
    UiNode *current;
    UiNode *node;
    void (*callback)(UiNode *);

    switch (event) {
    case 13:
        node = item->root->next;
        current = item->runtime;
        func_800D5E0C(node, node->next->next, node->kind, current);
        item->runtime->flags |= 1;
        break;
    case 12:
        current = item;
        func_800D5DA0(current);
        break;
    case 28:
        func_800DF72C();
        node = item->root->next;
        current = node->next;
        node->link->flags = (s32)current->next;
        callback = (void (*)(UiNode *))current->next->next;
        if (callback != NULL) {
            callback(current);
        }
        break;
    case 17:
        if (D_800C5C36 == 1) {
            func_8003A600(0, 0);
        }
        break;
    }
}
