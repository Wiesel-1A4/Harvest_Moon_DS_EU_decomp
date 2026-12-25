/*
 * Schedule of Mimi (ENTITY_MIMI, 0x22); see include/game/human_npc.h.
 */

#include "game/human_npc.h"

/* ---- Routine 0: any day ---- */

static const NpcMoveStep s_Steps_Mimi_00_0[] = {
    {  136,   144, DIR_DOWN,  0,  20 },
    {  136,   192, DIR_DOWN,  0,  20 },
};
static const NpcMoves s_Moves_Mimi_00_0 = { s_Steps_Mimi_00_0, ARRAY_COUNT(s_Steps_Mimi_00_0) };

static const RouteEntry s_Route_Mimi_00_Any[] = {
    {  6,  0, MAP_BARNEY_HOUSE, &s_Moves_Mimi_00_0 },
};

/* ---- Routine 1: Tuesday ---- */

static const NpcMoveStep s_Steps_Mimi_01_0[] = {
    {  136,   144, DIR_DOWN,  0,  20 },
    {  136,   192, DIR_DOWN,  0,  20 },
};
static const NpcMoves s_Moves_Mimi_01_0 = { s_Steps_Mimi_01_0, ARRAY_COUNT(s_Steps_Mimi_01_0) };

static const NpcMoveStep s_Steps_Mimi_01_1[] = {
    { 1072,   392, DIR_KEEP,  0,  -1 },
    { 1072,   512, DIR_KEEP,  0,  -1 },
    {  984,   512, DIR_KEEP,  0,  -1 },
    {  984,   496, DIR_KEEP,  0,  -1 },
    {  832,   496, DIR_KEEP,  0,  -1 },
    {  832,   488, DIR_KEEP,  0,  -1 },
    {  816,   488, DIR_KEEP,  0,  -1 },
    {  816,   400, DIR_KEEP,  0,  -1 },
    {  840,   400, DIR_KEEP,  0,  -1 },
    {  840,   296, DIR_KEEP,  0,  -1 },
    {  824,   296, DIR_KEEP,  0,  -1 },
    {  824,   176, DIR_KEEP,  0,  -1 },
    {  848,   176, DIR_KEEP,  0,  -1 },
    {  848,   168, DIR_KEEP,  0,  -1 },
    {  864,   168, DIR_KEEP,  0,  -1 },
    {  864,   136, DIR_KEEP,  0,  -1 },
    {  880,   136, DIR_KEEP,  0,  -1 },
    {  880,    56, DIR_KEEP,  0,  -1 },
    {  880,    56, DIR_KEEP,  0,  -1 },
    {  860,    56, DIR_KEEP,  0,  -1 },
    {  860,     0, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Mimi_01_1 = { s_Steps_Mimi_01_1, ARRAY_COUNT(s_Steps_Mimi_01_1) };

static const NpcMoveStep s_Steps_Mimi_01_2[] = {
    {  864,   608, DIR_KEEP,  0,  -1 },
    {  864,   192, DIR_KEEP,  0,  -1 },
    { 1024,   192, DIR_KEEP,  0,  -1 },
    { 1024,   168, DIR_KEEP,  0,  -1 },
    { 1168,   168, DIR_KEEP,  0,  -1 },
    { 1168,   136, DIR_KEEP,  0,  -1 },
    { 1232,   136, DIR_KEEP,  0,  -1 },
    { 1232,   112, DIR_KEEP,  0,  -1 },
    { 1296,   112, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Mimi_01_2 = { s_Steps_Mimi_01_2, ARRAY_COUNT(s_Steps_Mimi_01_2) };

static const NpcMoveStep s_Steps_Mimi_01_3[] = {
    {-0x80, -0x80, DIR_KEEP,  3,  -1 },
};
static const NpcMoves s_Moves_Mimi_01_3 = { s_Steps_Mimi_01_3, ARRAY_COUNT(s_Steps_Mimi_01_3) };

static const NpcMoveStep s_Steps_Mimi_01_4[] = {
    { 1296,   112, DIR_KEEP,  0,  -1 },
    { 1232,   112, DIR_KEEP,  0,  -1 },
    { 1232,   136, DIR_KEEP,  0,  -1 },
    { 1168,   136, DIR_KEEP,  0,  -1 },
    { 1168,   168, DIR_KEEP,  0,  -1 },
    { 1024,   168, DIR_KEEP,  0,  -1 },
    { 1024,   192, DIR_KEEP,  0,  -1 },
    {  864,   192, DIR_KEEP,  0,  -1 },
    {  864,   608, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Mimi_01_4 = { s_Steps_Mimi_01_4, ARRAY_COUNT(s_Steps_Mimi_01_4) };

static const NpcMoveStep s_Steps_Mimi_01_5[] = {
    {  860,     0, DIR_KEEP,  0,  -1 },
    {  860,    56, DIR_KEEP,  0,  -1 },
    {  880,    56, DIR_KEEP,  0,  -1 },
    {  880,   136, DIR_KEEP,  0,  -1 },
    {  864,   136, DIR_KEEP,  0,  -1 },
    {  864,   168, DIR_KEEP,  0,  -1 },
    {  848,   168, DIR_KEEP,  0,  -1 },
    {  848,   176, DIR_KEEP,  0,  -1 },
    {  824,   176, DIR_KEEP,  0,  -1 },
    {  824,   296, DIR_KEEP,  0,  -1 },
    {  840,   296, DIR_KEEP,  0,  -1 },
    {  840,   400, DIR_KEEP,  0,  -1 },
    {  816,   400, DIR_KEEP,  0,  -1 },
    {  816,   488, DIR_KEEP,  0,  -1 },
    {  832,   488, DIR_KEEP,  0,  -1 },
    {  832,   496, DIR_KEEP,  0,  -1 },
    {  984,   496, DIR_KEEP,  0,  -1 },
    {  984,   512, DIR_KEEP,  0,  -1 },
    { 1072,   512, DIR_KEEP,  0,  -1 },
    { 1072,   392, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Mimi_01_5 = { s_Steps_Mimi_01_5, ARRAY_COUNT(s_Steps_Mimi_01_5) };

static const NpcMoveStep s_Steps_Mimi_01_6[] = {
    {  136,   144, DIR_DOWN,  0,  20 },
    {  136,   192, DIR_DOWN,  0,  20 },
};
static const NpcMoves s_Moves_Mimi_01_6 = { s_Steps_Mimi_01_6, ARRAY_COUNT(s_Steps_Mimi_01_6) };

static const RouteEntry s_Route_Mimi_01_Tuesday[] = {
    {  6,  0, MAP_BARNEY_HOUSE, &s_Moves_Mimi_01_0 },
    {  9,  5, MAP_LAKE,         &s_Moves_Mimi_01_1 },
    { -1, -1, MAP_VESTA_FARM,   &s_Moves_Mimi_01_2 },
    { -1, -1, MAP_NONE,         &s_Moves_Mimi_01_3 },
    { 18,  5, MAP_VESTA_FARM,   &s_Moves_Mimi_01_4 },
    { -1, -1, MAP_LAKE,         &s_Moves_Mimi_01_5 },
    { -1, -1, MAP_BARNEY_HOUSE, &s_Moves_Mimi_01_6 },
};

/* ---- Routine 2: festival or storm ---- */

static const NpcMoveStep s_Steps_Mimi_02_0[] = {
    {  136,   144, DIR_DOWN,  0,  20 },
    {  136,   192, DIR_DOWN,  0,  20 },
};
static const NpcMoves s_Moves_Mimi_02_0 = { s_Steps_Mimi_02_0, ARRAY_COUNT(s_Steps_Mimi_02_0) };

static const RouteEntry s_Route_Mimi_02_FestivalOrStorm[] = {
    {  6,  0, MAP_BARNEY_HOUSE, &s_Moves_Mimi_02_0 },
};

extern const ScheduleVariant s_Schedule_Mimi[] = {
    { s_Route_Mimi_00_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_ANY, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Mimi_00_Any) },
    { s_Route_Mimi_01_Tuesday,         SCHED_DAY_TUESDAY,           SCHED_WEATHER_ANY, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Mimi_01_Tuesday) },
    { s_Route_Mimi_02_FestivalOrStorm, SCHED_DAY_FESTIVAL_OR_STORM, SCHED_WEATHER_ANY, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Mimi_02_FestivalOrStorm) },
    { NULL },
};
