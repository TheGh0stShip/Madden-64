#include "types.h"

typedef struct {
    u8 pad00[0x1E];
    u8 team;
} Inner;

typedef struct {
    u8 pad00[4];
    Inner *inner;
    u8 pad08[8];
    s16 team;
} Ctrl;

typedef struct {
    u8 pad00[0x20];
    s32 pos;
} Obj;

typedef struct {
    Obj *obj;
    s32 pad04;
} ObjEntry;

extern s16 D_8006B9BE;
extern s16 D_8006B9C6;
extern s16 D_8006B9C8;
extern s16 D_8007E80C;
typedef struct {
    u16 score;
    u8 pad02[0x214A];
} Team;

extern Team D_80082D94[2];
extern s16 D_80084F34;
extern s16 D_80085280;
extern s16 D_800857B2;
extern s16 D_800857C0;
extern s16 D_800857CA;
extern s16 D_8008580C;
extern char D_80085818[8][9];
extern ObjEntry D_80086DEC[];
extern s16 D_800876DC;
extern s16 D_80087758;
extern s16 D_80087768;
extern s16 D_800878D8;
extern s32 D_8008793C;
extern s16 D_80087AAC;
extern s16 D_80088088;
extern s16 D_800880B0;
extern s16 D_80088AE4;
extern s16 D_80089320;
extern s32 D_80089478;
extern s32 D_80089530[8];
#include "frame_delta.h"
extern u16 D_8008B370;

void func_800AD404(void);
void func_800AF104(void);
Ctrl *func_800209AC(void);
s16 func_800DD28C(s32);
s16 func_800DD524(s32);
s32 func_80030B54(s16);
void func_8003CE88(s32, s32, s32);
void func_800AE560(void);
void func_8002062C(void);
void func_80020938(void);
void func_800167FC(s16, char *);
void func_800AAEF0(s16, char *);
void func_8002E688(char *, char *);
s16 func_800B932C(s16, s16);
s16 func_800B93D0(s16);
void func_8001EAA8(s32);

void func_800AA370(void) {
    s16 i;
    s16 done;
    s32 flags;
    s16 cur;
    s16 target;
    s32 step;
    s16 val;
    s32 c;
    s32 r;
    s32 m;
    s32 btn;
    Ctrl *p;
    char buf[16];

    if (D_8006B9BE != -1 && D_800857C0 != 0) {
        D_800857CA -= D_8008A5B4;
        if (D_800857CA < 0) {
            func_800AD404();
            func_800AF104();
        }
    }

    done = 0;
    if (D_8006B9C6 != -1) {
        cur = D_8008580C;
        target = D_800878D8;
        if (cur != target) {
            step = (s16)(target - cur);
            step = D_8008A5B4 * ((step >> 15) | 1);
            D_8008580C = cur + step;
            if (((target - D_8008580C) ^ (s16)step) < 0) {
                D_8008580C = target;
            }
            D_80086DEC[D_8006B9C8].obj->pos = D_8008580C;
        }

        if (!(D_8008B370 & 0x80)) {
            D_80088088 -= D_8008A5B4;
            if (D_80088088 < 0) {
                flags = 0;
                p = func_800209AC();
                if (p->inner->team == D_80088AE4) {
                    btn = D_80085280;
                } else {
                    btn = D_800857B2;
                }
                if (!(btn & 0xC0)) {
                    if (D_80088088 < -120) {
                        if (D_800880B0 != D_80087768) {
                            if (p->inner->team != D_80088AE4) {
                                c = func_800DD28C(4);
                            } else {
                                c = func_800DD524(4);
                            }
                        } else {
                            m = p->inner->team != D_80088AE4;
                            if (p->team != D_80088AE4) {
                                m ^= 1;
                                if (m) {
                                    goto call28c;
                                }
                                c = func_800DD524(4);
                            } else {
                                if (m) {
                                call28c:
                                    c = func_800DD28C(4);
                                } else {
                                    c = func_800DD524(4);
                                }
                            }
                        }
                        if (c == 0xFE) {
                            flags = 2;
                        }
                        flags |= 4;
                    }
                } else {
                    D_80088088 = 0;
                    r = func_80030B54(btn & ~0xC0);
                    btn = r & ~D_80089478;
                    if (btn & 0x800) {
                        flags = 1;
                    } else if (btn & 0x400) {
                        flags = 2;
                    }
                    if (btn & 0xC004) {
                        flags |= 4;
                    }
                    D_80089478 = r;
                }
                if (flags & 1) {
                    if (D_800878D8 == 13) {
                        func_8003CE88(0x27, 0x69, 0x10);
                    }
                    D_8008B370 = 0;
                    D_800878D8 = 0;
                } else if (flags & 2) {
                    if (D_800878D8 == 0) {
                        func_8003CE88(0x27, 0x69, 0x10);
                    }
                    D_8008B370 = 1;
                    D_800878D8 = 13;
                }
                if (flags & 4) {
                    func_8003CE88(0x28, 0x69, 0x10);
                    done = 1;
                }
            }
            if (done == 1) {
                D_80088088 = 20;
                D_8008B370 |= 0x80;
            }
        } else {
            D_80088088 -= D_8008A5B4;
            if (D_80088088 < 0) {
                func_800AE560();
                if (!(D_8008B370 & 0xFF7F)) {
                    func_8002062C();
                } else {
                    func_80020938();
                }
            }
        }
    }

    D_8007E80C = 0;
    for (i = 0; i < 8; i++) {
        switch (i) {
        case 0:
            if (D_80082D94[0].score != D_80089530[i]) {
                D_80089530[i] = D_80082D94[0].score;
                func_800167FC(D_80082D94[0].score, D_80085818[i]);
                func_8001EAA8(9);
            }
            break;
        case 1:
            if (D_80082D94[1].score != D_80089530[i]) {
                D_80089530[i] = D_80082D94[1].score;
                func_800167FC(D_80082D94[1].score, D_80085818[i]);
                func_8001EAA8(10);
            }
            break;
        case 2:
            val = D_800876DC;
            if (val != D_80089530[i]) {
                D_80089530[i] = val;
                if (val < 5) {
                    func_800167FC(val, D_80085818[i]);
                } else if (val == 5) {
                    D_80085818[i][0] = 'O';
                    D_80085818[i][1] = 'T';
                    D_80085818[i][2] = 0;
                }
                func_8001EAA8(11);
            }
            break;
        case 3:
            val = D_80087AAC;
            if (val != D_80089530[i]) {
                D_80089530[i] = val;
                D_80085818[i][0] = 0;
                if (D_80087AAC < 60) {
                    D_80085818[i][0] = '0';
                    D_80085818[i][1] = 0;
                }
                func_800AAEF0(D_80087AAC, buf);
                func_8002E688(D_80085818[i], buf);
                func_8001EAA8(12);
            }
            break;
        case 4:
            val = D_80087758;
            if (val != D_80089530[i]) {
                if (D_80089320 != -1) {
                    D_80089530[i] = val;
                    func_800AAEF0(val, D_80085818[i]);
                } else {
                    D_80089530[i] = 1000;
                    D_80085818[i][0] = '-';
                    D_80085818[i][1] = 0;
                }
                func_8001EAA8(13);
            }
            break;
        case 5:
            val = D_80089320;
            if (val != D_80089530[i]) {
                D_80089530[i] = val;
                if (val <= 0) {
                    D_80085818[i][0] = '-';
                    D_80085818[i][1] = 0;
                } else {
                    func_800167FC(val, D_80085818[i]);
                }
                func_8001EAA8(14);
            }
            break;
        case 6:
            if (D_8008793C != 0x03200000) {
                val = -0x3BE;
                if (D_80089320 > 0) {
                    val = func_800B932C(D_80084F34, D_8008793C >> 16);
                }
                if (val != D_80089530[i]) {
                    D_80089530[i] = val;
                    if (D_80089320 <= 0) {
                        D_80085818[i][0] = '-';
                        D_80085818[i][1] = 0;
                    } else {
                        if (val <= 0) {
                            val = 1;
                        }
                        func_800167FC(val, D_80085818[i]);
                    }
                    func_8001EAA8(15);
                }
            } else {
                val = D_80089320 > 0 ? -0x3C0 : -0x3BF;
                if (val != D_80089530[i]) {
                    D_80089530[i] = val;
                    if (D_80089320 <= 0) {
                        D_80085818[i][0] = '-';
                        D_80085818[i][1] = 0;
                    } else {
                        D_80085818[i][0] = 'G';
                        D_80085818[i][1] = 'L';
                        D_80085818[i][2] = 0;
                    }
                    func_8001EAA8(15);
                }
            }
            break;
        case 7:
            val = func_800B93D0(D_80084F34);
            if (val != D_80089530[i]) {
                D_80089530[i] = val;
                func_800167FC(val, D_80085818[i]);
                func_8001EAA8(16);
            }
            break;
        }
    }
}
