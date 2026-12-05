#include "types.h"
typedef struct { u32 w0; u32 w1; } GfxPair;
typedef struct { s16 ob[3]; u16 flag; s16 tc[2]; u8 cn[4]; } SceneVtx;
typedef struct { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; } SceneArg;
extern GfxPair *D_80084F5C;
extern u16 D_80064A4C, D_80064A4E;
extern s16 D_8008955C;
extern f32 D_80065464, D_80087924, D_80087930;
extern volatile u16 D_8008A5B4;
extern s32 D_80065488, D_8006548C, D_80065490, D_80065494, D_80065498, D_8006549C;
extern SceneVtx *D_80065460;
extern s32 D_8008B654;
extern s16 D_80087A68;
extern s32 func_8002E828(s16); extern s32 func_8002E848(s16);
extern void func_8000C790(s32); extern void func_8000A3C0(s32); extern void func_80009E14(s32);
extern void func_8000A22C(s32); extern void func_8000A8B8(s32); extern void func_8000A984(s32);
extern void func_8000A874(s32); extern void func_8000A8FC(s32); extern void func_8000A830(s32);
extern void func_80009E58(s32); extern void func_8000B1D8(s32,s32,s32,s32,s32);
extern void func_8000A940(s32); extern void func_80009310(s32,s32);
extern void func_8000979C(s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32);
extern void func_8000B008(s32); extern void func_8000AFA8(s32); extern void func_8000A63C(s32,s32);
extern void func_8000AECC(s32,s32); extern void func_8000A08C(s32,s32,s32,s32);

void display_scene_render(s32 unused, SceneArg *arg) {
    s32 dist; s16 dx; s16 dy; s32 u0,v0,u1,v1; SceneVtx *vtx; s32 r,g,b; f32 c; s32 one,two,four;
    dist = D_80064A4E;
    if (dist < 300) dist = 300;
    if (dist > 700) dist = 700;
    D_8008955C = (D_80064A4C + 0xC00) & 0xFFF;
    D_80087924 = (f32)func_8002E828(D_8008955C) * D_80065464 * (1.0 / 768.0) * (f32)dist;
    D_80087930 = (f32)func_8002E848(D_8008955C) * D_80065464 * (1.0 / 768.0) * (f32)dist;
    D_80065498 = (s16)((f32)dist * (D_80087924 * (1.0 / 48.0)) * D_8008A5B4);
    D_8006549C = -(s16)((f32)dist * (D_80087930 * (1.0 / 48.0)) * D_8008A5B4);
    D_80065490 += D_80065498; D_80065488 += D_80065498;
    D_80065494 += D_8006549C; D_8006548C += D_8006549C;
    if (D_80065490 >= 0x4000) D_80065490 = 0;
    if (D_80065494 >= 0x4000) D_80065494 = 0;
    if (D_80065488 > 0x7FFF) D_80065488 = 0x4000;
    if (D_8006548C > 0x7FFF) D_8006548C = 0x4000;
    if (D_80065490 < -0x3FFF) D_80065490 = 0;
    if (D_80065494 < -0x3FFF) D_80065494 = 0;
    if (D_80065488 < 0) D_80065488 = 0x3FFF;
    if (D_8006548C < 0) D_8006548C = 0x3FFF;
    vtx = D_80065460; u0=D_80065490; v0=D_80065494; u1=D_80065488; v1=D_8006548C;
    vtx[0].tc[0]=u0; vtx[0].tc[1]=v0; vtx[1].tc[0]=u1; vtx[1].tc[1]=v0;
    vtx[2].tc[0]=u0; vtx[2].tc[1]=v1; vtx[3].tc[0]=u1; vtx[3].tc[1]=v1;
    vtx[4].tc[0]=u0; vtx[4].tc[1]=v0; vtx[5].tc[0]=u1; vtx[5].tc[1]=v0;
    vtx[6].tc[0]=u0; vtx[6].tc[1]=v1; vtx[7].tc[0]=u1; vtx[7].tc[1]=v1;
    vtx[8].tc[0]=u0; vtx[8].tc[1]=v0; vtx[9].tc[0]=u1; vtx[9].tc[1]=v0;
    vtx[10].tc[0]=u0; vtx[10].tc[1]=v1; vtx[11].tc[0]=u1; vtx[11].tc[1]=v1;
    vtx[12].tc[0]=u0; vtx[12].tc[1]=v0; vtx[13].tc[0]=u1; vtx[13].tc[1]=v0;
    vtx[14].tc[0]=u0; vtx[14].tc[1]=v1; vtx[15].tc[0]=u1; vtx[15].tc[1]=v1;
    func_8000C790(D_8008B654);
    { GfxPair *gfx=D_80084F5C; D_80084F5C=gfx+1; gfx->w0=0xE7000000; gfx->w1=0; }
    func_8000A3C0(0x100000); func_80009E14(0);
    { GfxPair *gfx=D_80084F5C; D_80084F5C=gfx+1; gfx->w0=0xFCFFFFFF; gfx->w1=0xFFFCF838; }
    func_8000A22C(0); func_8000A8B8(0x2000); func_8000A984(0x80000); func_8000A874(0);
    func_8000A8FC(0); func_8000A830(0xC00); func_80009E58(0); func_8000B1D8(0x8000,0x8000,0,0,1);
    func_8000A940(0x8000); func_80009310(0,arg->unkC);
    func_8000979C(arg->unk10,2,0x40,0x40,0,0,0,6,6,0,0);
    func_8000B008(0x32205); func_8000AFA8(0x10204); func_8000A63C(0xC8000000,0x112048);
    two=2; four=4; func_8000AECC(0x3C0,0x3DE);
    if (D_80087A68 == 3) { r=0xFF; g=0xFF; b=0xFF; }
    else if (D_80087A68 == 1) { r=0x20; g=0x20; b=0x20; }
    else if (D_80087A68 == two) { r=0x62; g=0x7F; b=0xD6; }
    else if (D_80087A68 == four) { r=0; g=0; b=0; }
    else { r=0x62; g=0x7F; b=0xD6; }
    func_8000A08C(r,g,b,0);
    { GfxPair *gfx=D_80084F5C; D_80084F5C=gfx+1; gfx->w0=0x040040FF; gfx->w1=(u32)vtx; }
    { GfxPair *gfx=D_80084F5C; D_80084F5C=gfx+1; gfx->w0=0xB1000402; gfx->w1=0x20406; }
    { GfxPair *gfx=D_80084F5C; D_80084F5C=gfx+1; gfx->w0=0xB1080C0A; gfx->w1=0xA0C0E; }
    { GfxPair *gfx=D_80084F5C; D_80084F5C=gfx+1; gfx->w0=0xB1101412; gfx->w1=0x121416; }
    { GfxPair *gfx=D_80084F5C; D_80084F5C=gfx+1; gfx->w0=0xB1181C1A; gfx->w1=0x1A1C1E; }
}
