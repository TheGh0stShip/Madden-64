#include "types.h"
#include "../../include/fixmul.h"
/* assembly-assisted: FIXMUL expands to inline asm in fixmul.h. */

extern s32 D_8008B35C;
extern s32 D_80085E68[][12];
extern s32 func_8002E848(s32 angle);
extern s32 func_8002E828(s32 angle);

void gameplay_record_update_tertiary(s32 angle)
{
    s32 temp[12];
    s32 sine = func_8002E848(angle);
    s32 cosine = func_8002E828(angle);
    s32 *matrix = D_80085E68[D_8008B35C];

    temp[0] = FIXMUL(matrix[0], cosine) + FIXMUL(matrix[3], sine);
    temp[3] = FIXMUL(matrix[0], -sine) + FIXMUL(matrix[3], cosine);
    temp[1] = FIXMUL(matrix[1], cosine) + FIXMUL(matrix[4], sine);
    temp[4] = FIXMUL(matrix[1], -sine) + FIXMUL(matrix[4], cosine);
    temp[2] = FIXMUL(matrix[2], cosine) + FIXMUL(matrix[5], sine);
    temp[5] = FIXMUL(matrix[2], -sine) + FIXMUL(matrix[5], cosine);
    matrix[0] = temp[0];
    matrix[1] = temp[1];
    matrix[2] = temp[2];
    matrix[3] = temp[3];
    matrix[4] = temp[4];
    matrix[5] = temp[5];
}
