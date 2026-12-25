/*
 * Schedule of Ann (ENTITY_ANN, 0x24); see include/game/human_npc.h.
 */

#include "game/human_npc.h"

/* ---- Routine 0: Friday, dry, while the guests from Mineral Town are here ---- */

static const NpcMoveStep s_Steps_Ann_00_0[] = {
    {  168,   160, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Ann_00_0 = { s_Steps_Ann_00_0, ARRAY_COUNT(s_Steps_Ann_00_0) };

static const NpcMoveStep s_Steps_Ann_00_1[] = {
    {  192,   112, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Ann_00_1 = { s_Steps_Ann_00_1, ARRAY_COUNT(s_Steps_Ann_00_1) };

static const NpcMoveStep s_Steps_Ann_00_2[] = {
    { 1000,   472, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
    { 1120,   496, DIR_KEEP,  0,  -1 },
    { 1120,   280, DIR_KEEP,  0,  -1 },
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
static const NpcMoves s_Moves_Ann_00_2 = { s_Steps_Ann_00_2, ARRAY_COUNT(s_Steps_Ann_00_2) };

static const NpcMoveStep s_Steps_Ann_00_3[] = {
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
static const NpcMoves s_Moves_Ann_00_3 = { s_Steps_Ann_00_3, ARRAY_COUNT(s_Steps_Ann_00_3) };

static const NpcMoveStep s_Steps_Ann_00_4[] = {
    {  728,   336, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_Ann_00_4 = { s_Steps_Ann_00_4, ARRAY_COUNT(s_Steps_Ann_00_4) };

static const NpcMoveStep s_Steps_Ann_00_5[] = {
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
static const NpcMoves s_Moves_Ann_00_5 = { s_Steps_Ann_00_5, ARRAY_COUNT(s_Steps_Ann_00_5) };

static const NpcMoveStep s_Steps_Ann_00_6[] = {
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
static const NpcMoves s_Moves_Ann_00_6 = { s_Steps_Ann_00_6, ARRAY_COUNT(s_Steps_Ann_00_6) };

static const NpcMoveStep s_Steps_Ann_00_7[] = {
    {  168,   160, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Ann_00_7 = { s_Steps_Ann_00_7, ARRAY_COUNT(s_Steps_Ann_00_7) };

static const RouteEntry s_Route_Ann_00_Friday[] = {
    {  6,  0, MAP_INN_WOMEN_ROOM, &s_Moves_Ann_00_0 },
    {  8,  0, MAP_INN_KITCHEN,    &s_Moves_Ann_00_1 },
    { 13,  5, MAP_VILLAGE,        &s_Moves_Ann_00_2 },
    { -1, -1, MAP_FOREST,         &s_Moves_Ann_00_3 },
    { -1, -1, MAP_FOREST,         &s_Moves_Ann_00_4 },
    { 21,  0, MAP_FOREST,         &s_Moves_Ann_00_5 },
    { -1, -1, MAP_VILLAGE,        &s_Moves_Ann_00_6 },
    { -1, -1, MAP_INN_WOMEN_ROOM, &s_Moves_Ann_00_7 },
};

/* ---- Routine 1: Friday, rain or snow, while the guests from Mineral Town are here ---- */

static const NpcMoveStep s_Steps_Ann_01_0[] = {
    {  168,   160, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Ann_01_0 = { s_Steps_Ann_01_0, ARRAY_COUNT(s_Steps_Ann_01_0) };

static const NpcMoveStep s_Steps_Ann_01_1[] = {
    {  192,   112, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Ann_01_1 = { s_Steps_Ann_01_1, ARRAY_COUNT(s_Steps_Ann_01_1) };

static const NpcMoveStep s_Steps_Ann_01_2[] = {
    {  112,   192, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Ann_01_2 = { s_Steps_Ann_01_2, ARRAY_COUNT(s_Steps_Ann_01_2) };

static const NpcMoveStep s_Steps_Ann_01_3[] = {
    {  168,   160, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Ann_01_3 = { s_Steps_Ann_01_3, ARRAY_COUNT(s_Steps_Ann_01_3) };

static const RouteEntry s_Route_Ann_01_Friday[] = {
    {  6,  0, MAP_INN_WOMEN_ROOM, &s_Moves_Ann_01_0 },
    {  8,  0, MAP_INN_KITCHEN,    &s_Moves_Ann_01_1 },
    { 13,  0, MAP_INN,            &s_Moves_Ann_01_2 },
    { 21,  0, MAP_INN_WOMEN_ROOM, &s_Moves_Ann_01_3 },
};

/* ---- Routine 2: festival or storm, while the guests from Mineral Town are here ---- */

static const NpcMoveStep s_Steps_Ann_02_0[] = {
    {  168,   160, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Ann_02_0 = { s_Steps_Ann_02_0, ARRAY_COUNT(s_Steps_Ann_02_0) };

static const RouteEntry s_Route_Ann_02_FestivalOrStorm[] = {
    {  6,  0, MAP_INN_WOMEN_ROOM, &s_Moves_Ann_02_0 },
};

extern const ScheduleVariant s_Schedule_Ann[] = {
    { s_Route_Ann_00_Friday,          SCHED_DAY_FRIDAY,            SCHED_WEATHER_DRY, SCHED_NORMAL, SCHED_FLAG_MINERAL_TOWN, ARRAY_COUNT(s_Route_Ann_00_Friday) },
    { s_Route_Ann_01_Friday,          SCHED_DAY_FRIDAY,            SCHED_WEATHER_WET, SCHED_NORMAL, SCHED_FLAG_MINERAL_TOWN, ARRAY_COUNT(s_Route_Ann_01_Friday) },
    { s_Route_Ann_02_FestivalOrStorm, SCHED_DAY_FESTIVAL_OR_STORM, SCHED_WEATHER_ANY, SCHED_NORMAL, SCHED_FLAG_MINERAL_TOWN, ARRAY_COUNT(s_Route_Ann_02_FestivalOrStorm) },
    { NULL },
};
