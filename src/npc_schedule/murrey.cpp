/*
 * Schedule of Murrey (ENTITY_MURREY, 0x1D); see include/game/human_npc.h.
 */

#include "game/human_npc.h"

/* ---- Routine 0: any day ---- */

static const NpcMoveStep s_Steps_Murrey_00_0[] = {
    {  120,   272, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Murrey_00_0 = { s_Steps_Murrey_00_0, ARRAY_COUNT(s_Steps_Murrey_00_0) };

static const NpcMoveStep s_Steps_Murrey_00_1[] = {
    {  120,   272, DIR_KEEP,  0,  -1 },
    {  120,   256, DIR_KEEP,  0,  -1 },
    {  320,   256, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Murrey_00_1 = { s_Steps_Murrey_00_1, ARRAY_COUNT(s_Steps_Murrey_00_1) };

static const NpcMoveStep s_Steps_Murrey_00_2[] = {
    {  320,   256, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Murrey_00_2 = { s_Steps_Murrey_00_2, ARRAY_COUNT(s_Steps_Murrey_00_2) };

static const NpcMoveStep s_Steps_Murrey_00_3[] = {
    {  320,   256, DIR_KEEP,  0,  -1 },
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
static const NpcMoves s_Moves_Murrey_00_3 = { s_Steps_Murrey_00_3, ARRAY_COUNT(s_Steps_Murrey_00_3) };

static const NpcMoveStep s_Steps_Murrey_00_4[] = {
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
    {  904,   280, DIR_KEEP,  0,  -1 },
    {  904,   264, DIR_KEEP,  0,  -1 },
    {  720,   264, DIR_KEEP,  0,  -1 },
    {  720,   288, DIR_KEEP,  0,  -1 },
    {  488,   288, DIR_KEEP,  0,  -1 },
    {  488,   256, DIR_KEEP,  0,  -1 },
    {  256,   256, DIR_KEEP,  0,  -1 },
    {  256,     0, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Murrey_00_4 = { s_Steps_Murrey_00_4, ARRAY_COUNT(s_Steps_Murrey_00_4) };

static const NpcMoveStep s_Steps_Murrey_00_5[] = {
    {  256,   656, DIR_KEEP,  0,  -1 },
    {  256,   304, DIR_KEEP,  0,  -1 },
    {  300,   304, DIR_KEEP,  0,  -1 },
    {  300,   208, DIR_KEEP,  0,  -1 },
    {  256,   208, DIR_KEEP,  0,  -1 },
    {  256,   192, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Murrey_00_5 = { s_Steps_Murrey_00_5, ARRAY_COUNT(s_Steps_Murrey_00_5) };

static const NpcMoveStep s_Steps_Murrey_00_6[] = {
    {   48,   208, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Murrey_00_6 = { s_Steps_Murrey_00_6, ARRAY_COUNT(s_Steps_Murrey_00_6) };

static const NpcMoveStep s_Steps_Murrey_00_7[] = {
    {  256,   192, DIR_KEEP,  0,  -1 },
    {  256,   208, DIR_KEEP,  0,  -1 },
    {  300,   208, DIR_KEEP,  0,  -1 },
    {  300,   304, DIR_KEEP,  0,  -1 },
    {  256,   304, DIR_KEEP,  0,  -1 },
    {  256,   656, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Murrey_00_7 = { s_Steps_Murrey_00_7, ARRAY_COUNT(s_Steps_Murrey_00_7) };

static const NpcMoveStep s_Steps_Murrey_00_8[] = {
    {  256,     0, DIR_KEEP,  0,  -1 },
    {  256,   256, DIR_KEEP,  0,  -1 },
    {  488,   256, DIR_KEEP,  0,  -1 },
    {  488,   288, DIR_KEEP,  0,  -1 },
    {  720,   288, DIR_KEEP,  0,  -1 },
    {  720,   264, DIR_KEEP,  0,  -1 },
    {  904,   264, DIR_KEEP,  0,  -1 },
    {  904,   280, DIR_KEEP,  0,  -1 },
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
static const NpcMoves s_Moves_Murrey_00_8 = { s_Steps_Murrey_00_8, ARRAY_COUNT(s_Steps_Murrey_00_8) };

static const NpcMoveStep s_Steps_Murrey_00_9[] = {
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
    {  320,   256, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Murrey_00_9 = { s_Steps_Murrey_00_9, ARRAY_COUNT(s_Steps_Murrey_00_9) };

static const NpcMoveStep s_Steps_Murrey_00_10[] = {
    {  320,   256, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Murrey_00_10 = { s_Steps_Murrey_00_10, ARRAY_COUNT(s_Steps_Murrey_00_10) };

static const NpcMoveStep s_Steps_Murrey_00_11[] = {
    {  320,   256, DIR_KEEP,  0,  -1 },
    {  120,   256, DIR_KEEP,  0,  -1 },
    {  120,   272, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Murrey_00_11 = { s_Steps_Murrey_00_11, ARRAY_COUNT(s_Steps_Murrey_00_11) };

static const NpcMoveStep s_Steps_Murrey_00_12[] = {
    {  120,   272, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Murrey_00_12 = { s_Steps_Murrey_00_12, ARRAY_COUNT(s_Steps_Murrey_00_12) };

static const RouteEntry s_Route_Murrey_00_Any[] = {
    {  6,  0, MAP_FOREST,      &s_Moves_Murrey_00_0 },
    {  8,  0, MAP_FOREST,      &s_Moves_Murrey_00_1 },
    { -1, -1, MAP_FOREST,      &s_Moves_Murrey_00_2 },
    { 12,  0, MAP_FOREST,      &s_Moves_Murrey_00_3 },
    { -1, -1, MAP_VILLAGE,     &s_Moves_Murrey_00_4 },
    { -1, -1, MAP_VILLA_FRONT, &s_Moves_Murrey_00_5 },
    { -1, -1, MAP_VILLA_HALL,  &s_Moves_Murrey_00_6 },
    { 19,  0, MAP_VILLA_FRONT, &s_Moves_Murrey_00_7 },
    { -1, -1, MAP_VILLAGE,     &s_Moves_Murrey_00_8 },
    { -1, -1, MAP_FOREST,      &s_Moves_Murrey_00_9 },
    { -1, -1, MAP_FOREST,      &s_Moves_Murrey_00_10 },
    { 23,  0, MAP_FOREST,      &s_Moves_Murrey_00_11 },
    { -1, -1, MAP_FOREST,      &s_Moves_Murrey_00_12 },
};

/* ---- Routine 1: Thursday ---- */

static const NpcMoveStep s_Steps_Murrey_01_0[] = {
    {  120,   272, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Murrey_01_0 = { s_Steps_Murrey_01_0, ARRAY_COUNT(s_Steps_Murrey_01_0) };

static const NpcMoveStep s_Steps_Murrey_01_1[] = {
    {  120,   272, DIR_KEEP,  0,  -1 },
    {  120,   256, DIR_KEEP,  0,  -1 },
    {  320,   256, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Murrey_01_1 = { s_Steps_Murrey_01_1, ARRAY_COUNT(s_Steps_Murrey_01_1) };

static const NpcMoveStep s_Steps_Murrey_01_2[] = {
    {  320,   256, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Murrey_01_2 = { s_Steps_Murrey_01_2, ARRAY_COUNT(s_Steps_Murrey_01_2) };

static const NpcMoveStep s_Steps_Murrey_01_3[] = {
    {  320,   256, DIR_KEEP,  0,  -1 },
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
static const NpcMoves s_Moves_Murrey_01_3 = { s_Steps_Murrey_01_3, ARRAY_COUNT(s_Steps_Murrey_01_3) };

static const NpcMoveStep s_Steps_Murrey_01_4[] = {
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
static const NpcMoves s_Moves_Murrey_01_4 = { s_Steps_Murrey_01_4, ARRAY_COUNT(s_Steps_Murrey_01_4) };

static const NpcMoveStep s_Steps_Murrey_01_5[] = {
    {   48,   168, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Murrey_01_5 = { s_Steps_Murrey_01_5, ARRAY_COUNT(s_Steps_Murrey_01_5) };

static const NpcMoveStep s_Steps_Murrey_01_6[] = {
    { 1000,   472, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
    {  656,   496, DIR_KEEP,  0,  -1 },
    {  656,   440, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Murrey_01_6 = { s_Steps_Murrey_01_6, ARRAY_COUNT(s_Steps_Murrey_01_6) };

static const NpcMoveStep s_Steps_Murrey_01_7[] = {
    {  176,   112, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Murrey_01_7 = { s_Steps_Murrey_01_7, ARRAY_COUNT(s_Steps_Murrey_01_7) };

static const NpcMoveStep s_Steps_Murrey_01_8[] = {
    {  656,   440, DIR_KEEP,  0,  -1 },
    {  656,   496, DIR_KEEP,  0,  -1 },
    {  752,   496, DIR_KEEP,  0,  -1 },
    {  752,   432, DIR_KEEP,  0,  -1 },
    {  804,   432, DIR_KEEP,  0,  -1 },
    {  804,   264, DIR_KEEP,  0,  -1 },
    {  904,   264, DIR_KEEP,  0,  -1 },
    {  904,   280, DIR_KEEP,  0,  -1 },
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
static const NpcMoves s_Moves_Murrey_01_8 = { s_Steps_Murrey_01_8, ARRAY_COUNT(s_Steps_Murrey_01_8) };

static const NpcMoveStep s_Steps_Murrey_01_9[] = {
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
    {  320,   256, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Murrey_01_9 = { s_Steps_Murrey_01_9, ARRAY_COUNT(s_Steps_Murrey_01_9) };

static const NpcMoveStep s_Steps_Murrey_01_10[] = {
    {  320,   256, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Murrey_01_10 = { s_Steps_Murrey_01_10, ARRAY_COUNT(s_Steps_Murrey_01_10) };

static const NpcMoveStep s_Steps_Murrey_01_11[] = {
    {  320,   256, DIR_KEEP,  0,  -1 },
    {  120,   256, DIR_KEEP,  0,  -1 },
    {  120,   272, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Murrey_01_11 = { s_Steps_Murrey_01_11, ARRAY_COUNT(s_Steps_Murrey_01_11) };

static const NpcMoveStep s_Steps_Murrey_01_12[] = {
    {  120,   272, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Murrey_01_12 = { s_Steps_Murrey_01_12, ARRAY_COUNT(s_Steps_Murrey_01_12) };

static const RouteEntry s_Route_Murrey_01_Thursday[] = {
    {  6,  0, MAP_FOREST,      &s_Moves_Murrey_01_0 },
    {  8,  0, MAP_FOREST,      &s_Moves_Murrey_01_1 },
    { -1, -1, MAP_FOREST,      &s_Moves_Murrey_01_2 },
    { 12,  0, MAP_FOREST,      &s_Moves_Murrey_01_3 },
    { -1, -1, MAP_VILLAGE,     &s_Moves_Murrey_01_4 },
    { -1, -1, MAP_INN_KITCHEN, &s_Moves_Murrey_01_5 },
    { 17,  5, MAP_VILLAGE,     &s_Moves_Murrey_01_6 },
    { -1, -1, MAP_BLUE_BAR,    &s_Moves_Murrey_01_7 },
    { 21,  5, MAP_VILLAGE,     &s_Moves_Murrey_01_8 },
    { -1, -1, MAP_FOREST,      &s_Moves_Murrey_01_9 },
    { -1, -1, MAP_FOREST,      &s_Moves_Murrey_01_10 },
    { 23, 30, MAP_FOREST,      &s_Moves_Murrey_01_11 },
    { -1, -1, MAP_FOREST,      &s_Moves_Murrey_01_12 },
};

/* ---- Routine 2: festival or storm ---- */

static const NpcMoveStep s_Steps_Murrey_02_0[] = {
    {  120,   272, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Murrey_02_0 = { s_Steps_Murrey_02_0, ARRAY_COUNT(s_Steps_Murrey_02_0) };

static const RouteEntry s_Route_Murrey_02_FestivalOrStorm[] = {
    {  6,  0, MAP_FOREST, &s_Moves_Murrey_02_0 },
};

extern const ScheduleVariant s_Schedule_Murrey[] = {
    { s_Route_Murrey_00_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_ANY, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Murrey_00_Any) },
    { s_Route_Murrey_01_Thursday,        SCHED_DAY_THURSDAY,          SCHED_WEATHER_ANY, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Murrey_01_Thursday) },
    { s_Route_Murrey_02_FestivalOrStorm, SCHED_DAY_FESTIVAL_OR_STORM, SCHED_WEATHER_ANY, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Murrey_02_FestivalOrStorm) },
    { NULL },
};
