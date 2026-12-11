#include "types.h"

typedef struct {
    u8 frames;
    u8 group;
} Anim;

typedef struct {
    Anim *anim;
    u8 pad04[4];
} AnimSlot;

typedef struct {
    AnimSlot header;
    AnimSlot entries[1];
} AnimTable;

typedef struct {
    void *descriptor;
    Anim *current;
    s16 playing;
    s16 frame;
    s16 length;
    u8 pad0E[2];
    u16 speed;
    u8 pad12[2];
    s16 index;
    u8 pad16[2];
    AnimTable *table;
} AnimPlayer;

typedef struct {
    u8 pad00[8];
    AnimPlayer *player;
    u8 pad0C[8];
    s32 flags;
} AnimOwner;

extern void resource_descriptor_select(AnimPlayer *player, u32 selector);
extern u16 encoded_stream_weight_sum(Anim *anim, s32 frame);
extern void func_800346B4(AnimOwner *owner);

void func_80034388(AnimOwner *owner, s32 anim) {
    AnimPlayer *player;
    Anim *current;
    Anim *next;
    u16 base;
    u8 slot = anim;

    player = owner->player;
    resource_descriptor_select(player, anim);
    next = player->table->entries[slot].anim;
    current = player->current;
    if (current != 0 && next->group == current->group && next->group != 0) {
        if (next != current) {
            base = encoded_stream_weight_sum(current, player->length);
            player->speed = player->speed * encoded_stream_weight_sum(next, 0) / base;
            player->current = next;
            player->length = next->frames;
            player->playing = 1;
            player->frame = 0;
            player->index = anim;
            if (player->speed != 0) {
                func_800346B4(owner);
            }
        }
    } else {
        player->current = next;
        if (next != 0) {
            player->length = next->frames;
            player->playing = 0;
            player->frame = 0;
            player->speed = 0;
            player->index = anim;
        }
        owner->flags |= 0x20000;
    }
}
