#include "types.h"

typedef struct {
    u32 w0;
    u32 w1;
} Gfx;

typedef struct Mtx {
    s32 m[16];
} Mtx;

typedef struct DisplayContext {
    u8 pad0[6];
    u8 red;
    u8 green;
    u8 blue;
    u8 pad9;
    u16 width;
    u16 height;
    u8 padE[2];
    s16 rec0;
    s16 rec1;
    s16 rec2;
    u8 pad16[2];
    s16 vx;
    s16 vy;
    s16 vz;
    u8 pad1E[0x28 - 0x1E];
    f32 combined[4][4];
    Mtx view;
    Mtx ortho;
    Mtx modelview[2];
    Mtx position[2];
    u16 unk_1E8;
    s16 unk_1EA;
    u8 pad1EC[4];
    void (*callback)(struct DisplayContext *);
    u8 pad1F4[4];
    u16 unk_1F8;
    u16 unk_1FA;
    u8 pad1FC[0x206 - 0x1FC];
    u16 flags;
    u8 pad208[0x218 - 0x208];
    u8 hudBuffer[1];
} DisplayContext;

void func_8000A3C0(s32);
void func_80009E14(s32);
void display_combine_mode_set(s32, u16, u16, u16, u16);
void func_8000A8FC(s32);
void func_8000A940(s32);
void func_8000A874(s32);
void func_8000A984(s32);
void func_8000A8B8(s32);
void func_8000A830(s32);
void func_8000A270(s32);
void func_80009E58(s32);
void func_8000A63C(s32, s32);
void func_8000A22C(s32);
void func_8000B008(s32);
void display_texture_parameters_set(s32, s32, s32, s32, s32);
void func_8000AFA8(s32);
void func_8000A1EC(s32);
void func_8000B140(u16);
void func_8000ADC0(s32);
void func_8000DDF0(void);
void func_8002CAA0(void);
void gameplay_record_update_primary(s32);
void gameplay_record_update_secondary(s32);
void gameplay_record_update_tertiary(s32);
void matrix_stack_transform_vector(s32 *);
void matrix_stack_export_fixed(Mtx *);
void object_display_segment_emit(DisplayContext *);
void object_display_segment_enable(DisplayContext *);
void guOrtho(Mtx *, f32, f32, f32, f32, f32, f32, f32);
void guPosition(Mtx *, f32, f32, f32, f32, f32, f32, f32);
void guMtxL2F(f32[4][4], Mtx *);
void guMtxCatF(f32[4][4], f32[4][4], f32[4][4]);

extern Gfx *D_80084F5C;
extern s32 D_80085294;
extern s16 D_80088634;
extern u32 D_800886F0;
extern u32 D_8008A068[];
extern u16 D_8008AFD4;
extern const f32 D_80000690;
extern const f32 D_80000694;
extern const f32 D_80000698;
extern const f32 D_8000069C;

/*
 * display_frame_build: emit the display-list setup for a frame (clear and colour images, fill
 * rectangle, optional background colour) and, when the context asks for 3D, set up the
 * ortho/position matrices and the combined view-model matrix before emitting segments.
 */
void display_frame_build(DisplayContext *ctx) {
    Gfx *g;
    s32 vector[3];
    f32 viewF[4][4];
    f32 modelF[4][4];
    u32 color;

    g = D_80084F5C++;
    g->w0 = 0xE7000000;
    g->w1 = 0;
    func_8000A3C0(0);
    func_80009E14(0x800000);
    display_combine_mode_set(0, ctx->unk_1F8, ctx->unk_1FA, ctx->width, ctx->height);
    func_8000A8FC(0);
    func_8000A940(0);
    func_8000A874(0);
    func_8000A984(0x80000);
    func_8000A8B8(0x2000);
    func_8000A830(0xC00);

    g = D_80084F5C++;
    g->w0 = 0xFCFFFFFF;
    g->w1 = 0xFFFE793C;

    func_8000A270(0);
    func_80009E58(0);
    func_8000A63C(0x0C084000, 0x03024000);
    func_8000A22C(0xC0);

    g = D_80084F5C++;
    g->w0 = 0xE7000000;
    g->w1 = 0;
    g = D_80084F5C++;
    g->w0 = 0x03800010;
    g->w1 = (u32)ctx->hudBuffer & 0x1FFFFFFF;

    func_8000B008(0x1F3204);
    display_texture_parameters_set(0, 0, 0, 0, 0);
    func_8000AFA8(0x204);

    g = D_80084F5C++;
    g->w0 = ((D_80088634 - 1) & 0xFFF) | 0xFF100000;
    g->w1 = D_800886F0 & 0x1FFFFFFF;
    func_8000A3C0(0x300000);
    func_8000A1EC(0xFFFCFFFC);

    g = D_80084F5C++;
    g->w0 = 0xF6000000 | (((ctx->width - 1) & 0x3FF) << 14) | (((ctx->height - 1) & 0x3FF) * 4);
    g->w1 = ((ctx->unk_1F8 & 0x3FF) << 14) | ((ctx->unk_1FA & 0x3FF) * 4);
    g = D_80084F5C++;
    g->w0 = 0xE7000000;
    g->w1 = 0;
    g = D_80084F5C++;
    g->w0 = ((D_80088634 - 1) & 0xFFF) | 0xFF100000;
    g->w1 = D_8008A068[D_80085294] & 0x1FFFFFFF;
    g = D_80084F5C++;
    g->w0 = 0xFE000000;
    g->w1 = D_800886F0 & 0x1FFFFFFF;

    if (ctx->flags & 0x10) {
        color = ((ctx->red << 8) & 0xF800) | ((ctx->green << 3) & 0x7C0) | ((ctx->blue >> 2) & 0x3E) | 1;
        func_8000A1EC(color | (color << 16));
        g = D_80084F5C++;
        g->w0 = 0xF6000000 | (((ctx->width - 1) & 0x3FF) << 14) | (((ctx->height - 1) & 0x3FF) * 4);
        g->w1 = ((ctx->unk_1F8 & 0x3FF) << 14) | ((ctx->unk_1FA & 0x3FF) * 4);
        g = D_80084F5C++;
        g->w0 = 0xE7000000;
        g->w1 = 0;
    }
    func_80009E14(0);
    ctx->unk_1EA = 2;
    guOrtho(&ctx->ortho, -160.0f, 160.0f, 120.0f, D_80000690, 0.0f, D_80000694, D_80000698);
    guPosition(&ctx->position[D_8008AFD4], 0.0f, 0.0f, 0.0f, D_80000698, 0.0f, 0.0f, D_8000069C);
    if (ctx->flags & 0x200) {
        if (ctx->callback != 0) {
            ctx->callback(ctx);
        }
        func_8002CAA0();
        gameplay_record_update_primary(ctx->rec0);
        gameplay_record_update_secondary(ctx->rec1);
        gameplay_record_update_tertiary(ctx->rec2);
        vector[0] = (-ctx->vx) << 16;
        vector[1] = (-ctx->vy) << 16;
        vector[2] = (-ctx->vz) << 16;
        matrix_stack_transform_vector(vector);
        matrix_stack_export_fixed(&ctx->modelview[D_8008AFD4]);
        guMtxL2F(viewF, &ctx->view);
        guMtxL2F(modelF, &ctx->modelview[D_8008AFD4]);
        guMtxCatF(modelF, viewF, ctx->combined);
        object_display_segment_emit(ctx);
        func_8000DDF0();
        func_8000B140(ctx->unk_1E8);
        func_8000ADC0(2);
        return;
    }
    object_display_segment_enable(ctx);
}
