/*
 * Schedule of Kate (ENTITY_KATE, 0x0B); see include/game/human_npc.h.
 */

#include "game/human_npc.h"

/* ---- Routine 0: any day ---- */

static const NpcMoveStep s_Steps_Kate_00_0[] = {
    {  184,   144, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Kate_00_0 = { s_Steps_Kate_00_0, ARRAY_COUNT(s_Steps_Kate_00_0) };

static const NpcMoveStep s_Steps_Kate_00_1[] = {
    {  168,    80, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Kate_00_1 = { s_Steps_Kate_00_1, ARRAY_COUNT(s_Steps_Kate_00_1) };

static const NpcMoveStep s_Steps_Kate_00_2[] = {
    {  656,   192, DIR_KEEP,  0,  -1 },
    {  656,   288, DIR_KEEP,  0,  -1 },
    {  488,   288, DIR_KEEP,  0,  -1 },
    {  488,   256, DIR_KEEP,  0,  -1 },
    {  256,   256, DIR_KEEP,  0,  -1 },
    {  256,     0, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Kate_00_2 = { s_Steps_Kate_00_2, ARRAY_COUNT(s_Steps_Kate_00_2) };

static const NpcMoveStep s_Steps_Kate_00_3[] = {
    {  256,   656, DIR_KEEP,  0,  -1 },
    {  256,   304, DIR_KEEP,  0,  -1 },
    {  300,   304, DIR_KEEP,  0,  -1 },
    {  300,   208, DIR_KEEP,  0,  -1 },
    {  256,   208, DIR_KEEP,  0,  -1 },
    {  256,   192, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Kate_00_3 = { s_Steps_Kate_00_3, ARRAY_COUNT(s_Steps_Kate_00_3) };

static const NpcMoveStep s_Steps_Kate_00_4[] = {
    {  112,   248, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_Kate_00_4 = { s_Steps_Kate_00_4, ARRAY_COUNT(s_Steps_Kate_00_4) };

static const NpcMoveStep s_Steps_Kate_00_5[] = {
    {  256,   192, DIR_KEEP,  0,  -1 },
    {  256,   208, DIR_KEEP,  0,  -1 },
    {  300,   208, DIR_KEEP,  0,  -1 },
    {  300,   304, DIR_KEEP,  0,  -1 },
    {  256,   304, DIR_KEEP,  0,  -1 },
    {  256,   656, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Kate_00_5 = { s_Steps_Kate_00_5, ARRAY_COUNT(s_Steps_Kate_00_5) };

static const NpcMoveStep s_Steps_Kate_00_6[] = {
    {  256,     0, DIR_KEEP,  0,  -1 },
    {  256,   256, DIR_KEEP,  0,  -1 },
    {  488,   256, DIR_KEEP,  0,  -1 },
    {  488,   288, DIR_KEEP,  0,  -1 },
    {  656,   288, DIR_KEEP,  0,  -1 },
    {  656,   192, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Kate_00_6 = { s_Steps_Kate_00_6, ARRAY_COUNT(s_Steps_Kate_00_6) };

static const NpcMoveStep s_Steps_Kate_00_7[] = {
    {  168,    80, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Kate_00_7 = { s_Steps_Kate_00_7, ARRAY_COUNT(s_Steps_Kate_00_7) };

static const NpcMoveStep s_Steps_Kate_00_8[] = {
    {  184,   144, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Kate_00_8 = { s_Steps_Kate_00_8, ARRAY_COUNT(s_Steps_Kate_00_8) };

static const RouteEntry s_Route_Kate_00_Any[] = {
    {  6,  0, MAP_GRANT_HOUSE_BEDROOM, &s_Moves_Kate_00_0 },
    {  9,  0, MAP_GRANT_HOUSE,         &s_Moves_Kate_00_1 },
    { 13,  0, MAP_VILLAGE,             &s_Moves_Kate_00_2 },
    { -1, -1, MAP_VILLA_FRONT,         &s_Moves_Kate_00_3 },
    { -1, -1, MAP_VILLA_HALL,          &s_Moves_Kate_00_4 },
    { 18,  5, MAP_VILLA_FRONT,         &s_Moves_Kate_00_5 },
    { -1, -1, MAP_VILLAGE,             &s_Moves_Kate_00_6 },
    { -1, -1, MAP_GRANT_HOUSE,         &s_Moves_Kate_00_7 },
    { 21,  0, MAP_GRANT_HOUSE_BEDROOM, &s_Moves_Kate_00_8 },
};

/* ---- Routine 1: Friday ---- */

static const NpcMoveStep s_Steps_Kate_01_0[] = {
    {  184,   144, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Kate_01_0 = { s_Steps_Kate_01_0, ARRAY_COUNT(s_Steps_Kate_01_0) };

static const NpcMoveStep s_Steps_Kate_01_1[] = {
    {  168,    80, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Kate_01_1 = { s_Steps_Kate_01_1, ARRAY_COUNT(s_Steps_Kate_01_1) };

static const NpcMoveStep s_Steps_Kate_01_2[] = {
    {  184,   144, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Kate_01_2 = { s_Steps_Kate_01_2, ARRAY_COUNT(s_Steps_Kate_01_2) };

static const RouteEntry s_Route_Kate_01_Friday[] = {
    {  6,  0, MAP_GRANT_HOUSE_BEDROOM, &s_Moves_Kate_01_0 },
    {  9,  0, MAP_GRANT_HOUSE,         &s_Moves_Kate_01_1 },
    { 21,  0, MAP_GRANT_HOUSE_BEDROOM, &s_Moves_Kate_01_2 },
};

/* ---- Routine 2: festival or storm ---- */

static const NpcMoveStep s_Steps_Kate_02_0[] = {
    {  184,   144, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Kate_02_0 = { s_Steps_Kate_02_0, ARRAY_COUNT(s_Steps_Kate_02_0) };

static const RouteEntry s_Route_Kate_02_FestivalOrStorm[] = {
    {  6,  0, MAP_GRANT_HOUSE_BEDROOM, &s_Moves_Kate_02_0 },
};

extern const ScheduleVariant s_Schedule_Kate[] = {
    { s_Route_Kate_00_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_ANY, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Kate_00_Any) },
    { s_Route_Kate_01_Friday,          SCHED_DAY_FRIDAY,            SCHED_WEATHER_ANY, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Kate_01_Friday) },
    { s_Route_Kate_02_FestivalOrStorm, SCHED_DAY_FESTIVAL_OR_STORM, SCHED_WEATHER_ANY, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Kate_02_FestivalOrStorm) },
    { NULL },
};
