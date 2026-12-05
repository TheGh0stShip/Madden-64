#include "types.h"

typedef struct Position {
    u8 pad00[0x1C];
    s32 x;
    s32 z;
    u8 pad24[8];
    s32 velocityZ;
} Position;

typedef struct Actor {
    u8 pad00[0x1F];
    u8 assignment;
    u8 pad20[4];
    Position *position;
    u8 pad28[0x64 - 0x28];
    u8 motion;
    u8 preferred;
    u8 direction;
    u8 pad67[0x8C - 0x67];
    s32 interval;
    s32 pad90;
    s32 selected;
    s32 heading;
    s32 speed;
} Actor;

typedef struct FieldCenter {
    s32 x;
    s32 z;
} FieldCenter;

extern Actor *D_80085040[][22];
extern Actor *D_8008A058;
extern FieldCenter D_80084F30;
extern s16 D_80088AE4;
extern s8 D_800886E8[];
extern s8 D_800884A3[];

s32 func_800DC6BC(s32 code);
s16 func_800C157C(Actor *actor);

void func_800DCDA4(Actor *actor) {
    s32 minX;
    s32 maxX;
    s32 preferredValid;
    Actor *candidate;
    Actor *selected;
    Position *position;
    s32 index;
    s32 slot;

    selected = 0;
    preferredValid = 0;
    if (actor->direction == 0) {
        minX = D_80084F30.x + 0x100000;
        maxX = 0x1900000;
    } else {
        minX = -0x1900000;
        maxX = D_80084F30.x - 0x100000;
    }
    if (func_800DC6BC(actor->preferred) == 0) {
        candidate = D_80085040[D_80088AE4][actor->preferred];
        if (candidate->motion != 0x1B) {
            Position *firstPosition = candidate->position;
            if (D_80084F30.z - 0x800000 < firstPosition->z &&
                firstPosition->z < actor->position->z + 0x300000 &&
                minX < firstPosition->x && firstPosition->x < maxX) {
                preferredValid = 1;
            }
        }
    }
    if (!preferredValid) {
        for (index = 4; index >= 0; index--) {
            candidate = D_80085040[D_80088AE4][D_800886E8[index]];
            if (candidate->motion != 0x1B) {
                position = candidate->position;
                if (D_80084F30.z - 0x800000 < position->z &&
                    position->z < actor->position->z + 0x300000 &&
                    minX < position->x && position->x < maxX) {
                    selected = candidate;
                    break;
                }
            }
        }
        if (selected != 0) {
            index = 0;
            slot = 1;
            for (; index < 5; index++, slot++) {
                if (D_800884A3[slot] == selected->assignment && func_800DC6BC(slot) == 0) {
                    actor->selected = slot;
                }
            }
        } else {
            actor->selected = 0;
        }
    } else {
        actor->selected = actor->preferred;
    }

    if (actor->interval < 100) {
        if (actor->direction == 0) {
            actor->heading = 0x2AA;
        } else if (actor->direction == 1) {
            actor->heading = 0xD54;
        } else if (actor->direction >= 20) {
            actor->heading = 0x155 + ((actor->direction - 20) * 4095) / 36;
        } else {
            actor->heading = 0xEA9 - ((actor->direction - 10) * 4095) / 36;
        }
        if (actor->selected != 0) {
            Actor *selectedActor = D_80085040[D_80088AE4][D_800884A3[actor->selected]];
            if (actor->heading < 0x800) {
                if (selectedActor->position->velocityZ <= 0) {
                    actor->heading = 0x155;
                } else {
                    goto smooth;
                }
            } else {
                if (selectedActor->position->velocityZ < 0) {
smooth:
                    actor->heading += (func_800C157C(selectedActor) - actor->heading) / 2;
                } else {
                    actor->heading = 0xEAA;
                }
            }
        }
        actor->speed = 0x9999;
    } else {
        actor->speed = 0x9999;
        if (D_8008A058 != 0) {
            if (D_8008A058->position->velocityZ != 0) {
                if (D_8008A058->position->velocityZ < 0) {
                    actor->heading = 0xD54;
                } else {
                    actor->heading = 0x2AA;
                }
            } else if (actor->position->z > D_80084F30.z) {
                actor->heading = 0x800;
                actor->speed = 0x6666;
            } else {
                actor->heading = -1;
            }
        } else {
            actor->heading = -1;
        }
    }
}
