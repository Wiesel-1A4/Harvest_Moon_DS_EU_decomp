/*
 * Schedule of Keira (ENTITY_KEIRA, 0x32); see include/game/human_npc.h.
 */

#include "game/human_npc.h"

/* ---- Routine 0: any day ---- */

static const NpcMoveStep s_Steps_Keira_00_0[] = {
    {  128,   122, DIR_DOWN,  6,  -1 },
};
static const NpcMoves s_Moves_Keira_00_0 = { s_Steps_Keira_00_0, ARRAY_COUNT(s_Steps_Keira_00_0) };

static const RouteEntry s_Route_Keira_00_Any[] = {
    {  6,  0, MAP_KEIRA_ROOM, &s_Moves_Keira_00_0 },
};

/* ---- Routine 1: festival or storm ---- */

static const NpcMoveStep s_Steps_Keira_01_0[] = {
    {  128,   122, DIR_DOWN,  6,  -1 },
};
static const NpcMoves s_Moves_Keira_01_0 = { s_Steps_Keira_01_0, ARRAY_COUNT(s_Steps_Keira_01_0) };

static const RouteEntry s_Route_Keira_01_FestivalOrStorm[] = {
    {  6,  0, MAP_KEIRA_ROOM, &s_Moves_Keira_01_0 },
};

/* ---- Routine 2: any day, the player's wife ---- */

static const NpcMoveStep s_Steps_Keira_02_0[] = {
    {  192,   112, DIR_DOWN,  0,   5 },
    {  248,   112, DIR_DOWN,  0,   5 },
};
static const NpcMoves s_Moves_Keira_02_0 = { s_Steps_Keira_02_0, ARRAY_COUNT(s_Steps_Keira_02_0) };

static const NpcMoveStep s_Steps_Keira_02_1[] = {
    {  288,    80, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Keira_02_1 = { s_Steps_Keira_02_1, ARRAY_COUNT(s_Steps_Keira_02_1) };

static const NpcMoveStep s_Steps_Keira_02_2[] = {
    {  192,   112, DIR_DOWN,  0,   5 },
    {  248,   112, DIR_DOWN,  0,   5 },
};
static const NpcMoves s_Moves_Keira_02_2 = { s_Steps_Keira_02_2, ARRAY_COUNT(s_Steps_Keira_02_2) };

static const NpcMoveStep s_Steps_Keira_02_3[] = {
    {   44,    72, DIR_DOWN,  3,  -1 },
};
static const NpcMoves s_Moves_Keira_02_3 = { s_Steps_Keira_02_3, ARRAY_COUNT(s_Steps_Keira_02_3) };

static const RouteEntry s_Route_Keira_02_Any[] = {
    {  6,  0, MAP_HOME, &s_Moves_Keira_02_0 },
    { 12,  0, MAP_HOME, &s_Moves_Keira_02_1 },
    { 19,  0, MAP_HOME, &s_Moves_Keira_02_2 },
    { 22,  0, MAP_HOME, &s_Moves_Keira_02_3 },
};

/* ---- Routine 3: ill in bed, the player's wife ---- */

static const NpcMoveStep s_Steps_Keira_03_0[] = {
    {   44,    72, DIR_DOWN,  3,  -1 },
};
static const NpcMoves s_Moves_Keira_03_0 = { s_Steps_Keira_03_0, ARRAY_COUNT(s_Steps_Keira_03_0) };

static const RouteEntry s_Route_Keira_03_WifeIsIll[] = {
    {  6,  0, MAP_HOME, &s_Moves_Keira_03_0 },
};

/* ---- Routine 4: festival or storm, the player's wife ---- */

static const NpcMoveStep s_Steps_Keira_04_0[] = {
    {  192,   112, DIR_DOWN,  0,   5 },
    {  248,   112, DIR_DOWN,  0,   5 },
};
static const NpcMoves s_Moves_Keira_04_0 = { s_Steps_Keira_04_0, ARRAY_COUNT(s_Steps_Keira_04_0) };

static const NpcMoveStep s_Steps_Keira_04_1[] = {
    {  288,    80, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Keira_04_1 = { s_Steps_Keira_04_1, ARRAY_COUNT(s_Steps_Keira_04_1) };

static const NpcMoveStep s_Steps_Keira_04_2[] = {
    {  192,   112, DIR_DOWN,  0,   5 },
    {  248,   112, DIR_DOWN,  0,   5 },
};
static const NpcMoves s_Moves_Keira_04_2 = { s_Steps_Keira_04_2, ARRAY_COUNT(s_Steps_Keira_04_2) };

static const NpcMoveStep s_Steps_Keira_04_3[] = {
    {   44,    72, DIR_DOWN,  3,  -1 },
};
static const NpcMoves s_Moves_Keira_04_3 = { s_Steps_Keira_04_3, ARRAY_COUNT(s_Steps_Keira_04_3) };

static const RouteEntry s_Route_Keira_04_FestivalOrStorm[] = {
    {  6,  0, MAP_HOME, &s_Moves_Keira_04_0 },
    { 12,  0, MAP_HOME, &s_Moves_Keira_04_1 },
    { 19,  0, MAP_HOME, &s_Moves_Keira_04_2 },
    { 22,  0, MAP_HOME, &s_Moves_Keira_04_3 },
};

extern const ScheduleVariant s_Schedule_Keira[] = {
    { s_Route_Keira_00_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_ANY, SCHED_NORMAL,       SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Keira_00_Any) },
    { s_Route_Keira_01_FestivalOrStorm, SCHED_DAY_FESTIVAL_OR_STORM, SCHED_WEATHER_ANY, SCHED_NORMAL,       SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Keira_01_FestivalOrStorm) },
    { s_Route_Keira_02_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_ANY, SCHED_PLAYERS_WIFE, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Keira_02_Any) },
    { s_Route_Keira_03_WifeIsIll,       SCHED_DAY_KEIRA_ILL,         SCHED_WEATHER_ANY, SCHED_PLAYERS_WIFE, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Keira_03_WifeIsIll) },
    { s_Route_Keira_04_FestivalOrStorm, SCHED_DAY_FESTIVAL_OR_STORM, SCHED_WEATHER_ANY, SCHED_PLAYERS_WIFE, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Keira_04_FestivalOrStorm) },
    { NULL },
};
