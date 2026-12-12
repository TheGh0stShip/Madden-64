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

#define RECORD_EVENT()                                                   \
    if (result->kind == 0 || priority < result->priority) {              \
        result->kind = kind;                                             \
        result->priority = priority;                                     \
        result->team = team;                                             \
        result->player = player;                                         \
        result->statistic = statistic;                                   \
        result->detail = (s32)((u32)current->raw << 28) >> 28;           \
        done = 1;                                                        \
    }

s16 gameplay_event_update(u16 team, u16 statistic, u16 player, s16 change)
{
    s16 priority = 0;
    s16 done = 0;
    RuleWord *current = D_8006BA24;
    s32 qualifier = 0x40;
    s32 stat_index = (u16)statistic;
    u32 team_offset;
    u32 player_offset;
    u32 player_index;
    u8 *base;
    s16 *value;
    GameplayEvent *result;

    team_offset = (u16)team * 8524;
    player_index = (u16)player;
    base = D_80081876;
    player_offset = player_index * 94;
    team_offset += (u32)base;
    player_offset += team_offset;
    value = (s16 *)(stat_index * 2 + player_offset);
    result = &D_800857C0;

    do
    {
        RuleWord rule = *current;
        s32 packed = rule.raw;
        if ((packed & 0x07F80000) == 0x00200000) {
            done = 1;
        } else if (stat_index == packed >> 27) {
            s16 old = 0;
            s32 operation = (s32)((u32)packed << 5) >> 24;
            s16 kind;
            s16 threshold;
            s32 a, b;
            s16 operand;
            s32 after;

            kind = 4;
            if ((operation & ~0x3F) != qualifier) {
                kind = 1;
            }
            switch (operation & 0x3F) {
            case 0:
                operand = *value;
                a = operand;
                b = (s32)((u32)packed << 13) >> 17;
                if (a < b && (s16)(operand + change) >= b) {
                    RECORD_EVENT();
                }
                break;
            case 1:
                old = *value;
            case 3:
                after = (s16)(old + change);
                threshold = (s32)((u32)current->raw << 13) >> 17;
                if (after >= threshold) {
                    RECORD_EVENT();
                }
                break;
            case 2:
                old = *value;
                if (old != 0) {
                    threshold = (s32)((u32)packed << 13) >> 17;
                    operand = change;
                    if (old / threshold != (old + operand) / threshold) {
                        RECORD_EVENT();
                    }
                }
                break;
            default:
                done = 1;
                break;
            }
        }
        current++;
        priority++;
    }
    while (!done);
    return done;
}
