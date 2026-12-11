#include "types.h"

extern s16 D_80089320;
typedef struct TeamEvent {
    u8 first;
    u8 second;
    u16 value;
} TeamEvent;

typedef struct TeamEventLog {
    s16 count;
    TeamEvent events[30];
    u8 pad7A[8524 - 0x7A];
} TeamEventLog;

extern TeamEventLog D_80082CA8[];

void team_event_append_secondary(u32 team, u32 first, u32 second, u32 value)
{
    u32 team_index;
    s32 kind;
    s32 test;

    if (D_80089320 != 0) {
        goto store;
    }
    kind = (u16)second;
    test = kind < 29;
    if (test == 0) {
        return;
    }
    test = kind < 26;
    if (test != 0) {
        return;
    }
store:
    team_index = (u16)team;
    if (D_80082CA8[team_index].count < 30) {
        D_80082CA8[team_index].events[D_80082CA8[team_index].count].first = first;
        D_80082CA8[team_index].events[D_80082CA8[team_index].count].second = second;
        D_80082CA8[team_index].events[D_80082CA8[team_index].count].value = value;
        D_80082CA8[team_index].count++;
    }
}
