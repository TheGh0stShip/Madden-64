#include "types.h"

#define FIELD(base, type, offset) (*(type)((u8 *)(base) + (offset)))

typedef struct {
    s32 entry[8];
} InitialValues;

typedef struct {
    s16 kind;
    void *payload;
    s32 argument;
    u8 reserved[4];
    s16 flags;
} NodeRequest;

extern void *display_node_create(s32, s32, void *);
extern s32 func_8000C8A0(s32);
extern void func_80016FC4(u16);
extern u16 func_80016FD4(void);
extern void func_80016FE4(void *);
extern void func_80017010(s32, s32);
extern void func_800D6424(void *, s32, s32, s32);
extern s32 func_800D6A18(s16, s16);
extern void *func_800DD634(void);
extern void func_800DD694(s32, s32, s32);
extern void *memory_move_overlap(void *destination, u8 *source, u32 size);
extern void memory_pool_finalize(u16, s32);
extern void *memory_pool_prepare(u16, s32);
extern void *memory_pool_range_take(s32, s32);
extern void resource_payload_prepare(s32);
extern void runtime_callback_process(void);

extern s32 D_80082DC8;
extern s32 D_80084F14;
extern u16 D_80084F40;
extern void *D_80085C30[8];
extern s16 D_80088DB8[4];
extern s16 D_80089308[9];
extern u16 D_80086CA8;
typedef struct {
    s32 template_id[8];
    u8 assignment[8];
    s16 left;
    s16 middle;
    s16 right;
    u8 reserved[2];
} ControllerSlots;

extern ControllerSlots *D_80086CAC;
extern u16 D_80086DA8;
extern u8 D_800878C8[];
extern s8 D_80087928[];
typedef struct {
    u8 reserved[0x4C];
    s32 selected_first;
    u8 spacer[0x10];
    s32 selected_second;
} ResourceSelection;
/* This runtime slot stores one pointer to the current resource array. */
extern ResourceSelection *D_80087934[1];
typedef struct {
    s32 id;
    s16 category;
    s16 left;
    s16 top;
    u8 pad[2];
    s32 argument;
} DisplayLabel;

extern DisplayLabel D_80087A38;
extern s32 D_80087AA8;
extern s32 D_80088090;
extern s16 D_800892B4;
extern s16 D_800892B6;
extern s32 D_80089490[];
extern s8 D_80089514;
extern s16 D_80089598[];
extern void *D_800895F8[];
extern s16 D_8008A5B0;
extern void *D_8008A758[];
extern void *D_8008AFA0;
extern void *D_8008B658;
extern s32 D_800C48B8[134];
extern u8 D_800C4B44[];
extern s32 D_800E6C28;

typedef struct { u8 pad[0x1C]; s32 position; s32 depth; } PositionedNode;
typedef struct { u8 pad[0x50]; void *entries[8]; } IconContext;
typedef struct { u8 pad[8]; void *image; } IconItem;
typedef struct { u8 pad[8]; void *pixels; } ImageNode;
typedef struct {
    u8 reserved00[0x3C];
    void *caption_node;
    void *slot_nodes[9];
    void *slot_state;
    s32 phase;
    u8 reserved6C[8];
    s32 list_count;
    s32 entries[0xB5];
} ControllerContext;

void func_800D6BA4(void *buffer) {
    ControllerContext *context = buffer;
    NodeRequest request;
    InitialValues initial = {{280, 288, 296, 304, 312, 320, 328, 336}};
    u16 resource_index;
    u16 index;
    void *pool_buffer;

    s32 slot_kind;
    s32 *fallback_art;
    ResourceSelection *selected_record;
    s32 active;
    u16 search_limit;
    void *caption_node;
    s32 slot_offset;
    s32 thumbnail_index;
    s32 slot_number;
    u16 previous_resource;
    s32 first_resource_index;
    s32 second_resource_index;
    void **slot_node_entry;
    void **grid_node_entry;
    void *entry_list;
    void *slot_node;
    void *caption;
    void *new_slot_node;
    void *first_icon;
    void *second_icon;
    void *third_icon;
    void *fourth_icon;
    void *fifth_icon;
    void *sixth_icon;
    ControllerSlots *slot_state;
    ControllerSlots *slot_state_now;
    void *depth_node;
    u16 slot_count;
    void *seventh_icon;
    void *eighth_icon;
    void *thumbnail_buffer;

    index = 0;
    runtime_callback_process();
    pool_buffer = memory_pool_range_take(0, 0x30);
    slot_state = pool_buffer;
    context->slot_state = slot_state;
    slot_state->left = -0x55;
    D_80086CAC = slot_state;
    slot_state->middle = 0;
    slot_state->right = 0x55;
    for (; index < 8; index++) {
        slot_state->template_id[index] = initial.entry[index];
        D_800895F8[index] = 0;
        context->slot_nodes[index] = 0;
    }
    entry_list = &context->list_count;
    context->phase = 0;
    context->list_count = 0xB5;
    for (index = 0; (index & 0xFFFF) < 0xB4; index++) {
        FIELD(entry_list, s32 *, 4 + (index & 0xFFFF) * 4) = 0;
    }
    /* Initialize the final list entry after the counted block. */
    FIELD(entry_list, s32 *, 4 + (index & 0xFFFF) * 4) = 0;

    D_80087934[0] = func_800DD634();
    if (D_800E6C28 == 1) {
        previous_resource = func_80016FD4();
        func_80016FC4(D_80084F40);
        if (D_8008A5B0 == 6) {
            first_resource_index = D_800C4B44[D_800892B4];
        } else {
            first_resource_index = D_800892B4;
        }
        D_80087934[0]->selected_first = (s32)D_800C48B8[first_resource_index];
        resource_payload_prepare((s32)D_80087934[0]->selected_first);
        if (D_8008A5B0 == 6) {
            second_resource_index = D_800C4B44[D_800892B6];
        } else {
            second_resource_index = D_800892B6;
        }
        D_80087934[0]->selected_second = (s32)D_800C48B8[second_resource_index];
        resource_payload_prepare((s32)D_80087934[0]->selected_second);
        func_80016FC4(previous_resource & 0xFFFF);
    } else {
        fallback_art = &D_80082DC8;
        func_80017010(*fallback_art, 4);
        func_80017010(D_80084F14, 4);
        selected_record = D_80087934[0];
        selected_record->selected_first = (s32) D_80084F14;
        selected_record->selected_second = *fallback_art;
    }

    request.kind = 0x110;
    request.payload = &context->list_count;
    request.argument = 0;
    request.flags = 7;
    caption = display_node_create(D_80087AA8, 1, &request);
    caption_node = caption;
    context->caption_node = caption;
    func_800DD694(0x8F, 0x13, 7);
    func_800DD694(0x8F, 0x14, 7);
    func_800DD694(0x8F, 0x15, 7);
    func_800DD694(0x8F, 0x16, 7);
    index = 0;
    if (D_80086DA8 != 0) {
        do {
            slot_number = index & 0xFFFF;
            slot_offset = slot_number * 4;
            slot_kind = D_80086CAC->template_id[slot_number];
            request.payload = 0;
            request.argument = 0;
            request.flags = 7;
            request.kind = (s16)slot_kind;
            new_slot_node = display_node_create(D_80087AA8, 1, &request);
            slot_node_entry = &D_800895F8[slot_number];
            slot_state_now = D_80086CAC;
            *slot_node_entry = new_slot_node;
            context->slot_nodes[slot_number] = new_slot_node;
            slot_state_now->assignment[slot_number] = 1;
            FIELD(D_800895F8[slot_number], s32 *, 0x1C) = (s32) (D_80086CAC->middle + 0x194);
            index += 1;
            depth_node = D_800895F8[slot_number];
            slot_count = D_80086DA8;
            FIELD(depth_node, s32 *, 0x20) = 0;
        } while ((u32) (index & 0xFFFF) < slot_count);
    }
    D_80086CAC->assignment[0] = 1U;
    D_80086CAC->assignment[1] = 1U;
    D_80086CAC->assignment[2] = 1U;
    D_80086CAC->assignment[3] = 1U;

    D_80087A38.id = 0x90;
    D_80087A38.argument = 0;
    D_80087A38.category = 1;
    D_80087A38.left = 0x87;
    D_80087A38.top = 0x66;
    first_icon = display_node_create(func_8000C8A0(D_80088090), 0, &D_80087A38);
    D_80085C30[0] = first_icon;
    resource_index = 0;
    func_80016FE4(first_icon);
    D_80087A38.left = 0xDF;
    D_80087A38.top = 0x66;
    second_icon = display_node_create(func_8000C8A0(D_80088090), 0, &D_80087A38);
    D_80085C30[1] = second_icon;
    func_80016FE4(second_icon);
    D_80087A38.left = 0x87;
    D_80087A38.top = 0x87;
    third_icon = display_node_create(func_8000C8A0(D_80088090), 0, &D_80087A38);
    D_80085C30[2] = third_icon;
    func_80016FE4(third_icon);
    D_80087A38.left = 0xDF;
    D_80087A38.top = 0x87;
    fourth_icon = display_node_create(func_8000C8A0(D_80088090), 0, &D_80087A38);
    D_80085C30[3] = fourth_icon;
    func_80016FE4(fourth_icon);
    D_80087A38.left = 0x87;
    D_80087A38.top = 0xA8;
    fifth_icon = display_node_create(func_8000C8A0(D_80088090), 0, &D_80087A38);
    D_80085C30[4] = fifth_icon;
    func_80016FE4(fifth_icon);
    D_80087A38.left = 0xDF;
    D_80087A38.top = 0xA8;
    sixth_icon = display_node_create(func_8000C8A0(D_80088090), 0, &D_80087A38);
    D_80085C30[5] = sixth_icon;
    func_80016FE4(sixth_icon);
    D_80087A38.left = 0x87;
    D_80087A38.top = 0xC9;
    seventh_icon = display_node_create(func_8000C8A0(D_80088090), 0, &D_80087A38);
    D_80085C30[6] = seventh_icon;
    func_80016FE4(seventh_icon);
    D_80087A38.left = 0xDF;
    D_80087A38.top = 0xC9;
    eighth_icon = display_node_create(func_8000C8A0(D_80088090), 0, &D_80087A38);
    D_80085C30[7] = eighth_icon;
    func_80016FE4(eighth_icon);

    D_80086CA8 = func_80016FD4();
    do {
        D_8008B658 = 0;
        thumbnail_index = resource_index & 0xFFFF;
        if (thumbnail_index == 0) {
            D_8008B658 = memory_pool_prepare(D_80086CA8, 0x92);
        }
        if (thumbnail_index == 1) {
            D_8008B658 = memory_pool_prepare(D_80086CA8, 0x93);
        }
        if (thumbnail_index == 2) {
            D_8008B658 = memory_pool_prepare(D_80086CA8, 0x94);
        }
        if (thumbnail_index == 3) {
            D_8008B658 = memory_pool_prepare(D_80086CA8, 0x95);
        }
        if (thumbnail_index == 4) {
            D_8008B658 = memory_pool_prepare(D_80086CA8, 0x96);
        }
        if (thumbnail_index == 5) {
            D_8008B658 = memory_pool_prepare(D_80086CA8, 0x97);
        }
        thumbnail_buffer = memory_pool_range_take(0, 0x100);
        D_8008A758[thumbnail_index] = thumbnail_buffer;
        memory_move_overlap(thumbnail_buffer, D_8008B658, 0x100);
        if (thumbnail_index == 0) {
            memory_pool_finalize(D_80086CA8, 0x92);
        }
        if (thumbnail_index == 1) {
            memory_pool_finalize(D_80086CA8, 0x93);
        }
        if (thumbnail_index == 2) {
            memory_pool_finalize(D_80086CA8, 0x94);
        }
        if (thumbnail_index == 3) {
            memory_pool_finalize(D_80086CA8, 0x95);
        }
        thumbnail_index = resource_index & 0xFFFF;
        if (thumbnail_index == 4) {
            memory_pool_finalize(D_80086CA8, 0x96);
        }
        if (thumbnail_index == 5) {
            memory_pool_finalize(D_80086CA8, 0x97);
        }
        resource_index += 1;
    } while ((u32) (resource_index & 0xFFFF) < 6U);

    if ((D_800E6C28 == 2) && (D_80089514 == 1)) {
        index = 0;
        search_limit = D_80086DA8;
        if (search_limit != 0) {
            do {
                u16 search;
                for (search = 0; search < search_limit; search++, search_limit = D_80086DA8) {
                    s32 entry = D_800878C8[search];
                    s16 offset;
                    if (entry == 0xFF) {
                        break;
                    }
                    if (entry == index) {
                        s32 mode = D_80087928[entry];
                        switch (mode) {
                            case 0:
                                D_80086CAC->assignment[entry] = 2;
                                offset = D_80086CAC->right;
                                FIELD(D_800895F8[entry], s32 *, 0x1C) = offset + 0x194;
                                FIELD(D_800895F8[entry], s32 *, 0x20) = 0;
                                break;
                            case 1:
                                D_80086CAC->assignment[entry] = 0;
                                offset = D_80086CAC->left;
                                FIELD(D_800895F8[entry], s32 *, 0x1C) = offset + 0x194;
                                FIELD(D_800895F8[entry], s32 *, 0x20) = 0;
                                break;
                            default:
                                continue;
                        }
                    }
                }
                index++;
            } while ((u32)(index & 0xFFFF) < (search_limit = D_80086DA8));
        }
    } else {
        index = 0;
        search_limit = D_80086DA8;
        if (search_limit != 0) {
            do {
                u16 search;
                for (search = 0; search < search_limit; search++, search_limit = D_80086DA8) {
                    s32 entry = D_80089490[search];
                    s16 offset;
                    if (entry == -1) {
                        break;
                    }
                    if (entry == index) {
                        s32 mode = D_80089598[entry];
                        switch (mode) {
                            case 0:
                                D_80086CAC->assignment[entry] = 2;
                                offset = D_80086CAC->right;
                                FIELD(D_800895F8[entry], s32 *, 0x1C) = offset + 0x194;
                                FIELD(D_800895F8[entry], s32 *, 0x20) = 0;
                                break;
                            case 1:
                                D_80086CAC->assignment[entry] = 0;
                                offset = D_80086CAC->left;
                                FIELD(D_800895F8[entry], s32 *, 0x1C) = offset + 0x194;
                                FIELD(D_800895F8[entry], s32 *, 0x20) = 0;
                                break;
                            default:
                                continue;
                        }
                    }
                }
                index++;
            } while ((u32)(index & 0xFFFF) < (search_limit = D_80086DA8));
        }
    }

    FIELD(caption_node, s32 *, 0x1C) = 0;
    FIELD(caption_node, s32 *, 0x20) = 0x194;
    func_800D6424(caption_node, 0, 3, 0xA);
    index = 0;
    if (D_80086DA8 != 0) {
        do {
            slot_node = D_800895F8[index];
            func_800D6424(slot_node, FIELD(slot_node, s32 *, 0x1C) - 0x194, 1, 0xA);
            index += 1;
        } while ((u32) (index & 0xFFFF) < (u16) D_80086DA8);
    }
    for (index = 0; index < 8; index++) {
        grid_node_entry = &D_80085C30[index];
        FIELD(*grid_node_entry, s32 *, 0x1C) = 0;
        FIELD(*grid_node_entry, s32 *, 0x20) = 0x194;
        func_800D6424(*grid_node_entry, 0, 3, 0xA);
    }

    active = 1;
    pool_buffer = D_80086CAC;
    if (((ControllerSlots *)pool_buffer)->assignment[0] == active) {
        D_80088DB8[0] = -1;
        D_80089308[0] = func_800D6A18(1, 0);
    }
    if (D_80086CAC->assignment[1] == active) {
        D_80088DB8[1] = -1;
        D_80089308[1] = func_800D6A18(5, 0);
    }
    if (D_80086CAC->assignment[2] == active) {
        D_80088DB8[2] = -1;
        D_80089308[2] = func_800D6A18(4, 0);
    }
    if (D_80086CAC->assignment[3] == active) {
        D_80088DB8[3] = -1;
        D_80089308[3] = func_800D6A18(3, 0);
    }

    resource_index = 0;
    D_80089308[4] = -1;
    D_80089308[5] = -1;
    D_80089308[6] = -1;
    D_80089308[7] = -1;
    D_80089308[8] = 7;
    for (; resource_index < 4; resource_index++) {
        void *item = ((IconContext *)func_800DD634())->entries[resource_index];
        void *node = ((IconItem *)item)->image;
        D_8008AFA0 = node;
        memory_move_overlap(((ImageNode *)node)->pixels, D_8008A758[D_80089308[resource_index]], 0x100);
    }
}
