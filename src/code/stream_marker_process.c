#include "types.h"

typedef struct MarkerContext MarkerContext;

typedef struct MarkerEvent {
    u32 (*dispatch)(MarkerContext *context);
    u8 pad4[16];
    u32 type;
    u32 first;
    u32 second;
} MarkerEvent;

typedef struct MarkerStream {
    u8 *cursor;
    s32 remaining;
    u32 field8;
    u32 (*refill)(MarkerContext *context);
} MarkerStream;

struct MarkerContext {
    MarkerEvent *event;
    u8 pad4[16];
    MarkerStream *stream;
    u8 pad18[0x184];
    u32 marker;
};

u32 func_80058624(MarkerContext *context)
{
    u32 c;
    u32 c2;
    MarkerStream *datasrc = context->stream;
    u8 *next_input_byte = datasrc->cursor;
    u32 bytes_in_buffer = datasrc->remaining;

    do {
        if (bytes_in_buffer == 0) {
            if (!datasrc->refill(context)) {
                return 0;
            }
            next_input_byte = datasrc->cursor;
            bytes_in_buffer = datasrc->remaining;
        }
        bytes_in_buffer--;
        c = *next_input_byte++;
    } while (0);
    do {
        if (bytes_in_buffer == 0) {
            if (!datasrc->refill(context)) {
                return 0;
            }
            next_input_byte = datasrc->cursor;
            bytes_in_buffer = datasrc->remaining;
        }
        bytes_in_buffer--;
        c2 = *next_input_byte++;
    } while (0);

    if (c != 0xFF || c2 != 0xD8) {
        context->event->type = 0x34;
        context->event->first = c;
        context->event->second = c2;
        context->event->dispatch(context);
    }
    context->marker = c2;
    datasrc->cursor = next_input_byte;
    datasrc->remaining = bytes_in_buffer;
    return 1;
}
