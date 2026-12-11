#include "types.h"
#include "fixmul.h"

typedef struct DisplayVector {
    s32 x;
    s32 y;
    s32 velocity;
    s32 pad0C;
} DisplayVector;

extern s32 D_8007AB04[];

void display_vectors_integrate(DisplayVector *vectors)
{
    u16 i;

    for (i = 0; i < 8; i++) {
        vectors[i].x += FIXMUL(vectors[i].velocity, D_8007AB04[0]);
        vectors[i].y += FIXMUL(vectors[i].velocity, D_8007AB04[1]);
        vectors[i].velocity = 0;
    }
}
