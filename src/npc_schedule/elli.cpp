/*
 * Schedule of Elli (ENTITY_ELLI, 0x26); see include/game/human_npc.h.
 */

#include "game/human_npc.h"

/* ---- Routine 0: Wednesday, dry, while the guests from Mineral Town are here ---- */

static const NpcMoveStep s_Steps_Elli_00_0[] = {
    {   88,   112, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_Elli_00_0 = { s_Steps_Elli_00_0, ARRAY_COUNT(s_Steps_Elli_00_0) };

static const NpcMoveStep s_Steps_Elli_00_1[] = {
    { 1000,   472, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
    { 1120,   496, DIR_KEEP,  0,  -1 },
    { 1120,   280, DIR_KEEP,  0,  -1 },
    {  904,   280, DIR_KEEP,  0,  -1 },
    {  904,   264, DIR_KEEP,  0,  -1 },
    {  832,   264, DIR_KEEP,  0,  -1 },
    {  832,   192, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Elli_00_1 = { s_Steps_Elli_00_1, ARRAY_COUNT(s_Steps_Elli_00_1) };

static const NpcMoveStep s_Steps_Elli_00_2[] = {
    {  184,   144, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Elli_00_2 = { s_Steps_Elli_00_2, ARRAY_COUNT(s_Steps_Elli_00_2) };

static const NpcMoveStep s_Steps_Elli_00_3[] = {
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
static const NpcMoves s_Moves_Elli_00_3 = { s_Steps_Elli_00_3, ARRAY_COUNT(s_Steps_Elli_00_3) };

static const NpcMoveStep s_Steps_Elli_00_4[] = {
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
static const NpcMoves s_Moves_Elli_00_4 = { s_Steps_Elli_00_4, ARRAY_COUNT(s_Steps_Elli_00_4) };

static const NpcMoveStep s_Steps_Elli_00_5[] = {
    {  728,   336, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_Elli_00_5 = { s_Steps_Elli_00_5, ARRAY_COUNT(s_Steps_Elli_00_5) };

static const NpcMoveStep s_Steps_Elli_00_6[] = {
    {  728,   336, DIR_KEEP,  0,  -1 },
    {  688,   336, DIR_KEEP,  0,  -1 },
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
static const NpcMoves s_Moves_Elli_00_6 = { s_Steps_Elli_00_6, ARRAY_COUNT(s_Steps_Elli_00_6) };

static const NpcMoveStep s_Steps_Elli_00_7[] = {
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
static const NpcMoves s_Moves_Elli_00_7 = { s_Steps_Elli_00_7, ARRAY_COUNT(s_Steps_Elli_00_7) };

static const NpcMoveStep s_Steps_Elli_00_8[] = {
    {   88,   112, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_Elli_00_8 = { s_Steps_Elli_00_8, ARRAY_COUNT(s_Steps_Elli_00_8) };

static const RouteEntry s_Route_Elli_00_Wednesday[] = {
    {  6,  0, MAP_INN_WOMEN_ROOM, &s_Moves_Elli_00_0 },
    {  8,  5, MAP_VILLAGE,        &s_Moves_Elli_00_1 },
    { -1, -1, MAP_DR_HARDY_HOUSE, &s_Moves_Elli_00_2 },
    { 13,  0, MAP_VILLAGE,        &s_Moves_Elli_00_3 },
    { -1, -1, MAP_FOREST,         &s_Moves_Elli_00_4 },
    { -1, -1, MAP_FOREST,         &s_Moves_Elli_00_5 },
    { 20,  0, MAP_FOREST,         &s_Moves_Elli_00_6 },
    { -1, -1, MAP_VILLAGE,        &s_Moves_Elli_00_7 },
    { -1, -1, MAP_INN_WOMEN_ROOM, &s_Moves_Elli_00_8 },
};

/* ---- Routine 1: Wednesday, rain or snow, while the guests from Mineral Town are here ---- */

static const NpcMoveStep s_Steps_Elli_01_0[] = {
    {   88,   112, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_Elli_01_0 = { s_Steps_Elli_01_0, ARRAY_COUNT(s_Steps_Elli_01_0) };

static const NpcMoveStep s_Steps_Elli_01_1[] = {
    { 1000,   472, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
    { 1120,   496, DIR_KEEP,  0,  -1 },
    { 1120,   280, DIR_KEEP,  0,  -1 },
    {  904,   280, DIR_KEEP,  0,  -1 },
    {  904,   264, DIR_KEEP,  0,  -1 },
    {  832,   264, DIR_KEEP,  0,  -1 },
    {  832,   192, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Elli_01_1 = { s_Steps_Elli_01_1, ARRAY_COUNT(s_Steps_Elli_01_1) };

static const NpcMoveStep s_Steps_Elli_01_2[] = {
    {  184,   144, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Elli_01_2 = { s_Steps_Elli_01_2, ARRAY_COUNT(s_Steps_Elli_01_2) };

static const NpcMoveStep s_Steps_Elli_01_3[] = {
    {  832,   192, DIR_KEEP,  0,  -1 },
    {  832,   264, DIR_KEEP,  0,  -1 },
    {  720,   264, DIR_KEEP,  0,  -1 },
    {  720,   288, DIR_KEEP,  0,  -1 },
    {  488,   288, DIR_KEEP,  0,  -1 },
    {  488,   256, DIR_KEEP,  0,  -1 },
    {  256,   256, DIR_KEEP,  0,  -1 },
    {  256,     0, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Elli_01_3 = { s_Steps_Elli_01_3, ARRAY_COUNT(s_Steps_Elli_01_3) };

static const NpcMoveStep s_Steps_Elli_01_4[] = {
    {  256,   656, DIR_KEEP,  0,  -1 },
    {  256,   304, DIR_KEEP,  0,  -1 },
    {  300,   304, DIR_KEEP,  0,  -1 },
    {  300,   208, DIR_KEEP,  0,  -1 },
    {  256,   208, DIR_KEEP,  0,  -1 },
    {  256,   192, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Elli_01_4 = { s_Steps_Elli_01_4, ARRAY_COUNT(s_Steps_Elli_01_4) };

static const NpcMoveStep s_Steps_Elli_01_5[] = {
    {  288,   264, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_Elli_01_5 = { s_Steps_Elli_01_5, ARRAY_COUNT(s_Steps_Elli_01_5) };

static const NpcMoveStep s_Steps_Elli_01_6[] = {
    {  256,   192, DIR_KEEP,  0,  -1 },
    {  256,   208, DIR_KEEP,  0,  -1 },
    {  300,   208, DIR_KEEP,  0,  -1 },
    {  300,   304, DIR_KEEP,  0,  -1 },
    {  256,   304, DIR_KEEP,  0,  -1 },
    {  256,   656, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Elli_01_6 = { s_Steps_Elli_01_6, ARRAY_COUNT(s_Steps_Elli_01_6) };

static const NpcMoveStep s_Steps_Elli_01_7[] = {
    {  256,     0, DIR_KEEP,  0,  -1 },
    {  256,   256, DIR_KEEP,  0,  -1 },
    {  488,   256, DIR_KEEP,  0,  -1 },
    {  488,   288, DIR_KEEP,  0,  -1 },
    {  720,   288, DIR_KEEP,  0,  -1 },
    {  720,   264, DIR_KEEP,  0,  -1 },
    {  804,   264, DIR_KEEP,  0,  -1 },
    {  804,   432, DIR_KEEP,  0,  -1 },
    {  752,   432, DIR_KEEP,  0,  -1 },
    {  752,   496, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
    { 1000,   472, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Elli_01_7 = { s_Steps_Elli_01_7, ARRAY_COUNT(s_Steps_Elli_01_7) };

static const NpcMoveStep s_Steps_Elli_01_8[] = {
    {   88,   112, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_Elli_01_8 = { s_Steps_Elli_01_8, ARRAY_COUNT(s_Steps_Elli_01_8) };

static const RouteEntry s_Route_Elli_01_Wednesday[] = {
    {  6,  0, MAP_INN_WOMEN_ROOM, &s_Moves_Elli_01_0 },
    {  8,  5, MAP_VILLAGE,        &s_Moves_Elli_01_1 },
    { -1, -1, MAP_DR_HARDY_HOUSE, &s_Moves_Elli_01_2 },
    { 13,  0, MAP_VILLAGE,        &s_Moves_Elli_01_3 },
    { -1, -1, MAP_VILLA_FRONT,    &s_Moves_Elli_01_4 },
    { -1, -1, MAP_VILLA_HALL,     &s_Moves_Elli_01_5 },
    { 20,  0, MAP_VILLA_FRONT,    &s_Moves_Elli_01_6 },
    { -1, -1, MAP_VILLAGE,        &s_Moves_Elli_01_7 },
    { -1, -1, MAP_INN_WOMEN_ROOM, &s_Moves_Elli_01_8 },
};

/* ---- Routine 2: festival or storm, while the guests from Mineral Town are here ---- */

static const NpcMoveStep s_Steps_Elli_02_0[] = {
    {   88,   112, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_Elli_02_0 = { s_Steps_Elli_02_0, ARRAY_COUNT(s_Steps_Elli_02_0) };

static const RouteEntry s_Route_Elli_02_FestivalOrStorm[] = {
    {  6,  0, MAP_INN_WOMEN_ROOM, &s_Moves_Elli_02_0 },
};

extern const ScheduleVariant s_Schedule_Elli[] = {
    { s_Route_Elli_00_Wednesday,       SCHED_DAY_WEDNESDAY,         SCHED_WEATHER_DRY, SCHED_NORMAL, SCHED_FLAG_MINERAL_TOWN, ARRAY_COUNT(s_Route_Elli_00_Wednesday) },
    { s_Route_Elli_01_Wednesday,       SCHED_DAY_WEDNESDAY,         SCHED_WEATHER_WET, SCHED_NORMAL, SCHED_FLAG_MINERAL_TOWN, ARRAY_COUNT(s_Route_Elli_01_Wednesday) },
    { s_Route_Elli_02_FestivalOrStorm, SCHED_DAY_FESTIVAL_OR_STORM, SCHED_WEATHER_ANY, SCHED_NORMAL, SCHED_FLAG_MINERAL_TOWN, ARRAY_COUNT(s_Route_Elli_02_FestivalOrStorm) },
    { NULL },
};
