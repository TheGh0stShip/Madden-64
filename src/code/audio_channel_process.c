#include "types.h"

typedef struct AudioSlot {
    s32 left;
    s32 right;
    s32 field08;
    s32 field0C;
    void *source;
    void *callback;
    u32 flags;
    u32 pad1C;
} AudioSlot;

typedef struct AudioContext {
    u8 pad00[0x14];
    AudioSlot *slots;
} AudioContext;

typedef struct AudioResource {
    void *source;
    void *callback;
    s32 left_scale;
    s32 right_scale;
} AudioResource;

extern s32 D_80073508;
extern AudioContext *D_80064A00;
extern AudioResource D_80087B70[];
extern s8 D_80087B10[];
extern s8 D_80087B08[];
extern u8 D_8008B790[];

void audio_channel_process(s32 channel, s32 left_input, s32 right_input)
{
    s32 left = left_input;
    s32 right = right_input;
    AudioContext *context;
    s32 slot;
    AudioSlot *entry;
    s32 owner;
    s32 scale;
    s32 clamp;
    s32 scan_test;

    if (D_80073508 == 0) {
        return;
    }
    context = D_80064A00;
    if (context == 0) {
        return;
    }
    if (D_80087B70[channel].source == 0) {
        return;
    }
    if (D_80087B10[channel] >= 0) {
        return;
    }

    clamp = 0x7F;
    if (left < 0x80) {
        clamp = left;
    }
    left = clamp;
    clamp = 0x7F;
    if (right < 0x80) {
        clamp = right;
    }
    right = clamp;
    slot = 5;
    if (channel == 0x14) {
        slot = 6;
    }
    if (channel == 0x15) {
        slot = 6;
    }
    if (channel == 0x17) {
        slot = 7;
    }
    if (channel == 0x18) {
        slot = 7;
    }

    scan_test = slot;
    slot--;
    if (scan_test != 0) {
        entry = (AudioSlot *)((u32)(slot * sizeof(AudioSlot)) + (u32)context->slots);
        for (;;) {
            s32 prior = slot;
            if (!(entry->flags & 5)) {
                break;
            }
            entry--;
            slot--;
            if (!prior) {
                break;
            }
        }
    }
    if (slot < 0) {
        return;
    }

    owner = D_80087B08[slot];
    if (owner >= 0) {
        D_80087B10[owner] = -1;
        D_80087B08[slot] = -1;
        D_8008B790[slot] = 0;
    }
    if (D_80087B70[channel].source == 0) {
        return;
    }

    scale = D_80073508 + 1;
    left++;
    left *= scale;
    right++;
    right *= scale;
    left *= D_80087B70[channel].left_scale;
    right *= D_80087B70[channel].right_scale;
    entry = &D_80064A00->slots[slot];
    left >>= 14;
    right >>= 14;
    if (left >= 16) {
        left = 15;
    }
    if (right >= 16) {
        right = 15;
    }
    if (left < 0) {
        left = 0;
    }
    if (right < 0) {
        right = 0;
    }
    entry->left = left;
    entry->right = right;
    entry->source = D_80087B70[channel].source;
    entry->callback = D_80087B70[channel].callback;
    entry->field0C = 0;
    entry->field08 = 0;
    if (entry->callback != 0) {
        entry->flags |= 6;
    } else {
        entry->flags |= 4;
    }
    D_80087B10[channel] = slot;
    D_80087B08[slot] = channel;
}
