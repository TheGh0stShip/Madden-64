#ifndef MADDEN64_PENALTY_RULE_H
#define MADDEN64_PENALTY_RULE_H

#include "types.h"

typedef struct {
    s8 movement_step;
    s8 placement_mode;
    u8 flags;
    s8 chance;
    char *label;
    u16 presentation;
    u8 player_slot;
    u8 pad0B;
} PenaltyRule;

extern PenaltyRule D_80069ED4[19];

#endif
