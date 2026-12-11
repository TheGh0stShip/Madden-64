#include "types.h"
#include "fixmul.h"

void matrix_multiply_fixed(s32 *left, s32 *right, s32 *output)
{
    output[0] = FIXMUL(right[0], left[0]) + FIXMUL(right[3], left[1]) + FIXMUL(right[6], left[2]);
    output[1] = FIXMUL(right[1], left[0]) + FIXMUL(right[4], left[1]) + FIXMUL(right[7], left[2]);
    output[2] = FIXMUL(right[2], left[0]) + FIXMUL(right[5], left[1]) + FIXMUL(right[8], left[2]);
    output[3] = FIXMUL(right[0], left[3]) + FIXMUL(right[3], left[4]) + FIXMUL(right[6], left[5]);
    output[4] = FIXMUL(right[1], left[3]) + FIXMUL(right[4], left[4]) + FIXMUL(right[7], left[5]);
    output[5] = FIXMUL(right[2], left[3]) + FIXMUL(right[5], left[4]) + FIXMUL(right[8], left[5]);
    output[6] = FIXMUL(right[0], left[6]) + FIXMUL(right[3], left[7]) + FIXMUL(right[6], left[8]);
    output[7] = FIXMUL(right[1], left[6]) + FIXMUL(right[4], left[7]) + FIXMUL(right[7], left[8]);
    output[8] = FIXMUL(right[2], left[6]) + FIXMUL(right[5], left[7]) + FIXMUL(right[8], left[8]);
}
