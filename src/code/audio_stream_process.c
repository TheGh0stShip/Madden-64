#include "types.h"

typedef struct {
    u8 pad0[0xD];
    u8 stream;
    u8 pad1[40 - 0xE];
} StreamSlot;

#include "audio_range.h"

s16 audio_stream_process(u16 *ids, StreamSlot *slots, s16 channel, s16 start)
{
    s16 n;
    s16 i;

    n = start - 1;
    for (;;) {
        if (audio_range_value_get(channel, n) != 0) {
            if (ids != 0) {
                for (i = 0; i < 55; i++) {
                    if (ids[i] != 0xFFFF && slots[i].stream == n) {
                        break;
                    }
                }
                if (i == 55) {
                    return n;
                }
            } else {
                return n;
            }
        }
        n--;
        if (n == start - 1) {
            break;
        }
        if (n <= 0) {
            n = 99;
        }
    }

    n--;
    if (n <= 0) {
        n = 99;
    }
retry:
    for (i = 0; i < 55; i++) {
        if (ids[i] != 0xFFFF && slots[i].stream == n) {
            break;
        }
    }
    if (i == 55) {
        goto done;
    }
    n--;
    if (n == start - 1) {
        goto out;
    }
    if (n <= 0) {
        n = 99;
    }
    goto retry;
done:
    return n;
out:;
}
