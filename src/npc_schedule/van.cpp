/*
 * Schedule of Van (ENTITY_VAN, 0x1A); see include/game/human_npc.h.
 */

#include "game/human_npc.h"

/* ---- Routine 0: any day, market day ---- */

static const NpcMoveStep s_Steps_Van_00_0[] = {
    {-0x80, -0x80, DIR_KEEP,  3,  -1 },
};
static const NpcMoves s_Moves_Van_00_0 = { s_Steps_Van_00_0, ARRAY_COUNT(s_Steps_Van_00_0) };

static const NpcMoveStep s_Steps_Van_00_1[] = {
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
static const NpcMoves s_Moves_Van_00_1 = { s_Steps_Van_00_1, ARRAY_COUNT(s_Steps_Van_00_1) };

static const NpcMoveStep s_Steps_Van_00_2[] = {
    { 1544,   296, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1120,   280, DIR_KEEP,  0,  -1 },
    { 1120,   496, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
    { 1000,   472, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Van_00_2 = { s_Steps_Van_00_2, ARRAY_COUNT(s_Steps_Van_00_2) };

static const NpcMoveStep s_Steps_Van_00_3[] = {
    {  296,    96, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Van_00_3 = { s_Steps_Van_00_3, ARRAY_COUNT(s_Steps_Van_00_3) };

static const NpcMoveStep s_Steps_Van_00_4[] = {
    {   16,   160, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_Van_00_4 = { s_Steps_Van_00_4, ARRAY_COUNT(s_Steps_Van_00_4) };

static const NpcMoveStep s_Steps_Van_00_5[] = {
    { 1000,   472, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
    {  752,   496, DIR_KEEP,  0,  -1 },
    {  752,   432, DIR_KEEP,  0,  -1 },
    {  804,   432, DIR_KEEP,  0,  -1 },
    {  804,   264, DIR_KEEP,  0,  -1 },
    {  720,   264, DIR_KEEP,  0,  -1 },
    {  720,   288, DIR_KEEP,  0,  -1 },
    {  488,   288, DIR_KEEP,  0,  -1 },
    {  488,   256, DIR_KEEP,  0,  -1 },
    {  256,   256, DIR_KEEP,  0,  -1 },
    {  256,     0, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Van_00_5 = { s_Steps_Van_00_5, ARRAY_COUNT(s_Steps_Van_00_5) };

static const NpcMoveStep s_Steps_Van_00_6[] = {
    {  256,   656, DIR_KEEP,  0,  -1 },
    {  256,   304, DIR_KEEP,  0,  -1 },
    {  300,   304, DIR_KEEP,  0,  -1 },
    {  300,   208, DIR_KEEP,  0,  -1 },
    {  256,   208, DIR_KEEP,  0,  -1 },
    {  256,   192, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Van_00_6 = { s_Steps_Van_00_6, ARRAY_COUNT(s_Steps_Van_00_6) };

static const NpcMoveStep s_Steps_Van_00_7[] = {
    {  112,   248, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_Van_00_7 = { s_Steps_Van_00_7, ARRAY_COUNT(s_Steps_Van_00_7) };

static const NpcMoveStep s_Steps_Van_00_8[] = {
    {  256,   192, DIR_KEEP,  0,  -1 },
    {  256,   208, DIR_KEEP,  0,  -1 },
    {  300,   208, DIR_KEEP,  0,  -1 },
    {  300,   304, DIR_KEEP,  0,  -1 },
    {  256,   304, DIR_KEEP,  0,  -1 },
    {  256,   656, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Van_00_8 = { s_Steps_Van_00_8, ARRAY_COUNT(s_Steps_Van_00_8) };

static const NpcMoveStep s_Steps_Van_00_9[] = {
    {  256,     0, DIR_KEEP,  0,  -1 },
    {  256,   256, DIR_KEEP,  0,  -1 },
    {  488,   256, DIR_KEEP,  0,  -1 },
    {  488,   288, DIR_KEEP,  0,  -1 },
    {  720,   288, DIR_KEEP,  0,  -1 },
    {  720,   264, DIR_KEEP,  0,  -1 },
    {  904,   264, DIR_KEEP,  0,  -1 },
    {  904,   280, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1544,   296, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Van_00_9 = { s_Steps_Van_00_9, ARRAY_COUNT(s_Steps_Van_00_9) };

static const NpcMoveStep s_Steps_Van_00_10[] = {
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
static const NpcMoves s_Moves_Van_00_10 = { s_Steps_Van_00_10, ARRAY_COUNT(s_Steps_Van_00_10) };

static const NpcMoveStep s_Steps_Van_00_11[] = {
    {-0x80, -0x80, DIR_KEEP,  3,  -1 },
};
static const NpcMoves s_Moves_Van_00_11 = { s_Steps_Van_00_11, ARRAY_COUNT(s_Steps_Van_00_11) };

static const RouteEntry s_Route_Van_00_Any[] = {
    { -1, -1, MAP_NONE,           &s_Moves_Van_00_0 },
    {  7,  0, MAP_VESTA_FARM,     &s_Moves_Van_00_1 },
    { -1, -1, MAP_VILLAGE,        &s_Moves_Van_00_2 },
    { -1, -1, MAP_INN,            &s_Moves_Van_00_3 },
    { 10,  0, MAP_INN_GUEST_HALL, &s_Moves_Van_00_4 },
    { 18,  5, MAP_VILLAGE,        &s_Moves_Van_00_5 },
    { -1, -1, MAP_VILLA_FRONT,    &s_Moves_Van_00_6 },
    { -1, -1, MAP_VILLA_HALL,     &s_Moves_Van_00_7 },
    { 22,  0, MAP_VILLA_FRONT,    &s_Moves_Van_00_8 },
    { -1, -1, MAP_VILLAGE,        &s_Moves_Van_00_9 },
    { -1, -1, MAP_VESTA_FARM,     &s_Moves_Van_00_10 },
    { -1, -1, MAP_NONE,           &s_Moves_Van_00_11 },
};

/* ---- Routine 1: any day, no market day ---- */

static const NpcMoveStep s_Steps_Van_01_0[] = {
    {-0x80, -0x80, DIR_KEEP,  3,  -1 },
};
static const NpcMoves s_Moves_Van_01_0 = { s_Steps_Van_01_0, ARRAY_COUNT(s_Steps_Van_01_0) };

static const RouteEntry s_Route_Van_01_Any[] = {
    { -1, -1, MAP_NONE, &s_Moves_Van_01_0 },
};

/* ---- Routine 2: festival or storm ---- */

static const NpcMoveStep s_Steps_Van_02_0[] = {
    {-0x80, -0x80, DIR_KEEP,  3,  -1 },
};
static const NpcMoves s_Moves_Van_02_0 = { s_Steps_Van_02_0, ARRAY_COUNT(s_Steps_Van_02_0) };

static const RouteEntry s_Route_Van_02_FestivalOrStorm[] = {
    { -1, -1, MAP_NONE, &s_Moves_Van_02_0 },
};

extern const ScheduleVariant s_Schedule_Van[] = {
    { s_Route_Van_00_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_ANY, SCHED_VAN_MARKET_DAY, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Van_00_Any) },
    { s_Route_Van_01_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_ANY, SCHED_VAN_OTHER_DAY,  SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Van_01_Any) },
    { s_Route_Van_02_FestivalOrStorm, SCHED_DAY_FESTIVAL_OR_STORM, SCHED_WEATHER_ANY, SCHED_NORMAL,         SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Van_02_FestivalOrStorm) },
    { NULL },
};
