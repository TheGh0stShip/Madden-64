#include "types.h"
#include "fixmul.h"

extern s32 D_8008B35C;
extern s32 D_80085E68[][12];

void matrix_stack_scale_fixed(s32 x, s32 y, s32 z)
{
    s32 *matrix = D_80085E68[D_8008B35C];

    matrix[0] = FIXMUL(matrix[0], x);
    matrix[1] = FIXMUL(matrix[1], x);
    matrix[2] = FIXMUL(matrix[2], x);
    matrix[3] = FIXMUL(matrix[3], y);
    matrix[4] = FIXMUL(matrix[4], y);
    matrix[5] = FIXMUL(matrix[5], y);
    matrix[6] = FIXMUL(matrix[6], z);
    matrix[7] = FIXMUL(matrix[7], z);
    matrix[8] = FIXMUL(matrix[8], z);
}
