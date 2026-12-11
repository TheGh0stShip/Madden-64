#include "types.h"
#include "fixmul.h"

extern s32 D_8008B35C;
extern s32 D_80085E68[][12];

void matrix_stack_transform_point(s32 *input, s32 *output)
{
    s32 *matrix = D_80085E68[D_8008B35C];

    output[0] = FIXMUL(input[0], matrix[0]) + FIXMUL(input[1], matrix[3]) + FIXMUL(input[2], matrix[6]);
    output[1] = FIXMUL(input[0], matrix[1]) + FIXMUL(input[1], matrix[4]) + FIXMUL(input[2], matrix[7]);
    output[2] = FIXMUL(input[0], matrix[2]) + FIXMUL(input[1], matrix[5]) + FIXMUL(input[2], matrix[8]);
}
