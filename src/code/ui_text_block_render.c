#include "types.h"

typedef struct { u8 pad[0x1A]; s16 w; s16 h; } TextInfo;
typedef struct { u8 pad[8]; TextInfo *info; } TextObj;
typedef struct {
    void **ptrs;
    u8 pad04[6];
    u16 unkA;
    u8 pad0C[0xC];
    s32 unk18;
    u16 unk1C;
    u8 pad1E[2];
    u8 *flags8;
    u8 *flags4;
    TextObj **objs4;
    TextObj **objs8;
} TextBlock;
typedef struct { void **ptrs; s32 unk4; u16 tbl[4]; } TextTable;
extern u8 *D_80079478;
extern s16 D_80079514;
extern s16 D_80079518;
extern TextTable D_80069298;
extern u16 D_800692A0[];
typedef struct {
    s16 unk0; s16 unk2; s16 unk4; s16 unk6; s16 unk8;
    u8 padA[0x12];
    void *text;
    u16 pal;
} TextParams;
extern TextParams D_800692B8;

s32 func_8001C670(void);
s32 func_8001CA44(void);
TextObj *func_8000D740(s32, s32, TextParams *);
void func_80017CA4(TextObj *, s32);
void func_80017000(TextObj *, s32, s32);
void func_80016FE4(TextObj *);

void ui_text_block_render(TextBlock *arg0) {
    u8 type;
    s32 idx;
    u16 align;
    u16 idx3;
    u16 color;
    s32 f;
    TextObj *obj;
    TextInfo *info;

    type = *D_80079478;
    align = type & 0x60;
    align >>= 5;
    idx3 = type & 3;
    if (type & 0x10) {
        D_80079478++;
        color = *D_80079478;
        D_80079478++;
    } else {
        D_80079478++;
        color = 0;
    }
    D_80079514 = func_8001C670();
    D_80079518 = func_8001CA44();
    D_800692B8.unk6 = 0;
    D_800692B8.unk8 = 0;
    switch (type & 0xC) {
    case 0:
        D_800692B8.pal = D_800692A0[idx3];
        D_800692B8.text = D_80079478 + 1;
        D_800692B8.unk4 = arg0->unk1C - 2;
        D_80079478 += *D_80079478 + 1;
        if (arg0->unkA == 0) {
            type = *D_80079478;
            *D_80079478 = 0;
            obj = func_8000D740(arg0->unk18, 0, &D_800692B8);
            info = obj->info;
            switch (align) {
            case 1: D_80079514 -= info->w / 2; break;
            case 2: D_80079514 -= info->w; break;
            }
            D_80079518 -= info->h;
            func_80017CA4(obj, color);
            func_80017000(obj, D_80079514, D_80079518);
            func_80016FE4(obj);
            *D_80079478 = type;
        }
        return;
    case 4:
        if (D_80069298.ptrs) {
            idx = (u8)(*D_80079478 + 1);
            if (D_80069298.ptrs[idx]) {
                f = arg0->flags4[idx];
                if (!(f & 0x80)) {
                    if (f & 0x20) color = (u8)(f & 0xF);
                    D_800692B8.pal = D_80069298.tbl[idx3];
                    D_800692B8.text = D_80069298.ptrs[idx];
                    D_800692B8.unk4 = arg0->unk1C - 2;
                    obj = func_8000D740(arg0->unk18, 0, &D_800692B8);
                    arg0->objs4[idx] = obj;
                    arg0->flags4[idx] |= 0x80;
                    info = obj->info;
                    switch (align) {
                    case 1: D_80079514 -= info->w / 2; break;
                    case 2: D_80079514 -= info->w; break;
                    }
                    D_80079518 -= info->h;
                    func_80017000(obj, D_80079514, D_80079518);
                    func_80017CA4(obj, color);
                    func_80016FE4(obj);
                } else if (f & 0x40) {
                    if (f & 0x20) color = (u8)(f & 0xF);
                    arg0->flags4[idx] = f & 0xBF;
                    obj = arg0->objs4[idx];
                    info = obj->info;
                    switch (align) {
                    case 1: D_80079514 -= info->w / 2; break;
                    case 2: D_80079514 -= info->w; break;
                    }
                    D_80079518 -= info->h;
                    func_80017000(obj, D_80079514, D_80079518);
                    func_80017CA4(obj, color);
                }
            }
        }
        D_80079478++;
        return;
    case 8:
        if (arg0->ptrs) {
            idx = (u8)(*D_80079478 + 1);
            if (arg0->ptrs[idx]) {
                f = arg0->flags8[idx];
                if (!(f & 0x80)) {
                    if (f & 0x20) color = (u8)(f & 0xF);
                    D_800692B8.pal = D_800692A0[idx3];
                    D_800692B8.text = arg0->ptrs[*D_80079478 + 1];
                    D_800692B8.unk4 = arg0->unk1C - 2;
                    obj = func_8000D740(arg0->unk18, 0, &D_800692B8);
                    arg0->objs8[idx] = obj;
                    arg0->flags8[idx] |= 0x80;
                    info = obj->info;
                    switch (align) {
                    case 1: D_80079514 -= info->w / 2; break;
                    case 2: D_80079514 -= info->w; break;
                    }
                    D_80079518 -= info->h;
                    func_80017000(obj, D_80079514, D_80079518);
                    func_80017CA4(obj, color);
                    func_80016FE4(obj);
                } else if (f & 0x40) {
                    if (f & 0x20) color = (u8)(f & 0xF);
                    arg0->flags8[idx] = f & 0xBF;
                    obj = arg0->objs8[idx];
                    info = obj->info;
                    switch (align) {
                    case 1: D_80079514 -= info->w / 2; break;
                    case 2: D_80079514 -= info->w; break;
                    }
                    D_80079518 -= info->h;
                    func_80017000(obj, D_80079514, D_80079518);
                    func_80017CA4(obj, color);
                }
            }
        }
        D_80079478++;
        return;
    }
}
