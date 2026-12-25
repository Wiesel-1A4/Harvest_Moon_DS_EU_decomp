/*
 * Schedule of Ruby (ENTITY_RUBY, 0x11); see include/game/human_npc.h.
 */

#include "game/human_npc.h"

/* ---- Routine 0: any day ---- */

static const NpcMoveStep s_Steps_Ruby_00_0[] = {
    {  160,   112, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Ruby_00_0 = { s_Steps_Ruby_00_0, ARRAY_COUNT(s_Steps_Ruby_00_0) };

static const NpcMoveStep s_Steps_Ruby_00_1[] = {
    {  184,    88, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Ruby_00_1 = { s_Steps_Ruby_00_1, ARRAY_COUNT(s_Steps_Ruby_00_1) };

static const NpcMoveStep s_Steps_Ruby_00_2[] = {
    {   16,    80, DIR_UP,    0,  20 },
    {   72,    80, DIR_UP,    0,  20 },
};
static const NpcMoves s_Moves_Ruby_00_2 = { s_Steps_Ruby_00_2, ARRAY_COUNT(s_Steps_Ruby_00_2) };

static const NpcMoveStep s_Steps_Ruby_00_3[] = {
    {  160,   112, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Ruby_00_3 = { s_Steps_Ruby_00_3, ARRAY_COUNT(s_Steps_Ruby_00_3) };

static const RouteEntry s_Route_Ruby_00_Any[] = {
    {  6,  0, MAP_RUBY_ROOM,   &s_Moves_Ruby_00_0 },
    {  7,  0, MAP_INN,         &s_Moves_Ruby_00_1 },
    { 17,  0, MAP_INN_KITCHEN, &s_Moves_Ruby_00_2 },
    { 22,  0, MAP_RUBY_ROOM,   &s_Moves_Ruby_00_3 },
};

/* ---- Routine 1: Tuesday ---- */

static const NpcMoveStep s_Steps_Ruby_01_0[] = {
    {  160,   112, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Ruby_01_0 = { s_Steps_Ruby_01_0, ARRAY_COUNT(s_Steps_Ruby_01_0) };

static const NpcMoveStep s_Steps_Ruby_01_1[] = {
    { 1000,   472, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
    { 1120,   496, DIR_KEEP,  0,  -1 },
    { 1120,   280, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1544,   296, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Ruby_01_1 = { s_Steps_Ruby_01_1, ARRAY_COUNT(s_Steps_Ruby_01_1) };

static const NpcMoveStep s_Steps_Ruby_01_2[] = {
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
static const NpcMoves s_Moves_Ruby_01_2 = { s_Steps_Ruby_01_2, ARRAY_COUNT(s_Steps_Ruby_01_2) };

static const NpcMoveStep s_Steps_Ruby_01_3[] = {
    {-0x80, -0x80, DIR_KEEP,  3,  -1 },
};
static const NpcMoves s_Moves_Ruby_01_3 = { s_Steps_Ruby_01_3, ARRAY_COUNT(s_Steps_Ruby_01_3) };

static const NpcMoveStep s_Steps_Ruby_01_4[] = {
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
static const NpcMoves s_Moves_Ruby_01_4 = { s_Steps_Ruby_01_4, ARRAY_COUNT(s_Steps_Ruby_01_4) };

static const NpcMoveStep s_Steps_Ruby_01_5[] = {
    { 1544,   296, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1120,   280, DIR_KEEP,  0,  -1 },
    { 1120,   496, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
    { 1000,   472, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Ruby_01_5 = { s_Steps_Ruby_01_5, ARRAY_COUNT(s_Steps_Ruby_01_5) };

static const NpcMoveStep s_Steps_Ruby_01_6[] = {
    {   16,    80, DIR_UP,    0,  20 },
    {   72,    80, DIR_UP,    0,  20 },
};
static const NpcMoves s_Moves_Ruby_01_6 = { s_Steps_Ruby_01_6, ARRAY_COUNT(s_Steps_Ruby_01_6) };

static const NpcMoveStep s_Steps_Ruby_01_7[] = {
    {  160,   112, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Ruby_01_7 = { s_Steps_Ruby_01_7, ARRAY_COUNT(s_Steps_Ruby_01_7) };

static const RouteEntry s_Route_Ruby_01_Tuesday[] = {
    {  6,  0, MAP_RUBY_ROOM,   &s_Moves_Ruby_01_0 },
    {  8,  0, MAP_VILLAGE,     &s_Moves_Ruby_01_1 },
    { -1, -1, MAP_VESTA_FARM,  &s_Moves_Ruby_01_2 },
    { -1, -1, MAP_NONE,        &s_Moves_Ruby_01_3 },
    { 17,  0, MAP_VESTA_FARM,  &s_Moves_Ruby_01_4 },
    { -1, -1, MAP_VILLAGE,     &s_Moves_Ruby_01_5 },
    { -1, -1, MAP_INN_KITCHEN, &s_Moves_Ruby_01_6 },
    { 22,  0, MAP_RUBY_ROOM,   &s_Moves_Ruby_01_7 },
};

/* ---- Routine 2: Friday, while the guests from Mineral Town are here ---- */

static const NpcMoveStep s_Steps_Ruby_02_0[] = {
    {  160,   112, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Ruby_02_0 = { s_Steps_Ruby_02_0, ARRAY_COUNT(s_Steps_Ruby_02_0) };

static const NpcMoveStep s_Steps_Ruby_02_1[] = {
    {   16,    80, DIR_UP,    0,  20 },
    {   72,    80, DIR_UP,    0,  20 },
};
static const NpcMoves s_Moves_Ruby_02_1 = { s_Steps_Ruby_02_1, ARRAY_COUNT(s_Steps_Ruby_02_1) };

static const NpcMoveStep s_Steps_Ruby_02_2[] = {
    {  184,    88, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Ruby_02_2 = { s_Steps_Ruby_02_2, ARRAY_COUNT(s_Steps_Ruby_02_2) };

static const NpcMoveStep s_Steps_Ruby_02_3[] = {
    {  160,   112, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Ruby_02_3 = { s_Steps_Ruby_02_3, ARRAY_COUNT(s_Steps_Ruby_02_3) };

static const RouteEntry s_Route_Ruby_02_Friday[] = {
    {  6,  0, MAP_RUBY_ROOM,   &s_Moves_Ruby_02_0 },
    {  7,  0, MAP_INN_KITCHEN, &s_Moves_Ruby_02_1 },
    { 17,  0, MAP_INN,         &s_Moves_Ruby_02_2 },
    { 22,  0, MAP_RUBY_ROOM,   &s_Moves_Ruby_02_3 },
};

/* ---- Routine 3: festival or storm ---- */

static const NpcMoveStep s_Steps_Ruby_03_0[] = {
    {  160,   112, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Ruby_03_0 = { s_Steps_Ruby_03_0, ARRAY_COUNT(s_Steps_Ruby_03_0) };

static const RouteEntry s_Route_Ruby_03_FestivalOrStorm[] = {
    {  6,  0, MAP_RUBY_ROOM, &s_Moves_Ruby_03_0 },
};

extern const ScheduleVariant s_Schedule_Ruby[] = {
    { s_Route_Ruby_00_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_ANY, SCHED_NORMAL, SCHED_FLAG_ANY,          ARRAY_COUNT(s_Route_Ruby_00_Any) },
    { s_Route_Ruby_01_Tuesday,         SCHED_DAY_TUESDAY,           SCHED_WEATHER_ANY, SCHED_NORMAL, SCHED_FLAG_ANY,          ARRAY_COUNT(s_Route_Ruby_01_Tuesday) },
    { s_Route_Ruby_02_Friday,          SCHED_DAY_FRIDAY,            SCHED_WEATHER_ANY, SCHED_NORMAL, SCHED_FLAG_MINERAL_TOWN, ARRAY_COUNT(s_Route_Ruby_02_Friday) },
    { s_Route_Ruby_03_FestivalOrStorm, SCHED_DAY_FESTIVAL_OR_STORM, SCHED_WEATHER_ANY, SCHED_NORMAL, SCHED_FLAG_ANY,          ARRAY_COUNT(s_Route_Ruby_03_FestivalOrStorm) },
    { NULL },
};
