/*
 * Schedule of Gotz (ENTITY_GOTZ, 0x2F); see include/game/human_npc.h.
 * Rows 1 to 18 belong to the carpenter's orders 1 to 18: WorkOrder_SelectCarpenterRoute takes the row by the order,
 * their weather and special columns are never compared. WorkOrder_PlaceCarpenter overwrites a step at
 * (-0x80, -0x80) with the building site.
 */

#include "game/human_npc.h"

/* ---- Routine 0: Saturday ---- */

static const NpcMoveStep s_Steps_Gotz_00_0[] = {
    {-0x80, -0x80, DIR_KEEP,  3,  -1 },
};
static const NpcMoves s_Moves_Gotz_00_0 = { s_Steps_Gotz_00_0, ARRAY_COUNT(s_Steps_Gotz_00_0) };

static const NpcMoveStep s_Steps_Gotz_00_1[] = {
    { 1296,   112, DIR_KEEP,  0,  -1 },
    { 1232,   112, DIR_KEEP,  0,  -1 },
    { 1232,   136, DIR_KEEP,  0,  -1 },
    { 1168,   136, DIR_KEEP,  0,  -1 },
    { 1168,   168, DIR_KEEP,  0,  -1 },
    { 1024,   168, DIR_KEEP,  0,  -1 },
    { 1024,   192, DIR_KEEP,  0,  -1 },
    {  864,   192, DIR_KEEP,  0,  -1 },
    {  864,   608, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Gotz_00_1 = { s_Steps_Gotz_00_1, ARRAY_COUNT(s_Steps_Gotz_00_1) };

static const NpcMoveStep s_Steps_Gotz_00_2[] = {
    {  860,     0, DIR_KEEP,  0,  -1 },
    {  860,    56, DIR_KEEP,  0,  -1 },
    {  880,    56, DIR_KEEP,  0,  -1 },
    {  880,   136, DIR_KEEP,  0,  -1 },
    {  976,   136, DIR_KEEP,  0,  -1 },
    {  976,   144, DIR_KEEP,  0,  -1 },
    { 1264,   144, DIR_KEEP,  0,  -1 },
    { 1264,   224, DIR_KEEP,  0,  -1 },
    { 1296,   224, DIR_KEEP,  0,  -1 },
    { 1296,   384, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Gotz_00_2 = { s_Steps_Gotz_00_2, ARRAY_COUNT(s_Steps_Gotz_00_2) };

static const NpcMoveStep s_Steps_Gotz_00_3[] = {
    { 1296,   384, DIR_DOWN,  0,  10 },
    { 1296,   224, DIR_UP,    0,  10 },
};
static const NpcMoves s_Moves_Gotz_00_3 = { s_Steps_Gotz_00_3, ARRAY_COUNT(s_Steps_Gotz_00_3) };

static const NpcMoveStep s_Steps_Gotz_00_4[] = {
    { 1296,   384, DIR_KEEP,  0,  -1 },
    { 1296,   224, DIR_KEEP,  0,  -1 },
    { 1264,   224, DIR_KEEP,  0,  -1 },
    { 1264,   144, DIR_KEEP,  0,  -1 },
    {  976,   144, DIR_KEEP,  0,  -1 },
    {  976,   136, DIR_KEEP,  0,  -1 },
    {  880,   136, DIR_KEEP,  0,  -1 },
    {  880,    56, DIR_KEEP,  0,  -1 },
    {  860,    56, DIR_KEEP,  0,  -1 },
    {  860,     0, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Gotz_00_4 = { s_Steps_Gotz_00_4, ARRAY_COUNT(s_Steps_Gotz_00_4) };

static const NpcMoveStep s_Steps_Gotz_00_5[] = {
    {  864,   608, DIR_KEEP,  0,  -1 },
    {  864,   280, DIR_KEEP,  0,  -1 },
    {  608,   280, DIR_KEEP,  0,  -1 },
    {  608,   264, DIR_KEEP,  0,  -1 },
    {  112,   264, DIR_KEEP,  0,  -1 },
    {  112,   296, DIR_KEEP,  0,  -1 },
    {  -16,   296, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Gotz_00_5 = { s_Steps_Gotz_00_5, ARRAY_COUNT(s_Steps_Gotz_00_5) };

static const NpcMoveStep s_Steps_Gotz_00_6[] = {
    { 1544,   296, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1120,   280, DIR_KEEP,  0,  -1 },
    { 1120,   496, DIR_KEEP,  0,  -1 },
    {  656,   496, DIR_KEEP,  0,  -1 },
    {  656,   440, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Gotz_00_6 = { s_Steps_Gotz_00_6, ARRAY_COUNT(s_Steps_Gotz_00_6) };

static const NpcMoveStep s_Steps_Gotz_00_7[] = {
    {  112,   128, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Gotz_00_7 = { s_Steps_Gotz_00_7, ARRAY_COUNT(s_Steps_Gotz_00_7) };

static const NpcMoveStep s_Steps_Gotz_00_8[] = {
    {  656,   440, DIR_KEEP,  0,  -1 },
    {  656,   496, DIR_KEEP,  0,  -1 },
    { 1120,   496, DIR_KEEP,  0,  -1 },
    { 1120,   280, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1544,   296, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Gotz_00_8 = { s_Steps_Gotz_00_8, ARRAY_COUNT(s_Steps_Gotz_00_8) };

static const NpcMoveStep s_Steps_Gotz_00_9[] = {
    {  -16,   296, DIR_KEEP,  0,  -1 },
    {  112,   296, DIR_KEEP,  0,  -1 },
    {  112,   264, DIR_KEEP,  0,  -1 },
    {  608,   264, DIR_KEEP,  0,  -1 },
    {  608,   280, DIR_KEEP,  0,  -1 },
    {  864,   280, DIR_KEEP,  0,  -1 },
    {  864,   192, DIR_KEEP,  0,  -1 },
    { 1024,   192, DIR_KEEP,  0,  -1 },
    { 1024,   168, DIR_KEEP,  0,  -1 },
    { 1168,   168, DIR_KEEP,  0,  -1 },
    { 1168,   136, DIR_KEEP,  0,  -1 },
    { 1232,   136, DIR_KEEP,  0,  -1 },
    { 1232,   112, DIR_KEEP,  0,  -1 },
    { 1296,   112, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Gotz_00_9 = { s_Steps_Gotz_00_9, ARRAY_COUNT(s_Steps_Gotz_00_9) };

static const NpcMoveStep s_Steps_Gotz_00_10[] = {
    {-0x80, -0x80, DIR_KEEP,  3,  -1 },
};
static const NpcMoves s_Moves_Gotz_00_10 = { s_Steps_Gotz_00_10, ARRAY_COUNT(s_Steps_Gotz_00_10) };

static const RouteEntry s_Route_Gotz_00_Saturday[] = {
    { -1, -1, MAP_NONE,       &s_Moves_Gotz_00_0 },
    {  9, 30, MAP_VESTA_FARM, &s_Moves_Gotz_00_1 },
    { -1, -1, MAP_LAKE,       &s_Moves_Gotz_00_2 },
    { -1, -1, MAP_LAKE,       &s_Moves_Gotz_00_3 },
    { 16, 30, MAP_LAKE,       &s_Moves_Gotz_00_4 },
    { -1, -1, MAP_VESTA_FARM, &s_Moves_Gotz_00_5 },
    { -1, -1, MAP_VILLAGE,    &s_Moves_Gotz_00_6 },
    { -1, -1, MAP_BLUE_BAR,   &s_Moves_Gotz_00_7 },
    { 22,  5, MAP_VILLAGE,    &s_Moves_Gotz_00_8 },
    { -1, -1, MAP_VESTA_FARM, &s_Moves_Gotz_00_9 },
    { -1, -1, MAP_NONE,       &s_Moves_Gotz_00_10 },
};

/* ---- Routine 1: carpenter's order 1: house, second size ---- */

static const NpcMoveStep s_Steps_Gotz_01_0[] = {
    {-0x80, -0x80, DIR_KEEP,  3,  -1 },
};
static const NpcMoves s_Moves_Gotz_01_0 = { s_Steps_Gotz_01_0, ARRAY_COUNT(s_Steps_Gotz_01_0) };

static const RouteEntry s_Route_Gotz_01_CarpenterOrder[] = {
    { -1, -1, MAP_NONE, &s_Moves_Gotz_01_0 },
};

/* ---- Routine 2: carpenter's order 2: house, third size ---- */

static const NpcMoveStep s_Steps_Gotz_02_0[] = {
    {-0x80, -0x80, DIR_KEEP,  3,  -1 },
};
static const NpcMoves s_Moves_Gotz_02_0 = { s_Steps_Gotz_02_0, ARRAY_COUNT(s_Steps_Gotz_02_0) };

static const RouteEntry s_Route_Gotz_02_CarpenterOrder[] = {
    { -1, -1, MAP_NONE, &s_Moves_Gotz_02_0 },
};

/* ---- Routine 3: carpenter's order 3: bathroom ---- */

static const NpcMoveStep s_Steps_Gotz_03_0[] = {
    {-0x80, -0x80, DIR_KEEP,  3,  -1 },
};
static const NpcMoves s_Moves_Gotz_03_0 = { s_Steps_Gotz_03_0, ARRAY_COUNT(s_Steps_Gotz_03_0) };

static const RouteEntry s_Route_Gotz_03_CarpenterOrder[] = {
    { -1, -1, MAP_NONE, &s_Moves_Gotz_03_0 },
};

/* ---- Routine 4: carpenter's order 4: toilet ---- */

static const NpcMoveStep s_Steps_Gotz_04_0[] = {
    {-0x80, -0x80, DIR_KEEP,  3,  -1 },
};
static const NpcMoves s_Moves_Gotz_04_0 = { s_Steps_Gotz_04_0, ARRAY_COUNT(s_Steps_Gotz_04_0) };

static const RouteEntry s_Route_Gotz_04_CarpenterOrder[] = {
    { -1, -1, MAP_NONE, &s_Moves_Gotz_04_0 },
};

/* ---- Routine 5: carpenter's order 5: first basement room ---- */

static const NpcMoveStep s_Steps_Gotz_05_0[] = {
    {-0x80, -0x80, DIR_KEEP,  3,  -1 },
};
static const NpcMoves s_Moves_Gotz_05_0 = { s_Steps_Gotz_05_0, ARRAY_COUNT(s_Steps_Gotz_05_0) };

static const RouteEntry s_Route_Gotz_05_CarpenterOrder[] = {
    { -1, -1, MAP_NONE, &s_Moves_Gotz_05_0 },
};

/* ---- Routine 6: carpenter's order 6: second basement room ---- */

static const NpcMoveStep s_Steps_Gotz_06_0[] = {
    {-0x80, -0x80, DIR_KEEP,  3,  -1 },
};
static const NpcMoves s_Moves_Gotz_06_0 = { s_Steps_Gotz_06_0, ARRAY_COUNT(s_Steps_Gotz_06_0) };

static const RouteEntry s_Route_Gotz_06_CarpenterOrder[] = {
    { -1, -1, MAP_NONE, &s_Moves_Gotz_06_0 },
};

/* ---- Routine 7: carpenter's order 7: third basement room ---- */

static const NpcMoveStep s_Steps_Gotz_07_0[] = {
    {-0x80, -0x80, DIR_KEEP,  3,  -1 },
};
static const NpcMoves s_Moves_Gotz_07_0 = { s_Steps_Gotz_07_0, ARRAY_COUNT(s_Steps_Gotz_07_0) };

static const RouteEntry s_Route_Gotz_07_CarpenterOrder[] = {
    { -1, -1, MAP_NONE, &s_Moves_Gotz_07_0 },
};

/* ---- Routine 8: carpenter's order 8: chicken coop ---- */

static const NpcMoveStep s_Steps_Gotz_08_0[] = {
    {-0x80, -0x80, DIR_KEEP,  3,  -1 },
};
static const NpcMoves s_Moves_Gotz_08_0 = { s_Steps_Gotz_08_0, ARRAY_COUNT(s_Steps_Gotz_08_0) };

static const RouteEntry s_Route_Gotz_08_CarpenterOrder[] = {
    { -1, -1, MAP_NONE, &s_Moves_Gotz_08_0 },
};

/* ---- Routine 9: carpenter's order 9: barn ---- */

static const NpcMoveStep s_Steps_Gotz_09_0[] = {
    {-0x80, -0x80, DIR_KEEP,  3,  -1 },
};
static const NpcMoves s_Moves_Gotz_09_0 = { s_Steps_Gotz_09_0, ARRAY_COUNT(s_Steps_Gotz_09_0) };

static const RouteEntry s_Route_Gotz_09_CarpenterOrder[] = {
    { -1, -1, MAP_NONE, &s_Moves_Gotz_09_0 },
};

/* ---- Routine 10: carpenter's order 10: silo ---- */

static const NpcMoveStep s_Steps_Gotz_10_0[] = {
    {-0x80, -0x80, DIR_KEEP,  3,  -1 },
};
static const NpcMoves s_Moves_Gotz_10_0 = { s_Steps_Gotz_10_0, ARRAY_COUNT(s_Steps_Gotz_10_0) };

static const RouteEntry s_Route_Gotz_10_CarpenterOrder[] = {
    { -1, -1, MAP_NONE, &s_Moves_Gotz_10_0 },
};

/* ---- Routine 11: carpenter's order 11: mushroom house ---- */

static const NpcMoveStep s_Steps_Gotz_11_0[] = {
    {-0x80, -0x80, DIR_KEEP,  3,  -1 },
};
static const NpcMoves s_Moves_Gotz_11_0 = { s_Steps_Gotz_11_0, ARRAY_COUNT(s_Steps_Gotz_11_0) };

static const RouteEntry s_Route_Gotz_11_CarpenterOrder[] = {
    { -1, -1, MAP_NONE, &s_Moves_Gotz_11_0 },
};

/* ---- Routine 12: carpenter's order 12: maker shed ---- */

static const NpcMoveStep s_Steps_Gotz_12_0[] = {
    {-0x80, -0x80, DIR_KEEP,  3,  -1 },
};
static const NpcMoves s_Moves_Gotz_12_0 = { s_Steps_Gotz_12_0, ARRAY_COUNT(s_Steps_Gotz_12_0) };

static const RouteEntry s_Route_Gotz_12_CarpenterOrder[] = {
    { -1, -1, MAP_NONE, &s_Moves_Gotz_12_0 },
};

/* ---- Routine 13: carpenter's order 13: lumber shed ---- */

static const NpcMoveStep s_Steps_Gotz_13_0[] = {
    {-0x80, -0x80, DIR_KEEP,  3,  -1 },
};
static const NpcMoves s_Moves_Gotz_13_0 = { s_Steps_Gotz_13_0, ARRAY_COUNT(s_Steps_Gotz_13_0) };

static const RouteEntry s_Route_Gotz_13_CarpenterOrder[] = {
    { -1, -1, MAP_NONE, &s_Moves_Gotz_13_0 },
};

/* ---- Routine 14: carpenter's order 14: stone shed ---- */

static const NpcMoveStep s_Steps_Gotz_14_0[] = {
    {-0x80, -0x80, DIR_KEEP,  3,  -1 },
};
static const NpcMoves s_Moves_Gotz_14_0 = { s_Steps_Gotz_14_0, ARRAY_COUNT(s_Steps_Gotz_14_0) };

static const RouteEntry s_Route_Gotz_14_CarpenterOrder[] = {
    { -1, -1, MAP_NONE, &s_Moves_Gotz_14_0 },
};

/* ---- Routine 15: carpenter's order 15: golden lumber shed ---- */

static const NpcMoveStep s_Steps_Gotz_15_0[] = {
    {-0x80, -0x80, DIR_KEEP,  3,  -1 },
};
static const NpcMoves s_Moves_Gotz_15_0 = { s_Steps_Gotz_15_0, ARRAY_COUNT(s_Steps_Gotz_15_0) };

static const RouteEntry s_Route_Gotz_15_CarpenterOrder[] = {
    { -1, -1, MAP_NONE, &s_Moves_Gotz_15_0 },
};

/* ---- Routine 16: carpenter's order 16: cottage ---- */

static const NpcMoveStep s_Steps_Gotz_16_0[] = {
    {  168,   104, DIR_RIGHT, 3,  -1 },
};
static const NpcMoves s_Moves_Gotz_16_0 = { s_Steps_Gotz_16_0, ARRAY_COUNT(s_Steps_Gotz_16_0) };

static const RouteEntry s_Route_Gotz_16_CarpenterOrder[] = {
    { -1, -1, MAP_BOAT_LANDING, &s_Moves_Gotz_16_0 },
};

/* ---- Routine 17: carpenter's order 17: pond ---- */

static const NpcMoveStep s_Steps_Gotz_17_0[] = {
    {-0x80, -0x80, DIR_KEEP,  3,  -1 },
};
static const NpcMoves s_Moves_Gotz_17_0 = { s_Steps_Gotz_17_0, ARRAY_COUNT(s_Steps_Gotz_17_0) };

static const RouteEntry s_Route_Gotz_17_CarpenterOrder[] = {
    { -1, -1, MAP_NONE, &s_Moves_Gotz_17_0 },
};

/* ---- Routine 18: carpenter's order 18: pulling down ---- */

static const NpcMoveStep s_Steps_Gotz_18_0[] = {
    {-0x80, -0x80, DIR_KEEP,  3,  -1 },
};
static const NpcMoves s_Moves_Gotz_18_0 = { s_Steps_Gotz_18_0, ARRAY_COUNT(s_Steps_Gotz_18_0) };

static const RouteEntry s_Route_Gotz_18_CarpenterOrder[] = {
    { -1, -1, MAP_NONE, &s_Moves_Gotz_18_0 },
};

/* ---- Routine 19: festival or storm ---- */

static const NpcMoveStep s_Steps_Gotz_19_0[] = {
    {-0x80, -0x80, DIR_KEEP,  3,  -1 },
};
static const NpcMoves s_Moves_Gotz_19_0 = { s_Steps_Gotz_19_0, ARRAY_COUNT(s_Steps_Gotz_19_0) };

static const RouteEntry s_Route_Gotz_19_FestivalOrStorm[] = {
    { -1, -1, MAP_NONE, &s_Moves_Gotz_19_0 },
};

extern const ScheduleVariant s_Schedule_Gotz[] = {
    { s_Route_Gotz_00_Saturday,        SCHED_DAY_SATURDAY,          SCHED_WEATHER_ANY, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Gotz_00_Saturday) },
    { s_Route_Gotz_01_CarpenterOrder,  SCHED_DAY_CARPENTER,         2,                 17,           SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Gotz_01_CarpenterOrder) },
    { s_Route_Gotz_02_CarpenterOrder,  SCHED_DAY_CARPENTER,         3,                 18,           SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Gotz_02_CarpenterOrder) },
    { s_Route_Gotz_03_CarpenterOrder,  SCHED_DAY_CARPENTER,         5,                 20,           SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Gotz_03_CarpenterOrder) },
    { s_Route_Gotz_04_CarpenterOrder,  SCHED_DAY_CARPENTER,         6,                 21,           SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Gotz_04_CarpenterOrder) },
    { s_Route_Gotz_05_CarpenterOrder,  SCHED_DAY_CARPENTER,         7,                 22,           SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Gotz_05_CarpenterOrder) },
    { s_Route_Gotz_06_CarpenterOrder,  SCHED_DAY_CARPENTER,         8,                 23,           SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Gotz_06_CarpenterOrder) },
    { s_Route_Gotz_07_CarpenterOrder,  SCHED_DAY_CARPENTER,         9,                 24,           SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Gotz_07_CarpenterOrder) },
    { s_Route_Gotz_08_CarpenterOrder,  SCHED_DAY_CARPENTER,         10,                25,           SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Gotz_08_CarpenterOrder) },
    { s_Route_Gotz_09_CarpenterOrder,  SCHED_DAY_CARPENTER,         11,                26,           SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Gotz_09_CarpenterOrder) },
    { s_Route_Gotz_10_CarpenterOrder,  SCHED_DAY_CARPENTER,         12,                27,           SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Gotz_10_CarpenterOrder) },
    { s_Route_Gotz_11_CarpenterOrder,  SCHED_DAY_CARPENTER,         13,                28,           SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Gotz_11_CarpenterOrder) },
    { s_Route_Gotz_12_CarpenterOrder,  SCHED_DAY_CARPENTER,         14,                29,           SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Gotz_12_CarpenterOrder) },
    { s_Route_Gotz_13_CarpenterOrder,  SCHED_DAY_CARPENTER,         15,                30,           SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Gotz_13_CarpenterOrder) },
    { s_Route_Gotz_14_CarpenterOrder,  SCHED_DAY_CARPENTER,         16,                31,           SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Gotz_14_CarpenterOrder) },
    { s_Route_Gotz_15_CarpenterOrder,  SCHED_DAY_CARPENTER,         17,                32,           SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Gotz_15_CarpenterOrder) },
    { s_Route_Gotz_16_CarpenterOrder,  SCHED_DAY_CARPENTER,         19,                34,           SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Gotz_16_CarpenterOrder) },
    { s_Route_Gotz_17_CarpenterOrder,  SCHED_DAY_CARPENTER,         4,                 19,           SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Gotz_17_CarpenterOrder) },
    { s_Route_Gotz_18_CarpenterOrder,  SCHED_DAY_CARPENTER,         18,                33,           SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Gotz_18_CarpenterOrder) },
    { s_Route_Gotz_19_FestivalOrStorm, SCHED_DAY_FESTIVAL_OR_STORM, SCHED_WEATHER_ANY, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Gotz_19_FestivalOrStorm) },
    { NULL },
};
