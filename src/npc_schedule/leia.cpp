/*
 * Schedule of Leia (ENTITY_LEIA, 0x31); see include/game/human_npc.h.
 */

#include "game/human_npc.h"

/* ---- Routine 0: any day ---- */

static const NpcMoveStep s_Steps_Leia_00_0[] = {
    {  192,    64, DIR_DOWN,  3,  -1 },
};
static const NpcMoves s_Moves_Leia_00_0 = { s_Steps_Leia_00_0, ARRAY_COUNT(s_Steps_Leia_00_0) };

static const RouteEntry s_Route_Leia_00_Any[] = {
    {  6,  0, MAP_DARYL_CELLAR, &s_Moves_Leia_00_0 },
};

/* ---- Routine 1: festival or storm ---- */

static const NpcMoveStep s_Steps_Leia_01_0[] = {
    {  192,    64, DIR_DOWN,  3,  -1 },
};
static const NpcMoves s_Moves_Leia_01_0 = { s_Steps_Leia_01_0, ARRAY_COUNT(s_Steps_Leia_01_0) };

static const RouteEntry s_Route_Leia_01_FestivalOrStorm[] = {
    {  6,  0, MAP_DARYL_CELLAR, &s_Moves_Leia_01_0 },
};

/* ---- Routine 2: Tuesday ---- */

static const NpcMoveStep s_Steps_Leia_02_0[] = {
    {-0x80, -0x80, DIR_KEEP,  3,  -1 },
};
static const NpcMoves s_Moves_Leia_02_0 = { s_Steps_Leia_02_0, ARRAY_COUNT(s_Steps_Leia_02_0) };

static const NpcMoveStep s_Steps_Leia_02_1[] = {
    {  464,   608, DIR_KEEP,  0,  -1 },
    {  464,   456, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Leia_02_1 = { s_Steps_Leia_02_1, ARRAY_COUNT(s_Steps_Leia_02_1) };

static const NpcMoveStep s_Steps_Leia_02_2[] = {
    {  464,   456, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Leia_02_2 = { s_Steps_Leia_02_2, ARRAY_COUNT(s_Steps_Leia_02_2) };

static const RouteEntry s_Route_Leia_02_Tuesday[] = {
    {  6,  0, MAP_NONE,  &s_Moves_Leia_02_0 },
    { 23, 59, MAP_BEACH, &s_Moves_Leia_02_1 },
    { -1, -1, MAP_BEACH, &s_Moves_Leia_02_2 },
};

/* ---- Routine 3: any day, the player's wife ---- */

static const NpcMoveStep s_Steps_Leia_03_0[] = {
    {   -1,    -1, DIR_DOWN,  3,  -1 },
};
static const NpcMoves s_Moves_Leia_03_0 = { s_Steps_Leia_03_0, ARRAY_COUNT(s_Steps_Leia_03_0) };

static const RouteEntry s_Route_Leia_03_Any[] = {
    {  6,  0, MAP_FARM, &s_Moves_Leia_03_0 },
};

/* ---- Routine 4: festival or storm, the player's wife ---- */

static const NpcMoveStep s_Steps_Leia_04_0[] = {
    {   -1,    -1, DIR_DOWN,  3,  -1 },
};
static const NpcMoves s_Moves_Leia_04_0 = { s_Steps_Leia_04_0, ARRAY_COUNT(s_Steps_Leia_04_0) };

static const RouteEntry s_Route_Leia_04_FestivalOrStorm[] = {
    {  6,  0, MAP_FARM, &s_Moves_Leia_04_0 },
};

extern const ScheduleVariant s_Schedule_Leia[] = {
    { s_Route_Leia_00_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_ANY, SCHED_NORMAL,       SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Leia_00_Any) },
    { s_Route_Leia_01_FestivalOrStorm, SCHED_DAY_FESTIVAL_OR_STORM, SCHED_WEATHER_ANY, SCHED_NORMAL,       SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Leia_01_FestivalOrStorm) },
    { s_Route_Leia_02_Tuesday,         SCHED_DAY_TUESDAY,           SCHED_WEATHER_ANY, SCHED_NORMAL,       SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Leia_02_Tuesday) },
    { s_Route_Leia_03_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_ANY, SCHED_PLAYERS_WIFE, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Leia_03_Any) },
    { s_Route_Leia_04_FestivalOrStorm, SCHED_DAY_FESTIVAL_OR_STORM, SCHED_WEATHER_ANY, SCHED_PLAYERS_WIFE, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Leia_04_FestivalOrStorm) },
    { NULL },
};
