/*
 * Schedule of Karen (ENTITY_KAREN, 0x25); see include/game/human_npc.h.
 */

#include "game/human_npc.h"

/* ---- Routine 0: Tuesday, while the guests from Mineral Town are here ---- */

static const NpcMoveStep s_Steps_Karen_00_0[] = {
    {  168,   112, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Karen_00_0 = { s_Steps_Karen_00_0, ARRAY_COUNT(s_Steps_Karen_00_0) };

static const NpcMoveStep s_Steps_Karen_00_1[] = {
    { 1000,   472, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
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
static const NpcMoves s_Moves_Karen_00_1 = { s_Steps_Karen_00_1, ARRAY_COUNT(s_Steps_Karen_00_1) };

static const NpcMoveStep s_Steps_Karen_00_2[] = {
    {  -16,   296, DIR_KEEP,  0,  -1 },
    {  112,   296, DIR_KEEP,  0,  -1 },
    {  112,   264, DIR_KEEP,  0,  -1 },
    {  608,   264, DIR_KEEP,  0,  -1 },
    {  608,   216, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Karen_00_2 = { s_Steps_Karen_00_2, ARRAY_COUNT(s_Steps_Karen_00_2) };

static const NpcMoveStep s_Steps_Karen_00_3[] = {
    {  184,    96, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Karen_00_3 = { s_Steps_Karen_00_3, ARRAY_COUNT(s_Steps_Karen_00_3) };

static const NpcMoveStep s_Steps_Karen_00_4[] = {
    {  608,   216, DIR_KEEP,  0,  -1 },
    {  608,   264, DIR_KEEP,  0,  -1 },
    {  112,   264, DIR_KEEP,  0,  -1 },
    {  112,   296, DIR_KEEP,  0,  -1 },
    {  -16,   296, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Karen_00_4 = { s_Steps_Karen_00_4, ARRAY_COUNT(s_Steps_Karen_00_4) };

static const NpcMoveStep s_Steps_Karen_00_5[] = {
    { 1544,   296, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1120,   280, DIR_KEEP,  0,  -1 },
    { 1120,   496, DIR_KEEP,  0,  -1 },
    {  656,   496, DIR_KEEP,  0,  -1 },
    {  656,   440, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Karen_00_5 = { s_Steps_Karen_00_5, ARRAY_COUNT(s_Steps_Karen_00_5) };

static const NpcMoveStep s_Steps_Karen_00_6[] = {
    {  144,   128, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Karen_00_6 = { s_Steps_Karen_00_6, ARRAY_COUNT(s_Steps_Karen_00_6) };

static const NpcMoveStep s_Steps_Karen_00_7[] = {
    {  656,   440, DIR_KEEP,  0,  -1 },
    {  656,   496, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
    { 1000,   472, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Karen_00_7 = { s_Steps_Karen_00_7, ARRAY_COUNT(s_Steps_Karen_00_7) };

static const NpcMoveStep s_Steps_Karen_00_8[] = {
    {  168,   112, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Karen_00_8 = { s_Steps_Karen_00_8, ARRAY_COUNT(s_Steps_Karen_00_8) };

static const RouteEntry s_Route_Karen_00_Tuesday[] = {
    {  6,  0, MAP_INN_WOMEN_ROOM, &s_Moves_Karen_00_0 },
    {  9,  0, MAP_VILLAGE,        &s_Moves_Karen_00_1 },
    { -1, -1, MAP_VESTA_FARM,     &s_Moves_Karen_00_2 },
    { -1, -1, MAP_CELIA_ROOM,     &s_Moves_Karen_00_3 },
    { 17,  5, MAP_VESTA_FARM,     &s_Moves_Karen_00_4 },
    { -1, -1, MAP_VILLAGE,        &s_Moves_Karen_00_5 },
    { -1, -1, MAP_BLUE_BAR,       &s_Moves_Karen_00_6 },
    { 22, 10, MAP_VILLAGE,        &s_Moves_Karen_00_7 },
    { -1, -1, MAP_INN_WOMEN_ROOM, &s_Moves_Karen_00_8 },
};

/* ---- Routine 1: festival or storm, while the guests from Mineral Town are here ---- */

static const NpcMoveStep s_Steps_Karen_01_0[] = {
    {  168,   112, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Karen_01_0 = { s_Steps_Karen_01_0, ARRAY_COUNT(s_Steps_Karen_01_0) };

static const RouteEntry s_Route_Karen_01_FestivalOrStorm[] = {
    {  6,  0, MAP_INN_WOMEN_ROOM, &s_Moves_Karen_01_0 },
};

extern const ScheduleVariant s_Schedule_Karen[] = {
    { s_Route_Karen_00_Tuesday,         SCHED_DAY_TUESDAY,           SCHED_WEATHER_ANY, SCHED_NORMAL, SCHED_FLAG_MINERAL_TOWN, ARRAY_COUNT(s_Route_Karen_00_Tuesday) },
    { s_Route_Karen_01_FestivalOrStorm, SCHED_DAY_FESTIVAL_OR_STORM, SCHED_WEATHER_ANY, SCHED_NORMAL, SCHED_FLAG_MINERAL_TOWN, ARRAY_COUNT(s_Route_Karen_01_FestivalOrStorm) },
    { NULL },
};
