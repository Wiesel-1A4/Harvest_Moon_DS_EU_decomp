/*
 * Schedule of Barney (ENTITY_BARNEY, 0x21); see include/game/human_npc.h.
 */

#include "game/human_npc.h"

/* ---- Routine 0: any day ---- */

static const NpcMoveStep s_Steps_Barney_00_0[] = {
    {  216,   104, DIR_DOWN,  0,  10 },
    {  264,   104, DIR_UP,    0,  10 },
};
static const NpcMoves s_Moves_Barney_00_0 = { s_Steps_Barney_00_0, ARRAY_COUNT(s_Steps_Barney_00_0) };

static const RouteEntry s_Route_Barney_00_Any[] = {
    {  6,  0, MAP_BARNEY_HOUSE, &s_Moves_Barney_00_0 },
};

/* ---- Routine 1: Tuesday ---- */

static const NpcMoveStep s_Steps_Barney_01_0[] = {
    {  216,   104, DIR_DOWN,  0,  10 },
    {  264,   104, DIR_UP,    0,  10 },
};
static const NpcMoves s_Moves_Barney_01_0 = { s_Steps_Barney_01_0, ARRAY_COUNT(s_Steps_Barney_01_0) };

static const NpcMoveStep s_Steps_Barney_01_1[] = {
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
    {  976,   136, DIR_KEEP,  0,  -1 },
    {  976,   144, DIR_KEEP,  0,  -1 },
    { 1100,   144, DIR_KEEP,  0,  -1 },
    { 1100,   112, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Barney_01_1 = { s_Steps_Barney_01_1, ARRAY_COUNT(s_Steps_Barney_01_1) };

static const NpcMoveStep s_Steps_Barney_01_2[] = {
    { 1100,   112, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_Barney_01_2 = { s_Steps_Barney_01_2, ARRAY_COUNT(s_Steps_Barney_01_2) };

static const NpcMoveStep s_Steps_Barney_01_3[] = {
    { 1100,   112, DIR_KEEP,  0,  -1 },
    { 1100,   144, DIR_KEEP,  0,  -1 },
    {  976,   144, DIR_KEEP,  0,  -1 },
    {  976,   136, DIR_KEEP,  0,  -1 },
    {  880,   136, DIR_KEEP,  0,  -1 },
    {  880,    56, DIR_KEEP,  0,  -1 },
    {  860,    56, DIR_KEEP,  0,  -1 },
    {  860,     0, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Barney_01_3 = { s_Steps_Barney_01_3, ARRAY_COUNT(s_Steps_Barney_01_3) };

static const NpcMoveStep s_Steps_Barney_01_4[] = {
    {  864,   608, DIR_KEEP,  0,  -1 },
    {  864,   280, DIR_KEEP,  0,  -1 },
    {  608,   280, DIR_KEEP,  0,  -1 },
    {  608,   264, DIR_KEEP,  0,  -1 },
    {  112,   264, DIR_KEEP,  0,  -1 },
    {  112,   296, DIR_KEEP,  0,  -1 },
    {  -16,   296, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Barney_01_4 = { s_Steps_Barney_01_4, ARRAY_COUNT(s_Steps_Barney_01_4) };

static const NpcMoveStep s_Steps_Barney_01_5[] = {
    { 1544,   296, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1120,   280, DIR_KEEP,  0,  -1 },
    { 1120,   496, DIR_KEEP,  0,  -1 },
    {  656,   496, DIR_KEEP,  0,  -1 },
    {  656,   440, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Barney_01_5 = { s_Steps_Barney_01_5, ARRAY_COUNT(s_Steps_Barney_01_5) };

static const NpcMoveStep s_Steps_Barney_01_6[] = {
    {  112,   128, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Barney_01_6 = { s_Steps_Barney_01_6, ARRAY_COUNT(s_Steps_Barney_01_6) };

static const NpcMoveStep s_Steps_Barney_01_7[] = {
    {  656,   440, DIR_KEEP,  0,  -1 },
    {  656,   496, DIR_KEEP,  0,  -1 },
    {  752,   496, DIR_KEEP,  0,  -1 },
    {  752,   432, DIR_KEEP,  0,  -1 },
    {  804,   432, DIR_KEEP,  0,  -1 },
    {  804,   264, DIR_KEEP,  0,  -1 },
    {  904,   264, DIR_KEEP,  0,  -1 },
    {  904,   280, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1544,   296, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Barney_01_7 = { s_Steps_Barney_01_7, ARRAY_COUNT(s_Steps_Barney_01_7) };

static const NpcMoveStep s_Steps_Barney_01_8[] = {
    {  -16,   296, DIR_KEEP,  0,  -1 },
    {  112,   296, DIR_KEEP,  0,  -1 },
    {  112,   264, DIR_KEEP,  0,  -1 },
    {  608,   264, DIR_KEEP,  0,  -1 },
    {  608,   280, DIR_KEEP,  0,  -1 },
    {  864,   280, DIR_KEEP,  0,  -1 },
    {  864,   608, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Barney_01_8 = { s_Steps_Barney_01_8, ARRAY_COUNT(s_Steps_Barney_01_8) };

static const NpcMoveStep s_Steps_Barney_01_9[] = {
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
static const NpcMoves s_Moves_Barney_01_9 = { s_Steps_Barney_01_9, ARRAY_COUNT(s_Steps_Barney_01_9) };

static const NpcMoveStep s_Steps_Barney_01_10[] = {
    {  216,   104, DIR_DOWN,  0,  10 },
    {  264,   104, DIR_UP,    0,  10 },
};
static const NpcMoves s_Moves_Barney_01_10 = { s_Steps_Barney_01_10, ARRAY_COUNT(s_Steps_Barney_01_10) };

static const RouteEntry s_Route_Barney_01_Tuesday[] = {
    {  6,  0, MAP_BARNEY_HOUSE, &s_Moves_Barney_01_0 },
    {  9,  0, MAP_LAKE,         &s_Moves_Barney_01_1 },
    { -1, -1, MAP_LAKE,         &s_Moves_Barney_01_2 },
    { 18,  0, MAP_LAKE,         &s_Moves_Barney_01_3 },
    { -1, -1, MAP_VESTA_FARM,   &s_Moves_Barney_01_4 },
    { -1, -1, MAP_VILLAGE,      &s_Moves_Barney_01_5 },
    { -1, -1, MAP_BLUE_BAR,     &s_Moves_Barney_01_6 },
    { 23,  0, MAP_VILLAGE,      &s_Moves_Barney_01_7 },
    { -1, -1, MAP_VESTA_FARM,   &s_Moves_Barney_01_8 },
    { -1, -1, MAP_LAKE,         &s_Moves_Barney_01_9 },
    { -1, -1, MAP_BARNEY_HOUSE, &s_Moves_Barney_01_10 },
};

/* ---- Routine 2: festival or storm ---- */

static const NpcMoveStep s_Steps_Barney_02_0[] = {
    {  216,   104, DIR_DOWN,  0,  10 },
    {  264,   104, DIR_UP,    0,  10 },
};
static const NpcMoves s_Moves_Barney_02_0 = { s_Steps_Barney_02_0, ARRAY_COUNT(s_Steps_Barney_02_0) };

static const RouteEntry s_Route_Barney_02_FestivalOrStorm[] = {
    {  6,  0, MAP_BARNEY_HOUSE, &s_Moves_Barney_02_0 },
};

extern const ScheduleVariant s_Schedule_Barney[] = {
    { s_Route_Barney_00_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_ANY, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Barney_00_Any) },
    { s_Route_Barney_01_Tuesday,         SCHED_DAY_TUESDAY,           SCHED_WEATHER_ANY, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Barney_01_Tuesday) },
    { s_Route_Barney_02_FestivalOrStorm, SCHED_DAY_FESTIVAL_OR_STORM, SCHED_WEATHER_ANY, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Barney_02_FestivalOrStorm) },
    { NULL },
};
