#include "types.h"

typedef struct { s32 ids[200]; s16 count; } Roster;
typedef struct { s32 value; s32 unk4; } Item;
typedef struct { s8 type; u8 pad01[3]; u8 *text; } Entry;
typedef struct { u8 pad00[0xC]; Entry entries[1]; } Table;
typedef struct { u8 pad00[0x14]; s32 flags; } Flags;
typedef struct {
    s32 unk_0;
    s16 unk_4;
    s16 unk_6;
    s16 unk_8;
    u8 pad0A[2];
    s32 unk_C;
    s32 unk_10;
    u8 pad14[0x14];
    s32 unk_28;
    u8 pad2C[4];
    s32 unk_30;
    u8 pad34[4];
    s32 unk_38;
    u8 pad3C[0x14];
    s32 unk_50;
} Game;
typedef struct {
    s32 root;
    u8 pad04[0x14];
    s32 unk_18;
    s32 unk_1C;
    s32 unk_20;
    u8 pad24[8];
    s32 unk_2C;
    s32 unk_30;
    s32 unk_34;
    u8 pad38[0x3C];
    s32 slot0;
    void *unk_78[0x45];
} Obj;
typedef struct {
    u8 pad00[0x24];
    s32 unk_24;
    s32 unk_28;
    s32 unk_2C;
    s32 unk_30;
    u8 pad34[0x10];
    s32 unk_44;
    void *unk_48;
} State;

extern s16 D_8006B9E0;
extern u16 D_8006B9E4[];
extern u8 D_80071A28[];
extern u8 D_80080C90[];
extern u16 D_80084F40;
extern Game *D_80087938;
extern u16 D_800892B4;
extern s32 D_800892E8[4];
extern u16 D_800BDF0C;
extern s32 D_800BDF10[];
extern s32 D_800BDF58[];
extern void *D_800BDF7C[];
extern s16 D_800BDFA6;
extern s32 D_800BDFAC[2];
typedef struct { s8 count; s8 unk1; Item *items; } ListHead;
extern ListHead D_800BF1F0[2];
extern s32 D_800BFA6C[];
extern s32 D_800BFA8C[];
extern s8 D_800BFAB4[];
typedef struct { s8 unk0; s8 unk1; u8 pad2[0x20]; s16 unk22; } MenuInfo;
extern MenuInfo D_800BFAC0;
extern void *D_800BFAE8[];
extern void *D_800BFAF0[];
extern u16 D_800C391C[];
extern Item *D_800C3A18;
extern Item *D_800C3A20;
extern void *D_800C48B8[];
extern s16 D_800C4EE0;
extern u16 D_800C4EE8;
extern s16 D_800C502A;
extern Table *D_800C505C;
extern Table D_800C06AC;
extern s16 D_800C507C;
extern Roster *D_800C5094;
extern u16 D_800C5CD8;
extern s16 D_800C5CE0;
extern s16 D_800C5D30;

void func_80016FC4(u16);
s16 func_80016FD4(void);
void func_80016FE4(s32);
void func_80016FF4(s32);
void func_80017B80(void *);
s32 func_8000D8DC(s32, Game *);
void func_8001F25C(s32, s16, s32);
void func_8001F848(s32, s32, s32);
void func_8001FA0C(void);
void func_80024694(void);
void *func_80032E00(s32, s32);
void func_80033308(s32, void *, s32, s32);
void func_8003647C(u16, s32);
u8 *func_8003A7B8(s32);
void func_8003A7DC(s32, void *);
void func_8003A8CC(s32, void *);
void func_8003AE80(void *, void *);
s32 func_800B2E94(u8 *);
Roster *func_800D3FF4(s32, s32, Entry *, s32, s32);
void func_800D54E4(s32);
void func_800D5C1C(s32, Obj *, s32 *);
void func_800D6060(s32, MenuInfo *, Obj *);
State *func_800DD634(void);
void func_800DD694(s32, s32, s32);
void func_800DFAF8(s32, s32 *, s32);

/* Sets up the player-select screen: clears the object slots, builds the two list
 * headers (D_800BF1F0), loads the highlighted player's model and fills the menu rows. */
void func_800B1F68(Obj *arg0) {
    Obj *obj;
    State *state;
    State *other;
    s32 *slots;
    s8 i;
    s8 count;
    u16 *id;
    u16 *id2;
    u8 *text;
    u8 *p;
    s32 handle;
    s32 seven;

    state = func_800DD634();
    obj = arg0;
    slots = &obj->slot0;
    D_800C5CD8 = D_800BDF0C;
    func_800DD694(0x48, 0x12, 9);
    for (i = 1; i < 0x46; i++) {
        slots[i] = 0;
    }
    func_80024694();
    D_800C505C = &D_800C06AC;
    D_800BDFA6 = 0;
    D_800C5D30 = 0;
    D_800C507C = 0;
    D_800C5CE0 = 0;
    D_800C5094 = func_800D3FF4(D_800BDF10[0] | 0x02000001, D_8006B9E0, D_800C06AC.entries, 0, 0);
    while (D_800C505C->entries[D_800C502A].type != -1) {
        D_800C502A++;
    }
    if (D_800C4EE8 != 0x5AA5) {
        D_800C3A18 = func_80032E00(0, 0x48);
        for (i = 0; i < 9; i++) {
            D_800C3A18[i].value = D_800BDF58[i];
            D_800C3A18[i].unk4 = 0;
        }
        D_800BF1F0[0].count = 9;
    } else {
        D_800C3A18 = func_80032E00(0, 8);
        D_800C3A18->value = D_800BDF58[0];
        D_800C3A18->unk4 = 0;
        D_800BF1F0[0].count = 1;
    }
    D_800BF1F0[0].unk1 = 0;
    D_800BF1F0[0].items = D_800C3A18;
    D_800C3A20 = func_80032E00(0, D_800C502A * 8);
    for (i = 0; i < D_800C502A; i++) {
        D_800C3A20[i].value = (s32)D_800C505C->entries[i].text;
        D_800C3A20[i].unk4 = 0;
    }
    D_800BF1F0[1].unk1 = 0;
    D_800BF1F0[1].count = D_800C502A;
    D_800BF1F0[1].items = D_800C3A20;
    obj->unk_18 = 0x3F8;
    obj->unk_1C = 0;
    obj->unk_20 = 0xFA;
    func_800D5C1C(0x3E8, obj, D_800BFA8C);
    if (D_800C4EE8 == 0x5AA5) {
        func_800DFAF8(obj->root, D_800BFA6C, 0);
    }
    slots[0] = 0x46;
    func_800D54E4(1);
    other = func_800DD634();
    other->unk_24 = D_800892E8[0];
    other->unk_28 = D_800892E8[1];
    other->unk_2C = D_800892E8[2];
    other->unk_30 = D_800892E8[3];
    func_80016FF4(D_800892E8[0]);
    func_80016FF4(D_800892E8[1]);
    func_80016FF4(D_800892E8[2]);
    func_80016FF4(D_800892E8[3]);
    D_800BFAC0.unk1 = D_800C5094->count;
    D_800BFAC0.unk0 = 6;
    D_800BFAC0.unk22 = D_800C502A + 1;
    D_800C4EE0 = func_80016FD4();
    func_80016FC4(D_80084F40);
    D_80087938 = func_80032E00(0, 0x88);
    func_80033308(0, D_80087938, 0x88, 0);
    if (D_800C5094->count > 0) {
        seven = 7;
        text = func_8003A7B8(D_8006B9E4[D_800C5094->ids[0]]);
        obj->unk_78[6] = D_800BFAE8[text[0x60]];
        obj->unk_78[7] = D_800BFAF0[text[0x61]];
        D_80087938->unk_28 = -1;
        D_80087938->unk_38 = 0;
        D_80087938->unk_4 = 4;
        D_80087938->unk_6 = 0;
        D_80087938->unk_8 = 0;
        D_80087938->unk_10 = 0;
        D_80087938->unk_30 = D_800C391C[D_80071A28[D_8006B9E4[D_800C5094->ids[0]]]];
        D_80087938->unk_50 = (s32)D_800C48B8[D_8006B9E4[D_800C5094->ids[0]]];
        id = &D_800892B4;
        *id = D_8006B9E4[D_800C5094->ids[0]];
        func_80017B80((void *)D_80087938->unk_50);
        state->unk_44 = 0;
        state->unk_48 = (void *)D_80087938->unk_50;
        D_80087938->unk_28 = seven;
        func_8003647C(D_80084F40, 7);
        D_80087938->unk_C = 0x18;
        D_80087938->unk_0 = seven;
        handle = func_8000D8DC(0, D_80087938);
        D_80087938->unk_38 = handle;
        func_80016FE4(handle);
        state->unk_44 = D_80087938->unk_38;
        func_8003A7DC(*id, D_80080C90);
        func_8003A8CC(*id, D_80080C90 + 0x6C);
        func_8003AE80(D_80080C90 + 0x6C, D_80080C90 + 0xDA);
        func_8001F25C(0, *id, 0);
        func_8003A7DC(*id, D_80080C90);
        func_8001F848(0, *id, 0);
        func_8001FA0C();
    } else {
        state->unk_44 = 0;
        state->unk_48 = 0;
    }
    count = 4;
    if (D_800C502A < 4) {
        count = D_800C502A;
    }
    for (i = 0; i < count; i++) {
        obj->unk_78[D_800BFAB4[i]] = D_800C505C->entries[i].text;
        p = D_800C505C->entries[i].text;
        while (*p++ != 0) {
        }
        *(D_800BFAB4[i] + 1 + obj->unk_78) = p;
    }
    obj->unk_34 = 0x400;
    obj->unk_2C = 0;
    obj->unk_30 = 0xFA;
    func_800D6060(0x3F0, &D_800BFAC0, obj);
    obj->unk_78[0x37] = (void *)func_800B2E94(D_800C505C->entries[0].text);
    obj->unk_78[0x38] = D_800BDF7C[0];
    D_800BDFAC[0] = 0;
    D_800BDFAC[1] = 0;
    id2 = &D_800892B4;
    func_8001F25C(0, *id2, 0);
    func_8003A7DC(*id2, D_80080C90);
    func_8001F848(0, *id2, 0);
    func_8001FA0C();
}
