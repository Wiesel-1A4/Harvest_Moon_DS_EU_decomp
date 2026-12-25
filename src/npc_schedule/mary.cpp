/*
 * Schedule of Mary (ENTITY_MARY, 0x27); see include/game/human_npc.h.
 */

#include "game/human_npc.h"

/* ---- Routine 0: Monday, while the guests from Mineral Town are here ---- */

static const NpcMoveStep s_Steps_Mary_00_0[] = {
    {-0x80, -0x80, DIR_KEEP,  3,  -1 },
};
static const NpcMoves s_Moves_Mary_00_0 = { s_Steps_Mary_00_0, ARRAY_COUNT(s_Steps_Mary_00_0) };

static const NpcMoveStep s_Steps_Mary_00_1[] = {
    {  128,    96, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Mary_00_1 = { s_Steps_Mary_00_1, ARRAY_COUNT(s_Steps_Mary_00_1) };

static const NpcMoveStep s_Steps_Mary_00_2[] = {
    {  288,   264, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_Mary_00_2 = { s_Steps_Mary_00_2, ARRAY_COUNT(s_Steps_Mary_00_2) };

static const NpcMoveStep s_Steps_Mary_00_3[] = {
    {-0x80, -0x80, DIR_KEEP,  3,  -1 },
};
static const NpcMoves s_Moves_Mary_00_3 = { s_Steps_Mary_00_3, ARRAY_COUNT(s_Steps_Mary_00_3) };

static const RouteEntry s_Route_Mary_00_Monday[] = {
    {  6,  0, MAP_NONE,        &s_Moves_Mary_00_0 },
    {  8,  0, MAP_LUMINA_ROOM, &s_Moves_Mary_00_1 },
    { 11,  0, MAP_VILLA_HALL,  &s_Moves_Mary_00_2 },
    { 18,  0, MAP_NONE,        &s_Moves_Mary_00_3 },
};

extern const ScheduleVariant s_Schedule_Mary[] = {
    { s_Route_Mary_00_Monday, SCHED_DAY_MONDAY, SCHED_WEATHER_ANY, SCHED_NORMAL, SCHED_FLAG_MINERAL_TOWN, ARRAY_COUNT(s_Route_Mary_00_Monday) },
    { NULL },
};
