#include "types.h"

typedef union RuleWord {
    s32 raw;
    struct {
        s32 statistic : 5;
        s32 operation : 8;
        s32 threshold : 15;
        s32 detail : 4;
    } field;
} RuleWord;

typedef struct GameplayEvent {
    s16 kind;
    s16 priority;
    u16 team;
    u16 player;
    u16 statistic;
    u8 reserved[2];
    s8 detail;
} GameplayEvent;

extern RuleWord D_8006BA24[];
extern GameplayEvent D_800857C0;
extern u8 D_80081876[];

s16 gameplay_event_update(u16 team, u16 statistic, u16 player, s16 change)
{
    s16 priority = ({ s16 initial; do { do { initial = 0; } while (0); } while (0); initial; });
    s16 done = ({ s16 initial; do { do { initial = 0; } while (0); } while (0); initial; });
    RuleWord *current = D_8006BA24;
    s32 qualifier = 0x40;
    s32 stat_index = (u16)statistic;
    u32 team_offset;
    u32 player_offset;
    u32 player_index;
    u8 *base;
    s16 *value;
    GameplayEvent *result;
    s32 b;
    s32 a;

    team_offset = (u16)team * 8524;
    player_index = (u16)player;
    base = D_80081876;
    player_offset = player_index * 94;
    team_offset += (u32)base;
    player_offset += team_offset;
    value = (s16 *)(stat_index * 2 + player_offset);

    result = &D_800857C0;

loop_start:
    {
        RuleWord rule = *current;
        s32 packed = rule.raw;
        if ((packed & 0x07F80000) == 0x00200000) goto stop;
        if (stat_index == packed >> 27) {
            s16 old = 0;
            s16 existing;
            s32 operation = (s32)((u32)packed << 5) >> 24;
            s16 kind;
            s16 threshold;
            s32 before_quotient;
            s32 after;

            do { do { kind = 4; } while (0); } while (0);
            if ((operation & ~0x3F) != qualifier) {
                do { kind = 1; } while (0);
            }
            switch (operation & 0x3F) {
            case 0:
                existing = *value;
                a = existing;
                b = (s32)((u32)packed << 13) >> 17;
                if (a < b) {
                    if ((s16)(existing + change) < b) {
                        goto advance;
                    }
                    goto eligible;
                }
                goto next;
            case 1:
                old = *value;
                /* Fall through to the same threshold test with a different starting value. */
            case 3:
                after = (s16)(old + change);
                threshold = (s32)((u32)current->raw << 13) >> 17;
                if (after < threshold) {
                    goto advance;
                }
                goto eligible;
            case 2:
                old = *value;
                if (old == 0) {
                    goto next;
                }
                threshold = (s32)((u32)packed << 13) >> 17;
                before_quotient = old / threshold;
                if (before_quotient == (old + (s16)change) / threshold) {
                    goto advance;
                }
                goto eligible;
            default:
                goto stop;
            }
eligible:
            if (result->kind == 0 || priority < result->priority) {
                do { result->kind = kind; } while (0);
                do { result->priority = priority; } while (0);
                do { do { do { result->team = team; } while (0); } while (0); } while (0);
                result->player = player;
                do { do { do { result->statistic = statistic; } while (0); } while (0); } while (0);
                result->detail = (s32)((u32)current->raw << 28) >> 28;
                done = 1;
                goto next;
            }
        }
        goto next;
advance:
        current++;
        goto advance_done;
stop:
        done = 1;
next:
        current++;
advance_done:
        do { priority++; } while (0);
    }
    if (!done) goto loop_start;
    return done;
}
