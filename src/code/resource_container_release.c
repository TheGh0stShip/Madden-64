#include "types.h"

typedef struct ResourceRecord {
    u8 unk00[0x98];
    void *payload;
    u8 unk9C[0x08];
} ResourceRecord;

typedef struct ResourceContainer {
    u8 *header;
    void *first;
    void *second;
    void *third;
    ResourceRecord *records;
} ResourceContainer;

extern void func_8000D684(void *pointer);
extern void func_80032F3C(s32 unused, void *pointer);

void resource_container_release(void *owner)
{
    ResourceContainer *container = *(ResourceContainer **)((u8 *)owner + 8);
    u8 count = container->header[5] + container->header[7];
    u8 index = count - 1;

    if (count != 0) {
        do {
            void *payload = container->records[index].payload;
            if (payload != 0) {
                func_80032F3C(0, payload);
            }
        } while (index-- != 0);
    }

    func_8000D684(container->first);
    func_8000D684(container->second);
    func_80032F3C(0, container->third);
    func_80032F3C(0, container->records);
    func_80032F3C(0, container->header);
}
