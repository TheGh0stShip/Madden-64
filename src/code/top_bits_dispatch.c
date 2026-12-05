#include "types.h"

typedef struct Entry Entry;

extern void gameplay_interface_update(void *value, s16 *stats);
extern void gameplay_interface_process(void *value, s16 *stats);
extern void gameplay_interface_finalize(void *value, s16 *stats);
extern void packed_field_process(void *value, s16 *stats);

void top_bits_dispatch(Entry *value, s16 *stats)
{
    s32 type = *(u32 *)value >> 30;

    if (type == 1) {
        goto case1;
    }
    if (type < 2) {
        if (type == 0) {
            goto case0;
        }
        goto done;
    }
    if (type == 2) {
        goto case2;
    }
    if (type == 3) {
        goto case3;
    }
    goto done;
case0:
    gameplay_interface_update(value, stats);
    goto done;
case1:
    gameplay_interface_process(value, stats);
    goto done;
case2:
    gameplay_interface_finalize(value, stats);
    goto done;
case3:
    packed_field_process(value, stats);
done:
    return;
}
