#include "types.h"

typedef struct {
    u8 pad00[8];
    u16 unk08;
    u16 unk0A;
    u8 unk0C;
} Unk800AB5D4_C;

typedef struct {
    u8 pad00[0xC];
    Unk800AB5D4_C *unk0C;
} Unk800AB5D4_24;

typedef struct {
    u8 pad00[0x14];
    u32 unk14;
} Unk800AB5D4_38;

typedef struct {
    u8 pad00[0x24];
    Unk800AB5D4_24 *unk24;
    u8 pad28[0x10];
    Unk800AB5D4_38 *unk38;
} Unk800AB5D4_0;

typedef struct {
    u8 pad00[0x14];
    void *unk14;
    void *unk18;
    u8 pad1C[0x28];
    void *unk44;
} Unk800AB5D4_Ctx;

Unk800AB5D4_Ctx *func_800DD634(void);
void func_800DB44C(Unk800AB5D4_C *arg0, s32 *arg1, s32 *arg2, s32 *arg3);
void func_80016FE4(void *arg0);
void func_80016FF4(void *arg0);
void func_800DF6EC(void);
void func_80017B80(void *arg0);
void func_80017C24(void *arg0);
void func_800AB088(Unk800AB5D4_0 *arg0, s16 arg1, s32 arg2);
void func_800DB0AC(Unk800AB5D4_C *arg0, s32 arg1, s32 arg2);
void func_800DB478(Unk800AB5D4_C *arg0);
void func_800AACA8(Unk800AB5D4_38 *arg0, s32 arg1, Unk800AB5D4_0 *arg2);
void func_800D63B4(Unk800AB5D4_0 *arg0);
void func_800DF72C(void);
void func_800DD4B8(void);

extern s16 D_800C5016;
extern u8 D_800C509E[];
extern void *D_800C48B8[];
extern s8 D_800C5C39;

void func_800AB5D4(void *arg0, s32 arg1, s32 arg2) {
    Unk800AB5D4_0 *self = arg0;
    Unk800AB5D4_C *obj;
    Unk800AB5D4_Ctx *ctx;
    void *old;
    s32 a, b, c;

    ctx = func_800DD634();
    obj = self->unk24->unk0C;
    func_800DB44C(obj, &a, &b, &c);
    func_80016FE4(ctx->unk14);
    func_80016FE4(ctx->unk18);
    if (obj->unk0A == 0) {
        func_80016FF4(ctx->unk14);
    }
    if (obj->unk0A + obj->unk0C == obj->unk08) {
        func_80016FF4(ctx->unk18);
    }
    switch ((s16)arg2) {
        case 2:
            func_800DF6EC();
            if (D_800C5016 > 0) {
                D_800C5016--;
            } else {
                D_800C5016 = 29;
            }
            old = ctx->unk44;
            ctx->unk44 = D_800C48B8[D_800C509E[D_800C5016]];
            func_80017B80(ctx->unk44);
            func_80016FE4(ctx->unk44);
            func_80017C24(old);
            func_800AB088(self, D_800C5016, 1);
            func_800DB0AC(obj, 0, 0);
            obj->unk08 = D_800C5C39;
            obj->unk0C = 8;
            obj->unk0A = 0;
            if (D_800C5C39 < 8) {
                obj->unk08 = 8;
            }
            func_800DB478(obj);
            break;
        case 3:
            func_800DF6EC();
            if (D_800C5016 < 29) {
                D_800C5016++;
            } else {
                D_800C5016 = 0;
            }
            old = ctx->unk44;
            ctx->unk44 = D_800C48B8[D_800C509E[D_800C5016]];
            func_80017B80(ctx->unk44);
            func_80016FE4(ctx->unk44);
            func_80017C24(old);
            func_800AB088(self, D_800C5016, 1);
            func_800DB0AC(obj, 0, 0);
            obj->unk08 = D_800C5C39;
            obj->unk0C = 8;
            obj->unk0A = 0;
            if (D_800C5C39 < 8) {
                obj->unk08 = 8;
            }
            func_800DB478(obj);
            break;
        case 13:
            func_800AACA8(self->unk38, 0, self);
            self->unk38->unk14 &= ~1;
            break;
        case 12:
            func_800D63B4(self);
            break;
        case 8:
        case 28:
            func_800DF72C();
            func_800DD4B8();
            break;
    }
}
