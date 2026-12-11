#include "types.h"

typedef u16 histcell;
typedef histcell *histptr;
typedef histcell hist1d[32];
typedef hist1d *hist2d;
typedef hist2d *hist3d;

typedef struct TexelLookupOwner {
    u8 pad00[0x18];
    hist3d histogram;
} TexelLookupOwner;

typedef struct TexelIndexContext {
    u8 pad000[0x70];
    u32 output_width;
    u8 pad074[0x154];
    TexelLookupOwner *cquantize;
} TexelIndexContext;

void indexed_texel_increment(TexelIndexContext *cinfo, u8 **input_buf,
                             u8 **output_buf, s32 num_rows)
{
    TexelLookupOwner *cquantize = cinfo->cquantize;
    u8 *ptr;
    histptr histp;
    hist3d histogram = cquantize->histogram;
    s32 row;
    u32 col;
    u32 width = cinfo->output_width;

    for (row = 0; row < num_rows; row++) {
        ptr = input_buf[row];
        for (col = width; col > 0; col--) {
            histp = &histogram[ptr[0] >> 3][ptr[1] >> 2][ptr[2] >> 3];
            if (++(*histp) <= 0)
                (*histp)--;
            ptr += 3;
        }
    }
}
