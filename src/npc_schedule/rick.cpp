/*
 * Schedule of Rick (ENTITY_RICK, 0x2A); see include/game/human_npc.h.
 */

#include "game/human_npc.h"

/* ---- Routine 0: Sunday, dry, while the guests from Mineral Town are here ---- */

static const NpcMoveStep s_Steps_Rick_00_0[] = {
    {  112,   184, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Rick_00_0 = { s_Steps_Rick_00_0, ARRAY_COUNT(s_Steps_Rick_00_0) };

static const NpcMoveStep s_Steps_Rick_00_1[] = {
    { 1000,   472, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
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
static const NpcMoves s_Moves_Rick_00_1 = { s_Steps_Rick_00_1, ARRAY_COUNT(s_Steps_Rick_00_1) };

static const NpcMoveStep s_Steps_Rick_00_2[] = {
    {  -16,   296, DIR_KEEP,  0,  -1 },
    {  112,   296, DIR_KEEP,  0,  -1 },
    {  112,   264, DIR_KEEP,  0,  -1 },
    {  552,   264, DIR_KEEP,  0,  -1 },
    {  552,   104, DIR_KEEP,  0,  -1 },
    {  440,   104, DIR_KEEP,  0,  -1 },
    {  440,   160, DIR_KEEP,  0,  -1 },
    {  368,   160, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Rick_00_2 = { s_Steps_Rick_00_2, ARRAY_COUNT(s_Steps_Rick_00_2) };

static const NpcMoveStep s_Steps_Rick_00_3[] = {
    {  368,   160, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Rick_00_3 = { s_Steps_Rick_00_3, ARRAY_COUNT(s_Steps_Rick_00_3) };

static const NpcMoveStep s_Steps_Rick_00_4[] = {
    {  368,   160, DIR_KEEP,  0,  -1 },
    {  440,   160, DIR_KEEP,  0,  -1 },
    {  440,   104, DIR_KEEP,  0,  -1 },
    {  552,   104, DIR_KEEP,  0,  -1 },
    {  552,   264, DIR_KEEP,  0,  -1 },
    {  112,   264, DIR_KEEP,  0,  -1 },
    {  112,   296, DIR_KEEP,  0,  -1 },
    {  -16,   296, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Rick_00_4 = { s_Steps_Rick_00_4, ARRAY_COUNT(s_Steps_Rick_00_4) };

static const NpcMoveStep s_Steps_Rick_00_5[] = {
    { 1544,   296, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1400,   136, DIR_KEEP,  0,  -1 },
    { 1424,   136, DIR_KEEP,  0,  -1 },
    { 1424,    96, DIR_KEEP,  0,  -1 },
    { 1440,    96, DIR_KEEP,  0,  -1 },
    { 1440,    72, DIR_KEEP,  0,  -1 },
    { 1456,    72, DIR_KEEP,  0,  -1 },
    { 1456,    40, DIR_KEEP,  0,  -1 },
    { 1480,    40, DIR_KEEP,  0,  -1 },
    { 1480,     0, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Rick_00_5 = { s_Steps_Rick_00_5, ARRAY_COUNT(s_Steps_Rick_00_5) };

static const NpcMoveStep s_Steps_Rick_00_6[] = {
    {  188,   656, DIR_KEEP,  0,  -1 },
    {  188,   584, DIR_KEEP,  0,  -1 },
    {  212,   584, DIR_KEEP,  0,  -1 },
    {  212,   560, DIR_KEEP,  0,  -1 },
    {  252,   560, DIR_KEEP,  0,  -1 },
    {  252,   544, DIR_KEEP,  0,  -1 },
    {  592,   544, DIR_KEEP,  0,  -1 },
    {  592,   528, DIR_KEEP,  0,  -1 },
    {  648,   528, DIR_KEEP,  0,  -1 },
    {  648,   504, DIR_KEEP,  0,  -1 },
    {  672,   504, DIR_KEEP,  0,  -1 },
    {  672,   480, DIR_KEEP,  0,  -1 },
    {  688,   480, DIR_KEEP,  0,  -1 },
    {  688,   336, DIR_KEEP,  0,  -1 },
    {  728,   336, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Rick_00_6 = { s_Steps_Rick_00_6, ARRAY_COUNT(s_Steps_Rick_00_6) };

static const NpcMoveStep s_Steps_Rick_00_7[] = {
    {  728,   336, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_Rick_00_7 = { s_Steps_Rick_00_7, ARRAY_COUNT(s_Steps_Rick_00_7) };

static const NpcMoveStep s_Steps_Rick_00_8[] = {
    {  728,   336, DIR_KEEP,  0,  -1 },
    {  688,   336, DIR_KEEP,  0,  -1 },
    {  688,   480, DIR_KEEP,  0,  -1 },
    {  672,   480, DIR_KEEP,  0,  -1 },
    {  672,   504, DIR_KEEP,  0,  -1 },
    {  648,   504, DIR_KEEP,  0,  -1 },
    {  648,   528, DIR_KEEP,  0,  -1 },
    {  592,   528, DIR_KEEP,  0,  -1 },
    {  592,   544, DIR_KEEP,  0,  -1 },
    {  252,   544, DIR_KEEP,  0,  -1 },
    {  252,   560, DIR_KEEP,  0,  -1 },
    {  212,   560, DIR_KEEP,  0,  -1 },
    {  212,   584, DIR_KEEP,  0,  -1 },
    {  188,   584, DIR_KEEP,  0,  -1 },
    {  188,   656, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Rick_00_8 = { s_Steps_Rick_00_8, ARRAY_COUNT(s_Steps_Rick_00_8) };

static const NpcMoveStep s_Steps_Rick_00_9[] = {
    { 1480,     0, DIR_KEEP,  0,  -1 },
    { 1480,    40, DIR_KEEP,  0,  -1 },
    { 1456,    40, DIR_KEEP,  0,  -1 },
    { 1456,    72, DIR_KEEP,  0,  -1 },
    { 1440,    72, DIR_KEEP,  0,  -1 },
    { 1440,    96, DIR_KEEP,  0,  -1 },
    { 1424,    96, DIR_KEEP,  0,  -1 },
    { 1424,   136, DIR_KEEP,  0,  -1 },
    { 1400,   136, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1120,   280, DIR_KEEP,  0,  -1 },
    { 1120,   496, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
    { 1000,   472, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Rick_00_9 = { s_Steps_Rick_00_9, ARRAY_COUNT(s_Steps_Rick_00_9) };

static const NpcMoveStep s_Steps_Rick_00_10[] = {
    {  112,   184, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Rick_00_10 = { s_Steps_Rick_00_10, ARRAY_COUNT(s_Steps_Rick_00_10) };

static const RouteEntry s_Route_Rick_00_Sunday[] = {
    {  6,  0, MAP_INN_MEN_ROOM, &s_Moves_Rick_00_0 },
    {  8,  5, MAP_VILLAGE,      &s_Moves_Rick_00_1 },
    { -1, -1, MAP_VESTA_FARM,   &s_Moves_Rick_00_2 },
    { -1, -1, MAP_VESTA_FARM,   &s_Moves_Rick_00_3 },
    { 16,  0, MAP_VESTA_FARM,   &s_Moves_Rick_00_4 },
    { -1, -1, MAP_VILLAGE,      &s_Moves_Rick_00_5 },
    { -1, -1, MAP_FOREST,       &s_Moves_Rick_00_6 },
    { -1, -1, MAP_FOREST,       &s_Moves_Rick_00_7 },
    { 21,  0, MAP_FOREST,       &s_Moves_Rick_00_8 },
    { -1, -1, MAP_VILLAGE,      &s_Moves_Rick_00_9 },
    { -1, -1, MAP_INN_MEN_ROOM, &s_Moves_Rick_00_10 },
};

/* ---- Routine 1: Sunday, rain or snow, while the guests from Mineral Town are here ---- */

static const NpcMoveStep s_Steps_Rick_01_0[] = {
    {  112,   184, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Rick_01_0 = { s_Steps_Rick_01_0, ARRAY_COUNT(s_Steps_Rick_01_0) };

static const NpcMoveStep s_Steps_Rick_01_1[] = {
    { 1000,   472, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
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
static const NpcMoves s_Moves_Rick_01_1 = { s_Steps_Rick_01_1, ARRAY_COUNT(s_Steps_Rick_01_1) };

static const NpcMoveStep s_Steps_Rick_01_2[] = {
    {  -16,   296, DIR_KEEP,  0,  -1 },
    {  112,   296, DIR_KEEP,  0,  -1 },
    {  112,   264, DIR_KEEP,  0,  -1 },
    {  552,   264, DIR_KEEP,  0,  -1 },
    {  552,   104, DIR_KEEP,  0,  -1 },
    {  440,   104, DIR_KEEP,  0,  -1 },
    {  440,   160, DIR_KEEP,  0,  -1 },
    {  368,   160, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Rick_01_2 = { s_Steps_Rick_01_2, ARRAY_COUNT(s_Steps_Rick_01_2) };

static const NpcMoveStep s_Steps_Rick_01_3[] = {
    {  368,   160, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Rick_01_3 = { s_Steps_Rick_01_3, ARRAY_COUNT(s_Steps_Rick_01_3) };

static const NpcMoveStep s_Steps_Rick_01_4[] = {
    {  368,   160, DIR_KEEP,  0,  -1 },
    {  440,   160, DIR_KEEP,  0,  -1 },
    {  440,   104, DIR_KEEP,  0,  -1 },
    {  552,   104, DIR_KEEP,  0,  -1 },
    {  552,   264, DIR_KEEP,  0,  -1 },
    {  112,   264, DIR_KEEP,  0,  -1 },
    {  112,   296, DIR_KEEP,  0,  -1 },
    {  -16,   296, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Rick_01_4 = { s_Steps_Rick_01_4, ARRAY_COUNT(s_Steps_Rick_01_4) };

static const NpcMoveStep s_Steps_Rick_01_5[] = {
    { 1544,   296, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1120,   280, DIR_KEEP,  0,  -1 },
    { 1120,   496, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
    { 1000,   472, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Rick_01_5 = { s_Steps_Rick_01_5, ARRAY_COUNT(s_Steps_Rick_01_5) };

static const NpcMoveStep s_Steps_Rick_01_6[] = {
    {  112,   192, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Rick_01_6 = { s_Steps_Rick_01_6, ARRAY_COUNT(s_Steps_Rick_01_6) };

static const NpcMoveStep s_Steps_Rick_01_7[] = {
    {  112,   184, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Rick_01_7 = { s_Steps_Rick_01_7, ARRAY_COUNT(s_Steps_Rick_01_7) };

static const RouteEntry s_Route_Rick_01_Sunday[] = {
    {  6,  0, MAP_INN_MEN_ROOM, &s_Moves_Rick_01_0 },
    {  8,  5, MAP_VILLAGE,      &s_Moves_Rick_01_1 },
    { -1, -1, MAP_VESTA_FARM,   &s_Moves_Rick_01_2 },
    { -1, -1, MAP_VESTA_FARM,   &s_Moves_Rick_01_3 },
    { 16,  0, MAP_VESTA_FARM,   &s_Moves_Rick_01_4 },
    { -1, -1, MAP_VILLAGE,      &s_Moves_Rick_01_5 },
    { -1, -1, MAP_INN,          &s_Moves_Rick_01_6 },
    { 21,  0, MAP_INN_MEN_ROOM, &s_Moves_Rick_01_7 },
};

/* ---- Routine 2: festival or storm, while the guests from Mineral Town are here ---- */

static const NpcMoveStep s_Steps_Rick_02_0[] = {
    {  112,   184, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Rick_02_0 = { s_Steps_Rick_02_0, ARRAY_COUNT(s_Steps_Rick_02_0) };

static const RouteEntry s_Route_Rick_02_FestivalOrStorm[] = {
    {  6,  0, MAP_INN_MEN_ROOM, &s_Moves_Rick_02_0 },
};

extern const ScheduleVariant s_Schedule_Rick[] = {
    { s_Route_Rick_00_Sunday,          SCHED_DAY_SUNDAY,            SCHED_WEATHER_DRY, SCHED_NORMAL, SCHED_FLAG_MINERAL_TOWN, ARRAY_COUNT(s_Route_Rick_00_Sunday) },
    { s_Route_Rick_01_Sunday,          SCHED_DAY_SUNDAY,            SCHED_WEATHER_WET, SCHED_NORMAL, SCHED_FLAG_MINERAL_TOWN, ARRAY_COUNT(s_Route_Rick_01_Sunday) },
    { s_Route_Rick_02_FestivalOrStorm, SCHED_DAY_FESTIVAL_OR_STORM, SCHED_WEATHER_ANY, SCHED_NORMAL, SCHED_FLAG_MINERAL_TOWN, ARRAY_COUNT(s_Route_Rick_02_FestivalOrStorm) },
    { NULL },
};
