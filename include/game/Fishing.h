#ifndef GAME_FISHING_H
#define GAME_FISHING_H

#include "types.h"
#include "game/map.h"

/*
 * Fishing (src/fishing_020e7db0.cpp, fishing_020e8700.cpp, fishing_020e9264.cpp).
 *
 * Fish ids: 0..0x2C fish (item 0x13F/0x140/0x141 small/medium/large by size <= 25 / <= 50 / else),
 * 0x2D..0x39 other catches (Fishing_GetCatchItem), 0x3B = nothing.
 * Per-season fish tables (s_FishBySeason_Spring spring, s_FishBySeason_Summer summer, s_FishBySeason_Autumn autumn,
 * s_FishBySeason_Winter winter): 45 rows (fish) of 9 s8 columns (area); a fish can be caught when
 * 0 < value <= (rod level + 1) * kind (kind > 0) or kind < 0, (rod level + 1) * kind <= value < 0.
 */

/* One row (fish) of a season's fish table. */
struct FishAreaRow {
    s8 area[9];
};

/* s_FishSizes[fish]: size range of a fish (random size Rand_Range(min, max)). */
struct FishSizeRange {
    u16 min;
    u16 max;
};

/*
 * Fishing line / bobber (Fishing+0x14, 0x70 bytes): init FishingLine_Init, cast FishingLine_Cast,
 * flight FishingLine_Fly, animate FishingLine_Animate, draw FishingLine_Draw.
 */
struct FishingLine {
    MapSprite bobber;   /* 0x00: unk8 = height above the ground */
    MapSprite splash;   /* 0x2C */
    int bobberAnim;     /* 0x58: third argument of SpriteAnim_Play for the bobber */
    u8 unk5C[4];        /* 0x5C */
    s32 vx;             /* 0x60: per frame while flying, +-0x180 by the player's direction */
    s32 vy;             /* 0x64 */
    s32 vz;             /* 0x68: height speed, minus (power + 1) * 0x28 per frame */
    int power;          /* 0x6C: cast power */
};

/* Fishing state with the cast line (0x90 bytes). */
struct Fishing {
    Map *map;           /* 0x00 */
    u8 unk4[4];         /* 0x04 */
    s32 x;              /* 0x08: line position (24.8, copied from the bobber) */
    s32 y;              /* 0x0C */
    int unk10;          /* 0x10: set to 1 by Fishing_Resolve */
    FishingLine line;   /* 0x14 */
    u8 area;            /* 0x84: column of the fish tables */
    u8 power;           /* 0x85: cast power (rod level) */
    s8 kind;            /* 0x86: sign selects positive / negative table values */
    u8 active;          /* 0x87 */
    u8 fish;            /* 0x88: 0x3B = none */
    u8 size;            /* 0x89 */
    u8 unk8A[2];        /* 0x8A */
    s16 timer8C;        /* 0x8C */
    s16 timer8E;        /* 0x8E */
};

/*
 * Fish spot state used by FishSpot_Update / FishSpot_Roll (callers SpriteWork_WorkerJobFish, SpriteWork_WorkerOffscreenFish,
 * SpriteWork_WorkerInstantFish); same fish tables as Fishing.
 */
struct FishSpot {
    u8 area;            /* 0x0: column of the fish tables (s_FishRatesByWater[area % 10]: catch rates) */
    u8 level;           /* 0x1: rod level 0..6 (FishSpot_UpdateRodLevel) */
    u8 unk2;            /* 0x2 */
    s8 kind;            /* 0x3: +1 / -1 (FishSpot_RollResult) */
    u8 unk4;            /* 0x4 */
    u8 fish;            /* 0x5: 0x3B = none */
    u8 size;            /* 0x6 */
    u8 unk7;            /* 0x7 */
    s16 timer;          /* 0x8: frames to the next bite test (s_FishBiteTimers[area] by hour) */
};

/*
 * s_FishRatesByWater[area % 10] -> first word: catch chances in percent, summed up in this order
 * against a random 0..99/100 (Fishing_RollResult results 0..4, 6 = above all of them;
 * FishSpot_RollResult merges `other` into `junk`).
 */
struct FishRates {
    u32 none : 8;       /* bits 0-7: nothing (result 0) */
    u32 other : 4;      /* bits 8-11: result 1 (Fishing_PickSeasonal: seasonal catch) */
    u32 junk : 8;       /* bits 12-19: result 2 (Fishing_PickJunk / FishSpot_PickJunk) */
    u32 fish : 8;       /* bits 20-27: result 3 (fish tables) */
    u32 special : 4;    /* bits 28-31: result 4 (special catches 0x34..0x39, Fishing_RollResult) */
};

#define FISHING_ASSERT_OFFSET(type, field, off) \
    typedef char __check_##type##_##field[((unsigned long)&((type *)0)->field == (off)) ? 1 : -1]

typedef char __check_FishingLine_size[(sizeof(FishingLine) == 0x70) ? 1 : -1];
typedef char __check_Fishing_size[(sizeof(Fishing) == 0x90) ? 1 : -1];
FISHING_ASSERT_OFFSET(Fishing, line, 0x14);
FISHING_ASSERT_OFFSET(Fishing, area, 0x84);
FISHING_ASSERT_OFFSET(Fishing, timer8E, 0x8E);
FISHING_ASSERT_OFFSET(FishingLine, power, 0x6C);
FISHING_ASSERT_OFFSET(FishSpot, timer, 0x8);

#endif
