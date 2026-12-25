#ifndef GAME_MAKER_H
#define GAME_MAKER_H

#include "types.h"

/*
 * The six processing machines of the maker shed (map 0x35; src/maker_020f2080.cpp).
 * State: GameData+0x4E54 (u32 bitfield each, Maker_Get / Maker_GetWithPos), tile position
 * table s_MushroomWoodPos, per-type info s_MushroomTypes. The machine graphics are map patches
 * drawn on the current map (g_MakerMap, set by Maker_AttachMap).
 */
struct MakerRec {
    u32 used : 1;      /* bit 0: machine present */
    u32 unk1 : 1;      /* bit 1 */
    u32 unk2 : 1;      /* bit 2: finished / emptied (Maker_TakeProduct) */
    u32 active : 1;    /* bit 3: processing */
    u32 type : 2;      /* bits 4-5: input item - 0xE0 */
    u32 count : 7;     /* bits 6-12: number of items put in (< 99) */
    u32 timer : 5;     /* bits 13-17: days left in the current stage? */
    u32 stage : 3;     /* bits 18-20 */
    u32 productsLeft : 6;     /* bits 21-26: products left */
    u32 ready : 1;     /* bit 27: product ready to take */
    u32 bonus : 1;     /* bit 28: one extra item was accepted (Maker_PutItems) */
    u32 unk29 : 3;     /* bits 29-31 */
};

/* s_MushroomTypes[type] (10 bytes). */
struct MakerInfo {
    u16 patch;         /* 0x0: product patch base */
    u8 stageTime[6];   /* 0x2: timer per stage */
    u8 products;           /* 0x8: products (+ random 0..3 - 2) */
    u8 unk9;           /* 0x9 */
};

/* s_MushroomWoodPos[machine]: tile position (patch drawn at x + 1, y + 1). */
struct MakerPos {
    u8 x;
    u8 y;
};

/* Product taken out of a machine (Maker_TakeProduct): item id and amount. */
struct MakerProduct {
    s16 id;
    u16 count;
};

typedef char __check_MakerRec_size[(sizeof(MakerRec) == 4) ? 1 : -1];
typedef char __check_MakerInfo_size[(sizeof(MakerInfo) == 10) ? 1 : -1];

#endif
