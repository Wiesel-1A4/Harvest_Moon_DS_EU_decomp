/*
 * Schedule of Sebastian (ENTITY_SEBASTIAN, 0x06); see include/game/human_npc.h.
 */

#include "game/human_npc.h"

/* ---- Routine 0: any day ---- */

static const NpcMoveStep s_Steps_Sebastian_00_0[] = {
    {  188,   104, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Sebastian_00_0 = { s_Steps_Sebastian_00_0, ARRAY_COUNT(s_Steps_Sebastian_00_0) };

static const NpcMoveStep s_Steps_Sebastian_00_1[] = {
    {  256,   192, DIR_KEEP,  0,  -1 },
    {  256,   208, DIR_KEEP,  0,  -1 },
    {  104,   208, DIR_KEEP,  0,  -1 },
    {  104,   224, DIR_KEEP,  0,  -1 },
    {   88,   224, DIR_KEEP,  0,  -1 },
    {   88,   288, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Sebastian_00_1 = { s_Steps_Sebastian_00_1, ARRAY_COUNT(s_Steps_Sebastian_00_1) };

static const NpcMoveStep s_Steps_Sebastian_00_2[] = {
    {   88,   288, DIR_DOWN,  0,   5 },
    {   88,   224, DIR_UP,    0,   5 },
};
static const NpcMoves s_Moves_Sebastian_00_2 = { s_Steps_Sebastian_00_2, ARRAY_COUNT(s_Steps_Sebastian_00_2) };

static const NpcMoveStep s_Steps_Sebastian_00_3[] = {
    {   88,   288, DIR_KEEP,  0,  -1 },
    {   88,   224, DIR_KEEP,  0,  -1 },
    {  104,   224, DIR_KEEP,  0,  -1 },
    {  104,   208, DIR_KEEP,  0,  -1 },
    {  256,   208, DIR_KEEP,  0,  -1 },
    {  256,   192, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Sebastian_00_3 = { s_Steps_Sebastian_00_3, ARRAY_COUNT(s_Steps_Sebastian_00_3) };

static const NpcMoveStep s_Steps_Sebastian_00_4[] = {
    {  152,   112, DIR_UP,    0,  20 },
    {  200,   112, DIR_UP,    0,  20 },
};
static const NpcMoves s_Moves_Sebastian_00_4 = { s_Steps_Sebastian_00_4, ARRAY_COUNT(s_Steps_Sebastian_00_4) };

static const NpcMoveStep s_Steps_Sebastian_00_5[] = {
    {  188,   104, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Sebastian_00_5 = { s_Steps_Sebastian_00_5, ARRAY_COUNT(s_Steps_Sebastian_00_5) };

static const RouteEntry s_Route_Sebastian_00_Any[] = {
    {  6,  0, MAP_SEBASTIAN_ROOM, &s_Moves_Sebastian_00_0 },
    {  7,  0, MAP_VILLA_FRONT,    &s_Moves_Sebastian_00_1 },
    { -1, -1, MAP_VILLA_FRONT,    &s_Moves_Sebastian_00_2 },
    { 15,  0, MAP_VILLA_FRONT,    &s_Moves_Sebastian_00_3 },
    { -1, -1, MAP_VILLA_0D,       &s_Moves_Sebastian_00_4 },
    { 20,  0, MAP_SEBASTIAN_ROOM, &s_Moves_Sebastian_00_5 },
};

/* ---- Routine 1: Saturday ---- */

static const NpcMoveStep s_Steps_Sebastian_01_0[] = {
    {  188,   104, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Sebastian_01_0 = { s_Steps_Sebastian_01_0, ARRAY_COUNT(s_Steps_Sebastian_01_0) };

static const NpcMoveStep s_Steps_Sebastian_01_1[] = {
    {  136,   104, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Sebastian_01_1 = { s_Steps_Sebastian_01_1, ARRAY_COUNT(s_Steps_Sebastian_01_1) };

static const NpcMoveStep s_Steps_Sebastian_01_2[] = {
    {  280,   240, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_Sebastian_01_2 = { s_Steps_Sebastian_01_2, ARRAY_COUNT(s_Steps_Sebastian_01_2) };

static const NpcMoveStep s_Steps_Sebastian_01_3[] = {
    {  188,   104, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Sebastian_01_3 = { s_Steps_Sebastian_01_3, ARRAY_COUNT(s_Steps_Sebastian_01_3) };

static const RouteEntry s_Route_Sebastian_01_Saturday[] = {
    {  6,  0, MAP_SEBASTIAN_ROOM, &s_Moves_Sebastian_01_0 },
    {  7,  0, MAP_ROMANA_ROOM,    &s_Moves_Sebastian_01_1 },
    { 13, 30, MAP_VILLA_HALL,     &s_Moves_Sebastian_01_2 },
    { 20,  0, MAP_SEBASTIAN_ROOM, &s_Moves_Sebastian_01_3 },
};

/* ---- Routine 2: festival or storm ---- */

static const NpcMoveStep s_Steps_Sebastian_02_0[] = {
    {  188,   104, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Sebastian_02_0 = { s_Steps_Sebastian_02_0, ARRAY_COUNT(s_Steps_Sebastian_02_0) };

static const RouteEntry s_Route_Sebastian_02_FestivalOrStorm[] = {
    {  6,  0, MAP_SEBASTIAN_ROOM, &s_Moves_Sebastian_02_0 },
};

extern const ScheduleVariant s_Schedule_Sebastian[] = {
    { s_Route_Sebastian_00_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_ANY, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Sebastian_00_Any) },
    { s_Route_Sebastian_01_Saturday,        SCHED_DAY_SATURDAY,          SCHED_WEATHER_ANY, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Sebastian_01_Saturday) },
    { s_Route_Sebastian_02_FestivalOrStorm, SCHED_DAY_FESTIVAL_OR_STORM, SCHED_WEATHER_ANY, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Sebastian_02_FestivalOrStorm) },
    { NULL },
};
