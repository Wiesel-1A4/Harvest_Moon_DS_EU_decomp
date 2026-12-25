/*
 * Schedule of Griffin (ENTITY_GRIFFIN, 0x19); see include/game/human_npc.h.
 */

#include "game/human_npc.h"

/* ---- Routine 0: any day ---- */

static const NpcMoveStep s_Steps_Griffin_00_0[] = {
    {  160,   104, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Griffin_00_0 = { s_Steps_Griffin_00_0, ARRAY_COUNT(s_Steps_Griffin_00_0) };

static const NpcMoveStep s_Steps_Griffin_00_1[] = {
    {   56,    88, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Griffin_00_1 = { s_Steps_Griffin_00_1, ARRAY_COUNT(s_Steps_Griffin_00_1) };

static const NpcMoveStep s_Steps_Griffin_00_2[] = {
    {  160,   104, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Griffin_00_2 = { s_Steps_Griffin_00_2, ARRAY_COUNT(s_Steps_Griffin_00_2) };

static const RouteEntry s_Route_Griffin_00_Any[] = {
    {  6,  0, MAP_GRIFFIN_ROOM, &s_Moves_Griffin_00_0 },
    { 17,  0, MAP_BLUE_BAR,     &s_Moves_Griffin_00_1 },
    { 23,  0, MAP_GRIFFIN_ROOM, &s_Moves_Griffin_00_2 },
};

/* ---- Routine 1: Wednesday ---- */

static const NpcMoveStep s_Steps_Griffin_01_0[] = {
    {  160,   104, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Griffin_01_0 = { s_Steps_Griffin_01_0, ARRAY_COUNT(s_Steps_Griffin_01_0) };

static const NpcMoveStep s_Steps_Griffin_01_1[] = {
    {  656,   440, DIR_KEEP,  0,  -1 },
    {  656,   496, DIR_KEEP,  0,  -1 },
    {  752,   496, DIR_KEEP,  0,  -1 },
    {  752,   432, DIR_KEEP,  0,  -1 },
    {  804,   432, DIR_KEEP,  0,  -1 },
    {  804,   264, DIR_KEEP,  0,  -1 },
    {  904,   264, DIR_KEEP,  0,  -1 },
    {  904,   280, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1544,   296, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Griffin_01_1 = { s_Steps_Griffin_01_1, ARRAY_COUNT(s_Steps_Griffin_01_1) };

static const NpcMoveStep s_Steps_Griffin_01_2[] = {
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
static const NpcMoves s_Moves_Griffin_01_2 = { s_Steps_Griffin_01_2, ARRAY_COUNT(s_Steps_Griffin_01_2) };

static const NpcMoveStep s_Steps_Griffin_01_3[] = {
    {-0x80, -0x80, DIR_KEEP,  3,  -1 },
};
static const NpcMoves s_Moves_Griffin_01_3 = { s_Steps_Griffin_01_3, ARRAY_COUNT(s_Steps_Griffin_01_3) };

static const NpcMoveStep s_Steps_Griffin_01_4[] = {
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
static const NpcMoves s_Moves_Griffin_01_4 = { s_Steps_Griffin_01_4, ARRAY_COUNT(s_Steps_Griffin_01_4) };

static const NpcMoveStep s_Steps_Griffin_01_5[] = {
    { 1544,   296, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1120,   280, DIR_KEEP,  0,  -1 },
    { 1120,   496, DIR_KEEP,  0,  -1 },
    {  656,   496, DIR_KEEP,  0,  -1 },
    {  656,   440, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Griffin_01_5 = { s_Steps_Griffin_01_5, ARRAY_COUNT(s_Steps_Griffin_01_5) };

static const NpcMoveStep s_Steps_Griffin_01_6[] = {
    {  160,   104, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Griffin_01_6 = { s_Steps_Griffin_01_6, ARRAY_COUNT(s_Steps_Griffin_01_6) };

static const RouteEntry s_Route_Griffin_01_Wednesday[] = {
    {  6,  0, MAP_GRIFFIN_ROOM, &s_Moves_Griffin_01_0 },
    {  8,  5, MAP_VILLAGE,      &s_Moves_Griffin_01_1 },
    { -1, -1, MAP_VESTA_FARM,   &s_Moves_Griffin_01_2 },
    { -1, -1, MAP_NONE,         &s_Moves_Griffin_01_3 },
    { 21,  0, MAP_VESTA_FARM,   &s_Moves_Griffin_01_4 },
    { -1, -1, MAP_VILLAGE,      &s_Moves_Griffin_01_5 },
    { -1, -1, MAP_GRIFFIN_ROOM, &s_Moves_Griffin_01_6 },
};

/* ---- Routine 2: festival or storm ---- */

static const NpcMoveStep s_Steps_Griffin_02_0[] = {
    {  160,   104, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Griffin_02_0 = { s_Steps_Griffin_02_0, ARRAY_COUNT(s_Steps_Griffin_02_0) };

static const RouteEntry s_Route_Griffin_02_FestivalOrStorm[] = {
    {  6,  0, MAP_GRIFFIN_ROOM, &s_Moves_Griffin_02_0 },
};

/* ---- Routine 3: any day, married to Muffy ---- */

static const NpcMoveStep s_Steps_Griffin_03_0[] = {
    {  160,   104, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Griffin_03_0 = { s_Steps_Griffin_03_0, ARRAY_COUNT(s_Steps_Griffin_03_0) };

static const NpcMoveStep s_Steps_Griffin_03_1[] = {
    {   56,    88, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Griffin_03_1 = { s_Steps_Griffin_03_1, ARRAY_COUNT(s_Steps_Griffin_03_1) };

static const NpcMoveStep s_Steps_Griffin_03_2[] = {
    {  160,   104, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Griffin_03_2 = { s_Steps_Griffin_03_2, ARRAY_COUNT(s_Steps_Griffin_03_2) };

static const RouteEntry s_Route_Griffin_03_Any[] = {
    {  6,  0, MAP_GRIFFIN_ROOM, &s_Moves_Griffin_03_0 },
    { 17,  0, MAP_BLUE_BAR,     &s_Moves_Griffin_03_1 },
    { 23,  0, MAP_GRIFFIN_ROOM, &s_Moves_Griffin_03_2 },
};

/* ---- Routine 4: Wednesday, married to Muffy ---- */

static const NpcMoveStep s_Steps_Griffin_04_0[] = {
    {  160,   104, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Griffin_04_0 = { s_Steps_Griffin_04_0, ARRAY_COUNT(s_Steps_Griffin_04_0) };

static const NpcMoveStep s_Steps_Griffin_04_1[] = {
    {  656,   440, DIR_KEEP,  0,  -1 },
    {  656,   496, DIR_KEEP,  0,  -1 },
    {  752,   496, DIR_KEEP,  0,  -1 },
    {  752,   432, DIR_KEEP,  0,  -1 },
    {  804,   432, DIR_KEEP,  0,  -1 },
    {  804,   264, DIR_KEEP,  0,  -1 },
    {  904,   264, DIR_KEEP,  0,  -1 },
    {  904,   280, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1544,   296, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Griffin_04_1 = { s_Steps_Griffin_04_1, ARRAY_COUNT(s_Steps_Griffin_04_1) };

static const NpcMoveStep s_Steps_Griffin_04_2[] = {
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
static const NpcMoves s_Moves_Griffin_04_2 = { s_Steps_Griffin_04_2, ARRAY_COUNT(s_Steps_Griffin_04_2) };

static const NpcMoveStep s_Steps_Griffin_04_3[] = {
    {-0x80, -0x80, DIR_KEEP,  3,  -1 },
};
static const NpcMoves s_Moves_Griffin_04_3 = { s_Steps_Griffin_04_3, ARRAY_COUNT(s_Steps_Griffin_04_3) };

static const NpcMoveStep s_Steps_Griffin_04_4[] = {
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
static const NpcMoves s_Moves_Griffin_04_4 = { s_Steps_Griffin_04_4, ARRAY_COUNT(s_Steps_Griffin_04_4) };

static const NpcMoveStep s_Steps_Griffin_04_5[] = {
    { 1544,   296, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1120,   280, DIR_KEEP,  0,  -1 },
    { 1120,   496, DIR_KEEP,  0,  -1 },
    {  656,   496, DIR_KEEP,  0,  -1 },
    {  656,   440, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Griffin_04_5 = { s_Steps_Griffin_04_5, ARRAY_COUNT(s_Steps_Griffin_04_5) };

static const NpcMoveStep s_Steps_Griffin_04_6[] = {
    {  160,   104, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Griffin_04_6 = { s_Steps_Griffin_04_6, ARRAY_COUNT(s_Steps_Griffin_04_6) };

static const RouteEntry s_Route_Griffin_04_Wednesday[] = {
    {  6,  0, MAP_GRIFFIN_ROOM, &s_Moves_Griffin_04_0 },
    {  8,  5, MAP_VILLAGE,      &s_Moves_Griffin_04_1 },
    { -1, -1, MAP_VESTA_FARM,   &s_Moves_Griffin_04_2 },
    { -1, -1, MAP_NONE,         &s_Moves_Griffin_04_3 },
    { 21,  0, MAP_VESTA_FARM,   &s_Moves_Griffin_04_4 },
    { -1, -1, MAP_VILLAGE,      &s_Moves_Griffin_04_5 },
    { -1, -1, MAP_GRIFFIN_ROOM, &s_Moves_Griffin_04_6 },
};

/* ---- Routine 5: festival or storm, married to Muffy ---- */

static const NpcMoveStep s_Steps_Griffin_05_0[] = {
    {  160,   104, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Griffin_05_0 = { s_Steps_Griffin_05_0, ARRAY_COUNT(s_Steps_Griffin_05_0) };

static const RouteEntry s_Route_Griffin_05_FestivalOrStorm[] = {
    {  6,  0, MAP_GRIFFIN_ROOM, &s_Moves_Griffin_05_0 },
};

extern const ScheduleVariant s_Schedule_Griffin[] = {
    { s_Route_Griffin_00_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_ANY, SCHED_NORMAL,             SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Griffin_00_Any) },
    { s_Route_Griffin_01_Wednesday,       SCHED_DAY_WEDNESDAY,         SCHED_WEATHER_ANY, SCHED_NORMAL,             SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Griffin_01_Wednesday) },
    { s_Route_Griffin_02_FestivalOrStorm, SCHED_DAY_FESTIVAL_OR_STORM, SCHED_WEATHER_ANY, SCHED_NORMAL,             SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Griffin_02_FestivalOrStorm) },
    { s_Route_Griffin_03_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_ANY, SCHED_GRIFFIN_WITH_MUFFY, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Griffin_03_Any) },
    { s_Route_Griffin_04_Wednesday,       SCHED_DAY_WEDNESDAY,         SCHED_WEATHER_ANY, SCHED_GRIFFIN_WITH_MUFFY, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Griffin_04_Wednesday) },
    { s_Route_Griffin_05_FestivalOrStorm, SCHED_DAY_FESTIVAL_OR_STORM, SCHED_WEATHER_ANY, SCHED_GRIFFIN_WITH_MUFFY, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Griffin_05_FestivalOrStorm) },
    { NULL },
};
