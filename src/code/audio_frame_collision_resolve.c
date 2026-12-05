#include "types.h"

typedef struct AudioFrameSmallRecord {
    u8 reserved[13];
    u8 tag;
    u8 range_flags;
    u8 tail[25];
} AudioFrameSmallRecord;

extern s32 func_80037258(void);
extern void func_80037290(void *state);
typedef struct StreamEntry StreamEntry;
extern s16 audio_stream_update(u16 *indices, StreamEntry *records,
                               s16 value, s16 tag);
extern void audio_frame_record_copy(u16 index,
                                    AudioFrameSmallRecord *destination);

void audio_frame_collision_resolve(u16 *indices,
                                   AudioFrameSmallRecord *records)
{
    u16 *base_indices = indices;
    AudioFrameSmallRecord *base_records = records;
    s32 state;
    s16 i;
    s16 j;
    s32 outer_index;
    const u32 sentinel = 0xFFFF;

    state = func_80037258();
    for (i = 0; i < 55; i++) {
        audio_frame_record_copy(*indices++, records++);
    }
    func_80037290((void *)state);

    i = 0;
    do {
        AudioFrameSmallRecord *first;
        u32 scale;
        if (base_indices[i] == sentinel) {
            break;
        }
        j = i + 1;
        if (j < 55) {
            AudioFrameSmallRecord *second;
            scale = i << 2;
            outer_index = i;
            first = (AudioFrameSmallRecord *)
                    ((((u32)scale + (u32)outer_index) << 3) + (u32)base_records);
            while (j < 55) {
                u8 first_tag;
                u8 second_tag;
                if (base_indices[j] == sentinel) {
                    break;
                }
                if (outer_index != j) {
                    second = (AudioFrameSmallRecord *)
                        ((u32)(j * 40) + (u32)base_records);
                    first_tag = first->tag;
                    second_tag = second->tag;
                    if (first_tag == second_tag) {
                        if (j < outer_index) {
                            first->tag = audio_stream_update(
                                base_indices, (StreamEntry *)base_records,
                                first->range_flags & 0x3F, first_tag);
                        } else {
                            second->tag = audio_stream_update(
                                base_indices, (StreamEntry *)base_records,
                                second->range_flags & 0x3F, second_tag);
                        }
                    }
                }
                j++;
            }
        }
        i++;
    } while (i < 54);
}
