#include "types.h"

typedef struct FileResource {
    void *header_copy;
    void *pixel_data;
    void *palette;
    u16 tile_type;
    u16 width;
    u16 height;
    u16 columns;
    u16 rows;
    u16 x;
    u16 y;
    u16 total_width;
    u16 total_height;
    u16 stride;
    void *extra_palette;
    u8 pad24[8];
    s32 file;
    u8 pad30[8];
    u16 field38;
    s16 group;
    u16 field3C;
} FileResource;

typedef struct {
    u16 pixel_offset;
    u16 width;
    u16 height;
    u16 tag;
} ResourceHeader;

typedef struct {
    s32 bytes;
    u16 columns;
    u16 rows;
} ResourcePixels;

typedef struct {
    u16 flags;
    u16 colors;
    u16 tile_type;
    u16 values[1];
} ResourcePalette;

extern u16 D_80085BF8;
extern s16 D_80087750;
extern void *D_8008A700;
extern const u8 D_800009C0[];

extern u8 *func_80035D7C(u16 handle, s32 file);
extern void func_80035F88(u16 handle, s32 file);
extern s32 func_8002E628(const u8 *left, const u8 *right);
extern void func_80017650(FileResource *item, s16 group, s16 x, s16 y, s16 mode,
                         u8 *source, void *pixels);
extern u32 func_80035598(u16 handle, s32 file);
extern void *func_80032E00(s32 pool, u32 bytes);
extern void func_80031AB8(u8 *compressed, u8 *output);
extern void func_8002E17C(void *destination, const void *source, u32 bytes);
extern void *func_80033298(void *handle);
extern void func_80032F3C(s32 pool, void *buffer);

FileResource *resource_file_load(FileResource *destination, s32 file, s16 group, u16 x,
                                u16 y, s16 mode, u32 flags_arg, FileResource *copy_from,
                                void *pixels, void *palette)
{
    s16 flags = (s16)flags_arg;
    FileResource *item;
    u8 *source;
    u8 *temporary = 0;
    s16 temporary_used = 0;
    s16 copy_allowed = 1;
    u32 capacity;
    ResourceHeader *header;
    u16 offset;
    ResourcePixels *image;
    ResourcePalette *colors;
    u32 total_width, total_height;

    if (flags_arg & 0x2000) {
        source = (u8 *)file;
    } else if (flags_arg & 0x40) {
        source = func_80035D7C(D_80085BF8, file);
        copy_allowed = 0;
    } else {
        source = func_80035D7C(D_80085BF8, file);
    }

    item = destination;
    if (func_8002E628(D_800009C0, source + 6) == 0) {
        func_80017650(item, group, (s16)x, (s16)y, mode, source, pixels);
        goto release_file;
    }

    item->group = group;
    item->file = file;
    item->field38 = 0;
    item->field3C = 0;
    if (copy_allowed == 1) {
        if (flags & 0x10) {
            goto expand;
        }
        if (flags & 1) {
            goto expand;
        }
        if (flags & 0x2000) {
            goto expand;
        }
    }
    goto read_image;

expand:
    {
        capacity = 0x2800;
        if (!(flags & 0x2000)) {
            capacity = func_80035598(D_80085BF8, file) * 2;
        }
        offset = ((ResourceHeader *)source)->pixel_offset;
        image = (ResourcePixels *)(source + offset);
        if (offset != 0) {
            goto pixels_ready;
        }
        temporary_used = 1;
        temporary = func_80032E00(0, capacity);
        func_80031AB8(source + 2, temporary);
        source = temporary;
    }

read_image:
    image = (ResourcePixels *)(source + ((ResourceHeader *)source)->pixel_offset);
pixels_ready:
    header = (ResourceHeader *)source;
    colors = (ResourcePalette *)((u8 *)image + image->bytes);
    item->tile_type = colors->tile_type;
    item->width = header->width;
    item->height = header->height;
    item->columns = image->columns;
    item->rows = image->rows;
    total_width = (u32)item->width * item->columns;
    item->x = x;
    total_height = (u32)item->height * item->rows;
    item->total_width = total_width;
    item->y = y;
    item->header_copy = 0;
    item->stride = item->total_width;
    item->total_height = total_height;
    if (header->tag != 0xFFFF) {
        item->header_copy = func_80032E00(0, header->pixel_offset - 6);
        func_8002E17C(item->header_copy, source + 6, header->pixel_offset - 6);
    }
    if (flags & 0x80) {
        item->pixel_data = pixels;
    } else {
        item->pixel_data = func_80032E00(0, image->bytes - 8);
    }
    func_8002E17C(item->pixel_data, (u8 *)image + 8, image->bytes - 8);

    item->palette = 0;
    if (flags & 8) {
        item->palette = copy_from->palette;
    } else {
        if (group == -1 && D_80087750 != -1) {
            goto extra;
        }
        if (flags & 0x4000) {
            item->palette = palette;
        } else if (colors->colors != 0) {
            item->palette = func_80032E00(0, colors->colors * 2);
            func_8002E17C(item->palette, colors->values, colors->colors * 2);
        }
    }

extra:
    if (flags & 0x400) {
        item->extra_palette = func_80033298(D_8008A700);
        func_8002E17C(item->extra_palette, colors->values, colors->colors * 2);
    }
    if (temporary_used == 1) {
        func_80032F3C(0, temporary);
    }

release_file:
    if (!(flags & 0x2010)) {
        func_80035F88(D_80085BF8, file);
    }
    return item;
}
