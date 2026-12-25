/*
 * Schedule of the child, second stage (affection up to 0x1E0) (ENTITY_CHILD, 0x01); see include/game/human_npc.h.
 */

#include "game/human_npc.h"

/* ---- Routine 0: any day, dry ---- */

static const NpcMoveStep s_Steps_ChildStage1_00_0[] = {
    {  104,   144, DIR_LEFT,  0,  15 },
    {  168,   144, DIR_RIGHT, 0,  15 },
};
static const NpcMoves s_Moves_ChildStage1_00_0 = { s_Steps_ChildStage1_00_0, ARRAY_COUNT(s_Steps_ChildStage1_00_0) };

static const NpcMoveStep s_Steps_ChildStage1_00_1[] = {
    {  404,   528, DIR_KEEP,  0,  -1 },
    {  404,   552, DIR_KEEP,  0,  -1 },
    {  616,   552, DIR_KEEP,  0,  -1 },
    {  616,   656, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_ChildStage1_00_1 = { s_Steps_ChildStage1_00_1, ARRAY_COUNT(s_Steps_ChildStage1_00_1) };

static const NpcMoveStep s_Steps_ChildStage1_00_2[] = {
    { 1128,     0, DIR_KEEP,  0,  -1 },
    { 1128,   280, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1544,   296, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_ChildStage1_00_2 = { s_Steps_ChildStage1_00_2, ARRAY_COUNT(s_Steps_ChildStage1_00_2) };

static const NpcMoveStep s_Steps_ChildStage1_00_3[] = {
    {  -16,   296, DIR_KEEP,  0,  -1 },
    {  112,   296, DIR_KEEP,  0,  -1 },
    {  112,   264, DIR_KEEP,  0,  -1 },
    {  552,   264, DIR_KEEP,  0,  -1 },
    {  552,   104, DIR_KEEP,  0,  -1 },
    {  440,   104, DIR_KEEP,  0,  -1 },
    {  440,   160, DIR_KEEP,  0,  -1 },
    {  368,   160, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_ChildStage1_00_3 = { s_Steps_ChildStage1_00_3, ARRAY_COUNT(s_Steps_ChildStage1_00_3) };

static const NpcMoveStep s_Steps_ChildStage1_00_4[] = {
    {  368,   160, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_ChildStage1_00_4 = { s_Steps_ChildStage1_00_4, ARRAY_COUNT(s_Steps_ChildStage1_00_4) };

static const NpcMoveStep s_Steps_ChildStage1_00_5[] = {
    {  368,   160, DIR_KEEP,  0,  -1 },
    {  440,   160, DIR_KEEP,  0,  -1 },
    {  440,   104, DIR_KEEP,  0,  -1 },
    {  552,   104, DIR_KEEP,  0,  -1 },
    {  552,   264, DIR_KEEP,  0,  -1 },
    {  112,   264, DIR_KEEP,  0,  -1 },
    {  112,   296, DIR_KEEP,  0,  -1 },
    {  -16,   296, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_ChildStage1_00_5 = { s_Steps_ChildStage1_00_5, ARRAY_COUNT(s_Steps_ChildStage1_00_5) };

static const NpcMoveStep s_Steps_ChildStage1_00_6[] = {
    { 1544,   296, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1128,   280, DIR_KEEP,  0,  -1 },
    { 1128,     0, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_ChildStage1_00_6 = { s_Steps_ChildStage1_00_6, ARRAY_COUNT(s_Steps_ChildStage1_00_6) };

static const NpcMoveStep s_Steps_ChildStage1_00_7[] = {
    {  616,   656, DIR_KEEP,  0,  -1 },
    {  616,   552, DIR_KEEP,  0,  -1 },
    {  404,   552, DIR_KEEP,  0,  -1 },
    {  404,   528, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_ChildStage1_00_7 = { s_Steps_ChildStage1_00_7, ARRAY_COUNT(s_Steps_ChildStage1_00_7) };

static const NpcMoveStep s_Steps_ChildStage1_00_8[] = {
    {  104,   144, DIR_LEFT,  0,  15 },
    {  168,   144, DIR_RIGHT, 0,  15 },
};
static const NpcMoves s_Moves_ChildStage1_00_8 = { s_Steps_ChildStage1_00_8, ARRAY_COUNT(s_Steps_ChildStage1_00_8) };

static const NpcMoveStep s_Steps_ChildStage1_00_9[] = {
    {   20,    72, DIR_DOWN,  3,  -1 },
};
static const NpcMoves s_Moves_ChildStage1_00_9 = { s_Steps_ChildStage1_00_9, ARRAY_COUNT(s_Steps_ChildStage1_00_9) };

static const RouteEntry s_Route_ChildStage1_00_Any[] = {
    {  6,  0, MAP_HOME,       &s_Moves_ChildStage1_00_0 },
    { 10,  5, MAP_FARM,       &s_Moves_ChildStage1_00_1 },
    { -1, -1, MAP_VILLAGE,    &s_Moves_ChildStage1_00_2 },
    { -1, -1, MAP_VESTA_FARM, &s_Moves_ChildStage1_00_3 },
    { -1, -1, MAP_VESTA_FARM, &s_Moves_ChildStage1_00_4 },
    { 17,  0, MAP_VESTA_FARM, &s_Moves_ChildStage1_00_5 },
    { -1, -1, MAP_VILLAGE,    &s_Moves_ChildStage1_00_6 },
    { -1, -1, MAP_FARM,       &s_Moves_ChildStage1_00_7 },
    { -1, -1, MAP_HOME,       &s_Moves_ChildStage1_00_8 },
    { 21,  0, MAP_HOME,       &s_Moves_ChildStage1_00_9 },
};

/* ---- Routine 1: any day, rain or snow ---- */

static const NpcMoveStep s_Steps_ChildStage1_01_0[] = {
    {  104,   144, DIR_LEFT,  0,  15 },
    {  168,   144, DIR_RIGHT, 0,  15 },
};
static const NpcMoves s_Moves_ChildStage1_01_0 = { s_Steps_ChildStage1_01_0, ARRAY_COUNT(s_Steps_ChildStage1_01_0) };

static const NpcMoveStep s_Steps_ChildStage1_01_1[] = {
    {   20,    72, DIR_DOWN,  3,  -1 },
};
static const NpcMoves s_Moves_ChildStage1_01_1 = { s_Steps_ChildStage1_01_1, ARRAY_COUNT(s_Steps_ChildStage1_01_1) };

static const RouteEntry s_Route_ChildStage1_01_Any[] = {
    {  6,  0, MAP_HOME, &s_Moves_ChildStage1_01_0 },
    { 21,  0, MAP_HOME, &s_Moves_ChildStage1_01_1 },
};

/* ---- Routine 2: Sunday, dry ---- */

static const NpcMoveStep s_Steps_ChildStage1_02_0[] = {
    {  104,   144, DIR_LEFT,  0,  15 },
    {  168,   144, DIR_RIGHT, 0,  15 },
};
static const NpcMoves s_Moves_ChildStage1_02_0 = { s_Steps_ChildStage1_02_0, ARRAY_COUNT(s_Steps_ChildStage1_02_0) };

static const NpcMoveStep s_Steps_ChildStage1_02_1[] = {
    {  404,   528, DIR_KEEP,  0,  -1 },
    {  404,   552, DIR_KEEP,  0,  -1 },
    {  616,   552, DIR_KEEP,  0,  -1 },
    {  616,   656, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_ChildStage1_02_1 = { s_Steps_ChildStage1_02_1, ARRAY_COUNT(s_Steps_ChildStage1_02_1) };

static const NpcMoveStep s_Steps_ChildStage1_02_2[] = {
    { 1128,     0, DIR_KEEP,  0,  -1 },
    { 1128,   280, DIR_KEEP,  0,  -1 },
    { 1296,   280, DIR_KEEP,  0,  -1 },
    { 1296,   608, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_ChildStage1_02_2 = { s_Steps_ChildStage1_02_2, ARRAY_COUNT(s_Steps_ChildStage1_02_2) };

static const NpcMoveStep s_Steps_ChildStage1_02_3[] = {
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
static const NpcMoves s_Moves_ChildStage1_02_3 = { s_Steps_ChildStage1_02_3, ARRAY_COUNT(s_Steps_ChildStage1_02_3) };

static const NpcMoveStep s_Steps_ChildStage1_02_4[] = {
    {  256,     0, DIR_KEEP,  0,  -1 },
    {  256,   456, DIR_KEEP,  0,  -1 },
    {  288,   456, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_ChildStage1_02_4 = { s_Steps_ChildStage1_02_4, ARRAY_COUNT(s_Steps_ChildStage1_02_4) };

static const NpcMoveStep s_Steps_ChildStage1_02_5[] = {
    {  288,   456, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_ChildStage1_02_5 = { s_Steps_ChildStage1_02_5, ARRAY_COUNT(s_Steps_ChildStage1_02_5) };

static const NpcMoveStep s_Steps_ChildStage1_02_6[] = {
    {  288,   456, DIR_KEEP,  0,  -1 },
    {  256,   456, DIR_KEEP,  0,  -1 },
    {  256,     0, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_ChildStage1_02_6 = { s_Steps_ChildStage1_02_6, ARRAY_COUNT(s_Steps_ChildStage1_02_6) };

static const NpcMoveStep s_Steps_ChildStage1_02_7[] = {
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
static const NpcMoves s_Moves_ChildStage1_02_7 = { s_Steps_ChildStage1_02_7, ARRAY_COUNT(s_Steps_ChildStage1_02_7) };

static const NpcMoveStep s_Steps_ChildStage1_02_8[] = {
    { 1296,   608, DIR_KEEP,  0,  -1 },
    { 1296,   280, DIR_KEEP,  0,  -1 },
    { 1128,   280, DIR_KEEP,  0,  -1 },
    { 1128,     0, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_ChildStage1_02_8 = { s_Steps_ChildStage1_02_8, ARRAY_COUNT(s_Steps_ChildStage1_02_8) };

static const NpcMoveStep s_Steps_ChildStage1_02_9[] = {
    {  616,   656, DIR_KEEP,  0,  -1 },
    {  616,   552, DIR_KEEP,  0,  -1 },
    {  404,   552, DIR_KEEP,  0,  -1 },
    {  404,   528, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_ChildStage1_02_9 = { s_Steps_ChildStage1_02_9, ARRAY_COUNT(s_Steps_ChildStage1_02_9) };

static const NpcMoveStep s_Steps_ChildStage1_02_10[] = {
    {  104,   144, DIR_LEFT,  0,  15 },
    {  168,   144, DIR_RIGHT, 0,  15 },
};
static const NpcMoves s_Moves_ChildStage1_02_10 = { s_Steps_ChildStage1_02_10, ARRAY_COUNT(s_Steps_ChildStage1_02_10) };

static const NpcMoveStep s_Steps_ChildStage1_02_11[] = {
    {   20,    72, DIR_DOWN,  3,  -1 },
};
static const NpcMoves s_Moves_ChildStage1_02_11 = { s_Steps_ChildStage1_02_11, ARRAY_COUNT(s_Steps_ChildStage1_02_11) };

static const RouteEntry s_Route_ChildStage1_02_Sunday[] = {
    {  6,  0, MAP_HOME,       &s_Moves_ChildStage1_02_0 },
    { 10,  0, MAP_FARM,       &s_Moves_ChildStage1_02_1 },
    { -1, -1, MAP_VILLAGE,    &s_Moves_ChildStage1_02_2 },
    { -1, -1, MAP_BEACH_ROAD, &s_Moves_ChildStage1_02_3 },
    { -1, -1, MAP_BEACH,      &s_Moves_ChildStage1_02_4 },
    { -1, -1, MAP_BEACH,      &s_Moves_ChildStage1_02_5 },
    { 17,  0, MAP_BEACH,      &s_Moves_ChildStage1_02_6 },
    { -1, -1, MAP_BEACH_ROAD, &s_Moves_ChildStage1_02_7 },
    { -1, -1, MAP_VILLAGE,    &s_Moves_ChildStage1_02_8 },
    { -1, -1, MAP_FARM,       &s_Moves_ChildStage1_02_9 },
    { -1, -1, MAP_HOME,       &s_Moves_ChildStage1_02_10 },
    { 21,  0, MAP_HOME,       &s_Moves_ChildStage1_02_11 },
};

/* ---- Routine 3: Sunday, rain or snow ---- */

static const NpcMoveStep s_Steps_ChildStage1_03_0[] = {
    {  104,   144, DIR_LEFT,  0,  15 },
    {  168,   144, DIR_RIGHT, 0,  15 },
};
static const NpcMoves s_Moves_ChildStage1_03_0 = { s_Steps_ChildStage1_03_0, ARRAY_COUNT(s_Steps_ChildStage1_03_0) };

static const NpcMoveStep s_Steps_ChildStage1_03_1[] = {
    {  404,   528, DIR_KEEP,  0,  -1 },
    {  404,   552, DIR_KEEP,  0,  -1 },
    {  616,   552, DIR_KEEP,  0,  -1 },
    {  616,   656, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_ChildStage1_03_1 = { s_Steps_ChildStage1_03_1, ARRAY_COUNT(s_Steps_ChildStage1_03_1) };

static const NpcMoveStep s_Steps_ChildStage1_03_2[] = {
    { 1128,     0, DIR_KEEP,  0,  -1 },
    { 1128,   280, DIR_KEEP,  0,  -1 },
    { 1120,   280, DIR_KEEP,  0,  -1 },
    { 1120,   496, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
    { 1000,   472, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_ChildStage1_03_2 = { s_Steps_ChildStage1_03_2, ARRAY_COUNT(s_Steps_ChildStage1_03_2) };

static const NpcMoveStep s_Steps_ChildStage1_03_3[] = {
    {   96,   128, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_ChildStage1_03_3 = { s_Steps_ChildStage1_03_3, ARRAY_COUNT(s_Steps_ChildStage1_03_3) };

static const NpcMoveStep s_Steps_ChildStage1_03_4[] = {
    { 1000,   472, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
    { 1120,   496, DIR_KEEP,  0,  -1 },
    { 1120,   280, DIR_KEEP,  0,  -1 },
    { 1128,   280, DIR_KEEP,  0,  -1 },
    { 1128,     0, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_ChildStage1_03_4 = { s_Steps_ChildStage1_03_4, ARRAY_COUNT(s_Steps_ChildStage1_03_4) };

static const NpcMoveStep s_Steps_ChildStage1_03_5[] = {
    {  616,   656, DIR_KEEP,  0,  -1 },
    {  616,   552, DIR_KEEP,  0,  -1 },
    {  404,   552, DIR_KEEP,  0,  -1 },
    {  404,   528, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_ChildStage1_03_5 = { s_Steps_ChildStage1_03_5, ARRAY_COUNT(s_Steps_ChildStage1_03_5) };

static const NpcMoveStep s_Steps_ChildStage1_03_6[] = {
    {  104,   144, DIR_LEFT,  0,  15 },
    {  168,   144, DIR_RIGHT, 0,  15 },
};
static const NpcMoves s_Moves_ChildStage1_03_6 = { s_Steps_ChildStage1_03_6, ARRAY_COUNT(s_Steps_ChildStage1_03_6) };

static const NpcMoveStep s_Steps_ChildStage1_03_7[] = {
    {   20,    72, DIR_DOWN,  3,  -1 },
};
static const NpcMoves s_Moves_ChildStage1_03_7 = { s_Steps_ChildStage1_03_7, ARRAY_COUNT(s_Steps_ChildStage1_03_7) };

static const RouteEntry s_Route_ChildStage1_03_Sunday[] = {
    {  6,  0, MAP_HOME,        &s_Moves_ChildStage1_03_0 },
    { 10,  0, MAP_FARM,        &s_Moves_ChildStage1_03_1 },
    { -1, -1, MAP_VILLAGE,     &s_Moves_ChildStage1_03_2 },
    { -1, -1, MAP_INN_KITCHEN, &s_Moves_ChildStage1_03_3 },
    { 17,  0, MAP_VILLAGE,     &s_Moves_ChildStage1_03_4 },
    { -1, -1, MAP_FARM,        &s_Moves_ChildStage1_03_5 },
    { -1, -1, MAP_HOME,        &s_Moves_ChildStage1_03_6 },
    { 21,  0, MAP_HOME,        &s_Moves_ChildStage1_03_7 },
};

/* ---- Routine 4: festival or storm ---- */

static const NpcMoveStep s_Steps_ChildStage1_04_0[] = {
    {  104,   144, DIR_LEFT,  0,  15 },
    {  168,   144, DIR_RIGHT, 0,  15 },
};
static const NpcMoves s_Moves_ChildStage1_04_0 = { s_Steps_ChildStage1_04_0, ARRAY_COUNT(s_Steps_ChildStage1_04_0) };

static const NpcMoveStep s_Steps_ChildStage1_04_1[] = {
    {   20,    72, DIR_DOWN,  3,  -1 },
};
static const NpcMoves s_Moves_ChildStage1_04_1 = { s_Steps_ChildStage1_04_1, ARRAY_COUNT(s_Steps_ChildStage1_04_1) };

static const RouteEntry s_Route_ChildStage1_04_FestivalOrStorm[] = {
    {  6,  0, MAP_HOME, &s_Moves_ChildStage1_04_0 },
    { 21,  0, MAP_HOME, &s_Moves_ChildStage1_04_1 },
};

extern const ScheduleVariant s_Schedule_ChildStage1[] = {
    { s_Route_ChildStage1_00_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_DRY, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_ChildStage1_00_Any) },
    { s_Route_ChildStage1_01_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_WET, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_ChildStage1_01_Any) },
    { s_Route_ChildStage1_02_Sunday,          SCHED_DAY_SUNDAY,            SCHED_WEATHER_DRY, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_ChildStage1_02_Sunday) },
    { s_Route_ChildStage1_03_Sunday,          SCHED_DAY_SUNDAY,            SCHED_WEATHER_WET, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_ChildStage1_03_Sunday) },
    { s_Route_ChildStage1_04_FestivalOrStorm, SCHED_DAY_FESTIVAL_OR_STORM, SCHED_WEATHER_ANY, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_ChildStage1_04_FestivalOrStorm) },
    { NULL },
};
