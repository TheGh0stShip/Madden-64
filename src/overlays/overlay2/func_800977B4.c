#include "types.h"

typedef struct { void *sprite; s16 x04; s8 x06; s8 x07; } Anim;
typedef struct { u8 pad00[0x14]; s32 flags; } Sprite;
typedef struct { s32 x; s32 y; } Pair;
typedef struct {
    u8 pad00[0x3C]; s32 x3C; Sprite *x40; Sprite *x44; u8 pad48[0x18];
    s32 row; s32 mode; s32 x68; u32 len; s32 x70; void *list[17]; void *flag[8];
} Obj;

extern u8 D_800C4AD4[][13];
extern u8 D_800C3094[];
extern s8 D_800C4B3C[];
extern s32 D_800C10C0;
extern s32 D_800C10C4;
extern Pair D_800892E0;
extern s32 D_800BFEA8;
extern s16 D_800C4AD0;

void *func_800DD634(void);
u32 func_80030DF0(void);
void func_80097E28(Obj *, s32);
void func_800DF6EC(void);
u8 *func_8004DFBC(u8 *, s32);
s32 func_8004DF94(u8 *);
void func_80097F20(Obj *);
void func_8001EC20(s32, s32);
void func_80092B98(void);
void func_800DF72C(void);
void func_80016FF4(s32);
void func_80016FE4(s32);
void func_800DD514(s32 *);
void func_8009809C(void);
void func_800DD7E8(Anim *);
void func_80024F5C(void);

void func_800977B4(void *arg0, s32 arg1, s16 msg) {
    Obj *obj = arg0;
    Anim anim;
    s32 list;
    Sprite *a;
    Sprite *b;
    u32 buttons;
    s32 row;
    u32 col;

    func_800DD634();
    list = obj->x3C;
    a = obj->x40;
    b = obj->x44;
    buttons = func_80030DF0();
    if (msg == 13) {
        func_80097E28(obj, 0);
        obj->x70 = 0;
    }
    if (obj->x70 == 1) {
        return;
    }
    if (buttons & 0x800) {
        func_800DF6EC();
        if (obj->mode == 0) {
            if (obj->row == 0) {
                obj->row = 7;
            } else {
                obj->row--;
            }
            func_80097E28(obj, obj->row);
        } else {
            u8 *p;
            row = obj->row;
            col = obj->len;
            p = func_8004DFBC(D_800C3094, D_800C4AD4[row][col]);
            if (p[1] != 0) {
                D_800C4AD4[row][col] = p[1];
            } else {
                D_800C4AD4[row][col] = D_800C3094[0];
            }
            func_80097F20(obj);
            func_8001EC20(list, obj->row + 9);
            func_80092B98();
        }
    }
    if (buttons & 0x400) {
        func_800DF6EC();
        if (obj->mode == 0) {
            if (obj->row == 7) {
                obj->row = 0;
            } else {
                obj->row++;
            }
            func_80097E28(obj, obj->row);
        } else {
            u8 *p;
            row = obj->row;
            col = obj->len;
            p = func_8004DFBC(D_800C3094, D_800C4AD4[row][col]);
            if (p == D_800C3094) {
                D_800C4AD4[row][col] = D_800C3094[func_8004DF94(p) - 1];
            } else {
                D_800C4AD4[row][col] = D_800C3094[p - D_800C3094 - 1];
            }
            func_80097F20(obj);
            func_8001EC20(list, obj->row + 9);
            func_80092B98();
        }
    }
    if (buttons & 0x200) {
        func_800DF6EC();
        if (obj->mode == 0) {
            D_800C4B3C[obj->row] ^= 1;
            if (D_800C4B3C[obj->row] == 0) {
                obj->flag[obj->row] = &D_800C10C0;
            } else {
                obj->flag[obj->row] = &D_800C10C4;
            }
            func_8001EC20(list, obj->row + 17);
        } else if (obj->len != 0) {
            obj->len--;
            func_80097F20(obj);
        }
    }
    if (buttons & 0x100) {
        func_800DF6EC();
        if (obj->mode == 0) {
            D_800C4B3C[obj->row] ^= 1;
            if (D_800C4B3C[obj->row] == 0) {
                obj->flag[obj->row] = &D_800C10C0;
            } else {
                obj->flag[obj->row] = &D_800C10C4;
            }
            func_8001EC20(list, obj->row + 17);
        } else if (obj->len < 8) {
            obj->len++;
            if (D_800C4AD4[obj->row][obj->len] == 0) {
                D_800C4AD4[obj->row][obj->len] = ' ';
                D_800C4AD4[obj->row][obj->len + 1] = 0;
                func_80097F20(obj);
                func_8001EC20(list, obj->row + 9);
                func_80092B98();
            } else {
                func_80097F20(obj);
            }
        }
    }
    if (buttons & 0x8000) {
        func_800DF72C();
        if (obj->mode == 0) {
            obj->mode = 1;
            func_80016FF4(D_800892E0.x);
            func_80016FF4(D_800892E0.y);
            D_800C4B3C[obj->row] = 1;
            obj->flag[obj->row] = &D_800C10C4;
            func_8001EC20(list, obj->row + 17);
            a->flags &= ~1;
            obj->len = 0;
            func_80097F20(obj);
            b->flags |= 1;
        } else {
            b->flags &= ~1;
            a->flags |= 1;
            obj->mode = 0;
            func_80016FE4(D_800892E0.x);
            func_80016FE4(D_800892E0.y);
        }
    }
    if (buttons & 0x1000) {
        func_800DD514(&D_800BFEA8);
        func_8009809C();
        func_800DF72C();
        anim.x04 = 0xF0;
        anim.x06 = 2;
        anim.x07 = 10;
        anim.sprite = (void *)list;
        func_800DD7E8(&anim);
        anim.sprite = a;
        func_800DD7E8(&anim);
        anim.sprite = b;
        func_800DD7E8(&anim);
    }
    if (msg == 17) {
        D_800C4AD0 = 0;
        func_80024F5C();
        func_800DF72C();
        anim.x04 = 0xF0;
        anim.x06 = 2;
        anim.x07 = 10;
        anim.sprite = (void *)list;
        func_800DD7E8(&anim);
        anim.sprite = a;
        func_800DD7E8(&anim);
        anim.sprite = b;
        func_800DD7E8(&anim);
    }
}
