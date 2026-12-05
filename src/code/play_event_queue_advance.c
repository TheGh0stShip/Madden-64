#include "types.h"

/*
 * play_event_queue_advance: moves the pending play event into the 30-entry event ring. When the
 * ring is full the oldest entry is overwritten and its weight is added to the dropped total.
 */

typedef struct PlayEvent {
    u8 kind;
    u8 weight;
    u8 arg0;
    u8 arg1;
} PlayEvent;

typedef struct PlayEventQueue {
    u8 dropped;
    u8 count;
    u8 head;
    PlayEvent events[30];
} PlayEventQueue;

extern PlayEventQueue D_80088AF8;
extern PlayEvent D_800892A4;

void play_event_queue_advance(void)
{
    s32 slot;
    u8 count;

    if (D_800892A4.kind == 0) {
        return;
    }
    count = D_80088AF8.count;
    if (count < 30) {
        slot = count;
        D_80088AF8.count = count + 1;
    } else {
        u8 head = D_80088AF8.head;

        D_80088AF8.dropped += D_80088AF8.events[head].weight;
        slot = head;
        D_80088AF8.head = (slot + 1) % 30;
    }
    D_80088AF8.events[slot] = D_800892A4;
    D_800892A4.kind = 0;
}
