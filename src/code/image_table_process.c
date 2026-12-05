/*
 * Adapted from create_colormap() and the trace macros in IJG libjpeg 6a.
 * Copyright (C) 1991-1996, Thomas G. Lane.
 * This code is based in part on the work of the Independent JPEG Group.
 * See the unmodified IJG README in docs/licenses/libjpeg-6a-README.
 *
 * This adaptation uses the linked target ABI declarations and keeps the
 * two neighboring helper routines as external calls.
 */
#include "types.h"

typedef struct jpeg_decompress_struct *j_decompress_ptr;
typedef struct jpeg_common_struct *j_common_ptr;
typedef struct jpeg_error_mgr {
    void (*error_exit)(j_common_ptr);
    void (*emit_message)(j_common_ptr, s32);
    void *other[3];
    s32 msg_code;
    union { s32 i[8]; char s[80]; } msg_parm;
} jpeg_error_mgr;
typedef struct jpeg_memory_mgr {
    void *alloc_small;
    void *alloc_large;
    u8 **(*alloc_sarray)(j_common_ptr, s32, u32, u32);
} jpeg_memory_mgr;
typedef struct {
    void *pub[4];
    u8 **sv_colormap;
    s32 sv_actual;
    u8 **colorindex;
    s32 is_padded;
    s32 Ncolors[4];
} my_cquantizer;
struct jpeg_decompress_struct {
    jpeg_error_mgr *err;
    jpeg_memory_mgr *mem;
    u8 pad008[0x70];
    s32 out_color_components;
    u8 pad07C[0x14C];
    my_cquantizer *cquantize;
};
struct jpeg_common_struct { jpeg_error_mgr *err; jpeg_memory_mgr *mem; };

typedef u8 JSAMPLE;
typedef u8 **JSAMPARRAY;
typedef u32 JDIMENSION;
typedef my_cquantizer *my_cquantize_ptr;

enum { JPOOL_IMAGE = 1, JTRC_QUANT_3_NCOLORS = 0x5D, JTRC_QUANT_NCOLORS = 0x5E };

extern s32 image_table_finalize(j_decompress_ptr, s32 *);
extern s32 func_800600E0(j_decompress_ptr, s32, s32, s32);

#define MAKESTMT(stuff) do { stuff } while (0)
#define TRACEMS1(cinfo,lvl,code,p1)  \
  ((cinfo)->err->msg_code = (code), \
   (cinfo)->err->msg_parm.i[0] = (p1), \
   (*(cinfo)->err->emit_message) ((j_common_ptr) (cinfo), (lvl)))
#define TRACEMS4(cinfo,lvl,code,p1,p2,p3,p4)  \
  MAKESTMT(int * _mp = (cinfo)->err->msg_parm.i; \
	   _mp[0] = (p1); _mp[1] = (p2); _mp[2] = (p3); _mp[3] = (p4); \
	   (cinfo)->err->msg_code = (code); \
	   (*(cinfo)->err->emit_message) ((j_common_ptr) (cinfo), (lvl)); )

void image_table_process(j_decompress_ptr cinfo)
{
  my_cquantize_ptr cquantize = (my_cquantize_ptr) cinfo->cquantize;
  JSAMPARRAY colormap;		/* Created colormap */
  int total_colors;		/* Number of distinct output colors */
  int i,j,k, nci, blksize, blkdist, ptr, val;

  /* Select number of colors for each component */
  total_colors = image_table_finalize(cinfo, cquantize->Ncolors);

  /* Report selected color counts */
  if (cinfo->out_color_components == 3)
    TRACEMS4(cinfo, 1, JTRC_QUANT_3_NCOLORS,
	     total_colors, cquantize->Ncolors[0],
	     cquantize->Ncolors[1], cquantize->Ncolors[2]);
  else
    TRACEMS1(cinfo, 1, JTRC_QUANT_NCOLORS, total_colors);

  /* Allocate and fill in the colormap. */
  /* The colors are ordered in the map in standard row-major order, */
  /* i.e. rightmost (highest-indexed) color changes most rapidly. */

  colormap = (*cinfo->mem->alloc_sarray)
    ((j_common_ptr) cinfo, JPOOL_IMAGE,
     (JDIMENSION) total_colors, (JDIMENSION) cinfo->out_color_components);

  /* blksize is number of adjacent repeated entries for a component */
  /* blkdist is distance between groups of identical entries for a component */
  blkdist = total_colors;

  for (i = 0; i < cinfo->out_color_components; i++) {
    /* fill in colormap entries for i'th color component */
    nci = cquantize->Ncolors[i]; /* # of distinct values for this color */
    blksize = blkdist / nci;
    for (j = 0; j < nci; j++) {
      /* Compute j'th output value (out of nci) for component */
      val = func_800600E0(cinfo, i, j, nci-1);
      /* Fill in all colormap entries that have this value of this component */
      for (ptr = j * blksize; ptr < total_colors; ptr += blkdist) {
	/* fill in blksize entries beginning at ptr */
	for (k = 0; k < blksize; k++)
	  colormap[i][ptr+k] = (JSAMPLE) val;
      }
    }
    blkdist = blksize;		/* blksize of this color is blkdist of next */
  }

  /* Save the colormap in private storage,
   * where it will survive color quantization mode changes.
   */
  cquantize->sv_colormap = colormap;
  cquantize->sv_actual = total_colors;
}
