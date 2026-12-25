/*
 * Schedule of Grant (ENTITY_GRANT, 0x0A); see include/game/human_npc.h.
 */

#include "game/human_npc.h"

/* ---- Routine 0: any day ---- */

static const NpcMoveStep s_Steps_Grant_00_0[] = {
    {  104,   144, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Grant_00_0 = { s_Steps_Grant_00_0, ARRAY_COUNT(s_Steps_Grant_00_0) };

static const NpcMoveStep s_Steps_Grant_00_1[] = {
    {  656,   192, DIR_KEEP,  0,  -1 },
    {  656,   288, DIR_KEEP,  0,  -1 },
    {  720,   288, DIR_KEEP,  0,  -1 },
    {  720,   264, DIR_KEEP,  0,  -1 },
    {  904,   264, DIR_KEEP,  0,  -1 },
    {  904,   280, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1544,   296, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Grant_00_1 = { s_Steps_Grant_00_1, ARRAY_COUNT(s_Steps_Grant_00_1) };

static const NpcMoveStep s_Steps_Grant_00_2[] = {
    {  -16,   296, DIR_KEEP,  0,  -1 },
    {  112,   296, DIR_KEEP,  0,  -1 },
    {  112,   264, DIR_KEEP,  0,  -1 },
    {  608,   264, DIR_KEEP,  0,  -1 },
    {  608,   280, DIR_KEEP,  0,  -1 },
    {  864,   280, DIR_KEEP,  0,  -1 },
    {  864,   192, DIR_KEEP,  0,  -1 },
    { 1024,   192, DIR_KEEP,  0,  -1 },
    { 1024,   168, DIR_KEEP,  0,  -1 },
    { 1168,   168, DIR_KEEP,  0,  -1 },
    { 1168,   136, DIR_KEEP,  0,  -1 },
    { 1232,   136, DIR_KEEP,  0,  -1 },
    { 1232,   112, DIR_KEEP,  0,  -1 },
    { 1296,   112, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Grant_00_2 = { s_Steps_Grant_00_2, ARRAY_COUNT(s_Steps_Grant_00_2) };

static const NpcMoveStep s_Steps_Grant_00_3[] = {
    {-0x80, -0x80, DIR_KEEP,  3,  -1 },
};
static const NpcMoves s_Moves_Grant_00_3 = { s_Steps_Grant_00_3, ARRAY_COUNT(s_Steps_Grant_00_3) };

static const NpcMoveStep s_Steps_Grant_00_4[] = {
    { 1296,   112, DIR_KEEP,  0,  -1 },
    { 1232,   112, DIR_KEEP,  0,  -1 },
    { 1232,   136, DIR_KEEP,  0,  -1 },
    { 1168,   136, DIR_KEEP,  0,  -1 },
    { 1168,   168, DIR_KEEP,  0,  -1 },
    { 1024,   168, DIR_KEEP,  0,  -1 },
    { 1024,   192, DIR_KEEP,  0,  -1 },
    {  864,   192, DIR_KEEP,  0,  -1 },
    {  864,   280, DIR_KEEP,  0,  -1 },
    {  608,   280, DIR_KEEP,  0,  -1 },
    {  608,   264, DIR_KEEP,  0,  -1 },
    {  112,   264, DIR_KEEP,  0,  -1 },
    {  112,   296, DIR_KEEP,  0,  -1 },
    {  -16,   296, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Grant_00_4 = { s_Steps_Grant_00_4, ARRAY_COUNT(s_Steps_Grant_00_4) };

static const NpcMoveStep s_Steps_Grant_00_5[] = {
    { 1544,   296, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    {  904,   280, DIR_KEEP,  0,  -1 },
    {  904,   264, DIR_KEEP,  0,  -1 },
    {  720,   264, DIR_KEEP,  0,  -1 },
    {  720,   288, DIR_KEEP,  0,  -1 },
    {  656,   288, DIR_KEEP,  0,  -1 },
    {  656,   192, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Grant_00_5 = { s_Steps_Grant_00_5, ARRAY_COUNT(s_Steps_Grant_00_5) };

static const NpcMoveStep s_Steps_Grant_00_6[] = {
    {   96,    80, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Grant_00_6 = { s_Steps_Grant_00_6, ARRAY_COUNT(s_Steps_Grant_00_6) };

static const NpcMoveStep s_Steps_Grant_00_7[] = {
    {  104,   144, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Grant_00_7 = { s_Steps_Grant_00_7, ARRAY_COUNT(s_Steps_Grant_00_7) };

static const RouteEntry s_Route_Grant_00_Any[] = {
    {  6,  0, MAP_GRANT_HOUSE_BEDROOM, &s_Moves_Grant_00_0 },
    {  7,  0, MAP_VILLAGE,             &s_Moves_Grant_00_1 },
    { -1, -1, MAP_VESTA_FARM,          &s_Moves_Grant_00_2 },
    { -1, -1, MAP_NONE,                &s_Moves_Grant_00_3 },
    { 20,  0, MAP_VESTA_FARM,          &s_Moves_Grant_00_4 },
    { -1, -1, MAP_VILLAGE,             &s_Moves_Grant_00_5 },
    { -1, -1, MAP_GRANT_HOUSE,         &s_Moves_Grant_00_6 },
    { 23,  0, MAP_GRANT_HOUSE_BEDROOM, &s_Moves_Grant_00_7 },
};

/* ---- Routine 1: Friday ---- */

static const NpcMoveStep s_Steps_Grant_01_0[] = {
    {  104,   144, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Grant_01_0 = { s_Steps_Grant_01_0, ARRAY_COUNT(s_Steps_Grant_01_0) };

static const NpcMoveStep s_Steps_Grant_01_1[] = {
    {   96,    80, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Grant_01_1 = { s_Steps_Grant_01_1, ARRAY_COUNT(s_Steps_Grant_01_1) };

static const NpcMoveStep s_Steps_Grant_01_2[] = {
    {  656,   192, DIR_KEEP,  0,  -1 },
    {  656,   288, DIR_KEEP,  0,  -1 },
    {  720,   288, DIR_KEEP,  0,  -1 },
    {  720,   264, DIR_KEEP,  0,  -1 },
    {  804,   264, DIR_KEEP,  0,  -1 },
    {  804,   432, DIR_KEEP,  0,  -1 },
    {  752,   432, DIR_KEEP,  0,  -1 },
    {  752,   496, DIR_KEEP,  0,  -1 },
    {  656,   496, DIR_KEEP,  0,  -1 },
    {  656,   440, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Grant_01_2 = { s_Steps_Grant_01_2, ARRAY_COUNT(s_Steps_Grant_01_2) };

static const NpcMoveStep s_Steps_Grant_01_3[] = {
    {   72,   128, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Grant_01_3 = { s_Steps_Grant_01_3, ARRAY_COUNT(s_Steps_Grant_01_3) };

static const NpcMoveStep s_Steps_Grant_01_4[] = {
    {  656,   440, DIR_KEEP,  0,  -1 },
    {  656,   496, DIR_KEEP,  0,  -1 },
    {  752,   496, DIR_KEEP,  0,  -1 },
    {  752,   432, DIR_KEEP,  0,  -1 },
    {  804,   432, DIR_KEEP,  0,  -1 },
    {  804,   264, DIR_KEEP,  0,  -1 },
    {  720,   264, DIR_KEEP,  0,  -1 },
    {  720,   288, DIR_KEEP,  0,  -1 },
    {  656,   288, DIR_KEEP,  0,  -1 },
    {  656,   192, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Grant_01_4 = { s_Steps_Grant_01_4, ARRAY_COUNT(s_Steps_Grant_01_4) };

static const NpcMoveStep s_Steps_Grant_01_5[] = {
    {  104,   144, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Grant_01_5 = { s_Steps_Grant_01_5, ARRAY_COUNT(s_Steps_Grant_01_5) };

static const RouteEntry s_Route_Grant_01_Friday[] = {
    {  6,  0, MAP_GRANT_HOUSE_BEDROOM, &s_Moves_Grant_01_0 },
    { 10,  0, MAP_GRANT_HOUSE,         &s_Moves_Grant_01_1 },
    { 18, 30, MAP_VILLAGE,             &s_Moves_Grant_01_2 },
    { -1, -1, MAP_BLUE_BAR,            &s_Moves_Grant_01_3 },
    { 23,  0, MAP_VILLAGE,             &s_Moves_Grant_01_4 },
    { -1, -1, MAP_GRANT_HOUSE_BEDROOM, &s_Moves_Grant_01_5 },
};

/* ---- Routine 2: festival or storm ---- */

static const NpcMoveStep s_Steps_Grant_02_0[] = {
    {  104,   144, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Grant_02_0 = { s_Steps_Grant_02_0, ARRAY_COUNT(s_Steps_Grant_02_0) };

static const RouteEntry s_Route_Grant_02_FestivalOrStorm[] = {
    {  6,  0, MAP_GRANT_HOUSE_BEDROOM, &s_Moves_Grant_02_0 },
};

extern const ScheduleVariant s_Schedule_Grant[] = {
    { s_Route_Grant_00_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_ANY, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Grant_00_Any) },
    { s_Route_Grant_01_Friday,          SCHED_DAY_FRIDAY,            SCHED_WEATHER_ANY, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Grant_01_Friday) },
    { s_Route_Grant_02_FestivalOrStorm, SCHED_DAY_FESTIVAL_OR_STORM, SCHED_WEATHER_ANY, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Grant_02_FestivalOrStorm) },
    { NULL },
};
