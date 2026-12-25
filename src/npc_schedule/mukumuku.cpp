/*
 * Schedule of Mukumuku (ENTITY_MUKUMUKU, 0x1F); see include/game/human_npc.h.
 */

#include "game/human_npc.h"

/* ---- Routine 0: any day, winter ---- */

static const NpcMoveStep s_Steps_Mukumuku_00_0[] = {
    {  120,   272, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Mukumuku_00_0 = { s_Steps_Mukumuku_00_0, ARRAY_COUNT(s_Steps_Mukumuku_00_0) };

static const NpcMoveStep s_Steps_Mukumuku_00_1[] = {
    {  120,   272, DIR_KEEP,  0,  -1 },
    {  120,   256, DIR_KEEP,  0,  -1 },
    {  344,   256, DIR_KEEP,  0,  -1 },
    {  344,   320, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Mukumuku_00_1 = { s_Steps_Mukumuku_00_1, ARRAY_COUNT(s_Steps_Mukumuku_00_1) };

static const NpcMoveStep s_Steps_Mukumuku_00_2[] = {
    {  344,   320, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Mukumuku_00_2 = { s_Steps_Mukumuku_00_2, ARRAY_COUNT(s_Steps_Mukumuku_00_2) };

static const NpcMoveStep s_Steps_Mukumuku_00_3[] = {
    {  344,   320, DIR_KEEP,  0,  -1 },
    {  344,   256, DIR_KEEP,  0,  -1 },
    {  120,   256, DIR_KEEP,  0,  -1 },
    {  120,   272, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Mukumuku_00_3 = { s_Steps_Mukumuku_00_3, ARRAY_COUNT(s_Steps_Mukumuku_00_3) };

static const NpcMoveStep s_Steps_Mukumuku_00_4[] = {
    {  120,   272, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Mukumuku_00_4 = { s_Steps_Mukumuku_00_4, ARRAY_COUNT(s_Steps_Mukumuku_00_4) };

static const RouteEntry s_Route_Mukumuku_00_Any[] = {
    {  6,  0, MAP_FOREST, &s_Moves_Mukumuku_00_0 },
    { 16,  0, MAP_FOREST, &s_Moves_Mukumuku_00_1 },
    { -1, -1, MAP_FOREST, &s_Moves_Mukumuku_00_2 },
    { 22,  0, MAP_FOREST, &s_Moves_Mukumuku_00_3 },
    { -1, -1, MAP_FOREST, &s_Moves_Mukumuku_00_4 },
};

/* ---- Routine 1: festival or storm, winter ---- */

static const NpcMoveStep s_Steps_Mukumuku_01_0[] = {
    {  120,   272, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Mukumuku_01_0 = { s_Steps_Mukumuku_01_0, ARRAY_COUNT(s_Steps_Mukumuku_01_0) };

static const RouteEntry s_Route_Mukumuku_01_FestivalOrStorm[] = {
    {  6,  0, MAP_FOREST, &s_Moves_Mukumuku_01_0 },
};

extern const ScheduleVariant s_Schedule_Mukumuku[] = {
    { s_Route_Mukumuku_00_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_ANY, SCHED_MUKUMUKU_WINTER, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Mukumuku_00_Any) },
    { s_Route_Mukumuku_01_FestivalOrStorm, SCHED_DAY_FESTIVAL_OR_STORM, SCHED_WEATHER_ANY, SCHED_MUKUMUKU_WINTER, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Mukumuku_01_FestivalOrStorm) },
    { NULL },
};
