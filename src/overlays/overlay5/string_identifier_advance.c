#include "types.h"

s32 overlay5_string_pair_record_exists(void *collection, u8 *identifier);

void overlay5_string_identifier_advance(
    void *collection,
    u8 *identifier
) {
    while (overlay5_string_pair_record_exists(collection, identifier) != 0) {
        (*identifier)++;
        if (*identifier == ':') {
            *identifier = 'A';
        }
    }
}
