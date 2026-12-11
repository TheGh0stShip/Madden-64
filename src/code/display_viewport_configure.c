#include "types.h"

extern const f32 D_800006A0;
extern const f32 D_800006A4;

typedef struct DisplayViewport {
    u8 pad0[0xA];
    s16 right;              /* 0x00A */
    s16 bottom;             /* 0x00C */
    u8 pad1[0x1F8 - 0xE];
    u16 x;                  /* 0x1F8 */
    u16 y;                  /* 0x1FA */
    u16 width;              /* 0x1FC */
    u16 height;             /* 0x1FE */
    u8 pad2[0x218 - 0x200];
    s16 scale[4];           /* 0x218 */
    s16 trans[2];           /* 0x220 */
    s16 extra[2];           /* 0x224 */
    f32 scale_f[2];         /* 0x228 */
    f32 trans_f[2];         /* 0x230 */
} DisplayViewport;

void display_viewport_configure(DisplayViewport* vp) {
    u16 width = vp->width;
    u16 x = vp->x;
    u16 y = vp->y;
    u16 height = vp->height;
    s16 cx;
    s16 cy;

    vp->scale[0] = 0x280;
    vp->scale[1] = 0x1E0;
    vp->scale[2] = 0x3FF;
    vp->right = x + width;
    vp->bottom = y + height;
    cx = x + width / 2;
    cy = vp->y + vp->height / 2;
    vp->scale[3] = 0;
    vp->extra[0] = 0;
    vp->extra[1] = 0;
    vp->scale_f[0] = D_800006A0;
    vp->scale_f[1] = D_800006A4;
    vp->trans_f[0] = cx;
    vp->trans_f[1] = cy;
    vp->trans[0] = cx << 2;
    vp->trans[1] = cy << 2;
}
