#include "types.h"

typedef struct {
    s32 address;
    s32 unpacked_size;
    s32 packed_size;
} PackedRecord;

typedef struct {
    PackedRecord *records;
    u8 **outputs;
    u8 *flags;
    s32 device;
    u32 record_count;
    s32 source;
} PoolRegion;

extern PoolRegion D_8008B078[];
extern s32 D_8008617C;

extern u32 memory_arena_process(s16 pool, u32 size, u32 alignment);
extern s32 func_80036628(s32 device, s32 address, s32 mode);
extern s32 func_800365B8(void *device, void *buffer, s32 size);
extern void memory_pool_block_resize(u32 pool, u32 address);

void memory_pool_process(u16 region_id, s32 index)
{
    u32 mask = 0x7FFFFFFF;
    s32 output_size = 0;
    s32 device;
    PackedRecord *records;
    s32 address;
    u32 packed_size;
    u8 *destination;
    u32 remaining;
    u8 *buffer;

    device = D_8008B078[(u16)region_id].device;
    records = D_8008B078[(u16)region_id].records;
    packed_size = records[index].packed_size;
    address = records[index].address;
    destination = D_8008B078[(u16)region_id].outputs[index];
    remaining = packed_size & mask;
    func_80036628(device, address, 0);
    buffer = (u8 *)memory_arena_process(0, 0x1000, 0x10);

    if (remaining != 0) {
        do {
            u32 amount;
            u32 consumed;
            u8 *cursor;
            u32 control;
            u32 stride;

            if (remaining > 0x1000) {
                amount = 0x1000;
                remaining -= 0x1000;
            } else {
                amount = remaining;
                remaining = 0;
            }
            device = (u16)region_id;
            stride = device * sizeof(PoolRegion);
            func_800365B8((void *)((PoolRegion *)((u8 *)D_8008B078 + stride))->device, buffer, amount);
            D_8008617C += 0x1000;
            /* The stream starts with a five-byte header. */
            consumed = output_size == 0 ? 5 : 0;
            cursor = buffer + consumed;
            control = *cursor;
            if (control != 0) {
                u32 literal_flag = 0x80;
                u32 first = 0;
                u8 *running_cursor = cursor;

                do {
                    u32 mode;
                    u8 index;

                    if (consumed >= 0x1000) {
                        break;
                    }
                    running_cursor++;
                    mode = control & 0x80;
                    consumed++;
                    if (mode != 0) {
                        if (mode == literal_flag) {
                            u32 count = control & 0x7F;
                            index = 0;
                            if (first < count) {
                                u8 *out = (u8 *)((u32)output_size + (u32)destination);
                                u8 *literal = (u8 *)((u32)consumed + (u32)buffer);
                                do {
                                    u8 value = *literal;
                                    literal++;
                                    running_cursor++;
                                    consumed++;
                                    output_size++;
                                    index++;
                                    *out = value;
                                    out++;
                                } while ((u8)index < count);
                            }
                        }
                    } else {
                        /* Back-references store their distance low byte first. */
                        u32 lo = running_cursor[0];
                        u32 hi = running_cursor[1] << 8;
                        s32 start;
                        u32 token_count;
                        running_cursor += 2;
                        consumed += 2;
                        index = 0;
                        start = lo + hi;
                        token_count = (u8)control;
                        start = output_size - start;
                        if (mode < token_count) {
                            u32 count = token_count;
                            u8 *out = (u8 *)((u32)output_size + (u32)destination);
                            do {
                                u8 value = destination[start + index];
                                output_size++;
                                index++;
                                *out = value;
                                out++;
                            } while ((u8)index < count);
                        }
                    }
                    control = *running_cursor;
                } while (control != 0);
            }
        } while (remaining != 0);
    }
    memory_pool_block_resize(0, (u32)buffer);
}
