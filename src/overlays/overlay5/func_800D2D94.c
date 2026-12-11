#include "types.h"

s32 func_800167FC();                   /* extern */
s32 func_8002E688();                   /* extern */
extern char D_80002040[];
extern s8 D_80002044;
extern s8 D_80002045;
extern u8 D_8006BE4C;

typedef struct NamePair {
    s16 first;
    s16 second;
} NamePair;

/* Eight-entry name/text-id table at 0x80088118. */
typedef struct NameTable {
    char names[8][11];      /* 0x00 */
    s16 text58[8];          /* 0x58 */
    s16 text68[8];          /* 0x68 */
    s16 text78[8];          /* 0x78 */
    s16 pad88[8];           /* 0x88 */
    NamePair title[8];      /* 0x98 */
    NamePair subtitle[8];   /* 0xB8 */
} NameTable;

extern NameTable D_80088118;
extern u8 D_800E7A48;
extern u8 D_800E7A54;
extern s32 D_800E7A58;
extern u8 D_800E7A80;
extern u8 D_800E7A8C;
struct Fields_var_arg0
{
  char pad_0[0xe4];
  u8 *unk_E4;
  char pad_E8[0x18];
  u8 *unk_100;
  char pad_104[0x18];
  void *unk_11C;
  u8 *unk_120;
  u8 *unk_124;
  u8 *unk_128;
};
struct Fields_object_D_800E7A5C
{
  u8 unk_0;
  s8 unk_1;
};
extern struct Fields_object_D_800E7A5C D_800E7A5C;

typedef struct { char c[2]; } Two;
void func_800D2D94(struct Fields_var_arg0 *arg0)
{
  u8 *var_s0_61;
  u8 *var_s0_90;
  if (arg0->unk_11C != (&D_8006BE4C))
  {
    arg0->unk_11C = D_80088118.names[D_800E7A58];
    func_800167FC(D_80088118.text58[D_800E7A58], &D_800E7A5C);
    func_800167FC(D_80088118.text68[D_800E7A58], &D_800E7A8C);
    func_800167FC(D_80088118.text78[D_800E7A58], &D_800E7A54);
    arg0->unk_120 = &D_800E7A5C;
    arg0->unk_124 = &D_800E7A8C;
    arg0->unk_128 = &D_800E7A54;
    var_s0_61 = &D_800E7A48;
    func_800167FC(D_80088118.title[D_800E7A58].first, &D_800E7A48);
    func_8002E688(&D_800E7A48, D_80002040);
    while (*var_s0_61++ != 0) { }
    func_800167FC(D_80088118.title[D_800E7A58].second, var_s0_61 - 1);
    arg0->unk_E4 = &D_800E7A48;
    var_s0_90 = &D_800E7A80;
    func_800167FC(D_80088118.subtitle[D_800E7A58].second, &D_800E7A80);
    func_8002E688(&D_800E7A80, D_80002040);
    while (*var_s0_90++ != 0) { }
    func_800167FC(D_80088118.subtitle[D_800E7A58].first, var_s0_90 - 1);
    arg0->unk_100 = &D_800E7A80;
    return;
  }
  *(Two *) &D_800E7A5C = *(Two *) &D_80002044;
  arg0->unk_120 = &D_800E7A5C;
  arg0->unk_124 = &D_800E7A5C;
  arg0->unk_128 = &D_800E7A5C;
  arg0->unk_E4 = &D_800E7A5C;
  arg0->unk_100 = &D_800E7A5C;
}
