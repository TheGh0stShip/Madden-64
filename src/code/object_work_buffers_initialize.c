#include "types.h"

/* IJG libjpeg jdphuff.c jinit_phuff_decoder(). */

typedef struct jpeg_decompress_struct *j_decompress_ptr;
typedef struct jpeg_common_struct *j_common_ptr;

struct jpeg_memory_mgr {
    void *(*alloc_small)(j_common_ptr cinfo, s32 pool_id, u32 sizeofobject);
};

typedef struct d_derived_tbl d_derived_tbl;

typedef struct {
    void (*start_pass)(j_decompress_ptr cinfo);
    s32 (*decode_mcu)(j_decompress_ptr cinfo, void *MCU_data);
    u32 get_buffer;
    s32 bits_left;
    s32 printed_eod_warning;
    u32 EOBRUN;
    s32 last_dc_val[4];
    u32 restarts_to_go;
    d_derived_tbl *derived_tbls[4];
    d_derived_tbl *ac_derived_tbl;
} phuff_entropy_decoder;

typedef phuff_entropy_decoder *phuff_entropy_ptr;

struct jpeg_decompress_struct {
    void *err;
    struct jpeg_memory_mgr *mem;
    u8 pad008[0x20 - 0x8];
    s32 num_components;
    u8 pad024[0xA0 - 0x24];
    s32 (*coef_bits)[64];
    u8 pad0A4[0x1B8 - 0xA4];
    void *entropy;
};

extern void func_80059A78(j_decompress_ptr cinfo); /* start_pass_phuff_decoder */

void object_work_buffers_initialize(j_decompress_ptr cinfo)
{
    phuff_entropy_ptr entropy;
    s32 *coef_bit_ptr;
    s32 ci, i;

    entropy = (phuff_entropy_ptr)(*cinfo->mem->alloc_small)(
        (j_common_ptr)cinfo, 1, sizeof(phuff_entropy_decoder));
    cinfo->entropy = entropy;
    entropy->start_pass = func_80059A78;

    for (i = 0; i < 4; i++) {
        entropy->derived_tbls[i] = 0;
    }

    cinfo->coef_bits = (s32 (*)[64])(*cinfo->mem->alloc_small)(
        (j_common_ptr)cinfo, 1, cinfo->num_components * 64 * sizeof(s32));
    coef_bit_ptr = &cinfo->coef_bits[0][0];
    for (ci = 0; ci < cinfo->num_components; ci++) {
        for (i = 0; i < 64; i++) {
            *coef_bit_ptr++ = -1;
        }
    }
}
