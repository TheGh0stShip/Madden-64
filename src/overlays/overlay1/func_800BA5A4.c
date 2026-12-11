#include "types.h"
#include "fixmul.h"

typedef struct {
    u8 unk_00[0x14];
    s32 flags;
    u8 unk_18[0x4];
    s32 x;
    s32 y;
} Cam;

typedef struct {
    u8 unk_00[0x24];
    Cam *cam;
} Player;

extern u16 D_800718EC;
#include "frame_delta.h"
typedef struct { s16 v; } DirEntry;
extern DirEntry D_80069BEC[];
extern u16 D_8008A640;
extern Cam *D_8008A5EC[];
extern Cam *D_8008794C;
extern Cam *D_80086178;
extern Player *D_80085040[2][22];
extern u16 D_80086BE0;
extern u16 D_80087988;

void func_800B9274(s16 angle, s32 *out, s32 length);
void func_800B6378(Cam *);

void func_800B5E80(u32 flags, s8 sx, s8 sy, u8 zoom) {
    s32 buf[4];
    s32 tmp[6];
    s32 x, y;
    s32 dx, dy, d;
    s32 m;
    u16 angle;
    s16 i;
    Cam *cam;

    D_800718EC -= D_8008A5B4;
    if ((s16)D_800718EC < 0) {
        angle = D_80069BEC[(flags & 0xF00) >> 8].v;
        if (sx == 0 && sy == 0) {
            zoom = 0;
        }
        D_800718EC = 0;
        if (D_80069BEC[(flags & 0xF00) >> 8].v == -1) {
            if (!zoom) {
                goto copy;
            }
        }
        if (zoom) {
            angle = D_8008A640;
            if (sy > 0) {
                angle = (angle + 0x800) & 0xFFF;
            } else {
                sx = -sx;
                sy = -sy;
            }
        } else {
            angle = (angle + D_8008A640) & 0xFFF;
        }
        if (D_8008A5EC[0] == D_8008794C) {
        if (zoom) {
            func_800B9274((angle - 0x400) & 0xFFF, buf, D_8008A5B4 << 17);
            tmp[0] = FIXMUL8(buf[0], sx << 13);
            tmp[1] = FIXMUL8(buf[1], sx << 13);
            func_800B9274(angle, buf, D_8008A5B4 << 17);
            buf[0] = tmp[0] + FIXMUL8(buf[0], sy << 13);
            buf[1] = tmp[1] + FIXMUL8(buf[1], sy << 13);
        } else {
            func_800B9274(angle, buf, D_8008A5B4 << 17);
        }
        cam = D_8008794C;
        x = cam->x + buf[0];
        y = cam->y + buf[1];
        if (x < -0x1900000) x = -0x1900000;
        if (x > 0x1900000) x = 0x1900000;
        if (y < -0x3C00000) y = -0x3C00000;
        if (y > 0x3C00000) y = 0x3C00000;
        cam->x = x;
        cam->y = y;

        dx = x - D_80086178->x;
        if (dx < 0) dx = -dx;
        dy = y - D_80086178->y;
        if (dy < 0) dy = -dy;
        if (dx < dy) d = dy + dx / 2; else d = dx + dy / 2;
        if (d <= 0x5FFFF) {
            func_800B6378(D_80086178);
            return;
        }
        for (i = 0; i < 11; i++) {
            dx = x - D_80085040[0][i]->cam->x;
            if (dx < 0) dx = -dx;
            dy = y - D_80085040[0][i]->cam->y;
            if (dy < 0) dy = -dy;
            if (dx < dy) d = dy + dx / 2; else d = dx + dy / 2;
            if (d <= 0x5FFFF) {
                goto hit;
            }
            dx = x - D_80085040[1][i]->cam->x;
            if (dx < 0) dx = -dx;
            dy = y - D_80085040[1][i]->cam->y;
            if (dy < 0) dy = -dy;
            if (dx < dy) d = dy + dx / 2; else d = dx + dy / 2;
            if (d <= 0x5FFFF) {
                D_80086BE0 = i;
                D_80087988 = 1;
                func_800B6378(D_80085040[1][i]->cam);
            }
        }
        } else {
            D_8008794C->flags |= 1;
            D_8008A5EC[0] = D_8008794C;
            func_800B9274(angle, buf, 0x80000);
            D_8008794C->x += buf[0];
            D_8008794C->y += buf[1];
        }
        return;
hit:
        D_80087988 = 0;
        D_80086BE0 = i;
        func_800B6378(D_80085040[0][i]->cam);
        return;
    }
copy:
    if (D_8008A5EC[0] != D_8008794C) {
        D_8008794C->x = D_8008A5EC[0]->x;
        D_8008794C->y = D_8008A5EC[0]->y;
    }
}
