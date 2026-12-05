#include "types.h"

s32 decode_lz_type_1(u8 *source, u8 *destination)
{
    u32 control = source[5];
    s32 output_size = 0;
    s32 input_offset = 5;

    if (control != 0) {
        s32 first_index = 0;
        u8 *cursor = source + 5;
        do {
            s16 index;
            s32 count;
            cursor++;
            count = control & 0x80;
            input_offset++;
            if (count != 0) {
                s32 literal_count = control & 0x7F;
                index = 0;
                if (first_index < literal_count) {
                    u8 *write;
                    u8 *literal;
                    s16 next_index;
                    count = literal_count;
                    write = (u8 *)((u32)output_size + (u32)destination);
                    literal = (u8 *)((u32)input_offset + (u32)source);
                    do {
                        u8 value = *literal;
                        literal++;
                        cursor++;
                        input_offset++;
                        output_size++;
                        next_index = index + 1;
                        index = next_index;
                        *write = value;
                        write++;
                    } while (next_index < count);
                }
            } else {
                u32 distance_low;
                u32 distance_high;
                s32 copy_start;
                s16 token_count;
                distance_low = cursor[0];
                distance_high = cursor[1] << 8;
                cursor += 2;
                input_offset += 2;
                index = 0;
                copy_start = distance_low + distance_high;
                token_count = control;
                copy_start = output_size - copy_start;
                if (count < token_count) {
                    s32 loop_count = token_count;
                    u8 *write =
                        (u8 *)((u32)output_size + (u32)destination);
                    s16 next_index;
                    do {
                        u8 value;
                        output_size++;
                        value = destination[copy_start + index];
                        next_index = index + 1;
                        index = next_index;
                        *write = value;
                        write++;
                    } while (next_index < loop_count);
                }
            }
            control = *cursor;
        } while (control != 0);
    }
    return output_size;
}
