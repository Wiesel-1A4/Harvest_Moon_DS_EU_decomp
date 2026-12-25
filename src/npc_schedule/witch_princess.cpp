/*
 * Schedule of the Witch Princess (ENTITY_WITCH_PRINCESS, 0x33); see include/game/human_npc.h.
 */

#include "game/human_npc.h"

/* ---- Routine 0: any day ---- */

static const NpcMoveStep s_Steps_WitchPrincess_00_0[] = {
    {   64,    72, DIR_UP,    0,  20 },
    {  128,    72, DIR_UP,    0,  20 },
};
static const NpcMoves s_Moves_WitchPrincess_00_0 = { s_Steps_WitchPrincess_00_0, ARRAY_COUNT(s_Steps_WitchPrincess_00_0) };

static const RouteEntry s_Route_WitchPrincess_00_Any[] = {
    {  6,  0, MAP_WITCH_PRINCESS_HOUSE, &s_Moves_WitchPrincess_00_0 },
};

/* ---- Routine 1: festival or storm ---- */

static const NpcMoveStep s_Steps_WitchPrincess_01_0[] = {
    {   64,    72, DIR_UP,    0,  20 },
    {  128,    72, DIR_UP,    0,  20 },
};
static const NpcMoves s_Moves_WitchPrincess_01_0 = { s_Steps_WitchPrincess_01_0, ARRAY_COUNT(s_Steps_WitchPrincess_01_0) };

static const RouteEntry s_Route_WitchPrincess_01_FestivalOrStorm[] = {
    {  6,  0, MAP_WITCH_PRINCESS_HOUSE, &s_Moves_WitchPrincess_01_0 },
};

/* ---- Routine 2: any day, the player's wife ---- */

static const NpcMoveStep s_Steps_WitchPrincess_02_0[] = {
    {  192,   112, DIR_DOWN,  0,   5 },
    {  248,   112, DIR_DOWN,  0,   5 },
};
static const NpcMoves s_Moves_WitchPrincess_02_0 = { s_Steps_WitchPrincess_02_0, ARRAY_COUNT(s_Steps_WitchPrincess_02_0) };

static const NpcMoveStep s_Steps_WitchPrincess_02_1[] = {
    {  288,    80, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_WitchPrincess_02_1 = { s_Steps_WitchPrincess_02_1, ARRAY_COUNT(s_Steps_WitchPrincess_02_1) };

static const NpcMoveStep s_Steps_WitchPrincess_02_2[] = {
    {  192,   112, DIR_DOWN,  0,   5 },
    {  248,   112, DIR_DOWN,  0,   5 },
};
static const NpcMoves s_Moves_WitchPrincess_02_2 = { s_Steps_WitchPrincess_02_2, ARRAY_COUNT(s_Steps_WitchPrincess_02_2) };

static const NpcMoveStep s_Steps_WitchPrincess_02_3[] = {
    {   44,    72, DIR_DOWN,  3,  -1 },
};
static const NpcMoves s_Moves_WitchPrincess_02_3 = { s_Steps_WitchPrincess_02_3, ARRAY_COUNT(s_Steps_WitchPrincess_02_3) };

static const RouteEntry s_Route_WitchPrincess_02_Any[] = {
    {  6,  0, MAP_HOME, &s_Moves_WitchPrincess_02_0 },
    { 12,  0, MAP_HOME, &s_Moves_WitchPrincess_02_1 },
    { 19,  0, MAP_HOME, &s_Moves_WitchPrincess_02_2 },
    { 22,  0, MAP_HOME, &s_Moves_WitchPrincess_02_3 },
};

/* ---- Routine 3: festival or storm, the player's wife ---- */

static const NpcMoveStep s_Steps_WitchPrincess_03_0[] = {
    {  192,   112, DIR_DOWN,  0,   5 },
    {  248,   112, DIR_DOWN,  0,   5 },
};
static const NpcMoves s_Moves_WitchPrincess_03_0 = { s_Steps_WitchPrincess_03_0, ARRAY_COUNT(s_Steps_WitchPrincess_03_0) };

static const NpcMoveStep s_Steps_WitchPrincess_03_1[] = {
    {  288,    80, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_WitchPrincess_03_1 = { s_Steps_WitchPrincess_03_1, ARRAY_COUNT(s_Steps_WitchPrincess_03_1) };

static const NpcMoveStep s_Steps_WitchPrincess_03_2[] = {
    {  192,   112, DIR_DOWN,  0,   5 },
    {  248,   112, DIR_DOWN,  0,   5 },
};
static const NpcMoves s_Moves_WitchPrincess_03_2 = { s_Steps_WitchPrincess_03_2, ARRAY_COUNT(s_Steps_WitchPrincess_03_2) };

static const NpcMoveStep s_Steps_WitchPrincess_03_3[] = {
    {   44,    72, DIR_DOWN,  3,  -1 },
};
static const NpcMoves s_Moves_WitchPrincess_03_3 = { s_Steps_WitchPrincess_03_3, ARRAY_COUNT(s_Steps_WitchPrincess_03_3) };

static const RouteEntry s_Route_WitchPrincess_03_FestivalOrStorm[] = {
    {  6,  0, MAP_HOME, &s_Moves_WitchPrincess_03_0 },
    { 12,  0, MAP_HOME, &s_Moves_WitchPrincess_03_1 },
    { 19,  0, MAP_HOME, &s_Moves_WitchPrincess_03_2 },
    { 22,  0, MAP_HOME, &s_Moves_WitchPrincess_03_3 },
};

extern const ScheduleVariant s_Schedule_WitchPrincess[] = {
    { s_Route_WitchPrincess_00_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_ANY, SCHED_NORMAL,       SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_WitchPrincess_00_Any) },
    { s_Route_WitchPrincess_01_FestivalOrStorm, SCHED_DAY_FESTIVAL_OR_STORM, SCHED_WEATHER_ANY, SCHED_NORMAL,       SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_WitchPrincess_01_FestivalOrStorm) },
    { s_Route_WitchPrincess_02_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_ANY, SCHED_PLAYERS_WIFE, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_WitchPrincess_02_Any) },
    { s_Route_WitchPrincess_03_FestivalOrStorm, SCHED_DAY_FESTIVAL_OR_STORM, SCHED_WEATHER_ANY, SCHED_PLAYERS_WIFE, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_WitchPrincess_03_FestivalOrStorm) },
    { NULL },
};
