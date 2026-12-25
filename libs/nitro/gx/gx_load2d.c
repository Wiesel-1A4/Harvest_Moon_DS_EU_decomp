// mwcc: 2.0/base -lang c99
// Based on pret/pokediamond's NitroSDK decompilation
#include "nitro/types.h"
#include "nitro/OS_system.h"
#include "nitro/gx.h"

extern u32 GXi_DmaId;

// This file's static .bss (dsd: data_022bf02c; mwcc addresses statics relative to the section),
// declared as one object until the data pass.
typedef struct {
    s32 sBGExtPltt;
    u32 sBGExtPlttLCDCBlk;
    u32 sBGExtPlttLCDCOffset;
    s32 sOBJExtPltt;
    u32 sOBJExtPlttLCDCBlk;
    s32 sSubBGExtPltt;
    s32 sSubOBJExtPltt;
} GXiLoad2dVars;
extern GXiLoad2dVars data_022bf02c[1];
#define sBGExtPltt           (data_022bf02c[0].sBGExtPltt)
#define sBGExtPlttLCDCBlk    (data_022bf02c[0].sBGExtPlttLCDCBlk)
#define sBGExtPlttLCDCOffset (data_022bf02c[0].sBGExtPlttLCDCOffset)
#define sOBJExtPltt          (data_022bf02c[0].sOBJExtPltt)
#define sOBJExtPlttLCDCBlk   (data_022bf02c[0].sOBJExtPlttLCDCBlk)
#define sSubBGExtPltt        (data_022bf02c[0].sSubBGExtPltt)
#define sSubOBJExtPltt       (data_022bf02c[0].sSubOBJExtPltt)


static inline void *_GX_OBJ_PTR(){
    return (void *)0x6400000;
}
static inline void *_GXS_OBJ_PTR(){
    return (void *)0x6600000;
}

// 0x021370b0
void GX_LoadOAM(void *src, u32 offset, u32 size){
    GXi_DmaCopy32(GXi_DmaId, src, (void *)(0x7000000 + offset), size);
}

// 0x02137104
void GXS_LoadOAM(void *src, u32 offset, u32 size){
    GXi_DmaCopy32(GXi_DmaId, src, (void *)(0x7000400 + offset), size);
}

// 0x0213715c
void GX_LoadOBJ(void *src, u32 offset, u32 size){
    u32 base = (u32)_GX_OBJ_PTR();
    GXi_DmaCopy32(GXi_DmaId, src, (void *)(base + offset), size);
}

// 0x021371b4
void GXS_LoadOBJ(void *src, u32 offset, u32 size){
    u32 base = (u32)_GXS_OBJ_PTR();
    GXi_DmaCopy32(GXi_DmaId, src, (void *)(base + offset), size);
}

// 0x0213720c
void GX_LoadBG0Scr(void *src, u32 offset, u32 size){
    u32 base = (u32)G2_GetBG0ScrPtr();
    GXi_DmaCopy16(GXi_DmaId, src, (void *)(base + offset), size);
}

// 0x0213726c
void GXS_LoadBG0Scr(void *src, u32 offset, u32 size){
    u32 base = (u32)G2S_GetBG0ScrPtr();
    GXi_DmaCopy16(GXi_DmaId, src, (void *)(base + offset), size);
}

// 0x021372cc
void GX_LoadBG1Scr(void *src, u32 offset, u32 size){
    u32 base = (u32)G2_GetBG1ScrPtr();
    GXi_DmaCopy16(GXi_DmaId, src, (void *)(base + offset), size);
}

// 0x0213732c
void GXS_LoadBG1Scr(void *src, u32 offset, u32 size){
    u32 base = (u32)G2S_GetBG1ScrPtr();
    GXi_DmaCopy16(GXi_DmaId, src, (void *)(base + offset), size);
}

// 0x0213738c
void GX_LoadBG2Scr(void *src, u32 offset, u32 size){
    u32 base = (u32)G2_GetBG2ScrPtr();
    GXi_DmaCopy16(GXi_DmaId, src, (void *)(base + offset), size);
}

// 0x021373ec
void GXS_LoadBG2Scr(void *src, u32 offset, u32 size){
    u32 base = (u32)G2S_GetBG2ScrPtr();
    GXi_DmaCopy16(GXi_DmaId, src, (void *)(base + offset), size);
}

// 0x0213744c
void GX_LoadBG3Scr(void *src, u32 offset, u32 size){
    u32 base = (u32)G2_GetBG3ScrPtr();
    GXi_DmaCopy16(GXi_DmaId, src, (void *)(base + offset), size);
}

// 0x021374ac
void GXS_LoadBG3Scr(void *src, u32 offset, u32 size){
    u32 base = (u32)G2S_GetBG3ScrPtr();
    GXi_DmaCopy16(GXi_DmaId, src, (void *)(base + offset), size);
}

// 0x0213750c
void GX_LoadBG0Char(void *src, u32 offset, u32 size){
    u32 base = (u32)G2_GetBG0CharPtr();
    GXi_DmaCopy32(GXi_DmaId, src, (void *)(base + offset), size);
}

// 0x0213756c
void GXS_LoadBG0Char(void *src, u32 offset, u32 size){
    u32 base = (u32)G2S_GetBG0CharPtr();
    GXi_DmaCopy32(GXi_DmaId, src, (void *)(base + offset), size);
}

// 0x021375cc
void GX_LoadBG1Char(void *src, u32 offset, u32 size){
    u32 base = (u32)G2_GetBG1CharPtr();
    GXi_DmaCopy32(GXi_DmaId, src, (void *)(base + offset), size);
}

// 0x0213762c
void GXS_LoadBG1Char(void *src, u32 offset, u32 size){
    u32 base = (u32)G2S_GetBG1CharPtr();
    GXi_DmaCopy32(GXi_DmaId, src, (void *)(base + offset), size);
}

// 0x0213768c
void GX_LoadBG2Char(void *src, u32 offset, u32 size){
    u32 base = (u32)G2_GetBG2CharPtr();
    GXi_DmaCopy32(GXi_DmaId, src, (void *)(base + offset), size);
}

// 0x021376ec
void GXS_LoadBG2Char(void *src, u32 offset, u32 size){
    u32 base = (u32)G2S_GetBG2CharPtr();
    GXi_DmaCopy32(GXi_DmaId, src, (void *)(base + offset), size);
}

// 0x0213774c
void GX_LoadBG3Char(void *src, u32 offset, u32 size){
    u32 base = (u32)G2_GetBG3CharPtr();
    GXi_DmaCopy32(GXi_DmaId, src, (void *)(base + offset), size);
}

// 0x021377ac
void GXS_LoadBG3Char(void *src, u32 offset, u32 size){
    u32 base = (u32)G2S_GetBG3CharPtr();
    GXi_DmaCopy32(GXi_DmaId, src, (void *)(base + offset), size);
}

// 0x0213780c
void GX_BeginLoadBGExtPltt(){
    sBGExtPltt = (s32)GX_ResetBankForBGExtPltt();
    switch (sBGExtPltt)
    {
    case 0: //needed to match
        break;
    case 0x10:
        sBGExtPlttLCDCBlk = 0x06880000;
        sBGExtPlttLCDCOffset = 0x0;
        break;
    case 0x40:
        sBGExtPlttLCDCBlk = 0x06894000;
        sBGExtPlttLCDCOffset = 0x4000;
        break;
    case 0x20:
    case 0x60:
        sBGExtPlttLCDCBlk = 0x06890000;
        sBGExtPlttLCDCOffset = 0x0;
        break;
    }
}

// 0x021378ac
void GX_LoadBGExtPltt(void *src, u32 offset, u32 size){
    GXi_DmaCopy32Async(GXi_DmaId, src, (void *)(sBGExtPlttLCDCBlk + offset - sBGExtPlttLCDCOffset), size, NULL, NULL);
}

// 0x0213791c
void GX_EndLoadBGExtPltt(){
    GXi_WaitDma(GXi_DmaId);
    GX_SetBankForBGExtPltt(sBGExtPltt);
    sBGExtPltt = 0x0;
    sBGExtPlttLCDCBlk = 0x0;
    sBGExtPlttLCDCOffset = 0x0;
}

// 0x02137964
void GX_BeginLoadOBJExtPltt(){
    sOBJExtPltt = (s32)GX_ResetBankForOBJExtPltt();
    switch (sOBJExtPltt)
    {
    case 0: //needed to match
        break;
    case 0x40:
        sOBJExtPlttLCDCBlk = 0x06894000;
        break;
    case 0x20:
        sOBJExtPlttLCDCBlk = 0x06890000;
        break;
    }
}

// 0x021379ac
void GX_LoadOBJExtPltt(void *src, u32 offset, u32 size){
    GXi_DmaCopy32Async(GXi_DmaId, src, (void *)(sOBJExtPlttLCDCBlk + offset), size, NULL, NULL);
}

// 0x02137a18
void GX_EndLoadOBJExtPltt(){
    GXi_WaitDma(GXi_DmaId);
    GX_SetBankForOBJExtPltt(sOBJExtPltt);
    sOBJExtPltt = 0x0;
    sOBJExtPlttLCDCBlk = 0x0;
}

// 0x02137a5c
void GXS_BeginLoadOBJExtPltt(){
    sSubOBJExtPltt = (s32)GX_ResetBankForSubOBJExtPltt();
}

// 0x02137a74
void GXS_LoadOBJExtPltt(void *src, u32 offset, u32 size){
    GXi_DmaCopy32Async(GXi_DmaId, src, (void *)(0x068A0000 + offset), size, NULL, NULL);
}

// 0x02137ad8
void GXS_EndLoadOBJExtPltt(){
    GXi_WaitDma(GXi_DmaId);
    GX_SetBankForSubOBJExtPltt(sSubOBJExtPltt);
    sSubOBJExtPltt = 0x0;
}

/* .bss of the TU (definition order permuted so that mwcc emits them in address order) [DP2]. */
GXiLoad2dVars data_022bf02c[1];

