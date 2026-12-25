/*
 * Schedule of the child, first stage (affection up to 0xF0) (ENTITY_CHILD, 0x01); see include/game/human_npc.h.
 */

#include "game/human_npc.h"

/* ---- Routine 0: any day, dry ---- */

static const NpcMoveStep s_Steps_ChildStage0_00_0[] = {
    {  104,   144, DIR_LEFT,  0,  15 },
    {  168,   144, DIR_RIGHT, 0,  15 },
};
static const NpcMoves s_Moves_ChildStage0_00_0 = { s_Steps_ChildStage0_00_0, ARRAY_COUNT(s_Steps_ChildStage0_00_0) };

static const NpcMoveStep s_Steps_ChildStage0_00_1[] = {
    {  404,   528, DIR_KEEP,  0,  -1 },
    {  404,   552, DIR_KEEP,  0,  -1 },
    {  616,   552, DIR_KEEP,  0,  -1 },
    {  616,   656, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_ChildStage0_00_1 = { s_Steps_ChildStage0_00_1, ARRAY_COUNT(s_Steps_ChildStage0_00_1) };

static const NpcMoveStep s_Steps_ChildStage0_00_2[] = {
    { 1128,     0, DIR_KEEP,  0,  -1 },
    { 1128,   280, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1544,   296, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_ChildStage0_00_2 = { s_Steps_ChildStage0_00_2, ARRAY_COUNT(s_Steps_ChildStage0_00_2) };

static const NpcMoveStep s_Steps_ChildStage0_00_3[] = {
    {  -16,   296, DIR_KEEP,  0,  -1 },
    {  112,   296, DIR_KEEP,  0,  -1 },
    {  112,   264, DIR_KEEP,  0,  -1 },
    {  552,   264, DIR_KEEP,  0,  -1 },
    {  552,   104, DIR_KEEP,  0,  -1 },
    {  440,   104, DIR_KEEP,  0,  -1 },
    {  440,   160, DIR_KEEP,  0,  -1 },
    {  368,   160, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_ChildStage0_00_3 = { s_Steps_ChildStage0_00_3, ARRAY_COUNT(s_Steps_ChildStage0_00_3) };

static const NpcMoveStep s_Steps_ChildStage0_00_4[] = {
    {  368,   160, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_ChildStage0_00_4 = { s_Steps_ChildStage0_00_4, ARRAY_COUNT(s_Steps_ChildStage0_00_4) };

static const NpcMoveStep s_Steps_ChildStage0_00_5[] = {
    {  368,   160, DIR_KEEP,  0,  -1 },
    {  440,   160, DIR_KEEP,  0,  -1 },
    {  440,   104, DIR_KEEP,  0,  -1 },
    {  552,   104, DIR_KEEP,  0,  -1 },
    {  552,   264, DIR_KEEP,  0,  -1 },
    {  112,   264, DIR_KEEP,  0,  -1 },
    {  112,   296, DIR_KEEP,  0,  -1 },
    {  -16,   296, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_ChildStage0_00_5 = { s_Steps_ChildStage0_00_5, ARRAY_COUNT(s_Steps_ChildStage0_00_5) };

static const NpcMoveStep s_Steps_ChildStage0_00_6[] = {
    { 1544,   296, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1128,   280, DIR_KEEP,  0,  -1 },
    { 1128,     0, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_ChildStage0_00_6 = { s_Steps_ChildStage0_00_6, ARRAY_COUNT(s_Steps_ChildStage0_00_6) };

static const NpcMoveStep s_Steps_ChildStage0_00_7[] = {
    {  616,   656, DIR_KEEP,  0,  -1 },
    {  616,   552, DIR_KEEP,  0,  -1 },
    {  404,   552, DIR_KEEP,  0,  -1 },
    {  404,   528, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_ChildStage0_00_7 = { s_Steps_ChildStage0_00_7, ARRAY_COUNT(s_Steps_ChildStage0_00_7) };

static const NpcMoveStep s_Steps_ChildStage0_00_8[] = {
    {  104,   144, DIR_LEFT,  0,  15 },
    {  168,   144, DIR_RIGHT, 0,  15 },
};
static const NpcMoves s_Moves_ChildStage0_00_8 = { s_Steps_ChildStage0_00_8, ARRAY_COUNT(s_Steps_ChildStage0_00_8) };

static const NpcMoveStep s_Steps_ChildStage0_00_9[] = {
    {   20,    72, DIR_DOWN,  3,  -1 },
};
static const NpcMoves s_Moves_ChildStage0_00_9 = { s_Steps_ChildStage0_00_9, ARRAY_COUNT(s_Steps_ChildStage0_00_9) };

static const RouteEntry s_Route_ChildStage0_00_Any[] = {
    {  6,  0, MAP_HOME,       &s_Moves_ChildStage0_00_0 },
    { 10,  5, MAP_FARM,       &s_Moves_ChildStage0_00_1 },
    { -1, -1, MAP_VILLAGE,    &s_Moves_ChildStage0_00_2 },
    { -1, -1, MAP_VESTA_FARM, &s_Moves_ChildStage0_00_3 },
    { -1, -1, MAP_VESTA_FARM, &s_Moves_ChildStage0_00_4 },
    { 17,  0, MAP_VESTA_FARM, &s_Moves_ChildStage0_00_5 },
    { -1, -1, MAP_VILLAGE,    &s_Moves_ChildStage0_00_6 },
    { -1, -1, MAP_FARM,       &s_Moves_ChildStage0_00_7 },
    { -1, -1, MAP_HOME,       &s_Moves_ChildStage0_00_8 },
    { 21,  0, MAP_HOME,       &s_Moves_ChildStage0_00_9 },
};

/* ---- Routine 1: any day, rain or snow ---- */

static const NpcMoveStep s_Steps_ChildStage0_01_0[] = {
    {  104,   144, DIR_LEFT,  0,  15 },
    {  168,   144, DIR_RIGHT, 0,  15 },
};
static const NpcMoves s_Moves_ChildStage0_01_0 = { s_Steps_ChildStage0_01_0, ARRAY_COUNT(s_Steps_ChildStage0_01_0) };

static const NpcMoveStep s_Steps_ChildStage0_01_1[] = {
    {   20,    72, DIR_DOWN,  3,  -1 },
};
static const NpcMoves s_Moves_ChildStage0_01_1 = { s_Steps_ChildStage0_01_1, ARRAY_COUNT(s_Steps_ChildStage0_01_1) };

static const RouteEntry s_Route_ChildStage0_01_Any[] = {
    {  6,  0, MAP_HOME, &s_Moves_ChildStage0_01_0 },
    { 21,  0, MAP_HOME, &s_Moves_ChildStage0_01_1 },
};

/* ---- Routine 2: Sunday, dry ---- */

static const NpcMoveStep s_Steps_ChildStage0_02_0[] = {
    {  104,   144, DIR_LEFT,  0,  15 },
    {  168,   144, DIR_RIGHT, 0,  15 },
};
static const NpcMoves s_Moves_ChildStage0_02_0 = { s_Steps_ChildStage0_02_0, ARRAY_COUNT(s_Steps_ChildStage0_02_0) };

static const NpcMoveStep s_Steps_ChildStage0_02_1[] = {
    {  404,   528, DIR_KEEP,  0,  -1 },
    {  404,   552, DIR_KEEP,  0,  -1 },
    {  616,   552, DIR_KEEP,  0,  -1 },
    {  616,   504, DIR_KEEP,  0,  -1 },
    {  584,   504, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_ChildStage0_02_1 = { s_Steps_ChildStage0_02_1, ARRAY_COUNT(s_Steps_ChildStage0_02_1) };

static const NpcMoveStep s_Steps_ChildStage0_02_2[] = {
    {  584,   504, DIR_UP,    0,  20 },
    {  616,   504, DIR_UP,    0,  20 },
};
static const NpcMoves s_Moves_ChildStage0_02_2 = { s_Steps_ChildStage0_02_2, ARRAY_COUNT(s_Steps_ChildStage0_02_2) };

static const NpcMoveStep s_Steps_ChildStage0_02_3[] = {
    {  584,   504, DIR_KEEP,  0,  -1 },
    {  616,   504, DIR_KEEP,  0,  -1 },
    {  616,   552, DIR_KEEP,  0,  -1 },
    {  404,   552, DIR_KEEP,  0,  -1 },
    {  404,   528, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_ChildStage0_02_3 = { s_Steps_ChildStage0_02_3, ARRAY_COUNT(s_Steps_ChildStage0_02_3) };

static const NpcMoveStep s_Steps_ChildStage0_02_4[] = {
    {  104,   144, DIR_LEFT,  0,  15 },
    {  168,   144, DIR_RIGHT, 0,  15 },
};
static const NpcMoves s_Moves_ChildStage0_02_4 = { s_Steps_ChildStage0_02_4, ARRAY_COUNT(s_Steps_ChildStage0_02_4) };

static const NpcMoveStep s_Steps_ChildStage0_02_5[] = {
    {   20,    72, DIR_DOWN,  3,  -1 },
};
static const NpcMoves s_Moves_ChildStage0_02_5 = { s_Steps_ChildStage0_02_5, ARRAY_COUNT(s_Steps_ChildStage0_02_5) };

static const RouteEntry s_Route_ChildStage0_02_Sunday[] = {
    {  6,  0, MAP_HOME, &s_Moves_ChildStage0_02_0 },
    { 10,  0, MAP_FARM, &s_Moves_ChildStage0_02_1 },
    { -1, -1, MAP_FARM, &s_Moves_ChildStage0_02_2 },
    { 17,  0, MAP_FARM, &s_Moves_ChildStage0_02_3 },
    { -1, -1, MAP_HOME, &s_Moves_ChildStage0_02_4 },
    { 21,  0, MAP_HOME, &s_Moves_ChildStage0_02_5 },
};

/* ---- Routine 3: Sunday, rain or snow ---- */

static const NpcMoveStep s_Steps_ChildStage0_03_0[] = {
    {  104,   144, DIR_LEFT,  0,  15 },
    {  168,   144, DIR_RIGHT, 0,  15 },
};
static const NpcMoves s_Moves_ChildStage0_03_0 = { s_Steps_ChildStage0_03_0, ARRAY_COUNT(s_Steps_ChildStage0_03_0) };

static const NpcMoveStep s_Steps_ChildStage0_03_1[] = {
    {   20,    72, DIR_DOWN,  3,  -1 },
};
static const NpcMoves s_Moves_ChildStage0_03_1 = { s_Steps_ChildStage0_03_1, ARRAY_COUNT(s_Steps_ChildStage0_03_1) };

static const RouteEntry s_Route_ChildStage0_03_Sunday[] = {
    {  6,  0, MAP_HOME, &s_Moves_ChildStage0_03_0 },
    { 21,  0, MAP_HOME, &s_Moves_ChildStage0_03_1 },
};

/* ---- Routine 4: festival or storm ---- */

static const NpcMoveStep s_Steps_ChildStage0_04_0[] = {
    {  104,   144, DIR_LEFT,  0,  15 },
    {  168,   144, DIR_RIGHT, 0,  15 },
};
static const NpcMoves s_Moves_ChildStage0_04_0 = { s_Steps_ChildStage0_04_0, ARRAY_COUNT(s_Steps_ChildStage0_04_0) };

static const NpcMoveStep s_Steps_ChildStage0_04_1[] = {
    {   20,    72, DIR_DOWN,  3,  -1 },
};
static const NpcMoves s_Moves_ChildStage0_04_1 = { s_Steps_ChildStage0_04_1, ARRAY_COUNT(s_Steps_ChildStage0_04_1) };

static const RouteEntry s_Route_ChildStage0_04_FestivalOrStorm[] = {
    {  6,  0, MAP_HOME, &s_Moves_ChildStage0_04_0 },
    { 21,  0, MAP_HOME, &s_Moves_ChildStage0_04_1 },
};

extern const ScheduleVariant s_Schedule_ChildStage0[] = {
    { s_Route_ChildStage0_00_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_DRY, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_ChildStage0_00_Any) },
    { s_Route_ChildStage0_01_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_WET, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_ChildStage0_01_Any) },
    { s_Route_ChildStage0_02_Sunday,          SCHED_DAY_SUNDAY,            SCHED_WEATHER_DRY, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_ChildStage0_02_Sunday) },
    { s_Route_ChildStage0_03_Sunday,          SCHED_DAY_SUNDAY,            SCHED_WEATHER_WET, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_ChildStage0_03_Sunday) },
    { s_Route_ChildStage0_04_FestivalOrStorm, SCHED_DAY_FESTIVAL_OR_STORM, SCHED_WEATHER_ANY, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_ChildStage0_04_FestivalOrStorm) },
    { NULL },
};
