/*
 * Schedule of Thomas (ENTITY_THOMAS, 0x2E); see include/game/human_npc.h.
 */

#include "game/human_npc.h"

/* ---- Routine 0: any day ---- */

static const NpcMoveStep s_Steps_Thomas_00_0[] = {
    {-0x80, -0x80, DIR_KEEP,  3,  -1 },
};
static const NpcMoves s_Moves_Thomas_00_0 = { s_Steps_Thomas_00_0, ARRAY_COUNT(s_Steps_Thomas_00_0) };

static const NpcMoveStep s_Steps_Thomas_00_1[] = {
    {-0x80, -0x80, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_Thomas_00_1 = { s_Steps_Thomas_00_1, ARRAY_COUNT(s_Steps_Thomas_00_1) };

static const NpcMoveStep s_Steps_Thomas_00_2[] = {
    {  610,   656, DIR_KEEP,  0,  -1 },
    {  610,   520, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Thomas_00_2 = { s_Steps_Thomas_00_2, ARRAY_COUNT(s_Steps_Thomas_00_2) };

static const NpcMoveStep s_Steps_Thomas_00_3[] = {
    {  610,   520, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_Thomas_00_3 = { s_Steps_Thomas_00_3, ARRAY_COUNT(s_Steps_Thomas_00_3) };

static const NpcMoveStep s_Steps_Thomas_00_4[] = {
    {  610,   520, DIR_KEEP,  0,  -1 },
    {  610,   656, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Thomas_00_4 = { s_Steps_Thomas_00_4, ARRAY_COUNT(s_Steps_Thomas_00_4) };

static const NpcMoveStep s_Steps_Thomas_00_5[] = {
    {-0x80, -0x80, DIR_KEEP,  3,  -1 },
};
static const NpcMoves s_Moves_Thomas_00_5 = { s_Steps_Thomas_00_5, ARRAY_COUNT(s_Steps_Thomas_00_5) };

static const RouteEntry s_Route_Thomas_00_Any[] = {
    { -1, -1, MAP_NONE,       &s_Moves_Thomas_00_0 },
    { 12,  5, MAP_VESTA_FARM, &s_Moves_Thomas_00_1 },
    { 16, 30, MAP_FARM,       &s_Moves_Thomas_00_2 },
    { -1, -1, MAP_FARM,       &s_Moves_Thomas_00_3 },
    { 17, 30, MAP_FARM,       &s_Moves_Thomas_00_4 },
    { -1, -1, MAP_NONE,       &s_Moves_Thomas_00_5 },
};

/* ---- Routine 1: Sunday ---- */

static const NpcMoveStep s_Steps_Thomas_01_0[] = {
    {-0x80, -0x80, DIR_KEEP,  3,  -1 },
};
static const NpcMoves s_Moves_Thomas_01_0 = { s_Steps_Thomas_01_0, ARRAY_COUNT(s_Steps_Thomas_01_0) };

static const NpcMoveStep s_Steps_Thomas_01_1[] = {
    {  288,   264, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_Thomas_01_1 = { s_Steps_Thomas_01_1, ARRAY_COUNT(s_Steps_Thomas_01_1) };

static const NpcMoveStep s_Steps_Thomas_01_2[] = {
    {  288,   264, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_Thomas_01_2 = { s_Steps_Thomas_01_2, ARRAY_COUNT(s_Steps_Thomas_01_2) };

static const NpcMoveStep s_Steps_Thomas_01_3[] = {
    {  610,   656, DIR_KEEP,  0,  -1 },
    {  610,   520, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Thomas_01_3 = { s_Steps_Thomas_01_3, ARRAY_COUNT(s_Steps_Thomas_01_3) };

static const NpcMoveStep s_Steps_Thomas_01_4[] = {
    {  610,   520, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_Thomas_01_4 = { s_Steps_Thomas_01_4, ARRAY_COUNT(s_Steps_Thomas_01_4) };

static const NpcMoveStep s_Steps_Thomas_01_5[] = {
    {  610,   520, DIR_KEEP,  0,  -1 },
    {  610,   656, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Thomas_01_5 = { s_Steps_Thomas_01_5, ARRAY_COUNT(s_Steps_Thomas_01_5) };

static const NpcMoveStep s_Steps_Thomas_01_6[] = {
    {-0x80, -0x80, DIR_KEEP,  3,  -1 },
};
static const NpcMoves s_Moves_Thomas_01_6 = { s_Steps_Thomas_01_6, ARRAY_COUNT(s_Steps_Thomas_01_6) };

static const RouteEntry s_Route_Thomas_01_Sunday[] = {
    { -1, -1, MAP_NONE,       &s_Moves_Thomas_01_0 },
    { 10,  0, MAP_VILLA_HALL, &s_Moves_Thomas_01_1 },
    { 12,  5, MAP_VILLA_HALL, &s_Moves_Thomas_01_2 },
    { 16, 30, MAP_FARM,       &s_Moves_Thomas_01_3 },
    { -1, -1, MAP_FARM,       &s_Moves_Thomas_01_4 },
    { 17, 30, MAP_FARM,       &s_Moves_Thomas_01_5 },
    { -1, -1, MAP_NONE,       &s_Moves_Thomas_01_6 },
};

/* ---- Routine 2: festival or storm ---- */

static const NpcMoveStep s_Steps_Thomas_02_0[] = {
    {-0x80, -0x80, DIR_KEEP,  3,  -1 },
};
static const NpcMoves s_Moves_Thomas_02_0 = { s_Steps_Thomas_02_0, ARRAY_COUNT(s_Steps_Thomas_02_0) };

static const RouteEntry s_Route_Thomas_02_FestivalOrStorm[] = {
    {  6,  0, MAP_NONE, &s_Moves_Thomas_02_0 },
};

extern const ScheduleVariant s_Schedule_Thomas[] = {
    { s_Route_Thomas_00_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_ANY, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Thomas_00_Any) },
    { s_Route_Thomas_01_Sunday,          SCHED_DAY_SUNDAY,            SCHED_WEATHER_ANY, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Thomas_01_Sunday) },
    { s_Route_Thomas_02_FestivalOrStorm, SCHED_DAY_FESTIVAL_OR_STORM, SCHED_WEATHER_ANY, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Thomas_02_FestivalOrStorm) },
    { NULL },
};
