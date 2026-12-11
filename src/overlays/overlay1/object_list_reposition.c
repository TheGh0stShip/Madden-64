#include "types.h"

typedef struct ObjectNode ObjectNode;

struct ObjectNode {
    u8 pad00[0x20];
    s32 key;
    u8 pad24[0x28];
    ObjectNode* previous;
    ObjectNode* next;
};

extern ObjectNode* D_80087940;

/* swap two adjacent list nodes: first currently precedes second */
static inline void object_list_swap(ObjectNode* first, ObjectNode* second) {
    if (first->previous == 0) {
        D_80087940 = second;
    } else {
        first->previous->next = second;
    }
    if (second->next != 0) {
        second->next->previous = first;
    }
    second->previous = first->previous;
    first->next = second->next;
    first->previous = second;
    second->next = first;
}
void func_800BDF44(ObjectNode* node) {
    ObjectNode* other;

    other = node;
    while ((other = other->previous) != 0 && other->key > node->key) {
        object_list_swap(other, node);
        other = node;
    }
    other = node;
    while ((other = other->next) != 0 && other->key < node->key) {
        object_list_swap(node, other);
        other = node;
    }
}
