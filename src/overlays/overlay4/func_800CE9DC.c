#include "types.h"
#include "fixmul.h"

#define NULL ((void *)0)
#define ABS(x) ((x) < 0 ? -(x) : (x))

typedef struct Body {
    u8 pad0[0x1C];
    s32 x;          /* 0x1C */
    s32 y;          /* 0x20 */
    u8 pad24[0x2C - 0x24];
    s32 vx;         /* 0x2C */
    s32 vy;         /* 0x30 */
} Body;

typedef struct Obj {
    u8 pad0[0x24];
    Body *body;             /* 0x24 */
    u8 pad28[0x40 - 0x28];
    struct Obj *target;     /* 0x40 */
    u8 pad44[0x48 - 0x44];
    s16 inactive;           /* 0x48 */
    u8 pad4A[0x64 - 0x4A];
    u8 role;                /* 0x64 */
    u8 attr[3];             /* 0x65 */
} Obj;

typedef struct Entry {
    Obj *obj;               /* 0x00 */
    union {
        s32 score;
        s8 attr[4];
    } u;                    /* 0x04 */
    s32 dist;               /* 0x08 */
    s16 heading;            /* 0x0C */
    s32 dx;                 /* 0x10 */
    s32 dy;                 /* 0x14 */
    u8 pad18[0x20 - 0x18];
    s16 flag;               /* 0x20 */
} Entry;

extern s32 D_80080C10;
extern u16 D_8008B65C;
#include "frame_delta.h"
extern s8 D_800876D0;
extern s32 D_80084F30;
extern s32 D_80084F34;
extern Obj *D_8008A058;
extern s32 D_80087A70;
extern s32 D_80087A74;
extern Body *D_80086178;
extern s16 D_80088AE4;
extern s16 D_800886E0;
extern Obj *D_80085040[][22];

int abs(int);
extern s32 func_8002E99C(s32 value);
extern void *func_80032E00(s32 pool, s32 size);
extern void func_80032F3C(s32 pool, void *ptr);
extern s16 func_800B9208(s32 *delta);
extern void func_800CC6A8(Entry *list);
extern void func_800CC7C4(Entry *list);
extern void func_800CC914(Entry *entry);
extern s16 func_800CC978(Entry *entry);
extern s32 func_800CCA7C(Entry *ours, Entry *theirs);

void func_800CD13C(void)
{
    s32 origin[3];
    Entry *ours;
    Entry *theirs;
    Entry *e;
    Entry *t;
    Entry *o;
    Entry *best;
    Entry *found;
    Obj *obj;
    s16 count;
    s16 i;
    s32 score;
    s32 value;
    s32 best_value;
    s32 dx;
    s32 dy;
    s32 oy;
    s32 approx;
    s16 turn;
    s16 diff;
    Body *body;

    if (D_80080C10 & 0x4000) {
        D_8008B65C -= D_8008A5B4;
        if ((s16)D_8008B65C < 0) {
            D_8008B65C = 5;
            ours = func_80032E00(0, 0x1B0);
            *(Obj **)&ours[0] = NULL;
            *(Obj **)&ours[1] = NULL;
            theirs = func_80032E00(0, 0x1B0);
            *(Obj **)&theirs[0] = NULL;
            *(Obj **)&theirs[1] = NULL;
            count = 0;
            if ((D_80080C10 & 0x88) == 0x80) {
                s32 offset = ((D_800876D0 - 5) << 19) + 0x40000;

                origin[0] = D_80084F30 + offset;
                origin[1] = D_80084F34 - 0x500000;
            } else if (D_8008A058 != NULL) {
                if ((D_80080C10 & 0x48) != 0x40) {
                    origin[0] = FIXMUL8(D_8008A058->body->vx, 0x1E0000);
                    origin[1] = FIXMUL8(D_8008A058->body->vy, 0x1E0000);
                    origin[0] += D_8008A058->body->x;
                    origin[1] += D_8008A058->body->y;
                } else {
                    origin[0] = D_8008A058->body->x;
                    origin[1] = D_8008A058->body->y;
                }
            } else if (D_80087A70 != 0x7FFFFFFF) {
                origin[0] = D_80087A70;
                origin[1] = D_80087A74;
            } else {
                origin[0] = D_80086178->x;
                origin[1] = D_80086178->y;
            }

            i = 0;
            do {
                obj = D_80085040[D_80088AE4][i];
                switch (obj->role) {
                    case 0x11:
                    case 0x1B:
                    case 0x2F:
                        if (obj->inactive == 0) {
                            ours[count].obj = obj;
                            ours[count].dx = obj->body->x - origin[0];
                            ours[count].dy = obj->body->y - origin[1];
                            ours[count].heading = func_800B9208(&ours[count].dx);
                            ours[count].dist = func_8002E99C(FIXMUL8(ours[count].dx >> 4, ours[count].dx >> 4) + FIXMUL8(ours[count].dy >> 4, ours[count].dy >> 4)) << 4;
                            if (obj->role != 0x11) {
                                ours[count].u.attr[0] = obj->attr[0];
                                ours[count].u.attr[1] = obj->attr[1];
                                ours[count].u.attr[2] = obj->attr[2];
                            } else {
                                ours[count].u.attr[0] = -1;
                            }
                            if (obj->role == 0x1B && !(D_80080C10 & 8)) {
                                ours[count].flag = 0;
                            } else {
                                ours[count].flag = 1;
                            }
                            count++;
                            ours[count].obj = NULL;
                        }
                        break;
                }
                i++;
            } while (i < 11);
            func_800CC7C4(ours);

            count = 0;
            i = 0;
            do {
                obj = D_80085040[D_800886E0][i];
                theirs[count].dx = obj->body->x - origin[0];
                theirs[count].dy = obj->body->y - origin[1];
                theirs[count].heading = func_800B9208(&theirs[count].dx);
                theirs[count].dist = func_8002E99C(FIXMUL8(theirs[count].dx >> 4, theirs[count].dx >> 4) + FIXMUL8(theirs[count].dy >> 4, theirs[count].dy >> 4)) << 4;
                theirs[count].obj = obj;
                theirs[count].flag = 0;
                if (func_800CC978(&theirs[count]) == 1) {
                    s32 range = theirs[count].dist;

                    if (D_80080C10 & 0x08000000) {
                        score = range >> 21;
                    } else {
                        score = range >> 19;
                    }
                    if (score < 50) {
                        score = 80 - score;
                    } else {
                        score = 5;
                    }
                    if (D_80080C10 & 0x40) {
                        score += abs(theirs[count].obj->body->x - D_80084F30) >> 22;
                    } else {
                        s16 heading = theirs[count].heading;

                        if (((heading + 0x471) & 0xFFF) >= 0x8E4) {
                            score /= 12;
                        } else if (((heading + 0x31C) & 0xFFF) >= 0x639) {
                            score /= 6;
                        }
                    }
                    body = obj->body;
                    if (body->vx | body->vy) {
                        diff = abs(func_800B9208(&body->vx) - theirs[count].heading);
                        turn = diff;
                        if (((0xFFF - diff) & 0xFFF) < diff) {
                            turn = (0xFFF - diff) & 0xFFF;
                        }
                        if (turn < 0x31C) {
                            theirs[count].flag = 1;
                            score = score * 5 / 6;
                        }
                    }
                    switch (obj->role) {
                        case 6:
                        case 0x1A:
                            score /= 3;
                            break;
                    }
                } else {
                    score = -1;
                }
                theirs[count].u.score = score;
                count++;
                i++;
                theirs[count].obj = NULL;
            } while (i < 11);
            func_800CC6A8(theirs);

            t = theirs;
            while (t->obj != NULL) {
                if (ours[0].obj == NULL) {
                    break;
                }
                if (t->u.score >= 6) {
                    o = ours;
                    best_value = 1;
                    best = NULL;
                    for (; o->obj != NULL; o++) {
                        dx = func_800CCA7C(o, t);
                        if (best_value < dx) {
                            best = o;
                            best_value = dx;
                        }
                    }
                    if (best != NULL) {
                        best->obj->target = t->obj;
                        t->u.score = -1;
                        func_800CC914(best);
                    }
                }
                t++;
            }

            for (o = ours; o->obj != NULL; o++) {
                if (D_80080C10 & 8) {
                    o->obj->target = NULL;
                    if (D_8008A058 != NULL) {
                        t = theirs;
                        if (o->obj->body->y < D_8008A058->body->y + 0x300000) {
                            found = NULL;
                            for (; t->obj != NULL; t++) {
                                if (t->u.score >= 0 && t->dist > o->dist) {
                                    origin[0] = o->obj->body->x - t->obj->body->x;
                                    oy = o->obj->body->y;
                                    origin[1] = oy - t->obj->body->y;
                                    dx = origin[0];
                                    if (dx < 0) {
                                        dx = -dx;
                                    }
                                    if (oy < 0) {
                                        oy = -oy;
                                    }
                                    dy = origin[1];
                                    if (dy < 0) {
                                        dy = -dy;
                                    }
                                    if (dx < dy) {
                                        dx = dy + dx / 2;
                                    } else {
                                        dx += dy / 2;
                                    }
                                    if (dx <= 0x5FFFFF) {
                                        found = t;
                                        break;
                                    }
                                }
                            }
                            if (found != NULL) {
                                o->obj->target = found->obj;
                                found->u.score = -1;
                            }
                        }
                    }
                } else {
                    o->obj->target = NULL;
                }
            }
            func_80032F3C(0, ours);
            func_80032F3C(0, theirs);
        }
    }
}
