/*
 * Schedule of Romana (ENTITY_ROMANA, 0x05); see include/game/human_npc.h.
 */

#include "game/human_npc.h"

/* ---- Routine 0: any day, dry ---- */

static const NpcMoveStep s_Steps_Romana_00_0[] = {
    {  200,   112, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Romana_00_0 = { s_Steps_Romana_00_0, ARRAY_COUNT(s_Steps_Romana_00_0) };

static const NpcMoveStep s_Steps_Romana_00_1[] = {
    {  344,   160, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Romana_00_1 = { s_Steps_Romana_00_1, ARRAY_COUNT(s_Steps_Romana_00_1) };

static const NpcMoveStep s_Steps_Romana_00_2[] = {
    {  256,   192, DIR_KEEP,  0,  -1 },
    {  256,   208, DIR_KEEP,  0,  -1 },
    {  400,   208, DIR_KEEP,  0,  -1 },
    {  400,   224, DIR_KEEP,  0,  -1 },
    {  424,   224, DIR_KEEP,  0,  -1 },
    {  424,   280, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Romana_00_2 = { s_Steps_Romana_00_2, ARRAY_COUNT(s_Steps_Romana_00_2) };

static const NpcMoveStep s_Steps_Romana_00_3[] = {
    {  424,   280, DIR_DOWN,  0,   5 },
    {  424,   224, DIR_UP,    0,   5 },
};
static const NpcMoves s_Moves_Romana_00_3 = { s_Steps_Romana_00_3, ARRAY_COUNT(s_Steps_Romana_00_3) };

static const NpcMoveStep s_Steps_Romana_00_4[] = {
    {  424,   280, DIR_KEEP,  0,  -1 },
    {  424,   224, DIR_KEEP,  0,  -1 },
    {  400,   224, DIR_KEEP,  0,  -1 },
    {  400,   208, DIR_KEEP,  0,  -1 },
    {  256,   208, DIR_KEEP,  0,  -1 },
    {  256,   192, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Romana_00_4 = { s_Steps_Romana_00_4, ARRAY_COUNT(s_Steps_Romana_00_4) };

static const NpcMoveStep s_Steps_Romana_00_5[] = {
    {  200,   112, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Romana_00_5 = { s_Steps_Romana_00_5, ARRAY_COUNT(s_Steps_Romana_00_5) };

static const RouteEntry s_Route_Romana_00_Any[] = {
    {  6,  0, MAP_ROMANA_ROOM, &s_Moves_Romana_00_0 },
    {  8,  0, MAP_VILLA_HALL,  &s_Moves_Romana_00_1 },
    { 15,  0, MAP_VILLA_FRONT, &s_Moves_Romana_00_2 },
    { -1, -1, MAP_VILLA_FRONT, &s_Moves_Romana_00_3 },
    { 19,  0, MAP_VILLA_FRONT, &s_Moves_Romana_00_4 },
    { -1, -1, MAP_ROMANA_ROOM, &s_Moves_Romana_00_5 },
};

/* ---- Routine 1: any day, rain or snow ---- */

static const NpcMoveStep s_Steps_Romana_01_0[] = {
    {  200,   112, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Romana_01_0 = { s_Steps_Romana_01_0, ARRAY_COUNT(s_Steps_Romana_01_0) };

static const NpcMoveStep s_Steps_Romana_01_1[] = {
    {  344,   160, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Romana_01_1 = { s_Steps_Romana_01_1, ARRAY_COUNT(s_Steps_Romana_01_1) };

static const NpcMoveStep s_Steps_Romana_01_2[] = {
    {  200,   112, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Romana_01_2 = { s_Steps_Romana_01_2, ARRAY_COUNT(s_Steps_Romana_01_2) };

static const RouteEntry s_Route_Romana_01_Any[] = {
    {  6,  0, MAP_ROMANA_ROOM, &s_Moves_Romana_01_0 },
    {  9, 30, MAP_VILLA_HALL,  &s_Moves_Romana_01_1 },
    { 19,  0, MAP_ROMANA_ROOM, &s_Moves_Romana_01_2 },
};

/* ---- Routine 2: Saturday ---- */

static const NpcMoveStep s_Steps_Romana_02_0[] = {
    {  200,   112, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Romana_02_0 = { s_Steps_Romana_02_0, ARRAY_COUNT(s_Steps_Romana_02_0) };

static const NpcMoveStep s_Steps_Romana_02_1[] = {
    {  344,   160, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Romana_02_1 = { s_Steps_Romana_02_1, ARRAY_COUNT(s_Steps_Romana_02_1) };

static const NpcMoveStep s_Steps_Romana_02_2[] = {
    {  200,   112, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Romana_02_2 = { s_Steps_Romana_02_2, ARRAY_COUNT(s_Steps_Romana_02_2) };

static const RouteEntry s_Route_Romana_02_Saturday[] = {
    {  6,  0, MAP_ROMANA_ROOM, &s_Moves_Romana_02_0 },
    { 13, 30, MAP_VILLA_HALL,  &s_Moves_Romana_02_1 },
    { 19,  0, MAP_ROMANA_ROOM, &s_Moves_Romana_02_2 },
};

/* ---- Routine 3: festival or storm ---- */

static const NpcMoveStep s_Steps_Romana_03_0[] = {
    {  200,   112, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Romana_03_0 = { s_Steps_Romana_03_0, ARRAY_COUNT(s_Steps_Romana_03_0) };

static const RouteEntry s_Route_Romana_03_FestivalOrStorm[] = {
    {  6,  0, MAP_ROMANA_ROOM, &s_Moves_Romana_03_0 },
};

extern const ScheduleVariant s_Schedule_Romana[] = {
    { s_Route_Romana_00_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_DRY, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Romana_00_Any) },
    { s_Route_Romana_01_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_WET, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Romana_01_Any) },
    { s_Route_Romana_02_Saturday,        SCHED_DAY_SATURDAY,          SCHED_WEATHER_ANY, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Romana_02_Saturday) },
    { s_Route_Romana_03_FestivalOrStorm, SCHED_DAY_FESTIVAL_OR_STORM, SCHED_WEATHER_ANY, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Romana_03_FestivalOrStorm) },
    { NULL },
};
