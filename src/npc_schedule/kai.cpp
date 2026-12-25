/*
 * Schedule of Kai (ENTITY_KAI, 0x28); see include/game/human_npc.h.
 */

#include "game/human_npc.h"

/* ---- Routine 0: summer, dry ---- */

static const NpcMoveStep s_Steps_Kai_00_0[] = {
    {   96,   112, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_Kai_00_0 = { s_Steps_Kai_00_0, ARRAY_COUNT(s_Steps_Kai_00_0) };

static const NpcMoveStep s_Steps_Kai_00_1[] = {
    { 1000,   472, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
    {  656,   496, DIR_KEEP,  0,  -1 },
    {  656,   608, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Kai_00_1 = { s_Steps_Kai_00_1, ARRAY_COUNT(s_Steps_Kai_00_1) };

static const NpcMoveStep s_Steps_Kai_00_2[] = {
    {  648,     0, DIR_KEEP,  0,  -1 },
    {  648,    48, DIR_KEEP,  0,  -1 },
    {  640,    48, DIR_KEEP,  0,  -1 },
    {  640,    80, DIR_KEEP,  0,  -1 },
    {  576,    80, DIR_KEEP,  0,  -1 },
    {  576,   252, DIR_KEEP,  0,  -1 },
    {  568,   252, DIR_KEEP,  0,  -1 },
    {  568,   352, DIR_KEEP,  0,  -1 },
    {  600,   352, DIR_KEEP,  0,  -1 },
    {  600,   376, DIR_KEEP,  0,  -1 },
    {  616,   376, DIR_KEEP,  0,  -1 },
    {  616,   400, DIR_KEEP,  0,  -1 },
    {  632,   400, DIR_KEEP,  0,  -1 },
    {  632,   432, DIR_KEEP,  0,  -1 },
    {  640,   432, DIR_KEEP,  0,  -1 },
    {  640,   456, DIR_KEEP,  0,  -1 },
    {  776,   456, DIR_KEEP,  0,  -1 },
    {  776,   480, DIR_KEEP,  0,  -1 },
    { 1040,   480, DIR_KEEP,  0,  -1 },
    { 1040,   648, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Kai_00_2 = { s_Steps_Kai_00_2, ARRAY_COUNT(s_Steps_Kai_00_2) };

static const NpcMoveStep s_Steps_Kai_00_3[] = {
    {  256,     0, DIR_KEEP,  0,  -1 },
    {  256,    72, DIR_KEEP,  0,  -1 },
    {  360,    72, DIR_KEEP,  0,  -1 },
    {  360,    88, DIR_KEEP,  0,  -1 },
    {  432,    88, DIR_KEEP,  0,  -1 },
    {  432,   129, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Kai_00_3 = { s_Steps_Kai_00_3, ARRAY_COUNT(s_Steps_Kai_00_3) };

static const NpcMoveStep s_Steps_Kai_00_4[] = {
    {  432,   126, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Kai_00_4 = { s_Steps_Kai_00_4, ARRAY_COUNT(s_Steps_Kai_00_4) };

static const NpcMoveStep s_Steps_Kai_00_5[] = {
    {  432,   129, DIR_KEEP,  0,  -1 },
    {  432,    88, DIR_KEEP,  0,  -1 },
    {  360,    88, DIR_KEEP,  0,  -1 },
    {  360,    72, DIR_KEEP,  0,  -1 },
    {  256,    72, DIR_KEEP,  0,  -1 },
    {  256,     0, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Kai_00_5 = { s_Steps_Kai_00_5, ARRAY_COUNT(s_Steps_Kai_00_5) };

static const NpcMoveStep s_Steps_Kai_00_6[] = {
    { 1040,   648, DIR_KEEP,  0,  -1 },
    { 1040,   480, DIR_KEEP,  0,  -1 },
    {  776,   480, DIR_KEEP,  0,  -1 },
    {  776,   456, DIR_KEEP,  0,  -1 },
    {  640,   456, DIR_KEEP,  0,  -1 },
    {  640,   432, DIR_KEEP,  0,  -1 },
    {  632,   432, DIR_KEEP,  0,  -1 },
    {  632,   400, DIR_KEEP,  0,  -1 },
    {  616,   400, DIR_KEEP,  0,  -1 },
    {  616,   376, DIR_KEEP,  0,  -1 },
    {  600,   376, DIR_KEEP,  0,  -1 },
    {  600,   352, DIR_KEEP,  0,  -1 },
    {  568,   352, DIR_KEEP,  0,  -1 },
    {  568,   252, DIR_KEEP,  0,  -1 },
    {  576,   252, DIR_KEEP,  0,  -1 },
    {  576,    80, DIR_KEEP,  0,  -1 },
    {  640,    80, DIR_KEEP,  0,  -1 },
    {  640,    48, DIR_KEEP,  0,  -1 },
    {  648,    48, DIR_KEEP,  0,  -1 },
    {  648,     0, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Kai_00_6 = { s_Steps_Kai_00_6, ARRAY_COUNT(s_Steps_Kai_00_6) };

static const NpcMoveStep s_Steps_Kai_00_7[] = {
    {  656,   608, DIR_KEEP,  0,  -1 },
    {  656,   496, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
    { 1000,   472, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Kai_00_7 = { s_Steps_Kai_00_7, ARRAY_COUNT(s_Steps_Kai_00_7) };

static const NpcMoveStep s_Steps_Kai_00_8[] = {
    {  136,   192, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Kai_00_8 = { s_Steps_Kai_00_8, ARRAY_COUNT(s_Steps_Kai_00_8) };

static const NpcMoveStep s_Steps_Kai_00_9[] = {
    {   96,   112, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_Kai_00_9 = { s_Steps_Kai_00_9, ARRAY_COUNT(s_Steps_Kai_00_9) };

static const RouteEntry s_Route_Kai_00_Summer[] = {
    {  6,  0, MAP_INN_MEN_ROOM, &s_Moves_Kai_00_0 },
    {  8, 10, MAP_VILLAGE,      &s_Moves_Kai_00_1 },
    { -1, -1, MAP_BEACH_ROAD,   &s_Moves_Kai_00_2 },
    { -1, -1, MAP_BEACH,        &s_Moves_Kai_00_3 },
    { -1, -1, MAP_BEACH,        &s_Moves_Kai_00_4 },
    { 17,  0, MAP_BEACH,        &s_Moves_Kai_00_5 },
    { -1, -1, MAP_BEACH_ROAD,   &s_Moves_Kai_00_6 },
    { -1, -1, MAP_VILLAGE,      &s_Moves_Kai_00_7 },
    { -1, -1, MAP_INN,          &s_Moves_Kai_00_8 },
    { 22,  0, MAP_INN_MEN_ROOM, &s_Moves_Kai_00_9 },
};

/* ---- Routine 1: summer, rain or snow ---- */

static const NpcMoveStep s_Steps_Kai_01_0[] = {
    {   96,   112, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_Kai_01_0 = { s_Steps_Kai_01_0, ARRAY_COUNT(s_Steps_Kai_01_0) };

static const NpcMoveStep s_Steps_Kai_01_1[] = {
    {  136,   192, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Kai_01_1 = { s_Steps_Kai_01_1, ARRAY_COUNT(s_Steps_Kai_01_1) };

static const NpcMoveStep s_Steps_Kai_01_2[] = {
    { 1000,   472, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
    {  656,   496, DIR_KEEP,  0,  -1 },
    {  656,   440, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Kai_01_2 = { s_Steps_Kai_01_2, ARRAY_COUNT(s_Steps_Kai_01_2) };

static const NpcMoveStep s_Steps_Kai_01_3[] = {
    {  224,   160, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Kai_01_3 = { s_Steps_Kai_01_3, ARRAY_COUNT(s_Steps_Kai_01_3) };

static const NpcMoveStep s_Steps_Kai_01_4[] = {
    {  656,   440, DIR_KEEP,  0,  -1 },
    {  656,   496, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
    { 1000,   472, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Kai_01_4 = { s_Steps_Kai_01_4, ARRAY_COUNT(s_Steps_Kai_01_4) };

static const NpcMoveStep s_Steps_Kai_01_5[] = {
    {   96,   112, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_Kai_01_5 = { s_Steps_Kai_01_5, ARRAY_COUNT(s_Steps_Kai_01_5) };

static const RouteEntry s_Route_Kai_01_Summer[] = {
    {  6,  0, MAP_INN_MEN_ROOM, &s_Moves_Kai_01_0 },
    {  8,  0, MAP_INN,          &s_Moves_Kai_01_1 },
    { 16, 30, MAP_VILLAGE,      &s_Moves_Kai_01_2 },
    { -1, -1, MAP_BLUE_BAR,     &s_Moves_Kai_01_3 },
    { 22, 20, MAP_VILLAGE,      &s_Moves_Kai_01_4 },
    { -1, -1, MAP_INN_MEN_ROOM, &s_Moves_Kai_01_5 },
};

/* ---- Routine 2: festival or storm ---- */

static const NpcMoveStep s_Steps_Kai_02_0[] = {
    {   96,   112, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_Kai_02_0 = { s_Steps_Kai_02_0, ARRAY_COUNT(s_Steps_Kai_02_0) };

static const RouteEntry s_Route_Kai_02_FestivalOrStorm[] = {
    {  6,  0, MAP_INN_MEN_ROOM, &s_Moves_Kai_02_0 },
};

extern const ScheduleVariant s_Schedule_Kai[] = {
    { s_Route_Kai_00_Summer,          SCHED_DAY_KAI_SUMMER,        SCHED_WEATHER_DRY, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Kai_00_Summer) },
    { s_Route_Kai_01_Summer,          SCHED_DAY_KAI_SUMMER,        SCHED_WEATHER_WET, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Kai_01_Summer) },
    { s_Route_Kai_02_FestivalOrStorm, SCHED_DAY_FESTIVAL_OR_STORM, SCHED_WEATHER_ANY, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Kai_02_FestivalOrStorm) },
    { NULL },
};
