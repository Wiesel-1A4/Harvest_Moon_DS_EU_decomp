/*
 * Schedule of Cody (ENTITY_CODY, 0x17); see include/game/human_npc.h.
 */

#include "game/human_npc.h"

/* ---- Routine 0: any day, dry ---- */

static const NpcMoveStep s_Steps_Cody_00_0[] = {
    {   88,    96, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_Cody_00_0 = { s_Steps_Cody_00_0, ARRAY_COUNT(s_Steps_Cody_00_0) };

static const NpcMoveStep s_Steps_Cody_00_1[] = {
    {  544,   496, DIR_KEEP,  0,  -1 },
    {  544,   520, DIR_KEEP,  0,  -1 },
    {  632,   520, DIR_KEEP,  0,  -1 },
    {  632,   504, DIR_KEEP,  0,  -1 },
    {  640,   504, DIR_KEEP,  0,  -1 },
    {  640,   456, DIR_KEEP,  0,  -1 },
    {  776,   456, DIR_KEEP,  0,  -1 },
    {  776,   480, DIR_KEEP,  0,  -1 },
    { 1040,   480, DIR_KEEP,  0,  -1 },
    { 1040,   648, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Cody_00_1 = { s_Steps_Cody_00_1, ARRAY_COUNT(s_Steps_Cody_00_1) };

static const NpcMoveStep s_Steps_Cody_00_2[] = {
    {  256,     0, DIR_KEEP,  0,  -1 },
    {  256,   144, DIR_KEEP,  0,  -1 },
    {   88,   144, DIR_KEEP,  0,  -1 },
    {   88,   328, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Cody_00_2 = { s_Steps_Cody_00_2, ARRAY_COUNT(s_Steps_Cody_00_2) };

static const NpcMoveStep s_Steps_Cody_00_3[] = {
    {   88,   328, DIR_DOWN,  0,   5 },
    {   88,   248, DIR_UP,    0,   5 },
};
static const NpcMoves s_Moves_Cody_00_3 = { s_Steps_Cody_00_3, ARRAY_COUNT(s_Steps_Cody_00_3) };

static const NpcMoveStep s_Steps_Cody_00_4[] = {
    {   88,   328, DIR_KEEP,  0,  -1 },
    {   88,   144, DIR_KEEP,  0,  -1 },
    {  256,   144, DIR_KEEP,  0,  -1 },
    {  256,     0, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Cody_00_4 = { s_Steps_Cody_00_4, ARRAY_COUNT(s_Steps_Cody_00_4) };

static const NpcMoveStep s_Steps_Cody_00_5[] = {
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
static const NpcMoves s_Moves_Cody_00_5 = { s_Steps_Cody_00_5, ARRAY_COUNT(s_Steps_Cody_00_5) };

static const NpcMoveStep s_Steps_Cody_00_6[] = {
    { 1296,   608, DIR_KEEP,  0,  -1 },
    { 1296,   280, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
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
static const NpcMoves s_Moves_Cody_00_6 = { s_Steps_Cody_00_6, ARRAY_COUNT(s_Steps_Cody_00_6) };

static const NpcMoveStep s_Steps_Cody_00_7[] = {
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
    {  688,   368, DIR_KEEP,  0,  -1 },
    {  672,   368, DIR_KEEP,  0,  -1 },
    {  672,   360, DIR_KEEP,  0,  -1 },
    {  520,   360, DIR_KEEP,  0,  -1 },
    {  520,   376, DIR_KEEP,  0,  -1 },
    {  472,   376, DIR_KEEP,  0,  -1 },
    {  472,   384, DIR_KEEP,  0,  -1 },
    {  328,   384, DIR_KEEP,  0,  -1 },
    {  328,   368, DIR_KEEP,  0,  -1 },
    {  304,   368, DIR_KEEP,  0,  -1 },
    {  304,   352, DIR_KEEP,  0,  -1 },
    {  288,   352, DIR_KEEP,  0,  -1 },
    {  288,   256, DIR_KEEP,  0,  -1 },
    {  272,   256, DIR_KEEP,  0,  -1 },
    {  272,   216, DIR_KEEP,  0,  -1 },
    {  248,   216, DIR_KEEP,  0,  -1 },
    {  248,   192, DIR_KEEP,  0,  -1 },
    {  192,   192, DIR_KEEP,  0,  -1 },
    {  192,   184, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Cody_00_7 = { s_Steps_Cody_00_7, ARRAY_COUNT(s_Steps_Cody_00_7) };

static const NpcMoveStep s_Steps_Cody_00_8[] = {
    {  192,   184, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Cody_00_8 = { s_Steps_Cody_00_8, ARRAY_COUNT(s_Steps_Cody_00_8) };

static const NpcMoveStep s_Steps_Cody_00_9[] = {
    {  192,   184, DIR_KEEP,  0,  -1 },
    {  192,   192, DIR_KEEP,  0,  -1 },
    {  248,   192, DIR_KEEP,  0,  -1 },
    {  248,   216, DIR_KEEP,  0,  -1 },
    {  272,   216, DIR_KEEP,  0,  -1 },
    {  272,   256, DIR_KEEP,  0,  -1 },
    {  288,   256, DIR_KEEP,  0,  -1 },
    {  288,   352, DIR_KEEP,  0,  -1 },
    {  304,   352, DIR_KEEP,  0,  -1 },
    {  304,   368, DIR_KEEP,  0,  -1 },
    {  328,   368, DIR_KEEP,  0,  -1 },
    {  328,   384, DIR_KEEP,  0,  -1 },
    {  472,   384, DIR_KEEP,  0,  -1 },
    {  472,   376, DIR_KEEP,  0,  -1 },
    {  520,   376, DIR_KEEP,  0,  -1 },
    {  520,   360, DIR_KEEP,  0,  -1 },
    {  672,   360, DIR_KEEP,  0,  -1 },
    {  672,   368, DIR_KEEP,  0,  -1 },
    {  688,   368, DIR_KEEP,  0,  -1 },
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
static const NpcMoves s_Moves_Cody_00_9 = { s_Steps_Cody_00_9, ARRAY_COUNT(s_Steps_Cody_00_9) };

static const NpcMoveStep s_Steps_Cody_00_10[] = {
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
    { 1296,   280, DIR_KEEP,  0,  -1 },
    { 1296,   608, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Cody_00_10 = { s_Steps_Cody_00_10, ARRAY_COUNT(s_Steps_Cody_00_10) };

static const NpcMoveStep s_Steps_Cody_00_11[] = {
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
    {  776,   480, DIR_KEEP,  0,  -1 },
    {  776,   456, DIR_KEEP,  0,  -1 },
    {  640,   456, DIR_KEEP,  0,  -1 },
    {  640,   432, DIR_KEEP,  0,  -1 },
    {  632,   432, DIR_KEEP,  0,  -1 },
    {  632,   412, DIR_KEEP,  0,  -1 },
    {  468,   412, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Cody_00_11 = { s_Steps_Cody_00_11, ARRAY_COUNT(s_Steps_Cody_00_11) };

static const NpcMoveStep s_Steps_Cody_00_12[] = {
    {  468,   412, DIR_LEFT,  0,  20 },
    {  632,   412, DIR_RIGHT, 0,  20 },
};
static const NpcMoves s_Moves_Cody_00_12 = { s_Steps_Cody_00_12, ARRAY_COUNT(s_Steps_Cody_00_12) };

static const NpcMoveStep s_Steps_Cody_00_13[] = {
    {  468,   412, DIR_KEEP,  0,  -1 },
    {  632,   412, DIR_KEEP,  0,  -1 },
    {  632,   432, DIR_KEEP,  0,  -1 },
    {  640,   432, DIR_KEEP,  0,  -1 },
    {  640,   504, DIR_KEEP,  0,  -1 },
    {  632,   504, DIR_KEEP,  0,  -1 },
    {  632,   520, DIR_KEEP,  0,  -1 },
    {  544,   520, DIR_KEEP,  0,  -1 },
    {  544,   496, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Cody_00_13 = { s_Steps_Cody_00_13, ARRAY_COUNT(s_Steps_Cody_00_13) };

static const NpcMoveStep s_Steps_Cody_00_14[] = {
    {   88,    96, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_Cody_00_14 = { s_Steps_Cody_00_14, ARRAY_COUNT(s_Steps_Cody_00_14) };

static const RouteEntry s_Route_Cody_00_Any[] = {
    {  6,  0, MAP_CODY_HOUSE, &s_Moves_Cody_00_0 },
    {  7,  0, MAP_BEACH_ROAD, &s_Moves_Cody_00_1 },
    { -1, -1, MAP_BEACH,      &s_Moves_Cody_00_2 },
    { -1, -1, MAP_BEACH,      &s_Moves_Cody_00_3 },
    { 12,  0, MAP_BEACH,      &s_Moves_Cody_00_4 },
    { -1, -1, MAP_BEACH_ROAD, &s_Moves_Cody_00_5 },
    { -1, -1, MAP_VILLAGE,    &s_Moves_Cody_00_6 },
    { -1, -1, MAP_FOREST,     &s_Moves_Cody_00_7 },
    { -1, -1, MAP_FOREST,     &s_Moves_Cody_00_8 },
    { 17,  0, MAP_FOREST,     &s_Moves_Cody_00_9 },
    { -1, -1, MAP_VILLAGE,    &s_Moves_Cody_00_10 },
    { -1, -1, MAP_BEACH_ROAD, &s_Moves_Cody_00_11 },
    { -1, -1, MAP_BEACH_ROAD, &s_Moves_Cody_00_12 },
    { 22,  0, MAP_BEACH_ROAD, &s_Moves_Cody_00_13 },
    {  6,  0, MAP_CODY_HOUSE, &s_Moves_Cody_00_14 },
};

/* ---- Routine 1: any day, rain or snow ---- */

static const NpcMoveStep s_Steps_Cody_01_0[] = {
    {   88,    96, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_Cody_01_0 = { s_Steps_Cody_01_0, ARRAY_COUNT(s_Steps_Cody_01_0) };

static const NpcMoveStep s_Steps_Cody_01_1[] = {
    {  544,   496, DIR_KEEP,  0,  -1 },
    {  544,   520, DIR_KEEP,  0,  -1 },
    {  632,   520, DIR_KEEP,  0,  -1 },
    {  632,   504, DIR_KEEP,  0,  -1 },
    {  640,   504, DIR_KEEP,  0,  -1 },
    {  640,   432, DIR_KEEP,  0,  -1 },
    {  632,   432, DIR_KEEP,  0,  -1 },
    {  632,   412, DIR_KEEP,  0,  -1 },
    {  468,   412, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Cody_01_1 = { s_Steps_Cody_01_1, ARRAY_COUNT(s_Steps_Cody_01_1) };

static const NpcMoveStep s_Steps_Cody_01_2[] = {
    {  468,   412, DIR_LEFT,  0,  20 },
    {  632,   412, DIR_RIGHT, 0,  20 },
};
static const NpcMoves s_Moves_Cody_01_2 = { s_Steps_Cody_01_2, ARRAY_COUNT(s_Steps_Cody_01_2) };

static const NpcMoveStep s_Steps_Cody_01_3[] = {
    {  468,   412, DIR_KEEP,  0,  -1 },
    {  632,   412, DIR_KEEP,  0,  -1 },
    {  632,   432, DIR_KEEP,  0,  -1 },
    {  640,   432, DIR_KEEP,  0,  -1 },
    {  640,   504, DIR_KEEP,  0,  -1 },
    {  632,   504, DIR_KEEP,  0,  -1 },
    {  632,   520, DIR_KEEP,  0,  -1 },
    {  544,   520, DIR_KEEP,  0,  -1 },
    {  544,   496, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Cody_01_3 = { s_Steps_Cody_01_3, ARRAY_COUNT(s_Steps_Cody_01_3) };

static const NpcMoveStep s_Steps_Cody_01_4[] = {
    {   88,    96, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_Cody_01_4 = { s_Steps_Cody_01_4, ARRAY_COUNT(s_Steps_Cody_01_4) };

static const NpcMoveStep s_Steps_Cody_01_5[] = {
    {  544,   496, DIR_KEEP,  0,  -1 },
    {  544,   520, DIR_KEEP,  0,  -1 },
    {  632,   520, DIR_KEEP,  0,  -1 },
    {  632,   504, DIR_KEEP,  0,  -1 },
    {  640,   504, DIR_KEEP,  0,  -1 },
    {  640,   432, DIR_KEEP,  0,  -1 },
    {  632,   432, DIR_KEEP,  0,  -1 },
    {  632,   412, DIR_KEEP,  0,  -1 },
    {  468,   412, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Cody_01_5 = { s_Steps_Cody_01_5, ARRAY_COUNT(s_Steps_Cody_01_5) };

static const NpcMoveStep s_Steps_Cody_01_6[] = {
    {  468,   412, DIR_LEFT,  0,  20 },
    {  632,   412, DIR_RIGHT, 0,  20 },
};
static const NpcMoves s_Moves_Cody_01_6 = { s_Steps_Cody_01_6, ARRAY_COUNT(s_Steps_Cody_01_6) };

static const NpcMoveStep s_Steps_Cody_01_7[] = {
    {  468,   412, DIR_KEEP,  0,  -1 },
    {  632,   412, DIR_KEEP,  0,  -1 },
    {  632,   432, DIR_KEEP,  0,  -1 },
    {  640,   432, DIR_KEEP,  0,  -1 },
    {  640,   504, DIR_KEEP,  0,  -1 },
    {  632,   504, DIR_KEEP,  0,  -1 },
    {  632,   520, DIR_KEEP,  0,  -1 },
    {  544,   520, DIR_KEEP,  0,  -1 },
    {  544,   496, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Cody_01_7 = { s_Steps_Cody_01_7, ARRAY_COUNT(s_Steps_Cody_01_7) };

static const NpcMoveStep s_Steps_Cody_01_8[] = {
    {   88,    96, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_Cody_01_8 = { s_Steps_Cody_01_8, ARRAY_COUNT(s_Steps_Cody_01_8) };

static const RouteEntry s_Route_Cody_01_Any[] = {
    {  6,  0, MAP_CODY_HOUSE, &s_Moves_Cody_01_0 },
    {  8,  0, MAP_BEACH_ROAD, &s_Moves_Cody_01_1 },
    { -1, -1, MAP_BEACH_ROAD, &s_Moves_Cody_01_2 },
    { 12,  0, MAP_BEACH_ROAD, &s_Moves_Cody_01_3 },
    { -1, -1, MAP_CODY_HOUSE, &s_Moves_Cody_01_4 },
    { 16,  0, MAP_BEACH_ROAD, &s_Moves_Cody_01_5 },
    { -1, -1, MAP_BEACH_ROAD, &s_Moves_Cody_01_6 },
    { 19,  0, MAP_BEACH_ROAD, &s_Moves_Cody_01_7 },
    { -1, -1, MAP_CODY_HOUSE, &s_Moves_Cody_01_8 },
};

/* ---- Routine 2: festival or storm ---- */

static const NpcMoveStep s_Steps_Cody_02_0[] = {
    {   88,    96, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_Cody_02_0 = { s_Steps_Cody_02_0, ARRAY_COUNT(s_Steps_Cody_02_0) };

static const RouteEntry s_Route_Cody_02_FestivalOrStorm[] = {
    {  6,  0, MAP_CODY_HOUSE, &s_Moves_Cody_02_0 },
};

extern const ScheduleVariant s_Schedule_Cody[] = {
    { s_Route_Cody_00_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_DRY, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Cody_00_Any) },
    { s_Route_Cody_01_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_WET, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Cody_01_Any) },
    { s_Route_Cody_02_FestivalOrStorm, SCHED_DAY_FESTIVAL_OR_STORM, SCHED_WEATHER_ANY, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Cody_02_FestivalOrStorm) },
    { NULL },
};
