#include "types.h"
#include "../../include/fixmul.h"
/* assembly-assisted: FIXMUL expands to inline asm in fixmul.h. */

extern s32 D_8008B35C;
extern s32 D_80085E68[][12];
extern s32 func_8002E848(s32 angle);
extern s32 func_8002E828(s32 angle);

void gameplay_record_update_primary(s32 angle)
{
    s32 temp[12];
    s32 sine = func_8002E848(angle);
    s32 cosine = func_8002E828(angle);
    s32 *matrix = D_80085E68[D_8008B35C];

    temp[3] = FIXMUL(matrix[3], cosine) + FIXMUL(matrix[6], sine);
    temp[6] = FIXMUL(matrix[3], -sine) + FIXMUL(matrix[6], cosine);
    temp[4] = FIXMUL(matrix[4], cosine) + FIXMUL(matrix[7], sine);
    temp[7] = FIXMUL(matrix[4], -sine) + FIXMUL(matrix[7], cosine);
    temp[5] = FIXMUL(matrix[5], cosine) + FIXMUL(matrix[8], sine);
    temp[8] = FIXMUL(matrix[5], -sine) + FIXMUL(matrix[8], cosine);
    matrix[3] = temp[3];
    matrix[4] = temp[4];
    matrix[5] = temp[5];
    matrix[6] = temp[6];
    matrix[7] = temp[7];
    matrix[8] = temp[8];
}
