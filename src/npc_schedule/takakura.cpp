/*
 * Schedule of Takakura (ENTITY_TAKAKURA, 0x1E); see include/game/human_npc.h.
 */

#include "game/human_npc.h"

/* ---- Routine 0: any day ---- */

static const NpcMoveStep s_Steps_Takakura_00_0[] = {
    {   88,   112, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Takakura_00_0 = { s_Steps_Takakura_00_0, ARRAY_COUNT(s_Steps_Takakura_00_0) };

static const NpcMoveStep s_Steps_Takakura_00_1[] = {
    {  680,   528, DIR_KEEP,  0,  -1 },
    {  680,   552, DIR_KEEP,  0,  -1 },
    {  616,   552, DIR_KEEP,  0,  -1 },
    {  616,   656, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Takakura_00_1 = { s_Steps_Takakura_00_1, ARRAY_COUNT(s_Steps_Takakura_00_1) };

static const NpcMoveStep s_Steps_Takakura_00_2[] = {
    { 1128,     0, DIR_KEEP,  0,  -1 },
    { 1128,   280, DIR_KEEP,  0,  -1 },
    { 1296,   280, DIR_KEEP,  0,  -1 },
    { 1296,   608, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Takakura_00_2 = { s_Steps_Takakura_00_2, ARRAY_COUNT(s_Steps_Takakura_00_2) };

static const NpcMoveStep s_Steps_Takakura_00_3[] = {
    { 1300,     0, DIR_KEEP,  0,  -1 },
    { 1300,    48, DIR_KEEP,  0,  -1 },
    { 1328,    48, DIR_KEEP,  0,  -1 },
    { 1328,   104, DIR_KEEP,  0,  -1 },
    { 1304,   104, DIR_KEEP,  0,  -1 },
    { 1304,   120, DIR_KEEP,  0,  -1 },
    { 1256,   120, DIR_KEEP,  0,  -1 },
    { 1256,   128, DIR_KEEP,  0,  -1 },
    { 1216,   128, DIR_KEEP,  0,  -1 },
    { 1216,   152, DIR_KEEP,  0,  -1 },
    { 1184,   152, DIR_KEEP,  0,  -1 },
    { 1184,   480, DIR_KEEP,  0,  -1 },
    { 1040,   480, DIR_KEEP,  0,  -1 },
    { 1040,   648, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Takakura_00_3 = { s_Steps_Takakura_00_3, ARRAY_COUNT(s_Steps_Takakura_00_3) };

static const NpcMoveStep s_Steps_Takakura_00_4[] = {
    {  256,     0, DIR_KEEP,  0,  -1 },
    {  256,   456, DIR_KEEP,  0,  -1 },
    {  144,   456, DIR_KEEP,  0,  -1 },
    {  144,   480, DIR_KEEP,  0,  -1 },
    {  136,   480, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Takakura_00_4 = { s_Steps_Takakura_00_4, ARRAY_COUNT(s_Steps_Takakura_00_4) };

static const NpcMoveStep s_Steps_Takakura_00_5[] = {
    {  136,   480, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Takakura_00_5 = { s_Steps_Takakura_00_5, ARRAY_COUNT(s_Steps_Takakura_00_5) };

static const NpcMoveStep s_Steps_Takakura_00_6[] = {
    {  136,   480, DIR_KEEP,  0,  -1 },
    {  144,   480, DIR_KEEP,  0,  -1 },
    {  144,   456, DIR_KEEP,  0,  -1 },
    {  256,   456, DIR_KEEP,  0,  -1 },
    {  256,     0, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Takakura_00_6 = { s_Steps_Takakura_00_6, ARRAY_COUNT(s_Steps_Takakura_00_6) };

static const NpcMoveStep s_Steps_Takakura_00_7[] = {
    { 1040,   648, DIR_KEEP,  0,  -1 },
    { 1040,   480, DIR_KEEP,  0,  -1 },
    { 1184,   480, DIR_KEEP,  0,  -1 },
    { 1184,   152, DIR_KEEP,  0,  -1 },
    { 1216,   152, DIR_KEEP,  0,  -1 },
    { 1216,   128, DIR_KEEP,  0,  -1 },
    { 1256,   128, DIR_KEEP,  0,  -1 },
    { 1256,   120, DIR_KEEP,  0,  -1 },
    { 1304,   120, DIR_KEEP,  0,  -1 },
    { 1304,   104, DIR_KEEP,  0,  -1 },
    { 1328,   104, DIR_KEEP,  0,  -1 },
    { 1328,    48, DIR_KEEP,  0,  -1 },
    { 1300,    48, DIR_KEEP,  0,  -1 },
    { 1300,     0, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Takakura_00_7 = { s_Steps_Takakura_00_7, ARRAY_COUNT(s_Steps_Takakura_00_7) };

static const NpcMoveStep s_Steps_Takakura_00_8[] = {
    { 1296,   608, DIR_KEEP,  0,  -1 },
    { 1296,   280, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1544,   296, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Takakura_00_8 = { s_Steps_Takakura_00_8, ARRAY_COUNT(s_Steps_Takakura_00_8) };

static const NpcMoveStep s_Steps_Takakura_00_9[] = {
    {  -16,   296, DIR_KEEP,  0,  -1 },
    {  112,   296, DIR_KEEP,  0,  -1 },
    {  112,   264, DIR_KEEP,  0,  -1 },
    {  552,   264, DIR_KEEP,  0,  -1 },
    {  552,   104, DIR_KEEP,  0,  -1 },
    {  440,   104, DIR_KEEP,  0,  -1 },
    {  440,   160, DIR_KEEP,  0,  -1 },
    {  368,   160, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Takakura_00_9 = { s_Steps_Takakura_00_9, ARRAY_COUNT(s_Steps_Takakura_00_9) };

static const NpcMoveStep s_Steps_Takakura_00_10[] = {
    {  368,   160, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Takakura_00_10 = { s_Steps_Takakura_00_10, ARRAY_COUNT(s_Steps_Takakura_00_10) };

static const NpcMoveStep s_Steps_Takakura_00_11[] = {
    {  368,   160, DIR_KEEP,  0,  -1 },
    {  440,   160, DIR_KEEP,  0,  -1 },
    {  440,   104, DIR_KEEP,  0,  -1 },
    {  552,   104, DIR_KEEP,  0,  -1 },
    {  552,   264, DIR_KEEP,  0,  -1 },
    {  112,   264, DIR_KEEP,  0,  -1 },
    {  112,   296, DIR_KEEP,  0,  -1 },
    {  -16,   296, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Takakura_00_11 = { s_Steps_Takakura_00_11, ARRAY_COUNT(s_Steps_Takakura_00_11) };

static const NpcMoveStep s_Steps_Takakura_00_12[] = {
    { 1544,   296, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1128,   280, DIR_KEEP,  0,  -1 },
    { 1128,     0, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Takakura_00_12 = { s_Steps_Takakura_00_12, ARRAY_COUNT(s_Steps_Takakura_00_12) };

static const NpcMoveStep s_Steps_Takakura_00_13[] = {
    {  616,   656, DIR_KEEP,  0,  -1 },
    {  616,   552, DIR_KEEP,  0,  -1 },
    {  680,   552, DIR_KEEP,  0,  -1 },
    {  680,   528, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Takakura_00_13 = { s_Steps_Takakura_00_13, ARRAY_COUNT(s_Steps_Takakura_00_13) };

static const NpcMoveStep s_Steps_Takakura_00_14[] = {
    {   88,   112, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Takakura_00_14 = { s_Steps_Takakura_00_14, ARRAY_COUNT(s_Steps_Takakura_00_14) };

static const RouteEntry s_Route_Takakura_00_Any[] = {
    {  6,  0, MAP_TAKAKURA_HOUSE, &s_Moves_Takakura_00_0 },
    {  9,  0, MAP_FARM,           &s_Moves_Takakura_00_1 },
    { -1, -1, MAP_VILLAGE,        &s_Moves_Takakura_00_2 },
    { -1, -1, MAP_BEACH_ROAD,     &s_Moves_Takakura_00_3 },
    { -1, -1, MAP_BEACH,          &s_Moves_Takakura_00_4 },
    { -1, -1, MAP_BEACH,          &s_Moves_Takakura_00_5 },
    { 15, 30, MAP_BEACH,          &s_Moves_Takakura_00_6 },
    { -1, -1, MAP_BEACH_ROAD,     &s_Moves_Takakura_00_7 },
    { -1, -1, MAP_VILLAGE,        &s_Moves_Takakura_00_8 },
    { -1, -1, MAP_VESTA_FARM,     &s_Moves_Takakura_00_9 },
    { -1, -1, MAP_VESTA_FARM,     &s_Moves_Takakura_00_10 },
    { 22,  0, MAP_VESTA_FARM,     &s_Moves_Takakura_00_11 },
    { -1, -1, MAP_VILLAGE,        &s_Moves_Takakura_00_12 },
    { -1, -1, MAP_FARM,           &s_Moves_Takakura_00_13 },
    { -1, -1, MAP_TAKAKURA_HOUSE, &s_Moves_Takakura_00_14 },
};

/* ---- Routine 1: Sunday ---- */

static const NpcMoveStep s_Steps_Takakura_01_0[] = {
    {   88,   112, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Takakura_01_0 = { s_Steps_Takakura_01_0, ARRAY_COUNT(s_Steps_Takakura_01_0) };

static const NpcMoveStep s_Steps_Takakura_01_1[] = {
    {  680,   528, DIR_KEEP,  0,  -1 },
    {  680,   552, DIR_KEEP,  0,  -1 },
    {  616,   552, DIR_KEEP,  0,  -1 },
    {  616,   656, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Takakura_01_1 = { s_Steps_Takakura_01_1, ARRAY_COUNT(s_Steps_Takakura_01_1) };

static const NpcMoveStep s_Steps_Takakura_01_2[] = {
    { 1128,     0, DIR_KEEP,  0,  -1 },
    { 1128,   280, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1544,   296, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Takakura_01_2 = { s_Steps_Takakura_01_2, ARRAY_COUNT(s_Steps_Takakura_01_2) };

static const NpcMoveStep s_Steps_Takakura_01_3[] = {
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
static const NpcMoves s_Moves_Takakura_01_3 = { s_Steps_Takakura_01_3, ARRAY_COUNT(s_Steps_Takakura_01_3) };

static const NpcMoveStep s_Steps_Takakura_01_4[] = {
    {-0x80, -0x80, DIR_KEEP,  3,  -1 },
};
static const NpcMoves s_Moves_Takakura_01_4 = { s_Steps_Takakura_01_4, ARRAY_COUNT(s_Steps_Takakura_01_4) };

static const NpcMoveStep s_Steps_Takakura_01_5[] = {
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
static const NpcMoves s_Moves_Takakura_01_5 = { s_Steps_Takakura_01_5, ARRAY_COUNT(s_Steps_Takakura_01_5) };

static const NpcMoveStep s_Steps_Takakura_01_6[] = {
    { 1544,   296, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1120,   280, DIR_KEEP,  0,  -1 },
    { 1120,   496, DIR_KEEP,  0,  -1 },
    {  656,   496, DIR_KEEP,  0,  -1 },
    {  656,   440, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Takakura_01_6 = { s_Steps_Takakura_01_6, ARRAY_COUNT(s_Steps_Takakura_01_6) };

static const NpcMoveStep s_Steps_Takakura_01_7[] = {
    {  112,   128, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Takakura_01_7 = { s_Steps_Takakura_01_7, ARRAY_COUNT(s_Steps_Takakura_01_7) };

static const NpcMoveStep s_Steps_Takakura_01_8[] = {
    {  656,   440, DIR_KEEP,  0,  -1 },
    {  656,   496, DIR_KEEP,  0,  -1 },
    {  752,   496, DIR_KEEP,  0,  -1 },
    {  752,   432, DIR_KEEP,  0,  -1 },
    {  804,   432, DIR_KEEP,  0,  -1 },
    {  804,   264, DIR_KEEP,  0,  -1 },
    {  904,   264, DIR_KEEP,  0,  -1 },
    {  904,   280, DIR_KEEP,  0,  -1 },
    { 1128,   280, DIR_KEEP,  0,  -1 },
    { 1128,     0, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Takakura_01_8 = { s_Steps_Takakura_01_8, ARRAY_COUNT(s_Steps_Takakura_01_8) };

static const NpcMoveStep s_Steps_Takakura_01_9[] = {
    {  616,   656, DIR_KEEP,  0,  -1 },
    {  616,   552, DIR_KEEP,  0,  -1 },
    {  680,   552, DIR_KEEP,  0,  -1 },
    {  680,   528, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Takakura_01_9 = { s_Steps_Takakura_01_9, ARRAY_COUNT(s_Steps_Takakura_01_9) };

static const NpcMoveStep s_Steps_Takakura_01_10[] = {
    {   88,   112, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Takakura_01_10 = { s_Steps_Takakura_01_10, ARRAY_COUNT(s_Steps_Takakura_01_10) };

static const RouteEntry s_Route_Takakura_01_Sunday[] = {
    {  6,  0, MAP_TAKAKURA_HOUSE, &s_Moves_Takakura_01_0 },
    {  9,  0, MAP_FARM,           &s_Moves_Takakura_01_1 },
    { -1, -1, MAP_VILLAGE,        &s_Moves_Takakura_01_2 },
    { -1, -1, MAP_VESTA_FARM,     &s_Moves_Takakura_01_3 },
    { -1, -1, MAP_NONE,           &s_Moves_Takakura_01_4 },
    { 17,  0, MAP_VESTA_FARM,     &s_Moves_Takakura_01_5 },
    { -1, -1, MAP_VILLAGE,        &s_Moves_Takakura_01_6 },
    { -1, -1, MAP_BLUE_BAR,       &s_Moves_Takakura_01_7 },
    { 23,  0, MAP_VILLAGE,        &s_Moves_Takakura_01_8 },
    { -1, -1, MAP_FARM,           &s_Moves_Takakura_01_9 },
    { -1, -1, MAP_TAKAKURA_HOUSE, &s_Moves_Takakura_01_10 },
};

/* ---- Routine 2: Sunday, while the guests from Mineral Town are here ---- */

static const NpcMoveStep s_Steps_Takakura_02_0[] = {
    {   88,   112, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Takakura_02_0 = { s_Steps_Takakura_02_0, ARRAY_COUNT(s_Steps_Takakura_02_0) };

static const NpcMoveStep s_Steps_Takakura_02_1[] = {
    {  680,   528, DIR_KEEP,  0,  -1 },
    {  680,   552, DIR_KEEP,  0,  -1 },
    {  616,   552, DIR_KEEP,  0,  -1 },
    {  616,   656, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Takakura_02_1 = { s_Steps_Takakura_02_1, ARRAY_COUNT(s_Steps_Takakura_02_1) };

static const NpcMoveStep s_Steps_Takakura_02_2[] = {
    { 1128,     0, DIR_KEEP,  0,  -1 },
    { 1128,   280, DIR_KEEP,  0,  -1 },
    { 1120,   280, DIR_KEEP,  0,  -1 },
    { 1120,   496, DIR_KEEP,  0,  -1 },
    {  656,   496, DIR_KEEP,  0,  -1 },
    {  656,   440, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Takakura_02_2 = { s_Steps_Takakura_02_2, ARRAY_COUNT(s_Steps_Takakura_02_2) };

static const NpcMoveStep s_Steps_Takakura_02_3[] = {
    {  112,   128, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Takakura_02_3 = { s_Steps_Takakura_02_3, ARRAY_COUNT(s_Steps_Takakura_02_3) };

static const NpcMoveStep s_Steps_Takakura_02_4[] = {
    {  656,   440, DIR_KEEP,  0,  -1 },
    {  656,   496, DIR_KEEP,  0,  -1 },
    {  752,   496, DIR_KEEP,  0,  -1 },
    {  752,   432, DIR_KEEP,  0,  -1 },
    {  804,   432, DIR_KEEP,  0,  -1 },
    {  804,   264, DIR_KEEP,  0,  -1 },
    {  904,   264, DIR_KEEP,  0,  -1 },
    {  904,   280, DIR_KEEP,  0,  -1 },
    { 1128,   280, DIR_KEEP,  0,  -1 },
    { 1128,     0, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Takakura_02_4 = { s_Steps_Takakura_02_4, ARRAY_COUNT(s_Steps_Takakura_02_4) };

static const NpcMoveStep s_Steps_Takakura_02_5[] = {
    {  616,   656, DIR_KEEP,  0,  -1 },
    {  616,   552, DIR_KEEP,  0,  -1 },
    {  680,   552, DIR_KEEP,  0,  -1 },
    {  680,   528, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Takakura_02_5 = { s_Steps_Takakura_02_5, ARRAY_COUNT(s_Steps_Takakura_02_5) };

static const NpcMoveStep s_Steps_Takakura_02_6[] = {
    {   88,   112, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Takakura_02_6 = { s_Steps_Takakura_02_6, ARRAY_COUNT(s_Steps_Takakura_02_6) };

static const RouteEntry s_Route_Takakura_02_Sunday[] = {
    {  6,  0, MAP_TAKAKURA_HOUSE, &s_Moves_Takakura_02_0 },
    { 17,  0, MAP_FARM,           &s_Moves_Takakura_02_1 },
    { -1, -1, MAP_VILLAGE,        &s_Moves_Takakura_02_2 },
    { -1, -1, MAP_BLUE_BAR,       &s_Moves_Takakura_02_3 },
    { 23,  0, MAP_VILLAGE,        &s_Moves_Takakura_02_4 },
    { -1, -1, MAP_FARM,           &s_Moves_Takakura_02_5 },
    { -1, -1, MAP_TAKAKURA_HOUSE, &s_Moves_Takakura_02_6 },
};

/* ---- Routine 3: festival or storm ---- */

static const NpcMoveStep s_Steps_Takakura_03_0[] = {
    {   88,   112, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Takakura_03_0 = { s_Steps_Takakura_03_0, ARRAY_COUNT(s_Steps_Takakura_03_0) };

static const RouteEntry s_Route_Takakura_03_FestivalOrStorm[] = {
    {  6,  0, MAP_TAKAKURA_HOUSE, &s_Moves_Takakura_03_0 },
};

extern const ScheduleVariant s_Schedule_Takakura[] = {
    { s_Route_Takakura_00_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_ANY, SCHED_NORMAL, SCHED_FLAG_ANY,          ARRAY_COUNT(s_Route_Takakura_00_Any) },
    { s_Route_Takakura_01_Sunday,          SCHED_DAY_SUNDAY,            SCHED_WEATHER_ANY, SCHED_NORMAL, SCHED_FLAG_ANY,          ARRAY_COUNT(s_Route_Takakura_01_Sunday) },
    { s_Route_Takakura_02_Sunday,          SCHED_DAY_SUNDAY,            SCHED_WEATHER_ANY, SCHED_NORMAL, SCHED_FLAG_MINERAL_TOWN, ARRAY_COUNT(s_Route_Takakura_02_Sunday) },
    { s_Route_Takakura_03_FestivalOrStorm, SCHED_DAY_FESTIVAL_OR_STORM, SCHED_WEATHER_ANY, SCHED_NORMAL, SCHED_FLAG_ANY,          ARRAY_COUNT(s_Route_Takakura_03_FestivalOrStorm) },
    { NULL },
};
