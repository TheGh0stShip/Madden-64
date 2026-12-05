#include "types.h"

typedef struct TextLines {
    s32 count;
    u8 *lines[0];
} TextLines;

extern u32 memory_pool_range_take(s32 pool, u32 length);
extern void memory_pool_block_resize(u32 pool, u32 address);
extern void *func_8004DF68(void *destination, const void *source, u32 size);
extern u32 func_8004DF94(const u8 *string);
extern s16 func_80016A24(s16 font, u8 *string);

void audio_bank_process(u8 *text, u8 **substitutions,
                        TextLines *result, s16 width, s16 font)
{
    u16 index = 0;
    u16 length;
    u16 input_length;
    u16 slot_index;
    u16 count;
    u8 *expanded;
    u8 *write_or_break;
    u8 *cursor;
    u8 *replacement;
    u16 wrapped;
    s16 segment_length;

    if (result->count > 0) {
        do {
            result->lines[index] = 0;
            index++;
        } while (index < result->count);
    }

    /* Reserve enough pool storage for the expanded text. */
    length = func_8004DF94(text);
    input_length = length;
    cursor = text;
    index = 0;
    if (length != 0) {
        do {
            u8 current = *cursor++;
            if (current == '~') {
                slot_index = *cursor + 0xFFC0;
                replacement = substitutions[slot_index];
                index++;
                cursor++;
                if (replacement != 0) {
                    length += func_8004DF94(replacement);
                }
            }
            index++;
        } while (index < input_length);
    }
    length++;
    expanded = (u8 *)memory_pool_range_take(0, length);

    write_or_break = expanded;
    cursor = text;
    index = 0;
    if (input_length != 0) {
        do {
            u8 current = *cursor++;
            if (current == '~') {
                segment_length = cursor - text - 1;
                if ((segment_length & 0xFFFF) != 0) {
                    func_8004DF68(write_or_break, text, (u16)segment_length);
                    write_or_break += (u16)segment_length;
                }
                text += (u16)segment_length + 2;
                slot_index = *cursor + 0xFFC0;
                replacement = substitutions[slot_index];
                index++;
                cursor++;
                if (replacement != 0) {
                    count = func_8004DF94(replacement);
                    if (count != 0) {
                        func_8004DF68(write_or_break, substitutions[slot_index], count);
                    }
                    write_or_break += count;
                }
            }
            index++;
        } while (index < input_length);
    }
    segment_length = cursor - text;
    if ((segment_length & 0xFFFF) != 0) {
        func_8004DF68(write_or_break, text, (u16)segment_length);
        write_or_break += (u16)segment_length;
    }
    *write_or_break = 0;

    /* Split on hard separators or at the previous break when a line is too wide. */
    text = expanded;
    cursor = expanded;
    write_or_break = expanded;
    slot_index = 0;
    length = func_8004DF94(expanded) + 1;
    index = 0;
    if (length != 0) {
        do {
            u8 current = *cursor;
            if (((current == ' ') | (current == 0)) || current == '|') {
                wrapped = 0;
                if (((segment_length = cursor - text) & 0xFFFF) != 0) {
                    u8 **slot;
                    u8 *temp;
                    temp = (u8 *)memory_pool_range_take(0, (u16)segment_length + 1);
                    slot = (u8 **)((u32)(u16)slot_index * 4 + (u32)result);
                    slot[1] = temp;
                    func_8004DF68(temp, text, (u16)segment_length);
                    (slot[1])[(u16)segment_length] = 0;
                    if (func_80016A24(font, slot[1]) > width) {
                        memory_pool_block_resize(0, (u32)slot[1]);
                        segment_length = write_or_break - text;
                        slot_index++;
                        temp = (u8 *)memory_pool_range_take(0, (u16)segment_length + 1);
                        slot[1] = temp;
                        func_8004DF68(temp, text, (u16)segment_length);
                        (slot[1])[(u16)segment_length] = 0;
                        wrapped = 1;
                        text = write_or_break + 1;
                    }

                    current = *cursor;
                    if ((current == 0) | (current == '|')) {
                        if (text < cursor || (current == '|' && text < cursor - 1)) {
                            if (wrapped != 0) {
                                u8 **tail;
                                u16 n = cursor - text;
                                temp = (u8 *)memory_pool_range_take(0, n + 1);
                                tail = (u8 **)((u32)(u16)slot_index * 4 + (u32)result);
                                tail[1] = temp;
                                func_8004DF68(temp, text, n);
                                (tail[1])[n] = 0;
                            }
                            write_or_break = cursor;
                            text = cursor + 1;
                            slot_index++;
                        }
                    } else if (wrapped == 0) {
                        memory_pool_block_resize(0, (u32)result->lines[slot_index]);
                        write_or_break = cursor;
                    }
                }
            }
            cursor++;
            index++;
        } while (index < length);
    }
    memory_pool_block_resize(0, (u32)expanded);
}
