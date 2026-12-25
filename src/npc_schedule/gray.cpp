/*
 * Schedule of Gray (ENTITY_GRAY, 0x2C); see include/game/human_npc.h.
 */

#include "game/human_npc.h"

/* ---- Routine 0: Thursday, dry, while the guests from Mineral Town are here ---- */

static const NpcMoveStep s_Steps_Gray_00_0[] = {
    {  160,   104, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Gray_00_0 = { s_Steps_Gray_00_0, ARRAY_COUNT(s_Steps_Gray_00_0) };

static const NpcMoveStep s_Steps_Gray_00_1[] = {
    { 1000,   472, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
    { 1120,   496, DIR_KEEP,  0,  -1 },
    { 1120,   280, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1544,   296, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Gray_00_1 = { s_Steps_Gray_00_1, ARRAY_COUNT(s_Steps_Gray_00_1) };

static const NpcMoveStep s_Steps_Gray_00_2[] = {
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
static const NpcMoves s_Moves_Gray_00_2 = { s_Steps_Gray_00_2, ARRAY_COUNT(s_Steps_Gray_00_2) };

static const NpcMoveStep s_Steps_Gray_00_3[] = {
    {  312,   656, DIR_KEEP,  0,  -1 },
    {  312,   544, DIR_KEEP,  0,  -1 },
    {  352,   544, DIR_KEEP,  0,  -1 },
    {  352,   512, DIR_KEEP,  0,  -1 },
    {  392,   512, DIR_KEEP,  0,  -1 },
    {  392,   400, DIR_KEEP,  0,  -1 },
    {  392,   376, DIR_KEEP,  0,  -1 },
    {  400,   376, DIR_KEEP,  0,  -1 },
    {  400,   232, DIR_KEEP,  0,  -1 },
    {  424,   232, DIR_KEEP,  0,  -1 },
    {  424,   216, DIR_KEEP,  0,  -1 },
    {  640,   216, DIR_KEEP,  0,  -1 },
    {  640,   128, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Gray_00_3 = { s_Steps_Gray_00_3, ARRAY_COUNT(s_Steps_Gray_00_3) };

static const NpcMoveStep s_Steps_Gray_00_4[] = {
    {   24,   160, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Gray_00_4 = { s_Steps_Gray_00_4, ARRAY_COUNT(s_Steps_Gray_00_4) };

static const NpcMoveStep s_Steps_Gray_00_5[] = {
    {  640,   128, DIR_KEEP,  0,  -1 },
    {  640,   216, DIR_KEEP,  0,  -1 },
    {  424,   216, DIR_KEEP,  0,  -1 },
    {  424,   232, DIR_KEEP,  0,  -1 },
    {  400,   232, DIR_KEEP,  0,  -1 },
    {  400,   376, DIR_KEEP,  0,  -1 },
    {  392,   376, DIR_KEEP,  0,  -1 },
    {  392,   400, DIR_KEEP,  0,  -1 },
    {  392,   512, DIR_KEEP,  0,  -1 },
    {  352,   512, DIR_KEEP,  0,  -1 },
    {  352,   544, DIR_KEEP,  0,  -1 },
    {  312,   544, DIR_KEEP,  0,  -1 },
    {  312,   656, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Gray_00_5 = { s_Steps_Gray_00_5, ARRAY_COUNT(s_Steps_Gray_00_5) };

static const NpcMoveStep s_Steps_Gray_00_6[] = {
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
static const NpcMoves s_Moves_Gray_00_6 = { s_Steps_Gray_00_6, ARRAY_COUNT(s_Steps_Gray_00_6) };

static const NpcMoveStep s_Steps_Gray_00_7[] = {
    { 1544,   296, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1120,   280, DIR_KEEP,  0,  -1 },
    { 1120,   496, DIR_KEEP,  0,  -1 },
    {  656,   496, DIR_KEEP,  0,  -1 },
    {  656,   440, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Gray_00_7 = { s_Steps_Gray_00_7, ARRAY_COUNT(s_Steps_Gray_00_7) };

static const NpcMoveStep s_Steps_Gray_00_8[] = {
    {   72,   128, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Gray_00_8 = { s_Steps_Gray_00_8, ARRAY_COUNT(s_Steps_Gray_00_8) };

static const NpcMoveStep s_Steps_Gray_00_9[] = {
    {  656,   440, DIR_KEEP,  0,  -1 },
    {  656,   496, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
    { 1000,   472, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Gray_00_9 = { s_Steps_Gray_00_9, ARRAY_COUNT(s_Steps_Gray_00_9) };

static const NpcMoveStep s_Steps_Gray_00_10[] = {
    {  160,   104, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Gray_00_10 = { s_Steps_Gray_00_10, ARRAY_COUNT(s_Steps_Gray_00_10) };

static const RouteEntry s_Route_Gray_00_Thursday[] = {
    {  6,  0, MAP_INN_MEN_ROOM,    &s_Moves_Gray_00_0 },
    {  8,  0, MAP_VILLAGE,         &s_Moves_Gray_00_1 },
    { -1, -1, MAP_VESTA_FARM,      &s_Moves_Gray_00_2 },
    { -1, -1, MAP_MOUNTAIN_PATH,   &s_Moves_Gray_00_3 },
    { -1, -1, MAP_EXCAVATION_SITE, &s_Moves_Gray_00_4 },
    { 17,  5, MAP_MOUNTAIN_PATH,   &s_Moves_Gray_00_5 },
    { -1, -1, MAP_VESTA_FARM,      &s_Moves_Gray_00_6 },
    { -1, -1, MAP_VILLAGE,         &s_Moves_Gray_00_7 },
    { -1, -1, MAP_BLUE_BAR,        &s_Moves_Gray_00_8 },
    { 22, 10, MAP_VILLAGE,         &s_Moves_Gray_00_9 },
    { -1, -1, MAP_INN_MEN_ROOM,    &s_Moves_Gray_00_10 },
};

/* ---- Routine 1: Thursday, rain or snow, while the guests from Mineral Town are here ---- */

static const NpcMoveStep s_Steps_Gray_01_0[] = {
    {  160,   104, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Gray_01_0 = { s_Steps_Gray_01_0, ARRAY_COUNT(s_Steps_Gray_01_0) };

static const NpcMoveStep s_Steps_Gray_01_1[] = {
    { 1000,   472, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
    { 1120,   496, DIR_KEEP,  0,  -1 },
    { 1120,   280, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1544,   296, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Gray_01_1 = { s_Steps_Gray_01_1, ARRAY_COUNT(s_Steps_Gray_01_1) };

static const NpcMoveStep s_Steps_Gray_01_2[] = {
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
static const NpcMoves s_Moves_Gray_01_2 = { s_Steps_Gray_01_2, ARRAY_COUNT(s_Steps_Gray_01_2) };

static const NpcMoveStep s_Steps_Gray_01_3[] = {
    {  312,   656, DIR_KEEP,  0,  -1 },
    {  312,   544, DIR_KEEP,  0,  -1 },
    {  352,   544, DIR_KEEP,  0,  -1 },
    {  352,   512, DIR_KEEP,  0,  -1 },
    {  392,   512, DIR_KEEP,  0,  -1 },
    {  392,   400, DIR_KEEP,  0,  -1 },
    {  392,   376, DIR_KEEP,  0,  -1 },
    {  400,   376, DIR_KEEP,  0,  -1 },
    {  400,   232, DIR_KEEP,  0,  -1 },
    {  424,   232, DIR_KEEP,  0,  -1 },
    {  424,   216, DIR_KEEP,  0,  -1 },
    {  640,   216, DIR_KEEP,  0,  -1 },
    {  640,   128, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Gray_01_3 = { s_Steps_Gray_01_3, ARRAY_COUNT(s_Steps_Gray_01_3) };

static const NpcMoveStep s_Steps_Gray_01_4[] = {
    {   24,   160, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Gray_01_4 = { s_Steps_Gray_01_4, ARRAY_COUNT(s_Steps_Gray_01_4) };

static const NpcMoveStep s_Steps_Gray_01_5[] = {
    {  640,   128, DIR_KEEP,  0,  -1 },
    {  640,   216, DIR_KEEP,  0,  -1 },
    {  424,   216, DIR_KEEP,  0,  -1 },
    {  424,   232, DIR_KEEP,  0,  -1 },
    {  400,   232, DIR_KEEP,  0,  -1 },
    {  400,   376, DIR_KEEP,  0,  -1 },
    {  392,   376, DIR_KEEP,  0,  -1 },
    {  392,   400, DIR_KEEP,  0,  -1 },
    {  392,   512, DIR_KEEP,  0,  -1 },
    {  352,   512, DIR_KEEP,  0,  -1 },
    {  352,   544, DIR_KEEP,  0,  -1 },
    {  312,   544, DIR_KEEP,  0,  -1 },
    {  312,   656, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Gray_01_5 = { s_Steps_Gray_01_5, ARRAY_COUNT(s_Steps_Gray_01_5) };

static const NpcMoveStep s_Steps_Gray_01_6[] = {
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
static const NpcMoves s_Moves_Gray_01_6 = { s_Steps_Gray_01_6, ARRAY_COUNT(s_Steps_Gray_01_6) };

static const NpcMoveStep s_Steps_Gray_01_7[] = {
    { 1544,   296, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1120,   280, DIR_KEEP,  0,  -1 },
    { 1120,   496, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
    { 1000,   472, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Gray_01_7 = { s_Steps_Gray_01_7, ARRAY_COUNT(s_Steps_Gray_01_7) };

static const NpcMoveStep s_Steps_Gray_01_8[] = {
    {  112,   192, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Gray_01_8 = { s_Steps_Gray_01_8, ARRAY_COUNT(s_Steps_Gray_01_8) };

static const NpcMoveStep s_Steps_Gray_01_9[] = {
    {  160,   104, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Gray_01_9 = { s_Steps_Gray_01_9, ARRAY_COUNT(s_Steps_Gray_01_9) };

static const RouteEntry s_Route_Gray_01_Thursday[] = {
    {  6,  0, MAP_INN_MEN_ROOM,    &s_Moves_Gray_01_0 },
    {  8,  0, MAP_VILLAGE,         &s_Moves_Gray_01_1 },
    { -1, -1, MAP_VESTA_FARM,      &s_Moves_Gray_01_2 },
    { -1, -1, MAP_MOUNTAIN_PATH,   &s_Moves_Gray_01_3 },
    { -1, -1, MAP_EXCAVATION_SITE, &s_Moves_Gray_01_4 },
    { 17,  5, MAP_MOUNTAIN_PATH,   &s_Moves_Gray_01_5 },
    { -1, -1, MAP_VESTA_FARM,      &s_Moves_Gray_01_6 },
    { -1, -1, MAP_VILLAGE,         &s_Moves_Gray_01_7 },
    { -1, -1, MAP_INN,             &s_Moves_Gray_01_8 },
    { 22,  0, MAP_INN_MEN_ROOM,    &s_Moves_Gray_01_9 },
};

/* ---- Routine 2: festival or storm, while the guests from Mineral Town are here ---- */

static const NpcMoveStep s_Steps_Gray_02_0[] = {
    {  160,   104, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Gray_02_0 = { s_Steps_Gray_02_0, ARRAY_COUNT(s_Steps_Gray_02_0) };

static const RouteEntry s_Route_Gray_02_FestivalOrStorm[] = {
    {  6,  0, MAP_INN_MEN_ROOM, &s_Moves_Gray_02_0 },
};

extern const ScheduleVariant s_Schedule_Gray[] = {
    { s_Route_Gray_00_Thursday,        SCHED_DAY_THURSDAY,          SCHED_WEATHER_DRY, SCHED_NORMAL, SCHED_FLAG_MINERAL_TOWN, ARRAY_COUNT(s_Route_Gray_00_Thursday) },
    { s_Route_Gray_01_Thursday,        SCHED_DAY_THURSDAY,          SCHED_WEATHER_WET, SCHED_NORMAL, SCHED_FLAG_MINERAL_TOWN, ARRAY_COUNT(s_Route_Gray_01_Thursday) },
    { s_Route_Gray_02_FestivalOrStorm, SCHED_DAY_FESTIVAL_OR_STORM, SCHED_WEATHER_ANY, SCHED_NORMAL, SCHED_FLAG_MINERAL_TOWN, ARRAY_COUNT(s_Route_Gray_02_FestivalOrStorm) },
    { NULL },
};
