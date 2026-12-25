/*
 * Schedule of Daryl (ENTITY_DARYL, 0x16); see include/game/human_npc.h.
 */

#include "game/human_npc.h"

/* ---- Routine 0: any day, dry ---- */

static const NpcMoveStep s_Steps_Daryl_00_0[] = {
    {  176,    96, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Daryl_00_0 = { s_Steps_Daryl_00_0, ARRAY_COUNT(s_Steps_Daryl_00_0) };

static const NpcMoveStep s_Steps_Daryl_00_1[] = {
    {   96,   112, DIR_LEFT,  0,  15 },
    {  160,   112, DIR_RIGHT, 0,  15 },
};
static const NpcMoves s_Moves_Daryl_00_1 = { s_Steps_Daryl_00_1, ARRAY_COUNT(s_Steps_Daryl_00_1) };

static const NpcMoveStep s_Steps_Daryl_00_2[] = {
    {  176,    96, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Daryl_00_2 = { s_Steps_Daryl_00_2, ARRAY_COUNT(s_Steps_Daryl_00_2) };

static const RouteEntry s_Route_Daryl_00_Any[] = {
    {  6,  0, MAP_DARYL_HOUSE,  &s_Moves_Daryl_00_0 },
    { 15,  0, MAP_DARYL_CELLAR, &s_Moves_Daryl_00_1 },
    { 22,  0, MAP_DARYL_HOUSE,  &s_Moves_Daryl_00_2 },
};

/* ---- Routine 1: any day, rain or snow ---- */

static const NpcMoveStep s_Steps_Daryl_01_0[] = {
    {  176,    96, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Daryl_01_0 = { s_Steps_Daryl_01_0, ARRAY_COUNT(s_Steps_Daryl_01_0) };

static const NpcMoveStep s_Steps_Daryl_01_1[] = {
    {  856,   128, DIR_KEEP,  0,  -1 },
    {  856,   136, DIR_KEEP,  0,  -1 },
    {  800,   136, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Daryl_01_1 = { s_Steps_Daryl_01_1, ARRAY_COUNT(s_Steps_Daryl_01_1) };

static const NpcMoveStep s_Steps_Daryl_01_2[] = {
    {  800,   136, DIR_RIGHT, 0,   5 },
    {  856,   136, DIR_LEFT,  0,   5 },
};
static const NpcMoves s_Moves_Daryl_01_2 = { s_Steps_Daryl_01_2, ARRAY_COUNT(s_Steps_Daryl_01_2) };

static const NpcMoveStep s_Steps_Daryl_01_3[] = {
    {  800,   136, DIR_KEEP,  0,  -1 },
    {  856,   136, DIR_KEEP,  0,  -1 },
    {  856,   128, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Daryl_01_3 = { s_Steps_Daryl_01_3, ARRAY_COUNT(s_Steps_Daryl_01_3) };

static const NpcMoveStep s_Steps_Daryl_01_4[] = {
    {   96,   112, DIR_LEFT,  0,  15 },
    {  160,   112, DIR_RIGHT, 0,  15 },
};
static const NpcMoves s_Moves_Daryl_01_4 = { s_Steps_Daryl_01_4, ARRAY_COUNT(s_Steps_Daryl_01_4) };

static const NpcMoveStep s_Steps_Daryl_01_5[] = {
    {  176,    96, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Daryl_01_5 = { s_Steps_Daryl_01_5, ARRAY_COUNT(s_Steps_Daryl_01_5) };

static const RouteEntry s_Route_Daryl_01_Any[] = {
    {  6,  0, MAP_DARYL_HOUSE,  &s_Moves_Daryl_01_0 },
    {  8,  0, MAP_BEACH_ROAD,   &s_Moves_Daryl_01_1 },
    { -1, -1, MAP_BEACH_ROAD,   &s_Moves_Daryl_01_2 },
    { 15,  0, MAP_BEACH_ROAD,   &s_Moves_Daryl_01_3 },
    { -1, -1, MAP_DARYL_CELLAR, &s_Moves_Daryl_01_4 },
    { 22,  0, MAP_DARYL_HOUSE,  &s_Moves_Daryl_01_5 },
};

/* ---- Routine 2: festival or storm ---- */

static const NpcMoveStep s_Steps_Daryl_02_0[] = {
    {  176,    96, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Daryl_02_0 = { s_Steps_Daryl_02_0, ARRAY_COUNT(s_Steps_Daryl_02_0) };

static const RouteEntry s_Route_Daryl_02_FestivalOrStorm[] = {
    {  6,  0, MAP_DARYL_HOUSE, &s_Moves_Daryl_02_0 },
};

extern const ScheduleVariant s_Schedule_Daryl[] = {
    { s_Route_Daryl_00_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_DRY, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Daryl_00_Any) },
    { s_Route_Daryl_01_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_WET, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Daryl_01_Any) },
    { s_Route_Daryl_02_FestivalOrStorm, SCHED_DAY_FESTIVAL_OR_STORM, SCHED_WEATHER_ANY, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Daryl_02_FestivalOrStorm) },
    { NULL },
};
