#include "types.h"
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct UiVtx {
    s16 ob[3];
    u16 flag;
    s16 tc[2];
    u32 color;
} UiVtx;

typedef struct UiNode {
    u8 pad0[4];
    struct UiNode *next;
} UiNode;

typedef struct UiNodeList {
    u8 pad0[8];
    UiNode *head;
} UiNodeList;

typedef struct UiResource {
    u8 pad0[0xA];
    u16 drawn;
    s16 x;
    s16 y;
    u8 *script;
    u8 pad14[4];
    UiNodeList *nodes;
    u16 depth;
    u8 pad1E[0x12];
    UiVtx *vtx[1];
} UiResource;

typedef struct UiOwner {
    u8 pad0[8];
    UiResource *res;
    u8 padC[0x10];
    s32 x;
    s32 y;
} UiOwner;

typedef struct UiView {
    u8 pad0[0x1F8];
    u16 left;
    u16 top;
    u16 width;
    u16 height;
} UiView;

typedef struct UiModelInfo {
    u8 pad0[0x3A];
    s16 layer;
} UiModelInfo;

typedef struct UiModel {
    u8 pad0[8];
    UiModelInfo *info;
} UiModel;

typedef struct UiModelTable {
    s32 count;
    UiModel *models[1];
} UiModelTable;

typedef struct UiElement {
    u16 x;
    u16 y;
    u8 width;
    u8 height;
    u8 model;
    u8 pad7[0x7C8 - 7];
} UiElement;

extern UiElement D_800784EC[];
typedef struct UiModels { UiModelTable *table; } UiModels;
extern UiModels D_8006929C;
extern u8 *D_80079478;
typedef struct UiColor { u32 rgba; } UiColor;
extern UiColor D_80079504;
extern UiColor D_80079508;
extern UiColor D_8007950C;
extern UiColor D_80079510;
extern s16 D_80079514;
extern s16 D_80079518;
extern s16 D_8007951C;
extern s16 D_80079520;
extern s16 D_80079524;
extern s16 D_80079528;
extern u16 D_8008AFD4;
extern UiView *D_8008B654;

void func_80008F30(void *, void *, s32, s32);
void func_8000DB20(UiNodeList *, void *);
void func_80017000(UiNode *, s16, s16);
s16 *func_80017C7C(UiNode *);
void func_8001C444(s32);
void func_8001C494(s32);
void func_8001C4E4(s32);
void func_8001C534(s32);
void func_8001C584(u32 *, s16, s16, s32);
s32 func_8001C670(void);
s32 func_8001CA44(void);
void ui_text_block_render(UiResource *, void *);
void func_8001B5C0(void);
void func_8001B738(void);
void func_8001B7C0(void);

#define DIM(c) ((((c) >> 1) & 0x7F7F7F7F) | 0x80)

void ui_resource_render(UiOwner *owner, void *list) {
    UiResource *res;
    u32 *vtx;
    UiNode *node;
    UiModel *model;
    register UiModel *model15 __asm__("$7");
    s16 *pos;
    s16 x;
    s16 y;
    s16 dx;
    s16 dy;
    u8 slot;
    u8 c;
    u8 k;
    s32 id;
    register s32 tag __asm__("$2");
    register UiModelInfo *info15 __asm__("$3");
    register void *call_list __asm__("$4");
    register void *callback15 __asm__("$5");
    register s32 middle15 __asm__("$6");
    s32 dd;
    register volatile u8 *cursor __asm__("$16");

    res = owner->res;
    vtx = (u32 *)res->vtx[D_8008AFD4];
    slot = 0;
    D_80079524 = owner->x;
    D_80079528 = owner->y;
    x = -(D_8008B654->left + (D_8008B654->width >> 1));
    y = -(D_8008B654->top + (D_8008B654->height >> 1));
    D_80079478 = res->script + 4;
    if (res->drawn != 0 && (owner->x != res->x || owner->y != res->y)) {
        dx = owner->x - res->x;
        dy = owner->y - res->y;
        for (node = res->nodes->head; node != NULL; node = node->next) {
            pos = func_80017C7C(node);
            func_80017000(node, dx + pos[0], dy + pos[1]);
        }
    }
    cursor = D_80079478;
    while (~*cursor & 0xFF) {
        if (*cursor & 0x80) {
            ui_text_block_render(res, list);
        } else {
            D_80079478 = (u8 *)cursor + 1;
            c = *cursor;
            switch (c & 0x1F) {
            case 0:
            case 16:
                id = c;
                func_8001C444(id);
                vtx[3] = vtx[7] = vtx[11] = vtx[15] = D_80079504.rgba | 0xFF;
                func_8001C584(vtx, x, y, id);
                vtx += 16;
                break;
            case 1:
            case 17:
                id = c;
                func_8001C444(id);
                func_8001C494(id);
                vtx[3] = vtx[7] = D_80079504.rgba | 0xFF;
                vtx[11] = vtx[15] = D_80079508.rgba;
                func_8001C584(vtx, x, y, id);
                vtx += 16;
                break;
            case 2:
            case 18:
                id = c;
                func_8001C444(id);
                func_8001C494(id);
                vtx[3] = vtx[11] = D_80079504.rgba | 0xFF;
                vtx[7] = vtx[15] = D_80079508.rgba;
                func_8001C584(vtx, x, y, id);
                vtx += 16;
                break;
            case 3:
            case 19:
                id = c;
                func_8001C444(id);
                func_8001C494(id);
                vtx[7] = vtx[15] = D_80079504.rgba | 0xFF;
                vtx[11] = D_80079508.rgba;
                func_8001C584(vtx, x, y, id);
                vtx += 16;
                break;
            case 4:
            case 20:
                id = c;
                func_8001C444(id);
                func_8001C494(id);
                vtx[11] = vtx[15] = D_80079504.rgba | 0xFF;
                vtx[3] = vtx[7] = D_80079508.rgba;
                func_8001C584(vtx, x, y, id);
                vtx += 16;
                break;
            case 6:
            case 9:
            case 22:
            case 25:
                id = c;
                func_8001C444(id);
                func_8001C494(id);
                vtx[3] = vtx[7] = D_80079504.rgba | 0xFF;
                vtx[11] = vtx[15] = D_80079508.rgba | 0xFF;
                func_8001C584(vtx, x, y, id);
                vtx += 16;
                break;
            case 7:
            case 8:
            case 23:
            case 24:
                id = c;
                func_8001C444(id);
                func_8001C494(id);
                vtx[3] = vtx[11] = D_80079504.rgba | 0xFF;
                vtx[7] = vtx[15] = D_80079508.rgba | 0xFF;
                func_8001C584(vtx, x, y, id);
                vtx += 16;
                break;
            case 5:
            case 21:
                id = c;
                func_8001C444(id);
                vtx[3] = vtx[7] = vtx[11] = vtx[15] = DIM(D_80079504.rgba);
                func_8001C584(vtx, x, y, id);
                vtx += 16;
                break;
            case 13:
            case 29:
                id = c;
                func_8001C444(id);
                func_8001C494(id);
                func_8001C4E4(id);
                func_8001C534(id);
                vtx[3] = D_80079504.rgba | 0xFF;
                vtx[7] = D_80079508.rgba | 0xFF;
                vtx[11] = D_8007950C.rgba | 0xFF;
                vtx[15] = D_80079510.rgba | 0xFF;
                func_8001C584(vtx, x, y, id);
                vtx += 16;
                break;
            case 10:
            case 26:
                id = c;
                func_8001C444(id);
                func_8001C494(id);
                func_8001C4E4(id);
                func_8001C534(id);
                vtx[3] = DIM(D_80079504.rgba);
                vtx[7] = DIM(D_80079508.rgba);
                vtx[11] = DIM(D_8007950C.rgba);
                vtx[15] = DIM(D_80079510.rgba);
                func_8001C584(vtx, x, y, id);
                vtx += 16;
                break;
            case 11:
            case 27:
                id = c;
                func_8001C444(id);
                func_8001C494(id);
                func_8001C4E4(id);
                func_8001C534(id);
                vtx[11] = D_80079504.rgba | 0xFF;
                vtx[15] = D_80079508.rgba | 0xFF;
                vtx[3] = D_8007950C.rgba;
                vtx[7] = D_80079510.rgba;
                func_8001C584(vtx, x, y, id);
                vtx += 16;
                break;
            case 12:
            case 28:
                id = c;
                func_8001C444(id);
                func_8001C494(id);
                func_8001C4E4(id);
                func_8001C534(id);
                vtx[11] = D_80079504.rgba;
                vtx[15] = D_80079508.rgba | 0xFF;
                vtx[3] = D_8007950C.rgba | 0xFF;
                vtx[7] = D_80079510.rgba;
                func_8001C584(vtx, x, y, id);
                vtx += 16;
                break;
            case 15:
                D_80079514 = func_8001C670();
                D_80079518 = func_8001CA44() + 1;
                k = *D_80079478;
                D_80079478++;
                if (D_8006929C.table != NULL) {
                    model15 = D_8006929C.table->models[k];
                    if (model15 != NULL) {
                        dd = D_80079514;
                        tag = k + 1;
                        __asm__("" : "=r"(tag) : "0"(tag), "r"(dd));
                        tag <<= 24;
                        call_list = list;
                        callback15 = (void *)func_8001B738;
                        __asm__("" : "=r"(model15) : "0"(model15), "r"(tag), "r"(call_list), "r"(callback15));
                        info15 = model15->info;
                        middle15 = (dd & 0xFFF) << 12;
                        __asm__("" : "=r"(info15) : "0"(info15), "r"(middle15));
                        func_80008F30(call_list, callback15,
                                      tag | (middle15 | (D_80079518 & 0xFFF)),
                                      info15->layer);
                    }
                }
                break;
            case 30:
                D_80079514 = func_8001C670();
                D_80079518 = func_8001CA44() + 1;
                c = *D_80079478;
                D_80079478++;
                D_8007951C = func_8001C670();
                D_80079520 = func_8001CA44();
                D_800784EC[slot].x = D_80079514;
                D_800784EC[slot].y = D_80079518;
                D_800784EC[slot].width = D_80079520;
                D_800784EC[slot].height = D_8007951C;
                D_800784EC[slot].model = c + 1;
                if (D_8006929C.table != NULL) {
                    model = D_8006929C.table->models[c];
                    if (model != NULL) {
                        func_80008F30(list, func_8001B7C0, slot + 1, model->info->layer);
                    }
                }
                slot++;
                break;
            }
        }
        cursor = D_80079478;
    }
    func_8000DB20(res->nodes, list);
    res->drawn = 1;
    res->x = owner->x;
    res->y = owner->y;
    func_80008F30(list, func_8001B5C0, (s32)owner, res->depth);
}
