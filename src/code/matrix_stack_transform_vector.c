#include "types.h"
#include "fixmul.h"

extern s32 D_8008B35C;
extern s32 D_80085E68[][12];

void matrix_stack_transform_vector(s32 *input)
{
    s32 *matrix = D_80085E68[D_8008B35C];
    s32 x = input[0];
    s32 y = input[1];
    s32 z = input[2];

    matrix[9] += FIXMUL(x, matrix[0]) + FIXMUL(y, matrix[3]) + FIXMUL(z, matrix[6]);
    matrix[10] += FIXMUL(x, matrix[1]) + FIXMUL(y, matrix[4]) + FIXMUL(z, matrix[7]);
    matrix[11] += FIXMUL(x, matrix[2]) + FIXMUL(y, matrix[5]) + FIXMUL(z, matrix[8]);
}
