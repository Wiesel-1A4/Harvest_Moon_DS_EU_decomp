/*
 * Schedule of Chris (ENTITY_CHRIS, 0x09); see include/game/human_npc.h.
 */

#include "game/human_npc.h"

/* ---- Routine 0: any day ---- */

static const NpcMoveStep s_Steps_Chris_00_0[] = {
    {   64,    72, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Chris_00_0 = { s_Steps_Chris_00_0, ARRAY_COUNT(s_Steps_Chris_00_0) };

static const NpcMoveStep s_Steps_Chris_00_1[] = {
    {  488,   192, DIR_KEEP,  0,  -1 },
    {  488,   288, DIR_KEEP,  0,  -1 },
    {  720,   288, DIR_KEEP,  0,  -1 },
    {  720,   264, DIR_KEEP,  0,  -1 },
    {  904,   264, DIR_KEEP,  0,  -1 },
    {  904,   280, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1544,   296, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Chris_00_1 = { s_Steps_Chris_00_1, ARRAY_COUNT(s_Steps_Chris_00_1) };

static const NpcMoveStep s_Steps_Chris_00_2[] = {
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
static const NpcMoves s_Moves_Chris_00_2 = { s_Steps_Chris_00_2, ARRAY_COUNT(s_Steps_Chris_00_2) };

static const NpcMoveStep s_Steps_Chris_00_3[] = {
    {-0x80, -0x80, DIR_KEEP,  3,  -1 },
};
static const NpcMoves s_Moves_Chris_00_3 = { s_Steps_Chris_00_3, ARRAY_COUNT(s_Steps_Chris_00_3) };

static const NpcMoveStep s_Steps_Chris_00_4[] = {
    { 1296,   112, DIR_KEEP,  0,  -1 },
    { 1232,   112, DIR_KEEP,  0,  -1 },
    { 1232,   136, DIR_KEEP,  0,  -1 },
    { 1168,   136, DIR_KEEP,  0,  -1 },
    { 1168,   168, DIR_KEEP,  0,  -1 },
    { 1024,   168, DIR_KEEP,  0,  -1 },
    { 1024,   192, DIR_KEEP,  0,  -1 },
    {  864,   192, DIR_KEEP,  0,  -1 },
    {  864,   280, DIR_KEEP,  0,  -1 },
    {  608,   280, DIR_KEEP,  0,  -1 },
    {  608,   264, DIR_KEEP,  0,  -1 },
    {  112,   264, DIR_KEEP,  0,  -1 },
    {  112,   296, DIR_KEEP,  0,  -1 },
    {  -16,   296, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Chris_00_4 = { s_Steps_Chris_00_4, ARRAY_COUNT(s_Steps_Chris_00_4) };

static const NpcMoveStep s_Steps_Chris_00_5[] = {
    { 1544,   296, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    {  904,   280, DIR_KEEP,  0,  -1 },
    {  904,   264, DIR_KEEP,  0,  -1 },
    {  720,   264, DIR_KEEP,  0,  -1 },
    {  720,   288, DIR_KEEP,  0,  -1 },
    {  488,   288, DIR_KEEP,  0,  -1 },
    {  488,   192, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Chris_00_5 = { s_Steps_Chris_00_5, ARRAY_COUNT(s_Steps_Chris_00_5) };

static const NpcMoveStep s_Steps_Chris_00_6[] = {
    {   72,    80, DIR_UP,    0,  20 },
    {  128,    80, DIR_UP,    0,  20 },
};
static const NpcMoves s_Moves_Chris_00_6 = { s_Steps_Chris_00_6, ARRAY_COUNT(s_Steps_Chris_00_6) };

static const NpcMoveStep s_Steps_Chris_00_7[] = {
    {   64,    72, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Chris_00_7 = { s_Steps_Chris_00_7, ARRAY_COUNT(s_Steps_Chris_00_7) };

static const RouteEntry s_Route_Chris_00_Any[] = {
    {  6,  0, MAP_WALLY_HOUSE_BEDROOM, &s_Moves_Chris_00_0 },
    {  8,  5, MAP_VILLAGE,             &s_Moves_Chris_00_1 },
    { -1, -1, MAP_VESTA_FARM,          &s_Moves_Chris_00_2 },
    { -1, -1, MAP_NONE,                &s_Moves_Chris_00_3 },
    { 18,  0, MAP_VESTA_FARM,          &s_Moves_Chris_00_4 },
    { -1, -1, MAP_VILLAGE,             &s_Moves_Chris_00_5 },
    { -1, -1, MAP_WALLY_HOUSE,         &s_Moves_Chris_00_6 },
    { 23,  0, MAP_WALLY_HOUSE_BEDROOM, &s_Moves_Chris_00_7 },
};

/* ---- Routine 1: Sunday ---- */

static const NpcMoveStep s_Steps_Chris_01_0[] = {
    {   64,    72, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Chris_01_0 = { s_Steps_Chris_01_0, ARRAY_COUNT(s_Steps_Chris_01_0) };

static const NpcMoveStep s_Steps_Chris_01_1[] = {
    {   72,    80, DIR_UP,    0,  20 },
    {  128,    80, DIR_UP,    0,  20 },
};
static const NpcMoves s_Moves_Chris_01_1 = { s_Steps_Chris_01_1, ARRAY_COUNT(s_Steps_Chris_01_1) };

static const NpcMoveStep s_Steps_Chris_01_2[] = {
    {  488,   192, DIR_KEEP,  0,  -1 },
    {  488,   288, DIR_KEEP,  0,  -1 },
    {  720,   288, DIR_KEEP,  0,  -1 },
    {  720,   264, DIR_KEEP,  0,  -1 },
    {  804,   264, DIR_KEEP,  0,  -1 },
    {  804,   432, DIR_KEEP,  0,  -1 },
    {  752,   432, DIR_KEEP,  0,  -1 },
    {  752,   496, DIR_KEEP,  0,  -1 },
    {  656,   496, DIR_KEEP,  0,  -1 },
    {  656,   608, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Chris_01_2 = { s_Steps_Chris_01_2, ARRAY_COUNT(s_Steps_Chris_01_2) };

static const NpcMoveStep s_Steps_Chris_01_3[] = {
    {  648,     0, DIR_KEEP,  0,  -1 },
    {  648,    48, DIR_KEEP,  0,  -1 },
    {  640,    48, DIR_KEEP,  0,  -1 },
    {  640,    80, DIR_KEEP,  0,  -1 },
    {  576,    80, DIR_KEEP,  0,  -1 },
    {  576,   252, DIR_KEEP,  0,  -1 },
    {  568,   252, DIR_KEEP,  0,  -1 },
    {  568,   352, DIR_KEEP,  0,  -1 },
    {  600,   352, DIR_KEEP,  0,  -1 },
    {  600,   376, DIR_KEEP,  0,  -1 },
    {  616,   376, DIR_KEEP,  0,  -1 },
    {  616,   400, DIR_KEEP,  0,  -1 },
    {  632,   400, DIR_KEEP,  0,  -1 },
    {  632,   432, DIR_KEEP,  0,  -1 },
    {  640,   432, DIR_KEEP,  0,  -1 },
    {  640,   456, DIR_KEEP,  0,  -1 },
    {  776,   456, DIR_KEEP,  0,  -1 },
    {  776,   480, DIR_KEEP,  0,  -1 },
    { 1040,   480, DIR_KEEP,  0,  -1 },
    { 1040,   648, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Chris_01_3 = { s_Steps_Chris_01_3, ARRAY_COUNT(s_Steps_Chris_01_3) };

static const NpcMoveStep s_Steps_Chris_01_4[] = {
    {  256,     0, DIR_KEEP,  0,  -1 },
    {  256,   144, DIR_KEEP,  0,  -1 },
    {  112,   144, DIR_KEEP,  0,  -1 },
    {  112,   136, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Chris_01_4 = { s_Steps_Chris_01_4, ARRAY_COUNT(s_Steps_Chris_01_4) };

static const NpcMoveStep s_Steps_Chris_01_5[] = {
    {  112,   136, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Chris_01_5 = { s_Steps_Chris_01_5, ARRAY_COUNT(s_Steps_Chris_01_5) };

static const NpcMoveStep s_Steps_Chris_01_6[] = {
    {  112,   136, DIR_KEEP,  0,  -1 },
    {  112,   144, DIR_KEEP,  0,  -1 },
    {  256,   144, DIR_KEEP,  0,  -1 },
    {  256,     0, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Chris_01_6 = { s_Steps_Chris_01_6, ARRAY_COUNT(s_Steps_Chris_01_6) };

static const NpcMoveStep s_Steps_Chris_01_7[] = {
    { 1040,   648, DIR_KEEP,  0,  -1 },
    { 1040,   480, DIR_KEEP,  0,  -1 },
    {  776,   480, DIR_KEEP,  0,  -1 },
    {  776,   456, DIR_KEEP,  0,  -1 },
    {  640,   456, DIR_KEEP,  0,  -1 },
    {  640,   432, DIR_KEEP,  0,  -1 },
    {  632,   432, DIR_KEEP,  0,  -1 },
    {  632,   400, DIR_KEEP,  0,  -1 },
    {  616,   400, DIR_KEEP,  0,  -1 },
    {  616,   376, DIR_KEEP,  0,  -1 },
    {  600,   376, DIR_KEEP,  0,  -1 },
    {  600,   352, DIR_KEEP,  0,  -1 },
    {  568,   352, DIR_KEEP,  0,  -1 },
    {  568,   252, DIR_KEEP,  0,  -1 },
    {  576,   252, DIR_KEEP,  0,  -1 },
    {  576,    80, DIR_KEEP,  0,  -1 },
    {  640,    80, DIR_KEEP,  0,  -1 },
    {  640,    48, DIR_KEEP,  0,  -1 },
    {  648,    48, DIR_KEEP,  0,  -1 },
    {  648,     0, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Chris_01_7 = { s_Steps_Chris_01_7, ARRAY_COUNT(s_Steps_Chris_01_7) };

static const NpcMoveStep s_Steps_Chris_01_8[] = {
    {  656,   608, DIR_KEEP,  0,  -1 },
    {  656,   496, DIR_KEEP,  0,  -1 },
    {  752,   496, DIR_KEEP,  0,  -1 },
    {  752,   432, DIR_KEEP,  0,  -1 },
    {  804,   432, DIR_KEEP,  0,  -1 },
    {  804,   264, DIR_KEEP,  0,  -1 },
    {  720,   264, DIR_KEEP,  0,  -1 },
    {  720,   288, DIR_KEEP,  0,  -1 },
    {  488,   288, DIR_KEEP,  0,  -1 },
    {  488,   192, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Chris_01_8 = { s_Steps_Chris_01_8, ARRAY_COUNT(s_Steps_Chris_01_8) };

static const NpcMoveStep s_Steps_Chris_01_9[] = {
    {   72,    80, DIR_UP,    0,  20 },
    {  128,    80, DIR_UP,    0,  20 },
};
static const NpcMoves s_Moves_Chris_01_9 = { s_Steps_Chris_01_9, ARRAY_COUNT(s_Steps_Chris_01_9) };

static const NpcMoveStep s_Steps_Chris_01_10[] = {
    {   64,    72, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Chris_01_10 = { s_Steps_Chris_01_10, ARRAY_COUNT(s_Steps_Chris_01_10) };

static const RouteEntry s_Route_Chris_01_Sunday[] = {
    {  6,  0, MAP_WALLY_HOUSE_BEDROOM, &s_Moves_Chris_01_0 },
    {  9,  0, MAP_WALLY_HOUSE,         &s_Moves_Chris_01_1 },
    { 11,  5, MAP_VILLAGE,             &s_Moves_Chris_01_2 },
    { -1, -1, MAP_BEACH_ROAD,          &s_Moves_Chris_01_3 },
    { -1, -1, MAP_BEACH,               &s_Moves_Chris_01_4 },
    { -1, -1, MAP_BEACH,               &s_Moves_Chris_01_5 },
    { 18, 30, MAP_BEACH,               &s_Moves_Chris_01_6 },
    { -1, -1, MAP_BEACH_ROAD,          &s_Moves_Chris_01_7 },
    { -1, -1, MAP_VILLAGE,             &s_Moves_Chris_01_8 },
    { -1, -1, MAP_WALLY_HOUSE,         &s_Moves_Chris_01_9 },
    { 23,  0, MAP_WALLY_HOUSE_BEDROOM, &s_Moves_Chris_01_10 },
};

/* ---- Routine 2: festival or storm ---- */

static const NpcMoveStep s_Steps_Chris_02_0[] = {
    {   64,    72, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Chris_02_0 = { s_Steps_Chris_02_0, ARRAY_COUNT(s_Steps_Chris_02_0) };

static const RouteEntry s_Route_Chris_02_FestivalOrStorm[] = {
    {  6,  0, MAP_WALLY_HOUSE_BEDROOM, &s_Moves_Chris_02_0 },
};

extern const ScheduleVariant s_Schedule_Chris[] = {
    { s_Route_Chris_00_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_ANY, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Chris_00_Any) },
    { s_Route_Chris_01_Sunday,          SCHED_DAY_SUNDAY,            SCHED_WEATHER_ANY, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Chris_01_Sunday) },
    { s_Route_Chris_02_FestivalOrStorm, SCHED_DAY_FESTIVAL_OR_STORM, SCHED_WEATHER_ANY, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Chris_02_FestivalOrStorm) },
    { NULL },
};
