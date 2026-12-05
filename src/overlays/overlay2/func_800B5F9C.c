#include "types.h"
#include "overlay2_roster_validation_strings.h"

typedef struct {
    void *title;
    void *text;
    void *unk08;
    void *yes;
    void *no;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
} Dialog;

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u8 pad6[0x10 - 0x6];
    u8 *unk10;
} Info;

typedef struct {
    u8 pad00[0x60];
    Info *unk60;
} Screen;

extern u16 D_80080CFC[];
extern u8 D_80080D78[][40];
extern u16 D_800BDF0A;
extern u8 D_800C0414[];
extern void *D_800C0648[];
extern u8 D_800C2AA0[];
extern u8 D_800C2AB0[];
extern u8 D_800C30BC[];
extern u8 D_800C30DC[];
extern u8 D_800C30F4[];
extern u8 D_800C3104[];
extern u8 D_800C317C[];
extern u8 D_800C3194[];
extern s16 D_800C5C36;

void func_80024694(void);
void func_80024E9C(void);
void func_80039D04(s32, u16);
u16 func_8003A1D0(void);
s32 func_8003A248(u16);
s32 func_8003FBF8(u16, s32);
void func_800AF0DC(Screen *, u16, s32);
u16 func_800AF1D4(s32);
void func_800AF23C(void);
void func_800B4078(Info *);
void func_800B411C(Screen *);
void func_800B4188(Info *, s32);
void func_800B41D4(Info *);
void func_800B478C(Screen *, u16);
void func_800B5DBC(Screen *);
s16 func_800B6398(Dialog *, s16);
s16 func_800BD520(u16);
s16 func_800D6454(Dialog *);
void func_800D67B8(Dialog *);

void func_800B5F9C(Screen *screen) {
    Dialog dialog;
    char line1[] = ROSTER_VALIDATION_HEADING;
    char line2[] = ROSTER_VALIDATION_SUBHEADING;
    Info *info;
    s16 ok;
    s16 valid;
    s16 done;
    u8 idx;
    u16 count;

    info = screen->unk60;
    func_800B411C(screen);
    func_800B4078(info);
    ok = 1;
    if (D_800C5C36 == 0 && func_800BD520(info->unk2) == 1) {
        func_800AF23C();
        ok = 0;
    }
    if (ok == 1) {
        if (D_800C5C36 == 0 && func_8003FBF8(D_80080CFC[info->unk4], 0) != 0xB) {
            ok = 0;
            func_800D67B8(&dialog);
            dialog.title = D_800C2AB0;
            dialog.text = D_800C2AA0;
            func_800D6454(&dialog);
        }
        valid = ok;
        if (valid == 1) {
            idx = D_80080D78[info->unk4][0] & 0x3F;
            count = func_800AF1D4(0);
            if (info->unk10[idx] <= D_800C0414[idx]) {
                func_800D67B8(&dialog);
                dialog.title = line1;
                dialog.text = line2;
                dialog.unk08 = D_800C0648[idx];
                ok = 0;
                func_800D6454(&dialog);
            } else if (count <= 40) {
                ok = 0;
                func_800D67B8(&dialog);
                dialog.title = D_800C317C;
                dialog.text = D_800C3194;
                func_800D6454(&dialog);
            } else if (func_8003A1D0() >= 127) {
                func_800D67B8(&dialog);
                ok = 0;
                dialog.title = D_800C30BC;
                if (D_800C5C36 == 1) {
                    dialog.text = D_800C30DC;
                } else {
                    dialog.text = D_800C30F4;
                }
                dialog.unk08 = D_800C3104;
                func_800D6454(&dialog);
            }
            valid = ok;
            if (valid == 1) {
                done = ok;
                if (func_800B6398(&dialog, info->unk4) != 0) {
                    done = 0;
                }
                if (done == ok) {
                    if (func_8003A248(D_80080CFC[info->unk4]) == done) {
                        func_80039D04(0, info->unk4);
                        func_80024E9C();
                        func_80024694();
                        D_800BDF0A = info->unk2;
                        func_800B478C(screen, info->unk2);
                        func_800AF0DC(screen, func_800AF1D4(0), 7);
                        func_800B41D4(info);
                        func_800B4188(info, 0);
                        func_800B5DBC(screen);
                    } else {
                        func_800D67B8(&dialog);
                        dialog.title = D_800C30BC;
                        if (D_800C5C36 == 1) {
                            dialog.text = D_800C30DC;
                        } else {
                            dialog.text = D_800C30F4;
                        }
                        dialog.unk08 = D_800C3104;
                        func_800D6454(&dialog);
                    }
                }
            }
        }
    }
}
