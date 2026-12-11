#include "types.h"

/* IJG libjpeg jdphuff.c process_restart(). */

typedef struct jpeg_decompress_struct *j_decompress_ptr;

struct jpeg_marker_reader {
    void (*reset_marker_reader)(j_decompress_ptr cinfo);
    s32 (*read_markers)(j_decompress_ptr cinfo);
    s32 (*read_restart_marker)(j_decompress_ptr cinfo);
    s32 (*process_COM)(j_decompress_ptr cinfo);
    s32 (*process_APPn[16])(j_decompress_ptr cinfo);
    s32 saw_SOI;
    s32 saw_SOF;
    s32 next_restart_num;
    u32 discarded_bytes;
};

typedef struct {
    u32 get_buffer;
    s32 bits_left;
    s32 printed_eod_warning;
} bitread_perm_state;

typedef struct {
    u32 EOBRUN;
    s32 last_dc_val[4];
} savable_state;

typedef struct {
    void (*start_pass)(j_decompress_ptr cinfo);
    s32 (*decode_mcu)(j_decompress_ptr cinfo, void *MCU_data);
    bitread_perm_state bitstate;
    savable_state saved;
    u32 restarts_to_go;
} phuff_entropy_decoder;

typedef phuff_entropy_decoder *phuff_entropy_ptr;

struct jpeg_decompress_struct {
    u8 pad000[0x114];
    u32 restart_interval;
    u8 pad118[0x144 - 0x118];
    s32 comps_in_scan;
    u8 pad148[0x1B4 - 0x148];
    struct jpeg_marker_reader *marker;
    void *entropy;
};

s32 object_state_finalize(j_decompress_ptr cinfo)
{
    phuff_entropy_ptr entropy = (phuff_entropy_ptr)cinfo->entropy;
    s32 ci;

    cinfo->marker->discarded_bytes += entropy->bitstate.bits_left / 8;
    entropy->bitstate.bits_left = 0;

    if (!(*cinfo->marker->read_restart_marker)(cinfo)) {
        return 0;
    }

    for (ci = 0; ci < cinfo->comps_in_scan; ci++) {
        entropy->saved.last_dc_val[ci] = 0;
    }
    entropy->saved.EOBRUN = 0;

    entropy->restarts_to_go = cinfo->restart_interval;

    entropy->bitstate.printed_eod_warning = 0;

    return 1;
}
