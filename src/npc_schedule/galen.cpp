/*
 * Schedule of Galen (ENTITY_GALEN, 0x14); see include/game/human_npc.h.
 */

#include "game/human_npc.h"

/* ---- Routine 0: any day ---- */

static const NpcMoveStep s_Steps_Galen_00_0[] = {
    {   96,    88, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Galen_00_0 = { s_Steps_Galen_00_0, ARRAY_COUNT(s_Steps_Galen_00_0) };

static const NpcMoveStep s_Steps_Galen_00_1[] = {
    {  520,   240, DIR_KEEP,  0,  -1 },
    {  520,   264, DIR_KEEP,  0,  -1 },
    {  632,   264, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Galen_00_1 = { s_Steps_Galen_00_1, ARRAY_COUNT(s_Steps_Galen_00_1) };

static const NpcMoveStep s_Steps_Galen_00_2[] = {
    {  632,   264, DIR_RIGHT, 0,  10 },
    {  608,   264, DIR_LEFT,  0,  10 },
};
static const NpcMoves s_Moves_Galen_00_2 = { s_Steps_Galen_00_2, ARRAY_COUNT(s_Steps_Galen_00_2) };

static const NpcMoveStep s_Steps_Galen_00_3[] = {
    {  632,   264, DIR_KEEP,  0,  -1 },
    {  468,   264, DIR_KEEP,  0,  -1 },
    {  468,   200, DIR_KEEP,  0,  -1 },
    {  424,   200, DIR_KEEP,  0,  -1 },
    {  424,   368, DIR_KEEP,  0,  -1 },
    {  184,   368, DIR_KEEP,  0,  -1 },
    {  184,   216, DIR_KEEP,  0,  -1 },
    {  160,   216, DIR_KEEP,  0,  -1 },
    {  160,   152, DIR_KEEP,  0,  -1 },
    {  136,   152, DIR_KEEP,  0,  -1 },
    {  136,    80, DIR_KEEP,  0,  -1 },
    {  104,    80, DIR_KEEP,  0,  -1 },
    {  104,     0, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Galen_00_3 = { s_Steps_Galen_00_3, ARRAY_COUNT(s_Steps_Galen_00_3) };

static const NpcMoveStep s_Steps_Galen_00_4[] = {
    {  112,   608, DIR_KEEP,  0,  -1 },
    {  112,   264, DIR_KEEP,  0,  -1 },
    {  496,   264, DIR_KEEP,  0,  -1 },
    {  496,   216, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Galen_00_4 = { s_Steps_Galen_00_4, ARRAY_COUNT(s_Steps_Galen_00_4) };

static const NpcMoveStep s_Steps_Galen_00_5[] = {
    {  200,   136, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_Galen_00_5 = { s_Steps_Galen_00_5, ARRAY_COUNT(s_Steps_Galen_00_5) };

static const NpcMoveStep s_Steps_Galen_00_6[] = {
    {  496,   216, DIR_KEEP,  0,  -1 },
    {  496,   264, DIR_KEEP,  0,  -1 },
    {  112,   264, DIR_KEEP,  0,  -1 },
    {  112,   296, DIR_KEEP,  0,  -1 },
    {  -16,   296, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Galen_00_6 = { s_Steps_Galen_00_6, ARRAY_COUNT(s_Steps_Galen_00_6) };

static const NpcMoveStep s_Steps_Galen_00_7[] = {
    { 1544,   296, DIR_KEEP,  0,  -1 },
    { 1496,   296, DIR_KEEP,  0,  -1 },
    { 1496,   280, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Galen_00_7 = { s_Steps_Galen_00_7, ARRAY_COUNT(s_Steps_Galen_00_7) };

static const NpcMoveStep s_Steps_Galen_00_8[] = {
    { 1496,   280, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Galen_00_8 = { s_Steps_Galen_00_8, ARRAY_COUNT(s_Steps_Galen_00_8) };

static const NpcMoveStep s_Steps_Galen_00_9[] = {
    { 1496,   280, DIR_KEEP,  0,  -1 },
    { 1496,   296, DIR_KEEP,  0,  -1 },
    { 1544,   296, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Galen_00_9 = { s_Steps_Galen_00_9, ARRAY_COUNT(s_Steps_Galen_00_9) };

static const NpcMoveStep s_Steps_Galen_00_10[] = {
    {  -16,   296, DIR_KEEP,  0,  -1 },
    {  112,   296, DIR_KEEP,  0,  -1 },
    {  112,   608, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Galen_00_10 = { s_Steps_Galen_00_10, ARRAY_COUNT(s_Steps_Galen_00_10) };

static const NpcMoveStep s_Steps_Galen_00_11[] = {
    {  104,     0, DIR_KEEP,  0,  -1 },
    {  104,    80, DIR_KEEP,  0,  -1 },
    {  136,    80, DIR_KEEP,  0,  -1 },
    {  136,   152, DIR_KEEP,  0,  -1 },
    {  160,   152, DIR_KEEP,  0,  -1 },
    {  160,   216, DIR_KEEP,  0,  -1 },
    {  184,   216, DIR_KEEP,  0,  -1 },
    {  184,   368, DIR_KEEP,  0,  -1 },
    {  424,   368, DIR_KEEP,  0,  -1 },
    {  424,   200, DIR_KEEP,  0,  -1 },
    {  468,   200, DIR_KEEP,  0,  -1 },
    {  468,   264, DIR_KEEP,  0,  -1 },
    {  520,   264, DIR_KEEP,  0,  -1 },
    {  520,   240, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Galen_00_11 = { s_Steps_Galen_00_11, ARRAY_COUNT(s_Steps_Galen_00_11) };

static const NpcMoveStep s_Steps_Galen_00_12[] = {
    {   96,    88, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Galen_00_12 = { s_Steps_Galen_00_12, ARRAY_COUNT(s_Steps_Galen_00_12) };

static const RouteEntry s_Route_Galen_00_Any[] = {
    {  6,  0, MAP_GALEN_HOUSE, &s_Moves_Galen_00_0 },
    {  7,  0, MAP_LAKE,        &s_Moves_Galen_00_1 },
    { -1, -1, MAP_LAKE,        &s_Moves_Galen_00_2 },
    { 11,  0, MAP_LAKE,        &s_Moves_Galen_00_3 },
    { -1, -1, MAP_VESTA_FARM,  &s_Moves_Galen_00_4 },
    { -1, -1, MAP_VESTA_SHOP,  &s_Moves_Galen_00_5 },
    { 17,  0, MAP_VESTA_FARM,  &s_Moves_Galen_00_6 },
    { -1, -1, MAP_VILLAGE,     &s_Moves_Galen_00_7 },
    { -1, -1, MAP_VILLAGE,     &s_Moves_Galen_00_8 },
    { 21,  0, MAP_VILLAGE,     &s_Moves_Galen_00_9 },
    { -1, -1, MAP_VESTA_FARM,  &s_Moves_Galen_00_10 },
    { -1, -1, MAP_LAKE,        &s_Moves_Galen_00_11 },
    { -1, -1, MAP_GALEN_HOUSE, &s_Moves_Galen_00_12 },
};

/* ---- Routine 1: Saturday ---- */

static const NpcMoveStep s_Steps_Galen_01_0[] = {
    {   96,    88, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Galen_01_0 = { s_Steps_Galen_01_0, ARRAY_COUNT(s_Steps_Galen_01_0) };

static const NpcMoveStep s_Steps_Galen_01_1[] = {
    {  520,   240, DIR_KEEP,  0,  -1 },
    {  520,   264, DIR_KEEP,  0,  -1 },
    {  632,   264, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Galen_01_1 = { s_Steps_Galen_01_1, ARRAY_COUNT(s_Steps_Galen_01_1) };

static const NpcMoveStep s_Steps_Galen_01_2[] = {
    {  632,   264, DIR_RIGHT, 0,  10 },
    {  608,   264, DIR_LEFT,  0,  10 },
};
static const NpcMoves s_Moves_Galen_01_2 = { s_Steps_Galen_01_2, ARRAY_COUNT(s_Steps_Galen_01_2) };

static const NpcMoveStep s_Steps_Galen_01_3[] = {
    {  632,   264, DIR_KEEP,  0,  -1 },
    {  520,   264, DIR_KEEP,  0,  -1 },
    {  520,   240, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Galen_01_3 = { s_Steps_Galen_01_3, ARRAY_COUNT(s_Steps_Galen_01_3) };

static const NpcMoveStep s_Steps_Galen_01_4[] = {
    {   96,    88, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Galen_01_4 = { s_Steps_Galen_01_4, ARRAY_COUNT(s_Steps_Galen_01_4) };

static const RouteEntry s_Route_Galen_01_Saturday[] = {
    {  6,  0, MAP_GALEN_HOUSE, &s_Moves_Galen_01_0 },
    {  7,  0, MAP_LAKE,        &s_Moves_Galen_01_1 },
    { -1, -1, MAP_LAKE,        &s_Moves_Galen_01_2 },
    { 11,  0, MAP_LAKE,        &s_Moves_Galen_01_3 },
    { -1, -1, MAP_GALEN_HOUSE, &s_Moves_Galen_01_4 },
};

/* ---- Routine 2: festival or storm ---- */

static const NpcMoveStep s_Steps_Galen_02_0[] = {
    {   96,    88, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Galen_02_0 = { s_Steps_Galen_02_0, ARRAY_COUNT(s_Steps_Galen_02_0) };

static const RouteEntry s_Route_Galen_02_FestivalOrStorm[] = {
    { -1, -1, MAP_GALEN_HOUSE, &s_Moves_Galen_02_0 },
};

/* ---- Routine 3: any day, the player has a child ---- */

static const NpcMoveStep s_Steps_Galen_03_0[] = {
    {   96,    88, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Galen_03_0 = { s_Steps_Galen_03_0, ARRAY_COUNT(s_Steps_Galen_03_0) };

static const NpcMoveStep s_Steps_Galen_03_1[] = {
    {  520,   240, DIR_KEEP,  0,  -1 },
    {  520,   264, DIR_KEEP,  0,  -1 },
    {  632,   264, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Galen_03_1 = { s_Steps_Galen_03_1, ARRAY_COUNT(s_Steps_Galen_03_1) };

static const NpcMoveStep s_Steps_Galen_03_2[] = {
    {  632,   264, DIR_RIGHT, 0,  10 },
    {  608,   264, DIR_LEFT,  0,  10 },
};
static const NpcMoves s_Moves_Galen_03_2 = { s_Steps_Galen_03_2, ARRAY_COUNT(s_Steps_Galen_03_2) };

static const NpcMoveStep s_Steps_Galen_03_3[] = {
    {  632,   264, DIR_KEEP,  0,  -1 },
    {  520,   264, DIR_KEEP,  0,  -1 },
    {  520,   240, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Galen_03_3 = { s_Steps_Galen_03_3, ARRAY_COUNT(s_Steps_Galen_03_3) };

static const NpcMoveStep s_Steps_Galen_03_4[] = {
    {   96,    88, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Galen_03_4 = { s_Steps_Galen_03_4, ARRAY_COUNT(s_Steps_Galen_03_4) };

static const RouteEntry s_Route_Galen_03_Any[] = {
    {  6,  0, MAP_GALEN_HOUSE, &s_Moves_Galen_03_0 },
    {  7,  0, MAP_LAKE,        &s_Moves_Galen_03_1 },
    { -1, -1, MAP_LAKE,        &s_Moves_Galen_03_2 },
    { 11,  0, MAP_LAKE,        &s_Moves_Galen_03_3 },
    { -1, -1, MAP_GALEN_HOUSE, &s_Moves_Galen_03_4 },
};

/* ---- Routine 4: festival or storm, the player has a child ---- */

static const NpcMoveStep s_Steps_Galen_04_0[] = {
    {   96,    88, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Galen_04_0 = { s_Steps_Galen_04_0, ARRAY_COUNT(s_Steps_Galen_04_0) };

static const RouteEntry s_Route_Galen_04_FestivalOrStorm[] = {
    { -1, -1, MAP_GALEN_HOUSE, &s_Moves_Galen_04_0 },
};

extern const ScheduleVariant s_Schedule_Galen[] = {
    { s_Route_Galen_00_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_ANY, SCHED_NORMAL,     SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Galen_00_Any) },
    { s_Route_Galen_01_Saturday,        SCHED_DAY_SATURDAY,          SCHED_WEATHER_ANY, SCHED_NORMAL,     SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Galen_01_Saturday) },
    { s_Route_Galen_02_FestivalOrStorm, SCHED_DAY_FESTIVAL_OR_STORM, SCHED_WEATHER_ANY, SCHED_NORMAL,     SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Galen_02_FestivalOrStorm) },
    { s_Route_Galen_03_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_ANY, SCHED_CHILD_BORN, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Galen_03_Any) },
    { s_Route_Galen_04_FestivalOrStorm, SCHED_DAY_FESTIVAL_OR_STORM, SCHED_WEATHER_ANY, SCHED_CHILD_BORN, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Galen_04_FestivalOrStorm) },
    { NULL },
};
