/*
 * Schedule of Kassey (ENTITY_KASSEY, 0x1B); see include/game/human_npc.h.
 */

#include "game/human_npc.h"

/* ---- Routine 0: any day ---- */

static const NpcMoveStep s_Steps_Kassey_00_0[] = {
    {   96,    88, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_Kassey_00_0 = { s_Steps_Kassey_00_0, ARRAY_COUNT(s_Steps_Kassey_00_0) };

static const NpcMoveStep s_Steps_Kassey_00_1[] = {
    {  220,   112, DIR_KEEP,  0,  -1 },
    {  220,   144, DIR_KEEP,  0,  -1 },
    {  288,   144, DIR_KEEP,  0,  -1 },
    {  288,   224, DIR_KEEP,  0,  -1 },
    {  448,   224, DIR_KEEP,  0,  -1 },
    {  448,    80, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Kassey_00_1 = { s_Steps_Kassey_00_1, ARRAY_COUNT(s_Steps_Kassey_00_1) };

static const NpcMoveStep s_Steps_Kassey_00_2[] = {
    {  448,    80, DIR_LEFT,  0,  15 },
    {  448,   224, DIR_LEFT,  0,  15 },
};
static const NpcMoves s_Moves_Kassey_00_2 = { s_Steps_Kassey_00_2, ARRAY_COUNT(s_Steps_Kassey_00_2) };

static const NpcMoveStep s_Steps_Kassey_00_3[] = {
    {  448,    80, DIR_KEEP,  0,  -1 },
    {  448,   224, DIR_KEEP,  0,  -1 },
    {  288,   224, DIR_KEEP,  0,  -1 },
    {  288,   144, DIR_KEEP,  0,  -1 },
    {  220,   144, DIR_KEEP,  0,  -1 },
    {  220,   112, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Kassey_00_3 = { s_Steps_Kassey_00_3, ARRAY_COUNT(s_Steps_Kassey_00_3) };

static const NpcMoveStep s_Steps_Kassey_00_4[] = {
    {   96,    88, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_Kassey_00_4 = { s_Steps_Kassey_00_4, ARRAY_COUNT(s_Steps_Kassey_00_4) };

static const RouteEntry s_Route_Kassey_00_Any[] = {
    {  6,  0, MAP_FIREWORKS_HOUSE, &s_Moves_Kassey_00_0 },
    {  8,  0, MAP_BEACH_ROAD,      &s_Moves_Kassey_00_1 },
    { -1, -1, MAP_BEACH_ROAD,      &s_Moves_Kassey_00_2 },
    { 12,  0, MAP_BEACH_ROAD,      &s_Moves_Kassey_00_3 },
    { -1, -1, MAP_FIREWORKS_HOUSE, &s_Moves_Kassey_00_4 },
};

/* ---- Routine 1: Monday ---- */

static const NpcMoveStep s_Steps_Kassey_01_0[] = {
    {   96,    88, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_Kassey_01_0 = { s_Steps_Kassey_01_0, ARRAY_COUNT(s_Steps_Kassey_01_0) };

static const NpcMoveStep s_Steps_Kassey_01_1[] = {
    {  220,   112, DIR_KEEP,  0,  -1 },
    {  220,   144, DIR_KEEP,  0,  -1 },
    {  288,   144, DIR_KEEP,  0,  -1 },
    {  288,   224, DIR_KEEP,  0,  -1 },
    {  448,   224, DIR_KEEP,  0,  -1 },
    {  448,    80, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Kassey_01_1 = { s_Steps_Kassey_01_1, ARRAY_COUNT(s_Steps_Kassey_01_1) };

static const NpcMoveStep s_Steps_Kassey_01_2[] = {
    {  448,    80, DIR_LEFT,  0,  15 },
    {  448,   224, DIR_LEFT,  0,  15 },
};
static const NpcMoves s_Moves_Kassey_01_2 = { s_Steps_Kassey_01_2, ARRAY_COUNT(s_Steps_Kassey_01_2) };

static const NpcMoveStep s_Steps_Kassey_01_3[] = {
    {  448,    80, DIR_KEEP,  0,  -1 },
    {  448,   224, DIR_KEEP,  0,  -1 },
    {  288,   224, DIR_KEEP,  0,  -1 },
    {  288,   144, DIR_KEEP,  0,  -1 },
    {  220,   144, DIR_KEEP,  0,  -1 },
    {  220,   296, DIR_KEEP,  0,  -1 },
    {  256,   296, DIR_KEEP,  0,  -1 },
    {  256,   328, DIR_KEEP,  0,  -1 },
    {  504,   328, DIR_KEEP,  0,  -1 },
    {  504,   304, DIR_KEEP,  0,  -1 },
    {  568,   304, DIR_KEEP,  0,  -1 },
    {  568,   252, DIR_KEEP,  0,  -1 },
    {  576,   252, DIR_KEEP,  0,  -1 },
    {  576,    80, DIR_KEEP,  0,  -1 },
    {  640,    80, DIR_KEEP,  0,  -1 },
    {  640,    48, DIR_KEEP,  0,  -1 },
    {  648,    48, DIR_KEEP,  0,  -1 },
    {  648,     0, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Kassey_01_3 = { s_Steps_Kassey_01_3, ARRAY_COUNT(s_Steps_Kassey_01_3) };

static const NpcMoveStep s_Steps_Kassey_01_4[] = {
    {  656,   608, DIR_KEEP,  0,  -1 },
    {  656,   496, DIR_KEEP,  0,  -1 },
    {  752,   496, DIR_KEEP,  0,  -1 },
    {  752,   432, DIR_KEEP,  0,  -1 },
    {  804,   432, DIR_KEEP,  0,  -1 },
    {  804,   264, DIR_KEEP,  0,  -1 },
    {  904,   264, DIR_KEEP,  0,  -1 },
    {  904,   280, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1544,   296, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Kassey_01_4 = { s_Steps_Kassey_01_4, ARRAY_COUNT(s_Steps_Kassey_01_4) };

static const NpcMoveStep s_Steps_Kassey_01_5[] = {
    {  -16,   296, DIR_KEEP,  0,  -1 },
    {  112,   296, DIR_KEEP,  0,  -1 },
    {  112,   264, DIR_KEEP,  0,  -1 },
    {  496,   264, DIR_KEEP,  0,  -1 },
    {  496,   216, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Kassey_01_5 = { s_Steps_Kassey_01_5, ARRAY_COUNT(s_Steps_Kassey_01_5) };

static const NpcMoveStep s_Steps_Kassey_01_6[] = {
    {   72,   168, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Kassey_01_6 = { s_Steps_Kassey_01_6, ARRAY_COUNT(s_Steps_Kassey_01_6) };

static const NpcMoveStep s_Steps_Kassey_01_7[] = {
    {  496,   216, DIR_KEEP,  0,  -1 },
    {  496,   264, DIR_KEEP,  0,  -1 },
    {  112,   264, DIR_KEEP,  0,  -1 },
    {  112,   296, DIR_KEEP,  0,  -1 },
    {  -16,   296, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Kassey_01_7 = { s_Steps_Kassey_01_7, ARRAY_COUNT(s_Steps_Kassey_01_7) };

static const NpcMoveStep s_Steps_Kassey_01_8[] = {
    { 1544,   296, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    {  904,   280, DIR_KEEP,  0,  -1 },
    {  904,   264, DIR_KEEP,  0,  -1 },
    {  804,   264, DIR_KEEP,  0,  -1 },
    {  804,   432, DIR_KEEP,  0,  -1 },
    {  752,   432, DIR_KEEP,  0,  -1 },
    {  752,   496, DIR_KEEP,  0,  -1 },
    {  656,   496, DIR_KEEP,  0,  -1 },
    {  656,   440, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Kassey_01_8 = { s_Steps_Kassey_01_8, ARRAY_COUNT(s_Steps_Kassey_01_8) };

static const NpcMoveStep s_Steps_Kassey_01_9[] = {
    {  144,   128, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Kassey_01_9 = { s_Steps_Kassey_01_9, ARRAY_COUNT(s_Steps_Kassey_01_9) };

static const NpcMoveStep s_Steps_Kassey_01_10[] = {
    {  656,   440, DIR_KEEP,  0,  -1 },
    {  656,   608, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Kassey_01_10 = { s_Steps_Kassey_01_10, ARRAY_COUNT(s_Steps_Kassey_01_10) };

static const NpcMoveStep s_Steps_Kassey_01_11[] = {
    {  648,     0, DIR_KEEP,  0,  -1 },
    {  648,    48, DIR_KEEP,  0,  -1 },
    {  640,    48, DIR_KEEP,  0,  -1 },
    {  640,    80, DIR_KEEP,  0,  -1 },
    {  576,    80, DIR_KEEP,  0,  -1 },
    {  576,   252, DIR_KEEP,  0,  -1 },
    {  568,   252, DIR_KEEP,  0,  -1 },
    {  568,   304, DIR_KEEP,  0,  -1 },
    {  504,   304, DIR_KEEP,  0,  -1 },
    {  504,   328, DIR_KEEP,  0,  -1 },
    {  256,   328, DIR_KEEP,  0,  -1 },
    {  256,   296, DIR_KEEP,  0,  -1 },
    {  220,   296, DIR_KEEP,  0,  -1 },
    {  220,   112, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Kassey_01_11 = { s_Steps_Kassey_01_11, ARRAY_COUNT(s_Steps_Kassey_01_11) };

static const NpcMoveStep s_Steps_Kassey_01_12[] = {
    {   96,    88, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_Kassey_01_12 = { s_Steps_Kassey_01_12, ARRAY_COUNT(s_Steps_Kassey_01_12) };

static const RouteEntry s_Route_Kassey_01_Monday[] = {
    {  6,  0, MAP_FIREWORKS_HOUSE, &s_Moves_Kassey_01_0 },
    {  8,  0, MAP_BEACH_ROAD,      &s_Moves_Kassey_01_1 },
    { -1, -1, MAP_BEACH_ROAD,      &s_Moves_Kassey_01_2 },
    { 12,  0, MAP_BEACH_ROAD,      &s_Moves_Kassey_01_3 },
    { -1, -1, MAP_VILLAGE,         &s_Moves_Kassey_01_4 },
    { -1, -1, MAP_VESTA_FARM,      &s_Moves_Kassey_01_5 },
    { -1, -1, MAP_VESTA_SHOP,      &s_Moves_Kassey_01_6 },
    { 17,  5, MAP_VESTA_FARM,      &s_Moves_Kassey_01_7 },
    { -1, -1, MAP_VILLAGE,         &s_Moves_Kassey_01_8 },
    { -1, -1, MAP_BLUE_BAR,        &s_Moves_Kassey_01_9 },
    { 22, 10, MAP_VILLAGE,         &s_Moves_Kassey_01_10 },
    { -1, -1, MAP_BEACH_ROAD,      &s_Moves_Kassey_01_11 },
    { -1, -1, MAP_FIREWORKS_HOUSE, &s_Moves_Kassey_01_12 },
};

/* ---- Routine 2: festival or storm ---- */

static const NpcMoveStep s_Steps_Kassey_02_0[] = {
    {   96,    88, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_Kassey_02_0 = { s_Steps_Kassey_02_0, ARRAY_COUNT(s_Steps_Kassey_02_0) };

static const RouteEntry s_Route_Kassey_02_FestivalOrStorm[] = {
    {  6,  0, MAP_FIREWORKS_HOUSE, &s_Moves_Kassey_02_0 },
};

extern const ScheduleVariant s_Schedule_Kassey[] = {
    { s_Route_Kassey_00_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_ANY, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Kassey_00_Any) },
    { s_Route_Kassey_01_Monday,          SCHED_DAY_MONDAY,            SCHED_WEATHER_ANY, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Kassey_01_Monday) },
    { s_Route_Kassey_02_FestivalOrStorm, SCHED_DAY_FESTIVAL_OR_STORM, SCHED_WEATHER_ANY, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Kassey_02_FestivalOrStorm) },
    { NULL },
};
