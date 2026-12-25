/*
 * Schedule of Nina (ENTITY_NINA, 0x15); see include/game/human_npc.h.
 */

#include "game/human_npc.h"

/* ---- Routine 0: any day, dry ---- */

static const NpcMoveStep s_Steps_Nina_00_0[] = {
    {   88,   160, DIR_RIGHT, 0,  10 },
    {  136,   160, DIR_LEFT,  0,  10 },
};
static const NpcMoves s_Moves_Nina_00_0 = { s_Steps_Nina_00_0, ARRAY_COUNT(s_Steps_Nina_00_0) };

static const NpcMoveStep s_Steps_Nina_00_1[] = {
    {  520,   240, DIR_KEEP,  0,  -1 },
    {  520,   264, DIR_KEEP,  0,  -1 },
    {  568,   264, DIR_KEEP,  0,  -1 },
    {  568,   240, DIR_KEEP,  0,  -1 },
    {  592,   240, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Nina_00_1 = { s_Steps_Nina_00_1, ARRAY_COUNT(s_Steps_Nina_00_1) };

static const NpcMoveStep s_Steps_Nina_00_2[] = {
    {  592,   240, DIR_DOWN,  0,  15 },
    {  624,   240, DIR_DOWN,  0,  15 },
};
static const NpcMoves s_Moves_Nina_00_2 = { s_Steps_Nina_00_2, ARRAY_COUNT(s_Steps_Nina_00_2) };

static const NpcMoveStep s_Steps_Nina_00_3[] = {
    {  592,   240, DIR_KEEP,  0,  -1 },
    {  568,   240, DIR_KEEP,  0,  -1 },
    {  568,   264, DIR_KEEP,  0,  -1 },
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
static const NpcMoves s_Moves_Nina_00_3 = { s_Steps_Nina_00_3, ARRAY_COUNT(s_Steps_Nina_00_3) };

static const NpcMoveStep s_Steps_Nina_00_4[] = {
    {  112,   608, DIR_KEEP,  0,  -1 },
    {  112,   296, DIR_KEEP,  0,  -1 },
    {  -16,   296, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Nina_00_4 = { s_Steps_Nina_00_4, ARRAY_COUNT(s_Steps_Nina_00_4) };

static const NpcMoveStep s_Steps_Nina_00_5[] = {
    { 1544,   296, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1296,   280, DIR_KEEP,  0,  -1 },
    { 1296,   608, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Nina_00_5 = { s_Steps_Nina_00_5, ARRAY_COUNT(s_Steps_Nina_00_5) };

static const NpcMoveStep s_Steps_Nina_00_6[] = {
    { 1300,     0, DIR_KEEP,  0,  -1 },
    { 1300,    48, DIR_KEEP,  0,  -1 },
    { 1328,    48, DIR_KEEP,  0,  -1 },
    { 1328,   104, DIR_KEEP,  0,  -1 },
    { 1304,   104, DIR_KEEP,  0,  -1 },
    { 1304,   120, DIR_KEEP,  0,  -1 },
    { 1256,   120, DIR_KEEP,  0,  -1 },
    { 1256,   128, DIR_KEEP,  0,  -1 },
    { 1216,   128, DIR_KEEP,  0,  -1 },
    { 1216,   152, DIR_KEEP,  0,  -1 },
    { 1184,   152, DIR_KEEP,  0,  -1 },
    { 1184,   480, DIR_KEEP,  0,  -1 },
    {  776,   480, DIR_KEEP,  0,  -1 },
    {  776,   456, DIR_KEEP,  0,  -1 },
    {  776,   400, DIR_KEEP,  0,  -1 },
    {  796,   400, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Nina_00_6 = { s_Steps_Nina_00_6, ARRAY_COUNT(s_Steps_Nina_00_6) };

static const NpcMoveStep s_Steps_Nina_00_7[] = {
    {  796,   400, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_Nina_00_7 = { s_Steps_Nina_00_7, ARRAY_COUNT(s_Steps_Nina_00_7) };

static const NpcMoveStep s_Steps_Nina_00_8[] = {
    {  796,   400, DIR_KEEP,  0,  -1 },
    {  776,   400, DIR_KEEP,  0,  -1 },
    {  776,   480, DIR_KEEP,  0,  -1 },
    { 1184,   480, DIR_KEEP,  0,  -1 },
    { 1184,   152, DIR_KEEP,  0,  -1 },
    { 1216,   152, DIR_KEEP,  0,  -1 },
    { 1216,   128, DIR_KEEP,  0,  -1 },
    { 1256,   128, DIR_KEEP,  0,  -1 },
    { 1256,   120, DIR_KEEP,  0,  -1 },
    { 1304,   120, DIR_KEEP,  0,  -1 },
    { 1304,   104, DIR_KEEP,  0,  -1 },
    { 1328,   104, DIR_KEEP,  0,  -1 },
    { 1328,    48, DIR_KEEP,  0,  -1 },
    { 1300,    48, DIR_KEEP,  0,  -1 },
    { 1300,     0, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Nina_00_8 = { s_Steps_Nina_00_8, ARRAY_COUNT(s_Steps_Nina_00_8) };

static const NpcMoveStep s_Steps_Nina_00_9[] = {
    { 1296,   608, DIR_KEEP,  0,  -1 },
    { 1296,   280, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1544,   296, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Nina_00_9 = { s_Steps_Nina_00_9, ARRAY_COUNT(s_Steps_Nina_00_9) };

static const NpcMoveStep s_Steps_Nina_00_10[] = {
    {  -16,   296, DIR_KEEP,  0,  -1 },
    {  112,   296, DIR_KEEP,  0,  -1 },
    {  112,   608, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Nina_00_10 = { s_Steps_Nina_00_10, ARRAY_COUNT(s_Steps_Nina_00_10) };

static const NpcMoveStep s_Steps_Nina_00_11[] = {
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
static const NpcMoves s_Moves_Nina_00_11 = { s_Steps_Nina_00_11, ARRAY_COUNT(s_Steps_Nina_00_11) };

static const NpcMoveStep s_Steps_Nina_00_12[] = {
    {   88,   160, DIR_RIGHT, 0,  10 },
    {  136,   160, DIR_LEFT,  0,  10 },
};
static const NpcMoves s_Moves_Nina_00_12 = { s_Steps_Nina_00_12, ARRAY_COUNT(s_Steps_Nina_00_12) };

static const RouteEntry s_Route_Nina_00_Any[] = {
    {  6,  0, MAP_GALEN_HOUSE, &s_Moves_Nina_00_0 },
    {  7,  5, MAP_LAKE,        &s_Moves_Nina_00_1 },
    { -1, -1, MAP_LAKE,        &s_Moves_Nina_00_2 },
    { 11,  0, MAP_LAKE,        &s_Moves_Nina_00_3 },
    { -1, -1, MAP_VESTA_FARM,  &s_Moves_Nina_00_4 },
    { -1, -1, MAP_VILLAGE,     &s_Moves_Nina_00_5 },
    { -1, -1, MAP_BEACH_ROAD,  &s_Moves_Nina_00_6 },
    { -1, -1, MAP_BEACH_ROAD,  &s_Moves_Nina_00_7 },
    { 19, 30, MAP_BEACH_ROAD,  &s_Moves_Nina_00_8 },
    { -1, -1, MAP_VILLAGE,     &s_Moves_Nina_00_9 },
    { -1, -1, MAP_VESTA_FARM,  &s_Moves_Nina_00_10 },
    { -1, -1, MAP_LAKE,        &s_Moves_Nina_00_11 },
    { -1, -1, MAP_GALEN_HOUSE, &s_Moves_Nina_00_12 },
};

/* ---- Routine 1: any day, rain or snow ---- */

static const NpcMoveStep s_Steps_Nina_01_0[] = {
    {   88,   160, DIR_RIGHT, 0,  10 },
    {  136,   160, DIR_LEFT,  0,  10 },
};
static const NpcMoves s_Moves_Nina_01_0 = { s_Steps_Nina_01_0, ARRAY_COUNT(s_Steps_Nina_01_0) };

static const RouteEntry s_Route_Nina_01_Any[] = {
    {  6,  0, MAP_GALEN_HOUSE, &s_Moves_Nina_01_0 },
};

/* ---- Routine 2: Saturday ---- */

static const NpcMoveStep s_Steps_Nina_02_0[] = {
    {   88,   160, DIR_RIGHT, 0,  10 },
    {  136,   160, DIR_LEFT,  0,  10 },
};
static const NpcMoves s_Moves_Nina_02_0 = { s_Steps_Nina_02_0, ARRAY_COUNT(s_Steps_Nina_02_0) };

static const NpcMoveStep s_Steps_Nina_02_1[] = {
    {  520,   240, DIR_KEEP,  0,  -1 },
    {  520,   264, DIR_KEEP,  0,  -1 },
    {  568,   264, DIR_KEEP,  0,  -1 },
    {  568,   240, DIR_KEEP,  0,  -1 },
    {  592,   240, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Nina_02_1 = { s_Steps_Nina_02_1, ARRAY_COUNT(s_Steps_Nina_02_1) };

static const NpcMoveStep s_Steps_Nina_02_2[] = {
    {  592,   240, DIR_DOWN,  0,  15 },
    {  624,   240, DIR_DOWN,  0,  15 },
};
static const NpcMoves s_Moves_Nina_02_2 = { s_Steps_Nina_02_2, ARRAY_COUNT(s_Steps_Nina_02_2) };

static const NpcMoveStep s_Steps_Nina_02_3[] = {
    {  592,   240, DIR_KEEP,  0,  -1 },
    {  568,   240, DIR_KEEP,  0,  -1 },
    {  568,   264, DIR_KEEP,  0,  -1 },
    {  520,   264, DIR_KEEP,  0,  -1 },
    {  520,   240, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Nina_02_3 = { s_Steps_Nina_02_3, ARRAY_COUNT(s_Steps_Nina_02_3) };

static const NpcMoveStep s_Steps_Nina_02_4[] = {
    {   88,   160, DIR_RIGHT, 0,  10 },
    {  136,   160, DIR_LEFT,  0,  10 },
};
static const NpcMoves s_Moves_Nina_02_4 = { s_Steps_Nina_02_4, ARRAY_COUNT(s_Steps_Nina_02_4) };

static const RouteEntry s_Route_Nina_02_Saturday[] = {
    {  6,  0, MAP_GALEN_HOUSE, &s_Moves_Nina_02_0 },
    {  7,  5, MAP_LAKE,        &s_Moves_Nina_02_1 },
    { -1, -1, MAP_LAKE,        &s_Moves_Nina_02_2 },
    { 11,  0, MAP_LAKE,        &s_Moves_Nina_02_3 },
    { -1, -1, MAP_GALEN_HOUSE, &s_Moves_Nina_02_4 },
};

/* ---- Routine 3: festival or storm ---- */

static const NpcMoveStep s_Steps_Nina_03_0[] = {
    {   88,   160, DIR_RIGHT, 0,  10 },
    {  136,   160, DIR_LEFT,  0,  10 },
};
static const NpcMoves s_Moves_Nina_03_0 = { s_Steps_Nina_03_0, ARRAY_COUNT(s_Steps_Nina_03_0) };

static const RouteEntry s_Route_Nina_03_FestivalOrStorm[] = {
    { -1, -1, MAP_GALEN_HOUSE, &s_Moves_Nina_03_0 },
};

/* ---- Routine 4: day 16 (never selected), the player has a child ---- */

static const NpcMoveStep s_Steps_Nina_04_0[] = {
    {-0x80, -0x80, DIR_KEEP,  3,  -1 },
};
static const NpcMoves s_Moves_Nina_04_0 = { s_Steps_Nina_04_0, ARRAY_COUNT(s_Steps_Nina_04_0) };

static const RouteEntry s_Route_Nina_04_Day16[] = {
    { -1, -1, MAP_NONE, &s_Moves_Nina_04_0 },
};

extern const ScheduleVariant s_Schedule_Nina[] = {
    { s_Route_Nina_00_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_DRY, SCHED_NORMAL,     SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Nina_00_Any) },
    { s_Route_Nina_01_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_WET, SCHED_NORMAL,     SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Nina_01_Any) },
    { s_Route_Nina_02_Saturday,        SCHED_DAY_SATURDAY,          SCHED_WEATHER_ANY, SCHED_NORMAL,     SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Nina_02_Saturday) },
    { s_Route_Nina_03_FestivalOrStorm, SCHED_DAY_FESTIVAL_OR_STORM, SCHED_WEATHER_ANY, SCHED_NORMAL,     SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Nina_03_FestivalOrStorm) },
    { s_Route_Nina_04_Day16,           SCHED_DAY_UNUSED_16,         SCHED_WEATHER_ANY, SCHED_CHILD_BORN, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Nina_04_Day16) },
    { NULL },
};
