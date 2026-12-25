/*
 * Schedule of Dr. Trent (ENTITY_DR_TRENT, 0x2B); see include/game/human_npc.h.
 */

#include "game/human_npc.h"

/* ---- Routine 0: Wednesday, dry, while the guests from Mineral Town are here ---- */

static const NpcMoveStep s_Steps_DrTrent_00_0[] = {
    {   80,   176, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_DrTrent_00_0 = { s_Steps_DrTrent_00_0, ARRAY_COUNT(s_Steps_DrTrent_00_0) };

static const NpcMoveStep s_Steps_DrTrent_00_1[] = {
    { 1000,   472, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
    { 1120,   496, DIR_KEEP,  0,  -1 },
    { 1120,   280, DIR_KEEP,  0,  -1 },
    {  904,   280, DIR_KEEP,  0,  -1 },
    {  904,   264, DIR_KEEP,  0,  -1 },
    {  832,   264, DIR_KEEP,  0,  -1 },
    {  832,   192, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_DrTrent_00_1 = { s_Steps_DrTrent_00_1, ARRAY_COUNT(s_Steps_DrTrent_00_1) };

static const NpcMoveStep s_Steps_DrTrent_00_2[] = {
    {  128,    96, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_DrTrent_00_2 = { s_Steps_DrTrent_00_2, ARRAY_COUNT(s_Steps_DrTrent_00_2) };

static const NpcMoveStep s_Steps_DrTrent_00_3[] = {
    {  832,   192, DIR_KEEP,  0,  -1 },
    {  832,   264, DIR_KEEP,  0,  -1 },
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
static const NpcMoves s_Moves_DrTrent_00_3 = { s_Steps_DrTrent_00_3, ARRAY_COUNT(s_Steps_DrTrent_00_3) };

static const NpcMoveStep s_Steps_DrTrent_00_4[] = {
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
    {  232,   384, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_DrTrent_00_4 = { s_Steps_DrTrent_00_4, ARRAY_COUNT(s_Steps_DrTrent_00_4) };

static const NpcMoveStep s_Steps_DrTrent_00_5[] = {
    {  232,   384, DIR_LEFT,  0,   5 },
    {  264,   384, DIR_RIGHT, 0,   5 },
};
static const NpcMoves s_Moves_DrTrent_00_5 = { s_Steps_DrTrent_00_5, ARRAY_COUNT(s_Steps_DrTrent_00_5) };

static const NpcMoveStep s_Steps_DrTrent_00_6[] = {
    {  232,   384, DIR_KEEP,  0,  -1 },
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
static const NpcMoves s_Moves_DrTrent_00_6 = { s_Steps_DrTrent_00_6, ARRAY_COUNT(s_Steps_DrTrent_00_6) };

static const NpcMoveStep s_Steps_DrTrent_00_7[] = {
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
static const NpcMoves s_Moves_DrTrent_00_7 = { s_Steps_DrTrent_00_7, ARRAY_COUNT(s_Steps_DrTrent_00_7) };

static const NpcMoveStep s_Steps_DrTrent_00_8[] = {
    {   80,   176, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_DrTrent_00_8 = { s_Steps_DrTrent_00_8, ARRAY_COUNT(s_Steps_DrTrent_00_8) };

static const RouteEntry s_Route_DrTrent_00_Wednesday[] = {
    {  6,  0, MAP_INN_MEN_ROOM,   &s_Moves_DrTrent_00_0 },
    {  8,  0, MAP_VILLAGE,        &s_Moves_DrTrent_00_1 },
    { -1, -1, MAP_DR_HARDY_HOUSE, &s_Moves_DrTrent_00_2 },
    { 13,  5, MAP_VILLAGE,        &s_Moves_DrTrent_00_3 },
    { -1, -1, MAP_FOREST,         &s_Moves_DrTrent_00_4 },
    { -1, -1, MAP_FOREST,         &s_Moves_DrTrent_00_5 },
    { 20,  0, MAP_FOREST,         &s_Moves_DrTrent_00_6 },
    { -1, -1, MAP_VILLAGE,        &s_Moves_DrTrent_00_7 },
    { -1, -1, MAP_INN_MEN_ROOM,   &s_Moves_DrTrent_00_8 },
};

/* ---- Routine 1: Wednesday, rain or snow, while the guests from Mineral Town are here ---- */

static const NpcMoveStep s_Steps_DrTrent_01_0[] = {
    {   80,   176, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_DrTrent_01_0 = { s_Steps_DrTrent_01_0, ARRAY_COUNT(s_Steps_DrTrent_01_0) };

static const NpcMoveStep s_Steps_DrTrent_01_1[] = {
    { 1000,   472, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
    { 1120,   496, DIR_KEEP,  0,  -1 },
    { 1120,   280, DIR_KEEP,  0,  -1 },
    {  904,   280, DIR_KEEP,  0,  -1 },
    {  904,   264, DIR_KEEP,  0,  -1 },
    {  832,   264, DIR_KEEP,  0,  -1 },
    {  832,   192, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_DrTrent_01_1 = { s_Steps_DrTrent_01_1, ARRAY_COUNT(s_Steps_DrTrent_01_1) };

static const NpcMoveStep s_Steps_DrTrent_01_2[] = {
    {  128,    96, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_DrTrent_01_2 = { s_Steps_DrTrent_01_2, ARRAY_COUNT(s_Steps_DrTrent_01_2) };

static const NpcMoveStep s_Steps_DrTrent_01_3[] = {
    {  832,   192, DIR_KEEP,  0,  -1 },
    {  832,   264, DIR_KEEP,  0,  -1 },
    {  904,   264, DIR_KEEP,  0,  -1 },
    {  904,   280, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1544,   296, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_DrTrent_01_3 = { s_Steps_DrTrent_01_3, ARRAY_COUNT(s_Steps_DrTrent_01_3) };

static const NpcMoveStep s_Steps_DrTrent_01_4[] = {
    {  -16,   296, DIR_KEEP,  0,  -1 },
    {  112,   296, DIR_KEEP,  0,  -1 },
    {  112,   264, DIR_KEEP,  0,  -1 },
    {  608,   264, DIR_KEEP,  0,  -1 },
    {  608,   280, DIR_KEEP,  0,  -1 },
    {  832,   280, DIR_KEEP,  0,  -1 },
    {  832,   152, DIR_KEEP,  0,  -1 },
    {  824,   152, DIR_KEEP,  0,  -1 },
    {  824,     0, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_DrTrent_01_4 = { s_Steps_DrTrent_01_4, ARRAY_COUNT(s_Steps_DrTrent_01_4) };

static const NpcMoveStep s_Steps_DrTrent_01_5[] = {
    {  312,   656, DIR_KEEP,  0,  -1 },
    {  312,   544, DIR_KEEP,  0,  -1 },
    {  352,   544, DIR_KEEP,  0,  -1 },
    {  352,   512, DIR_KEEP,  0,  -1 },
    {  392,   512, DIR_KEEP,  0,  -1 },
    {  392,   400, DIR_KEEP,  0,  -1 },
    {  392,   376, DIR_KEEP,  0,  -1 },
    {  432,   376, DIR_KEEP,  0,  -1 },
    {  432,   488, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_DrTrent_01_5 = { s_Steps_DrTrent_01_5, ARRAY_COUNT(s_Steps_DrTrent_01_5) };

static const NpcMoveStep s_Steps_DrTrent_01_6[] = {
    {  432,   488, DIR_UP,    0,  10 },
    {  432,   376, DIR_DOWN,  0,  10 },
};
static const NpcMoves s_Moves_DrTrent_01_6 = { s_Steps_DrTrent_01_6, ARRAY_COUNT(s_Steps_DrTrent_01_6) };

static const NpcMoveStep s_Steps_DrTrent_01_7[] = {
    {  432,   488, DIR_KEEP,  0,  -1 },
    {  432,   376, DIR_KEEP,  0,  -1 },
    {  392,   376, DIR_KEEP,  0,  -1 },
    {  392,   400, DIR_KEEP,  0,  -1 },
    {  392,   512, DIR_KEEP,  0,  -1 },
    {  352,   512, DIR_KEEP,  0,  -1 },
    {  352,   544, DIR_KEEP,  0,  -1 },
    {  312,   544, DIR_KEEP,  0,  -1 },
    {  312,   656, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_DrTrent_01_7 = { s_Steps_DrTrent_01_7, ARRAY_COUNT(s_Steps_DrTrent_01_7) };

static const NpcMoveStep s_Steps_DrTrent_01_8[] = {
    {  824,     0, DIR_KEEP,  0,  -1 },
    {  824,   152, DIR_KEEP,  0,  -1 },
    {  832,   152, DIR_KEEP,  0,  -1 },
    {  832,   280, DIR_KEEP,  0,  -1 },
    {  608,   280, DIR_KEEP,  0,  -1 },
    {  608,   264, DIR_KEEP,  0,  -1 },
    {  112,   264, DIR_KEEP,  0,  -1 },
    {  112,   296, DIR_KEEP,  0,  -1 },
    {  -16,   296, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_DrTrent_01_8 = { s_Steps_DrTrent_01_8, ARRAY_COUNT(s_Steps_DrTrent_01_8) };

static const NpcMoveStep s_Steps_DrTrent_01_9[] = {
    { 1544,   296, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1120,   280, DIR_KEEP,  0,  -1 },
    { 1120,   496, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
    { 1000,   472, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_DrTrent_01_9 = { s_Steps_DrTrent_01_9, ARRAY_COUNT(s_Steps_DrTrent_01_9) };

static const NpcMoveStep s_Steps_DrTrent_01_10[] = {
    {   80,   176, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_DrTrent_01_10 = { s_Steps_DrTrent_01_10, ARRAY_COUNT(s_Steps_DrTrent_01_10) };

static const RouteEntry s_Route_DrTrent_01_Wednesday[] = {
    {  6,  0, MAP_INN_MEN_ROOM,   &s_Moves_DrTrent_01_0 },
    {  8,  0, MAP_VILLAGE,        &s_Moves_DrTrent_01_1 },
    { -1, -1, MAP_DR_HARDY_HOUSE, &s_Moves_DrTrent_01_2 },
    { 13,  5, MAP_VILLAGE,        &s_Moves_DrTrent_01_3 },
    { -1, -1, MAP_VESTA_FARM,     &s_Moves_DrTrent_01_4 },
    { -1, -1, MAP_MOUNTAIN_PATH,  &s_Moves_DrTrent_01_5 },
    { -1, -1, MAP_MOUNTAIN_PATH,  &s_Moves_DrTrent_01_6 },
    { 20,  0, MAP_MOUNTAIN_PATH,  &s_Moves_DrTrent_01_7 },
    { -1, -1, MAP_VESTA_FARM,     &s_Moves_DrTrent_01_8 },
    { -1, -1, MAP_VILLAGE,        &s_Moves_DrTrent_01_9 },
    { -1, -1, MAP_INN_MEN_ROOM,   &s_Moves_DrTrent_01_10 },
};

/* ---- Routine 2: festival or storm, while the guests from Mineral Town are here ---- */

static const NpcMoveStep s_Steps_DrTrent_02_0[] = {
    {   80,   176, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_DrTrent_02_0 = { s_Steps_DrTrent_02_0, ARRAY_COUNT(s_Steps_DrTrent_02_0) };

static const RouteEntry s_Route_DrTrent_02_FestivalOrStorm[] = {
    {  6,  0, MAP_INN_MEN_ROOM, &s_Moves_DrTrent_02_0 },
};

extern const ScheduleVariant s_Schedule_DrTrent[] = {
    { s_Route_DrTrent_00_Wednesday,       SCHED_DAY_WEDNESDAY,         SCHED_WEATHER_DRY, SCHED_NORMAL, SCHED_FLAG_MINERAL_TOWN, ARRAY_COUNT(s_Route_DrTrent_00_Wednesday) },
    { s_Route_DrTrent_01_Wednesday,       SCHED_DAY_WEDNESDAY,         SCHED_WEATHER_WET, SCHED_NORMAL, SCHED_FLAG_MINERAL_TOWN, ARRAY_COUNT(s_Route_DrTrent_01_Wednesday) },
    { s_Route_DrTrent_02_FestivalOrStorm, SCHED_DAY_FESTIVAL_OR_STORM, SCHED_WEATHER_ANY, SCHED_NORMAL, SCHED_FLAG_MINERAL_TOWN, ARRAY_COUNT(s_Route_DrTrent_02_FestivalOrStorm) },
    { NULL },
};
