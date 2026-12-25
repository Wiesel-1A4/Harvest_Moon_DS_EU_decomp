#ifndef GAME_BUILDORDER_H
#define GAME_BUILDORDER_H

#include "types.h"
#include "game/GameData.h"
#include "game/map.h"
#include "game/human_npc.h"
#include "game/ScriptVM.h"

/*
 * Carpenter work orders, their placement cursor and the map icons (src/unk/unk_020c1570.cpp,
 * src/unk/unk_020c243c.cpp).
 */

/*
 * GameData+0x783C (GameData::unk783C): the order given to the carpenter (entity 0x2F).
 * Kinds: 1/2 house extensions (GameData::sub7808), 3..7 buildings on map 0x30, 8/9 farm
 * buildings (barn / coop records GameData+0x6170), 10..15 and 17 farm buildings
 * (GameData::unk61EC), 16 map 5, 18 = removal of a building chosen with the cursor.
 */
struct BuildOrder {
    s8 kind;       /* 0x0 (+0x783C): order being worked on, -1 = none */
    s8 pending;    /* 0x1 (+0x783D): order placed (WorkOrder_Place), -1 / 0 = none */
    s8 variant;    /* 0x2 (+0x783E) */
    u8 building;   /* 0x3 (+0x783F): building id chosen with the cursor (kind 18), 0xFF = none */
    u32 target;    /* 0x4 (+0x7840): farm building map 0x41..0x47 (kinds 8/9, 18) */
    u8 unk8[4];    /* 0x8 */
};

/* Order of the game state (GameData::unk783C is still a byte array in GameData.h). */
#define GD_ORDER(gd) ((BuildOrder *)(gd)->unk783C)

/* Field scene (HumanNpc::unk80) with its script runner at +8. */
struct BuildScene {
    u8 unk0[8];
    ScriptRunner runner;  /* 0x8 */
};

/* One step of a movement list (8 bytes). */
struct MoveStep {
    s16 x;         /* 0x0: pixels; x = y = -0x80: filled in by the code (build site) */
    s16 y;         /* 0x2 */
    s8 dir;        /* 0x4: 4 = facing 2 */
    u8 unk5[3];
};

/* Movement list of a route stop (RouteEntry::moves). */
struct RouteMoves {
    MoveStep *steps;  /* 0x0 */
    u32 count;        /* 0x4: copied to NpcSchedule::unkC[1] when a route starts */
};

/* Movement list of the current stop / current step (NpcSchedule::unkC[0] = step index). */
#define ROUTE_MOVES(s) ((RouteMoves *)(s)->route[(s)->routePos].moves)
#define CUR_STEP(s) (&ROUTE_MOVES(s)->steps[(s)->unkC[0]])

/* Farm building record of map `id` (0x41..0x47, GameData+0x6170). */
#define FARM_REC(gd, id) (&((FarmBuildingRec *)(gd)->farmBuildings)[(id) - 0x41])

/* Building footprint in tiles (s_BuildingSize, indexed by building id). */
struct BuildSize {
    u8 w;
    u8 h;
};

/*
 * Fixed area of the farm in tiles (s_FarmFixedLots, GameData::sub7808.unk0 + 5 entries are used:
 * the house grows with its extensions): x0 <= x < x1, y0 <= y < y1.
 */
struct BuildLot {
    u8 x0;
    u8 y0;
    u8 x1;
    u8 y1;
};

/* Placement cursor (g_BuildCursor, 0x1C bytes, the .bss of src/unk/unk_020c243c.cpp). */
struct BuildCursor {
    s16 x;         /* 0x00: pixels on the screen */
    s16 y;         /* 0x02 */
    s16 w;         /* 0x04: pixels */
    s16 h;         /* 0x06 */
    int building;  /* 0x08: building id (s_OrderBuilding[order]), 0xFF = none */
    int variant;   /* 0x0C */
    int target;    /* 0x10: farm building map (order 18), -1 = none */
    int unk14;     /* 0x14 */
    s8 result;     /* 0x18: 0 = moving; A: 1 = blocked, 2 = free, 3/4 (Field_CheckBuildArea 1/2);
                      touch (order 18): 4 = building chosen, 5 = building 0xF, 1/2; 6 = B */
    u8 unk19;
    u8 tileX;      /* 0x1A: tile of the top left corner when A was pressed */
    u8 tileY;      /* 0x1B */
};

/* One map icon sprite (0x30 bytes). */
struct MapIcon {
    MapSprite sprite;  /* 0x00 */
    u16 kind;          /* 0x2C: 0..0x17 (+10 in winter for 4..13), 0x19 = free */
    u16 map;           /* 0x2E: map id the icon is shown on */
};

/*
 * Map icons (g_MapIcons, 0x608 bytes, the .bss of src/unk/unk_020c1570.cpp; its static
 * constructor __sinit_02147ba8 runs MapSprite() for the 32 icons).
 */
struct MapIcons {
    Map *map;           /* 0x00: main screen map */
    Map *subMap;        /* 0x04: sub screen map (NULL = none) */
    MapIcon icons[32];  /* 0x08 */
};

#endif
