/*
 * Schedule of Vesta (ENTITY_VESTA, 0x0F); see include/game/human_npc.h.
 */

#include "game/human_npc.h"

/* ---- Routine 0: any day ---- */

static const NpcMoveStep s_Steps_Vesta_00_0[] = {
    {   80,   152, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Vesta_00_0 = { s_Steps_Vesta_00_0, ARRAY_COUNT(s_Steps_Vesta_00_0) };

static const NpcMoveStep s_Steps_Vesta_00_1[] = {
    {  608,   216, DIR_KEEP,  0,  -1 },
    {  608,   280, DIR_KEEP,  0,  -1 },
    {  864,   280, DIR_KEEP,  0,  -1 },
    {  864,   448, DIR_KEEP,  0,  -1 },
    {  192,   448, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Vesta_00_1 = { s_Steps_Vesta_00_1, ARRAY_COUNT(s_Steps_Vesta_00_1) };

static const NpcMoveStep s_Steps_Vesta_00_2[] = {
    {  192,   448, DIR_UP,    0,  10 },
    {  280,   448, DIR_UP,    0,  10 },
};
static const NpcMoves s_Moves_Vesta_00_2 = { s_Steps_Vesta_00_2, ARRAY_COUNT(s_Steps_Vesta_00_2) };

static const NpcMoveStep s_Steps_Vesta_00_3[] = {
    {  192,   448, DIR_KEEP,  0,  -1 },
    {  864,   448, DIR_KEEP,  0,  -1 },
    {  864,   280, DIR_KEEP,  0,  -1 },
    {  608,   280, DIR_KEEP,  0,  -1 },
    {  608,   264, DIR_KEEP,  0,  -1 },
    {  496,   264, DIR_KEEP,  0,  -1 },
    {  496,   216, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Vesta_00_3 = { s_Steps_Vesta_00_3, ARRAY_COUNT(s_Steps_Vesta_00_3) };

static const NpcMoveStep s_Steps_Vesta_00_4[] = {
    {  128,    88, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Vesta_00_4 = { s_Steps_Vesta_00_4, ARRAY_COUNT(s_Steps_Vesta_00_4) };

static const NpcMoveStep s_Steps_Vesta_00_5[] = {
    {  496,   216, DIR_KEEP,  0,  -1 },
    {  496,   264, DIR_KEEP,  0,  -1 },
    {  608,   264, DIR_KEEP,  0,  -1 },
    {  608,   216, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Vesta_00_5 = { s_Steps_Vesta_00_5, ARRAY_COUNT(s_Steps_Vesta_00_5) };

static const NpcMoveStep s_Steps_Vesta_00_6[] = {
    {   80,   152, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Vesta_00_6 = { s_Steps_Vesta_00_6, ARRAY_COUNT(s_Steps_Vesta_00_6) };

static const RouteEntry s_Route_Vesta_00_Any[] = {
    {  6,  0, MAP_VESTA_HOUSE, &s_Moves_Vesta_00_0 },
    {  8,  0, MAP_VESTA_FARM,  &s_Moves_Vesta_00_1 },
    { -1, -1, MAP_VESTA_FARM,  &s_Moves_Vesta_00_2 },
    { 15,  0, MAP_VESTA_FARM,  &s_Moves_Vesta_00_3 },
    { -1, -1, MAP_VESTA_SHOP,  &s_Moves_Vesta_00_4 },
    { 19,  0, MAP_VESTA_FARM,  &s_Moves_Vesta_00_5 },
    { -1, -1, MAP_VESTA_HOUSE, &s_Moves_Vesta_00_6 },
};

/* ---- Routine 1: Monday ---- */

static const NpcMoveStep s_Steps_Vesta_01_0[] = {
    {   80,   152, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Vesta_01_0 = { s_Steps_Vesta_01_0, ARRAY_COUNT(s_Steps_Vesta_01_0) };

static const NpcMoveStep s_Steps_Vesta_01_1[] = {
    {  608,   216, DIR_KEEP,  0,  -1 },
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
static const NpcMoves s_Moves_Vesta_01_1 = { s_Steps_Vesta_01_1, ARRAY_COUNT(s_Steps_Vesta_01_1) };

static const NpcMoveStep s_Steps_Vesta_01_2[] = {
    {-0x80, -0x80, DIR_KEEP,  3,  -1 },
};
static const NpcMoves s_Moves_Vesta_01_2 = { s_Steps_Vesta_01_2, ARRAY_COUNT(s_Steps_Vesta_01_2) };

static const NpcMoveStep s_Steps_Vesta_01_3[] = {
    { 1296,   112, DIR_KEEP,  0,  -1 },
    { 1232,   112, DIR_KEEP,  0,  -1 },
    { 1232,   136, DIR_KEEP,  0,  -1 },
    { 1168,   136, DIR_KEEP,  0,  -1 },
    { 1168,   168, DIR_KEEP,  0,  -1 },
    { 1024,   168, DIR_KEEP,  0,  -1 },
    { 1024,   192, DIR_KEEP,  0,  -1 },
    {  864,   192, DIR_KEEP,  0,  -1 },
    {  864,   448, DIR_KEEP,  0,  -1 },
    {  192,   448, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Vesta_01_3 = { s_Steps_Vesta_01_3, ARRAY_COUNT(s_Steps_Vesta_01_3) };

static const NpcMoveStep s_Steps_Vesta_01_4[] = {
    {  192,   448, DIR_UP,    0,  10 },
    {  280,   448, DIR_UP,    0,  10 },
};
static const NpcMoves s_Moves_Vesta_01_4 = { s_Steps_Vesta_01_4, ARRAY_COUNT(s_Steps_Vesta_01_4) };

static const NpcMoveStep s_Steps_Vesta_01_5[] = {
    {  192,   448, DIR_KEEP,  0,  -1 },
    {  864,   448, DIR_KEEP,  0,  -1 },
    {  864,   280, DIR_KEEP,  0,  -1 },
    {  608,   280, DIR_KEEP,  0,  -1 },
    {  608,   216, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Vesta_01_5 = { s_Steps_Vesta_01_5, ARRAY_COUNT(s_Steps_Vesta_01_5) };

static const NpcMoveStep s_Steps_Vesta_01_6[] = {
    {   80,   152, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Vesta_01_6 = { s_Steps_Vesta_01_6, ARRAY_COUNT(s_Steps_Vesta_01_6) };

static const RouteEntry s_Route_Vesta_01_Monday[] = {
    {  6,  0, MAP_VESTA_HOUSE, &s_Moves_Vesta_01_0 },
    {  8,  0, MAP_VESTA_FARM,  &s_Moves_Vesta_01_1 },
    { -1, -1, MAP_NONE,        &s_Moves_Vesta_01_2 },
    { 12,  0, MAP_VESTA_FARM,  &s_Moves_Vesta_01_3 },
    { -1, -1, MAP_VESTA_FARM,  &s_Moves_Vesta_01_4 },
    { 18,  0, MAP_VESTA_FARM,  &s_Moves_Vesta_01_5 },
    { -1, -1, MAP_VESTA_HOUSE, &s_Moves_Vesta_01_6 },
};

/* ---- Routine 2: festival or storm ---- */

static const NpcMoveStep s_Steps_Vesta_02_0[] = {
    {   80,   152, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Vesta_02_0 = { s_Steps_Vesta_02_0, ARRAY_COUNT(s_Steps_Vesta_02_0) };

static const RouteEntry s_Route_Vesta_02_FestivalOrStorm[] = {
    { -1, -1, MAP_VESTA_HOUSE, &s_Moves_Vesta_02_0 },
};

extern const ScheduleVariant s_Schedule_Vesta[] = {
    { s_Route_Vesta_00_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_ANY, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Vesta_00_Any) },
    { s_Route_Vesta_01_Monday,          SCHED_DAY_MONDAY,            SCHED_WEATHER_ANY, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Vesta_01_Monday) },
    { s_Route_Vesta_02_FestivalOrStorm, SCHED_DAY_FESTIVAL_OR_STORM, SCHED_WEATHER_ANY, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Vesta_02_FestivalOrStorm) },
    { NULL },
};
