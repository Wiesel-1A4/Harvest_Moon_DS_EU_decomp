/*
 * Schedule of Kate once the player has a child (ENTITY_KATE, 0x0B); see include/game/human_npc.h.
 */

#include "game/human_npc.h"

/* ---- Routine 0: any day ---- */

static const NpcMoveStep s_Steps_KateWithChild_00_0[] = {
    {  184,   144, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_KateWithChild_00_0 = { s_Steps_KateWithChild_00_0, ARRAY_COUNT(s_Steps_KateWithChild_00_0) };

static const NpcMoveStep s_Steps_KateWithChild_00_1[] = {
    {  168,    80, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_KateWithChild_00_1 = { s_Steps_KateWithChild_00_1, ARRAY_COUNT(s_Steps_KateWithChild_00_1) };

static const NpcMoveStep s_Steps_KateWithChild_00_2[] = {
    {  656,   192, DIR_KEEP,  0,  -1 },
    {  656,   288, DIR_KEEP,  0,  -1 },
    {  488,   288, DIR_KEEP,  0,  -1 },
    {  488,   256, DIR_KEEP,  0,  -1 },
    {  256,   256, DIR_KEEP,  0,  -1 },
    {  256,     0, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_KateWithChild_00_2 = { s_Steps_KateWithChild_00_2, ARRAY_COUNT(s_Steps_KateWithChild_00_2) };

static const NpcMoveStep s_Steps_KateWithChild_00_3[] = {
    {  256,   656, DIR_KEEP,  0,  -1 },
    {  256,   304, DIR_KEEP,  0,  -1 },
    {  300,   304, DIR_KEEP,  0,  -1 },
    {  300,   208, DIR_KEEP,  0,  -1 },
    {  256,   208, DIR_KEEP,  0,  -1 },
    {  256,   192, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_KateWithChild_00_3 = { s_Steps_KateWithChild_00_3, ARRAY_COUNT(s_Steps_KateWithChild_00_3) };

static const NpcMoveStep s_Steps_KateWithChild_00_4[] = {
    {  112,   248, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_KateWithChild_00_4 = { s_Steps_KateWithChild_00_4, ARRAY_COUNT(s_Steps_KateWithChild_00_4) };

static const NpcMoveStep s_Steps_KateWithChild_00_5[] = {
    {  256,   192, DIR_KEEP,  0,  -1 },
    {  256,   208, DIR_KEEP,  0,  -1 },
    {  300,   208, DIR_KEEP,  0,  -1 },
    {  300,   304, DIR_KEEP,  0,  -1 },
    {  256,   304, DIR_KEEP,  0,  -1 },
    {  256,   656, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_KateWithChild_00_5 = { s_Steps_KateWithChild_00_5, ARRAY_COUNT(s_Steps_KateWithChild_00_5) };

static const NpcMoveStep s_Steps_KateWithChild_00_6[] = {
    {  256,     0, DIR_KEEP,  0,  -1 },
    {  256,   256, DIR_KEEP,  0,  -1 },
    {  488,   256, DIR_KEEP,  0,  -1 },
    {  488,   288, DIR_KEEP,  0,  -1 },
    {  656,   288, DIR_KEEP,  0,  -1 },
    {  656,   192, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_KateWithChild_00_6 = { s_Steps_KateWithChild_00_6, ARRAY_COUNT(s_Steps_KateWithChild_00_6) };

static const NpcMoveStep s_Steps_KateWithChild_00_7[] = {
    {  168,    80, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_KateWithChild_00_7 = { s_Steps_KateWithChild_00_7, ARRAY_COUNT(s_Steps_KateWithChild_00_7) };

static const NpcMoveStep s_Steps_KateWithChild_00_8[] = {
    {  184,   144, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_KateWithChild_00_8 = { s_Steps_KateWithChild_00_8, ARRAY_COUNT(s_Steps_KateWithChild_00_8) };

static const RouteEntry s_Route_KateWithChild_00_Any[] = {
    {  6,  0, MAP_GRANT_HOUSE_BEDROOM, &s_Moves_KateWithChild_00_0 },
    {  9,  0, MAP_GRANT_HOUSE,         &s_Moves_KateWithChild_00_1 },
    { 13,  0, MAP_VILLAGE,             &s_Moves_KateWithChild_00_2 },
    { -1, -1, MAP_VILLA_FRONT,         &s_Moves_KateWithChild_00_3 },
    { -1, -1, MAP_VILLA_HALL,          &s_Moves_KateWithChild_00_4 },
    { 18,  5, MAP_VILLA_FRONT,         &s_Moves_KateWithChild_00_5 },
    { -1, -1, MAP_VILLAGE,             &s_Moves_KateWithChild_00_6 },
    { -1, -1, MAP_GRANT_HOUSE,         &s_Moves_KateWithChild_00_7 },
    { 21,  0, MAP_GRANT_HOUSE_BEDROOM, &s_Moves_KateWithChild_00_8 },
};

/* ---- Routine 1: Friday ---- */

static const NpcMoveStep s_Steps_KateWithChild_01_0[] = {
    {  184,   144, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_KateWithChild_01_0 = { s_Steps_KateWithChild_01_0, ARRAY_COUNT(s_Steps_KateWithChild_01_0) };

static const NpcMoveStep s_Steps_KateWithChild_01_1[] = {
    {  168,    80, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_KateWithChild_01_1 = { s_Steps_KateWithChild_01_1, ARRAY_COUNT(s_Steps_KateWithChild_01_1) };

static const NpcMoveStep s_Steps_KateWithChild_01_2[] = {
    {  656,   192, DIR_KEEP,  0,  -1 },
    {  656,   288, DIR_KEEP,  0,  -1 },
    {  720,   288, DIR_KEEP,  0,  -1 },
    {  720,   264, DIR_KEEP,  0,  -1 },
    {  804,   264, DIR_KEEP,  0,  -1 },
    {  804,   432, DIR_KEEP,  0,  -1 },
    {  752,   432, DIR_KEEP,  0,  -1 },
    {  752,   496, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
    { 1000,   472, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_KateWithChild_01_2 = { s_Steps_KateWithChild_01_2, ARRAY_COUNT(s_Steps_KateWithChild_01_2) };

static const NpcMoveStep s_Steps_KateWithChild_01_3[] = {
    {   96,   128, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_KateWithChild_01_3 = { s_Steps_KateWithChild_01_3, ARRAY_COUNT(s_Steps_KateWithChild_01_3) };

static const NpcMoveStep s_Steps_KateWithChild_01_4[] = {
    { 1000,   472, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
    {  752,   496, DIR_KEEP,  0,  -1 },
    {  752,   432, DIR_KEEP,  0,  -1 },
    {  804,   432, DIR_KEEP,  0,  -1 },
    {  804,   264, DIR_KEEP,  0,  -1 },
    {  720,   264, DIR_KEEP,  0,  -1 },
    {  720,   288, DIR_KEEP,  0,  -1 },
    {  656,   288, DIR_KEEP,  0,  -1 },
    {  656,   192, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_KateWithChild_01_4 = { s_Steps_KateWithChild_01_4, ARRAY_COUNT(s_Steps_KateWithChild_01_4) };

static const NpcMoveStep s_Steps_KateWithChild_01_5[] = {
    {  184,   144, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_KateWithChild_01_5 = { s_Steps_KateWithChild_01_5, ARRAY_COUNT(s_Steps_KateWithChild_01_5) };

static const RouteEntry s_Route_KateWithChild_01_Friday[] = {
    {  6,  0, MAP_GRANT_HOUSE_BEDROOM, &s_Moves_KateWithChild_01_0 },
    {  9,  0, MAP_GRANT_HOUSE,         &s_Moves_KateWithChild_01_1 },
    { 14,  0, MAP_VILLAGE,             &s_Moves_KateWithChild_01_2 },
    { -1, -1, MAP_INN_KITCHEN,         &s_Moves_KateWithChild_01_3 },
    { 20,  0, MAP_VILLAGE,             &s_Moves_KateWithChild_01_4 },
    { -1, -1, MAP_GRANT_HOUSE_BEDROOM, &s_Moves_KateWithChild_01_5 },
};

/* ---- Routine 2: festival or storm ---- */

static const NpcMoveStep s_Steps_KateWithChild_02_0[] = {
    {  184,   144, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_KateWithChild_02_0 = { s_Steps_KateWithChild_02_0, ARRAY_COUNT(s_Steps_KateWithChild_02_0) };

static const RouteEntry s_Route_KateWithChild_02_FestivalOrStorm[] = {
    {  6,  0, MAP_GRANT_HOUSE_BEDROOM, &s_Moves_KateWithChild_02_0 },
};

extern const ScheduleVariant s_Schedule_KateWithChild[] = {
    { s_Route_KateWithChild_00_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_ANY, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_KateWithChild_00_Any) },
    { s_Route_KateWithChild_01_Friday,          SCHED_DAY_FRIDAY,            SCHED_WEATHER_ANY, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_KateWithChild_01_Friday) },
    { s_Route_KateWithChild_02_FestivalOrStorm, SCHED_DAY_FESTIVAL_OR_STORM, SCHED_WEATHER_ANY, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_KateWithChild_02_FestivalOrStorm) },
    { NULL },
};
