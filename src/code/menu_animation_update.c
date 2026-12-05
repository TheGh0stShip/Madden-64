#include "types.h"
#include "penalty_rule.h"

typedef struct {
    u8 pad[0x1E];
    u8 side;
} TeamInfo;

typedef struct {
    u16 kind;
    u16 pad02;
    TeamInfo *team;
    void *subject;
    void *other;
    s16 team_id;
    u16 pad12;
} PenaltyEvent;

extern s16 D_80087768;
extern s16 D_80089320;
extern PenaltyEvent D_8008A740[];
extern u16 D_8008777C;
extern s16 D_8008777E;
extern s32 D_8008776C;
extern s32 D_80084F34;
extern s32 D_80087770;
extern s32 D_8008A748;
extern s32 D_8008B05C;
extern s32 D_8008793C;

s16 func_800278D8(s16 first, s16 second);

void menu_animation_update(void)
{
    s32 step;
    s32 next;
    u16 *flags;
    u16 fl;

    if (D_80087768 != 0) {
        return;
    }
    if (D_80089320 > 0) {
        switch (D_80069ED4[D_8008A740[0].kind].placement_mode) {
        case 0: /* stop: one frame, clear accum, mark settled */
            D_8008777E = 1;
            D_8008776C = 0;
            D_8008777C |= 8;
            break;
        case 6: /* stop and reset position */
            D_8008777E = 1;
            D_8008776C = 0;
            D_8008777C |= 8;
            D_80087770 = D_80084F34;
            break;
        case 1: /* follow count */
            D_8008777E = D_80089320;
            break;
        case 2: /* follow count, reset position */
            D_8008777E = D_80089320;
            D_80087770 = D_80084F34;
            break;
        case 5: /* reset position, then advance */
            D_80087770 = D_80084F34;
            /* fallthrough */
        case 3: /* advance count, capped */
            flags = &D_8008777C;
            fl = *flags;
            if (!(fl & 8)) {
                if ((D_8008777E = D_80089320 + 1) >= 5) {
                    *flags = fl | 4;
                    D_8008777E = 4;
                }
            }
            break;
        case 4: /* stop at clamped external position */
            D_8008777E = 1;
            D_8008776C = 0;
            D_8008777C |= 8;
            D_80087770 = D_8008A748;
            if (D_8008A748 > 0x31FFFFF) {
                D_80087770 = 0x3100000;
            } else if (D_8008A748 <= -0x3200000) {
                D_80087770 = D_80084F34;
            }
            if (D_8008777C & 2) {
                D_80087770 = -D_80087770;
            }
            break;
        }
    } else if (D_80089320 == 0) {
        D_80087770 = D_80084F34;
    }

    {
        s8 speed;
        u16 status;
        u16 original_direction;
        s32 saved_direction;
        s32 active_team;
        s32 self_team;
        speed = D_80069ED4[D_8008A740[0].kind].movement_step;
        status = D_8008777C;
        step = (u32)speed << 20;
        original_direction = (status >> 1) & 1;
        saved_direction = original_direction;
        self_team = D_8008A740[0].team_id;
        active_team = D_8008A740[0].team->side;
        if (self_team != active_team) {
            if ((original_direction ^ 1) & 1) {
                goto up;
            }
            goto down;
        } else if (!saved_direction) {
            goto down;
        }
    }
up:
    {
        s32 *p = &D_80087770;
        s32 cur = *p;
        s32 half;
        s32 val;
        half = (s32)(0x31F0000u - (u32)cur) / 2;
        next = (u32)cur + (u32)step;
        if (step >= half) {
            val = (u32)cur + (u32)half;
            *p = val;
            D_8008B05C = func_800278D8(0x31F, val >> 16);
        } else {
            *p = next;
            D_8008B05C = D_80069ED4[D_8008A740[0].kind].movement_step;
        }
    }
    goto done;
down:
    {
        s32 *p = &D_80087770;
        s32 cur = *p;
        s32 half;
        s32 val;
        half = (s32)((u32)cur + 0x31F0000u) / 2;
        next = (u32)cur - (u32)step;
        if (step >= half) {
            val = (u32)cur - (u32)half;
            *p = val;
            D_8008B05C = func_800278D8(val >> 16, -0x31F);
        } else {
            *p = next;
            D_8008B05C = D_80069ED4[D_8008A740[0].kind].movement_step;
        }
    }
done:

    if (D_80069ED4[D_8008A740[0].kind].movement_step == 0) {
        D_8008B05C = func_800278D8(D_80087770 >> 16, D_80084F34 >> 16);
    }

    {
        u16 *flags = &D_8008777C;
        u16 fl = *flags;

        if (!(fl & 2)) {
            if (D_80087770 >= D_8008793C || D_80089320 == -1) {
                *flags = (fl & ~4) | 8;
                D_8008777E = 1;
            }
        } else {
            if (D_80087770 <= D_8008793C || D_80089320 == -1) {
                *flags = (fl | 8) & ~4;
                D_8008777E = 1;
            }
        }
    }
    if (D_80089320 == 0) {
        D_8008777E = 0;
        D_8008777C &= ~8;
    }
}
