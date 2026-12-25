/*
 * Schedule of Popuri (ENTITY_POPURI, 0x23); see include/game/human_npc.h.
 */

#include "game/human_npc.h"

/* ---- Routine 0: Sunday, dry, while the guests from Mineral Town are here ---- */

static const NpcMoveStep s_Steps_Popuri_00_0[] = {
    {   88,   160, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_Popuri_00_0 = { s_Steps_Popuri_00_0, ARRAY_COUNT(s_Steps_Popuri_00_0) };

static const NpcMoveStep s_Steps_Popuri_00_1[] = {
    { 1000,   472, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
    { 1120,   496, DIR_KEEP,  0,  -1 },
    { 1120,   280, DIR_KEEP,  0,  -1 },
    { 1128,   280, DIR_KEEP,  0,  -1 },
    { 1128,     0, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Popuri_00_1 = { s_Steps_Popuri_00_1, ARRAY_COUNT(s_Steps_Popuri_00_1) };

static const NpcMoveStep s_Steps_Popuri_00_2[] = {
    {  616,   656, DIR_KEEP,  0,  -1 },
    {  616,   552, DIR_KEEP,  0,  -1 },
    {  680,   552, DIR_KEEP,  0,  -1 },
    {  680,   528, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Popuri_00_2 = { s_Steps_Popuri_00_2, ARRAY_COUNT(s_Steps_Popuri_00_2) };

static const NpcMoveStep s_Steps_Popuri_00_3[] = {
    {  176,   136, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Popuri_00_3 = { s_Steps_Popuri_00_3, ARRAY_COUNT(s_Steps_Popuri_00_3) };

static const NpcMoveStep s_Steps_Popuri_00_4[] = {
    {  680,   528, DIR_KEEP,  0,  -1 },
    {  680,   552, DIR_KEEP,  0,  -1 },
    {  616,   552, DIR_KEEP,  0,  -1 },
    {  616,   656, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Popuri_00_4 = { s_Steps_Popuri_00_4, ARRAY_COUNT(s_Steps_Popuri_00_4) };

static const NpcMoveStep s_Steps_Popuri_00_5[] = {
    { 1128,     0, DIR_KEEP,  0,  -1 },
    { 1128,   280, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1544,   296, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Popuri_00_5 = { s_Steps_Popuri_00_5, ARRAY_COUNT(s_Steps_Popuri_00_5) };

static const NpcMoveStep s_Steps_Popuri_00_6[] = {
    {  -16,   296, DIR_KEEP,  0,  -1 },
    {  112,   296, DIR_KEEP,  0,  -1 },
    {  112,   264, DIR_KEEP,  0,  -1 },
    {  552,   264, DIR_KEEP,  0,  -1 },
    {  552,   104, DIR_KEEP,  0,  -1 },
    {  440,   104, DIR_KEEP,  0,  -1 },
    {  440,   160, DIR_KEEP,  0,  -1 },
    {  368,   160, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Popuri_00_6 = { s_Steps_Popuri_00_6, ARRAY_COUNT(s_Steps_Popuri_00_6) };

static const NpcMoveStep s_Steps_Popuri_00_7[] = {
    {  368,   160, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Popuri_00_7 = { s_Steps_Popuri_00_7, ARRAY_COUNT(s_Steps_Popuri_00_7) };

static const NpcMoveStep s_Steps_Popuri_00_8[] = {
    {  368,   160, DIR_KEEP,  0,  -1 },
    {  440,   160, DIR_KEEP,  0,  -1 },
    {  440,   104, DIR_KEEP,  0,  -1 },
    {  552,   104, DIR_KEEP,  0,  -1 },
    {  552,   264, DIR_KEEP,  0,  -1 },
    {  112,   264, DIR_KEEP,  0,  -1 },
    {  112,   296, DIR_KEEP,  0,  -1 },
    {  -16,   296, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Popuri_00_8 = { s_Steps_Popuri_00_8, ARRAY_COUNT(s_Steps_Popuri_00_8) };

static const NpcMoveStep s_Steps_Popuri_00_9[] = {
    { 1544,   296, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1120,   280, DIR_KEEP,  0,  -1 },
    { 1120,   496, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
    { 1000,   472, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Popuri_00_9 = { s_Steps_Popuri_00_9, ARRAY_COUNT(s_Steps_Popuri_00_9) };

static const NpcMoveStep s_Steps_Popuri_00_10[] = {
    {   88,   160, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_Popuri_00_10 = { s_Steps_Popuri_00_10, ARRAY_COUNT(s_Steps_Popuri_00_10) };

static const RouteEntry s_Route_Popuri_00_Sunday[] = {
    {  6,  0, MAP_INN_WOMEN_ROOM, &s_Moves_Popuri_00_0 },
    {  8,  0, MAP_VILLAGE,        &s_Moves_Popuri_00_1 },
    { -1, -1, MAP_FARM,           &s_Moves_Popuri_00_2 },
    { -1, -1, MAP_TAKAKURA_HOUSE, &s_Moves_Popuri_00_3 },
    { 16,  0, MAP_FARM,           &s_Moves_Popuri_00_4 },
    { -1, -1, MAP_VILLAGE,        &s_Moves_Popuri_00_5 },
    { -1, -1, MAP_VESTA_FARM,     &s_Moves_Popuri_00_6 },
    { -1, -1, MAP_VESTA_FARM,     &s_Moves_Popuri_00_7 },
    { 21,  0, MAP_VESTA_FARM,     &s_Moves_Popuri_00_8 },
    { -1, -1, MAP_VILLAGE,        &s_Moves_Popuri_00_9 },
    { -1, -1, MAP_INN_WOMEN_ROOM, &s_Moves_Popuri_00_10 },
};

/* ---- Routine 1: Sunday, rain or snow, while the guests from Mineral Town are here ---- */

static const NpcMoveStep s_Steps_Popuri_01_0[] = {
    {   88,   160, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_Popuri_01_0 = { s_Steps_Popuri_01_0, ARRAY_COUNT(s_Steps_Popuri_01_0) };

static const NpcMoveStep s_Steps_Popuri_01_1[] = {
    { 1000,   472, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
    { 1120,   496, DIR_KEEP,  0,  -1 },
    { 1120,   280, DIR_KEEP,  0,  -1 },
    { 1128,   280, DIR_KEEP,  0,  -1 },
    { 1128,     0, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Popuri_01_1 = { s_Steps_Popuri_01_1, ARRAY_COUNT(s_Steps_Popuri_01_1) };

static const NpcMoveStep s_Steps_Popuri_01_2[] = {
    {  616,   656, DIR_KEEP,  0,  -1 },
    {  616,   552, DIR_KEEP,  0,  -1 },
    {  680,   552, DIR_KEEP,  0,  -1 },
    {  680,   528, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Popuri_01_2 = { s_Steps_Popuri_01_2, ARRAY_COUNT(s_Steps_Popuri_01_2) };

static const NpcMoveStep s_Steps_Popuri_01_3[] = {
    {  176,   136, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Popuri_01_3 = { s_Steps_Popuri_01_3, ARRAY_COUNT(s_Steps_Popuri_01_3) };

static const NpcMoveStep s_Steps_Popuri_01_4[] = {
    {  680,   528, DIR_KEEP,  0,  -1 },
    {  680,   552, DIR_KEEP,  0,  -1 },
    {  616,   552, DIR_KEEP,  0,  -1 },
    {  616,   656, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Popuri_01_4 = { s_Steps_Popuri_01_4, ARRAY_COUNT(s_Steps_Popuri_01_4) };

static const NpcMoveStep s_Steps_Popuri_01_5[] = {
    { 1128,     0, DIR_KEEP,  0,  -1 },
    { 1120,   280, DIR_KEEP,  0,  -1 },
    { 1128,   280, DIR_KEEP,  0,  -1 },
    { 1120,   496, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
    { 1000,   472, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Popuri_01_5 = { s_Steps_Popuri_01_5, ARRAY_COUNT(s_Steps_Popuri_01_5) };

static const NpcMoveStep s_Steps_Popuri_01_6[] = {
    {  296,    96, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Popuri_01_6 = { s_Steps_Popuri_01_6, ARRAY_COUNT(s_Steps_Popuri_01_6) };

static const NpcMoveStep s_Steps_Popuri_01_7[] = {
    {   88,   160, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_Popuri_01_7 = { s_Steps_Popuri_01_7, ARRAY_COUNT(s_Steps_Popuri_01_7) };

static const RouteEntry s_Route_Popuri_01_Sunday[] = {
    {  6,  0, MAP_INN_WOMEN_ROOM, &s_Moves_Popuri_01_0 },
    {  8,  0, MAP_VILLAGE,        &s_Moves_Popuri_01_1 },
    { -1, -1, MAP_FARM,           &s_Moves_Popuri_01_2 },
    { -1, -1, MAP_TAKAKURA_HOUSE, &s_Moves_Popuri_01_3 },
    { 16,  0, MAP_FARM,           &s_Moves_Popuri_01_4 },
    { -1, -1, MAP_VILLAGE,        &s_Moves_Popuri_01_5 },
    { -1, -1, MAP_INN,            &s_Moves_Popuri_01_6 },
    { 21,  0, MAP_INN_WOMEN_ROOM, &s_Moves_Popuri_01_7 },
};

/* ---- Routine 2: festival or storm, while the guests from Mineral Town are here ---- */

static const NpcMoveStep s_Steps_Popuri_02_0[] = {
    {   88,   160, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_Popuri_02_0 = { s_Steps_Popuri_02_0, ARRAY_COUNT(s_Steps_Popuri_02_0) };

static const RouteEntry s_Route_Popuri_02_FestivalOrStorm[] = {
    {  6,  0, MAP_INN_WOMEN_ROOM, &s_Moves_Popuri_02_0 },
};

extern const ScheduleVariant s_Schedule_Popuri[] = {
    { s_Route_Popuri_00_Sunday,          SCHED_DAY_SUNDAY,            SCHED_WEATHER_DRY, SCHED_NORMAL, SCHED_FLAG_MINERAL_TOWN, ARRAY_COUNT(s_Route_Popuri_00_Sunday) },
    { s_Route_Popuri_01_Sunday,          SCHED_DAY_SUNDAY,            SCHED_WEATHER_WET, SCHED_NORMAL, SCHED_FLAG_MINERAL_TOWN, ARRAY_COUNT(s_Route_Popuri_01_Sunday) },
    { s_Route_Popuri_02_FestivalOrStorm, SCHED_DAY_FESTIVAL_OR_STORM, SCHED_WEATHER_ANY, SCHED_NORMAL, SCHED_FLAG_MINERAL_TOWN, ARRAY_COUNT(s_Route_Popuri_02_FestivalOrStorm) },
    { NULL },
};
