/*
 * Schedule of Hugh once the player has a child (ENTITY_HUGH, 0x0C); see include/game/human_npc.h.
 */

#include "game/human_npc.h"

/* ---- Routine 0: any day, dry ---- */

static const NpcMoveStep s_Steps_HughWithChild_00_0[] = {
    {   56,   128, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_HughWithChild_00_0 = { s_Steps_HughWithChild_00_0, ARRAY_COUNT(s_Steps_HughWithChild_00_0) };

static const NpcMoveStep s_Steps_HughWithChild_00_1[] = {
    {  488,   192, DIR_KEEP,  0,  -1 },
    {  488,   288, DIR_KEEP,  0,  -1 },
    {  720,   288, DIR_KEEP,  0,  -1 },
    {  720,   264, DIR_KEEP,  0,  -1 },
    {  904,   264, DIR_KEEP,  0,  -1 },
    {  904,   280, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1400,   136, DIR_KEEP,  0,  -1 },
    { 1424,   136, DIR_KEEP,  0,  -1 },
    { 1424,    96, DIR_KEEP,  0,  -1 },
    { 1440,    96, DIR_KEEP,  0,  -1 },
    { 1440,    72, DIR_KEEP,  0,  -1 },
    { 1456,    72, DIR_KEEP,  0,  -1 },
    { 1456,    40, DIR_KEEP,  0,  -1 },
    { 1480,    40, DIR_KEEP,  0,  -1 },
    { 1480,     0, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_HughWithChild_00_1 = { s_Steps_HughWithChild_00_1, ARRAY_COUNT(s_Steps_HughWithChild_00_1) };

static const NpcMoveStep s_Steps_HughWithChild_00_2[] = {
    {  188,   656, DIR_KEEP,  0,  -1 },
    {  188,   584, DIR_KEEP,  0,  -1 },
    {  212,   584, DIR_KEEP,  0,  -1 },
    {  212,   560, DIR_KEEP,  0,  -1 },
    {  252,   560, DIR_KEEP,  0,  -1 },
    {  252,   544, DIR_KEEP,  0,  -1 },
    {  592,   544, DIR_KEEP,  0,  -1 },
    {  592,   528, DIR_KEEP,  0,  -1 },
    {  648,   528, DIR_KEEP,  0,  -1 },
    {  648,   504, DIR_KEEP,  0,  -1 },
    {  672,   504, DIR_KEEP,  0,  -1 },
    {  672,   480, DIR_KEEP,  0,  -1 },
    {  688,   480, DIR_KEEP,  0,  -1 },
    {  688,   368, DIR_KEEP,  0,  -1 },
    {  672,   368, DIR_KEEP,  0,  -1 },
    {  672,   360, DIR_KEEP,  0,  -1 },
    {  520,   360, DIR_KEEP,  0,  -1 },
    {  520,   376, DIR_KEEP,  0,  -1 },
    {  472,   376, DIR_KEEP,  0,  -1 },
    {  472,   384, DIR_KEEP,  0,  -1 },
    {  328,   384, DIR_KEEP,  0,  -1 },
    {  328,   368, DIR_KEEP,  0,  -1 },
    {  304,   368, DIR_KEEP,  0,  -1 },
    {  304,   352, DIR_KEEP,  0,  -1 },
    {  288,   352, DIR_KEEP,  0,  -1 },
    {  288,   256, DIR_KEEP,  0,  -1 },
    {  272,   256, DIR_KEEP,  0,  -1 },
    {  272,   152, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_HughWithChild_00_2 = { s_Steps_HughWithChild_00_2, ARRAY_COUNT(s_Steps_HughWithChild_00_2) };

static const NpcMoveStep s_Steps_HughWithChild_00_3[] = {
    {  272,   152, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_HughWithChild_00_3 = { s_Steps_HughWithChild_00_3, ARRAY_COUNT(s_Steps_HughWithChild_00_3) };

static const NpcMoveStep s_Steps_HughWithChild_00_4[] = {
    {  272,   152, DIR_KEEP,  0,  -1 },
    {  272,   256, DIR_KEEP,  0,  -1 },
    {  288,   256, DIR_KEEP,  0,  -1 },
    {  288,   352, DIR_KEEP,  0,  -1 },
    {  304,   352, DIR_KEEP,  0,  -1 },
    {  304,   368, DIR_KEEP,  0,  -1 },
    {  328,   368, DIR_KEEP,  0,  -1 },
    {  328,   384, DIR_KEEP,  0,  -1 },
    {  472,   384, DIR_KEEP,  0,  -1 },
    {  472,   376, DIR_KEEP,  0,  -1 },
    {  520,   376, DIR_KEEP,  0,  -1 },
    {  520,   360, DIR_KEEP,  0,  -1 },
    {  672,   360, DIR_KEEP,  0,  -1 },
    {  672,   368, DIR_KEEP,  0,  -1 },
    {  688,   368, DIR_KEEP,  0,  -1 },
    {  688,   480, DIR_KEEP,  0,  -1 },
    {  672,   480, DIR_KEEP,  0,  -1 },
    {  672,   504, DIR_KEEP,  0,  -1 },
    {  648,   504, DIR_KEEP,  0,  -1 },
    {  648,   528, DIR_KEEP,  0,  -1 },
    {  592,   528, DIR_KEEP,  0,  -1 },
    {  592,   544, DIR_KEEP,  0,  -1 },
    {  252,   544, DIR_KEEP,  0,  -1 },
    {  252,   560, DIR_KEEP,  0,  -1 },
    {  212,   560, DIR_KEEP,  0,  -1 },
    {  212,   584, DIR_KEEP,  0,  -1 },
    {  188,   584, DIR_KEEP,  0,  -1 },
    {  188,   656, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_HughWithChild_00_4 = { s_Steps_HughWithChild_00_4, ARRAY_COUNT(s_Steps_HughWithChild_00_4) };

static const NpcMoveStep s_Steps_HughWithChild_00_5[] = {
    { 1480,     0, DIR_KEEP,  0,  -1 },
    { 1480,    40, DIR_KEEP,  0,  -1 },
    { 1456,    40, DIR_KEEP,  0,  -1 },
    { 1456,    72, DIR_KEEP,  0,  -1 },
    { 1440,    72, DIR_KEEP,  0,  -1 },
    { 1440,    96, DIR_KEEP,  0,  -1 },
    { 1424,    96, DIR_KEEP,  0,  -1 },
    { 1424,   136, DIR_KEEP,  0,  -1 },
    { 1400,   136, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    {  904,   280, DIR_KEEP,  0,  -1 },
    {  904,   264, DIR_KEEP,  0,  -1 },
    {  720,   264, DIR_KEEP,  0,  -1 },
    {  720,   288, DIR_KEEP,  0,  -1 },
    {  488,   288, DIR_KEEP,  0,  -1 },
    {  488,   192, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_HughWithChild_00_5 = { s_Steps_HughWithChild_00_5, ARRAY_COUNT(s_Steps_HughWithChild_00_5) };

static const NpcMoveStep s_Steps_HughWithChild_00_6[] = {
    {  168,   120, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_HughWithChild_00_6 = { s_Steps_HughWithChild_00_6, ARRAY_COUNT(s_Steps_HughWithChild_00_6) };

static const NpcMoveStep s_Steps_HughWithChild_00_7[] = {
    {   56,   128, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_HughWithChild_00_7 = { s_Steps_HughWithChild_00_7, ARRAY_COUNT(s_Steps_HughWithChild_00_7) };

static const RouteEntry s_Route_HughWithChild_00_Any[] = {
    {  6,  0, MAP_WALLY_HOUSE_BEDROOM, &s_Moves_HughWithChild_00_0 },
    {  8, 10, MAP_VILLAGE,             &s_Moves_HughWithChild_00_1 },
    { -1, -1, MAP_FOREST,              &s_Moves_HughWithChild_00_2 },
    { -1, -1, MAP_FOREST,              &s_Moves_HughWithChild_00_3 },
    { 15,  0, MAP_FOREST,              &s_Moves_HughWithChild_00_4 },
    { -1, -1, MAP_VILLAGE,             &s_Moves_HughWithChild_00_5 },
    { -1, -1, MAP_WALLY_HOUSE,         &s_Moves_HughWithChild_00_6 },
    { 21,  0, MAP_WALLY_HOUSE_BEDROOM, &s_Moves_HughWithChild_00_7 },
};

/* ---- Routine 1: any day, rain or snow ---- */

static const NpcMoveStep s_Steps_HughWithChild_01_0[] = {
    {   56,   128, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_HughWithChild_01_0 = { s_Steps_HughWithChild_01_0, ARRAY_COUNT(s_Steps_HughWithChild_01_0) };

static const NpcMoveStep s_Steps_HughWithChild_01_1[] = {
    {  488,   192, DIR_KEEP,  0,  -1 },
    {  488,   288, DIR_KEEP,  0,  -1 },
    {  720,   288, DIR_KEEP,  0,  -1 },
    {  720,   264, DIR_KEEP,  0,  -1 },
    {  804,   264, DIR_KEEP,  0,  -1 },
    {  804,   432, DIR_KEEP,  0,  -1 },
    {  752,   432, DIR_KEEP,  0,  -1 },
    {  752,   496, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
    { 1000,   472, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_HughWithChild_01_1 = { s_Steps_HughWithChild_01_1, ARRAY_COUNT(s_Steps_HughWithChild_01_1) };

static const NpcMoveStep s_Steps_HughWithChild_01_2[] = {
    {  112,   152, DIR_LEFT,  0,   5 },
    {  160,   152, DIR_RIGHT, 0,   5 },
};
static const NpcMoves s_Moves_HughWithChild_01_2 = { s_Steps_HughWithChild_01_2, ARRAY_COUNT(s_Steps_HughWithChild_01_2) };

static const NpcMoveStep s_Steps_HughWithChild_01_3[] = {
    { 1000,   472, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
    {  752,   496, DIR_KEEP,  0,  -1 },
    {  752,   432, DIR_KEEP,  0,  -1 },
    {  804,   432, DIR_KEEP,  0,  -1 },
    {  804,   264, DIR_KEEP,  0,  -1 },
    {  720,   264, DIR_KEEP,  0,  -1 },
    {  720,   288, DIR_KEEP,  0,  -1 },
    {  496,   288, DIR_KEEP,  0,  -1 },
    {  488,   192, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_HughWithChild_01_3 = { s_Steps_HughWithChild_01_3, ARRAY_COUNT(s_Steps_HughWithChild_01_3) };

static const NpcMoveStep s_Steps_HughWithChild_01_4[] = {
    {  168,   120, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_HughWithChild_01_4 = { s_Steps_HughWithChild_01_4, ARRAY_COUNT(s_Steps_HughWithChild_01_4) };

static const NpcMoveStep s_Steps_HughWithChild_01_5[] = {
    {   56,   128, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_HughWithChild_01_5 = { s_Steps_HughWithChild_01_5, ARRAY_COUNT(s_Steps_HughWithChild_01_5) };

static const RouteEntry s_Route_HughWithChild_01_Any[] = {
    {  6,  0, MAP_WALLY_HOUSE_BEDROOM, &s_Moves_HughWithChild_01_0 },
    {  9,  0, MAP_VILLAGE,             &s_Moves_HughWithChild_01_1 },
    { -1, -1, MAP_INN,                 &s_Moves_HughWithChild_01_2 },
    { 15,  0, MAP_VILLAGE,             &s_Moves_HughWithChild_01_3 },
    { -1, -1, MAP_WALLY_HOUSE,         &s_Moves_HughWithChild_01_4 },
    { 21,  0, MAP_WALLY_HOUSE_BEDROOM, &s_Moves_HughWithChild_01_5 },
};

/* ---- Routine 2: Friday ---- */

static const NpcMoveStep s_Steps_HughWithChild_02_0[] = {
    {   56,   128, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_HughWithChild_02_0 = { s_Steps_HughWithChild_02_0, ARRAY_COUNT(s_Steps_HughWithChild_02_0) };

static const NpcMoveStep s_Steps_HughWithChild_02_1[] = {
    {  168,   120, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_HughWithChild_02_1 = { s_Steps_HughWithChild_02_1, ARRAY_COUNT(s_Steps_HughWithChild_02_1) };

static const NpcMoveStep s_Steps_HughWithChild_02_2[] = {
    {  488,   192, DIR_KEEP,  0,  -1 },
    {  488,   288, DIR_KEEP,  0,  -1 },
    {  720,   288, DIR_KEEP,  0,  -1 },
    {  720,   264, DIR_KEEP,  0,  -1 },
    {  904,   264, DIR_KEEP,  0,  -1 },
    {  904,   280, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1544,   296, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_HughWithChild_02_2 = { s_Steps_HughWithChild_02_2, ARRAY_COUNT(s_Steps_HughWithChild_02_2) };

static const NpcMoveStep s_Steps_HughWithChild_02_3[] = {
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
static const NpcMoves s_Moves_HughWithChild_02_3 = { s_Steps_HughWithChild_02_3, ARRAY_COUNT(s_Steps_HughWithChild_02_3) };

static const NpcMoveStep s_Steps_HughWithChild_02_4[] = {
    {-0x80, -0x80, DIR_KEEP,  3,  -1 },
};
static const NpcMoves s_Moves_HughWithChild_02_4 = { s_Steps_HughWithChild_02_4, ARRAY_COUNT(s_Steps_HughWithChild_02_4) };

static const NpcMoveStep s_Steps_HughWithChild_02_5[] = {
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
static const NpcMoves s_Moves_HughWithChild_02_5 = { s_Steps_HughWithChild_02_5, ARRAY_COUNT(s_Steps_HughWithChild_02_5) };

static const NpcMoveStep s_Steps_HughWithChild_02_6[] = {
    { 1544,   296, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1120,   280, DIR_KEEP,  0,  -1 },
    { 1120,   496, DIR_KEEP,  0,  -1 },
    {  656,   496, DIR_KEEP,  0,  -1 },
    {  656,   440, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_HughWithChild_02_6 = { s_Steps_HughWithChild_02_6, ARRAY_COUNT(s_Steps_HughWithChild_02_6) };

static const NpcMoveStep s_Steps_HughWithChild_02_7[] = {
    {  112,   128, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_HughWithChild_02_7 = { s_Steps_HughWithChild_02_7, ARRAY_COUNT(s_Steps_HughWithChild_02_7) };

static const NpcMoveStep s_Steps_HughWithChild_02_8[] = {
    {  656,   440, DIR_KEEP,  0,  -1 },
    {  656,   496, DIR_KEEP,  0,  -1 },
    {  752,   496, DIR_KEEP,  0,  -1 },
    {  752,   432, DIR_KEEP,  0,  -1 },
    {  804,   432, DIR_KEEP,  0,  -1 },
    {  804,   264, DIR_KEEP,  0,  -1 },
    {  720,   264, DIR_KEEP,  0,  -1 },
    {  720,   288, DIR_KEEP,  0,  -1 },
    {  488,   288, DIR_KEEP,  0,  -1 },
    {  488,   192, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_HughWithChild_02_8 = { s_Steps_HughWithChild_02_8, ARRAY_COUNT(s_Steps_HughWithChild_02_8) };

static const NpcMoveStep s_Steps_HughWithChild_02_9[] = {
    {   56,   128, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_HughWithChild_02_9 = { s_Steps_HughWithChild_02_9, ARRAY_COUNT(s_Steps_HughWithChild_02_9) };

static const RouteEntry s_Route_HughWithChild_02_Friday[] = {
    {  6,  0, MAP_WALLY_HOUSE_BEDROOM, &s_Moves_HughWithChild_02_0 },
    {  8,  0, MAP_WALLY_HOUSE,         &s_Moves_HughWithChild_02_1 },
    {  9,  0, MAP_VILLAGE,             &s_Moves_HughWithChild_02_2 },
    { -1, -1, MAP_VESTA_FARM,          &s_Moves_HughWithChild_02_3 },
    { -1, -1, MAP_NONE,                &s_Moves_HughWithChild_02_4 },
    { 18, 35, MAP_VESTA_FARM,          &s_Moves_HughWithChild_02_5 },
    { -1, -1, MAP_VILLAGE,             &s_Moves_HughWithChild_02_6 },
    { -1, -1, MAP_BLUE_BAR,            &s_Moves_HughWithChild_02_7 },
    { 23,  5, MAP_VILLAGE,             &s_Moves_HughWithChild_02_8 },
    { -1, -1, MAP_WALLY_HOUSE_BEDROOM, &s_Moves_HughWithChild_02_9 },
};

/* ---- Routine 3: festival or storm ---- */

static const NpcMoveStep s_Steps_HughWithChild_03_0[] = {
    {   56,   128, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_HughWithChild_03_0 = { s_Steps_HughWithChild_03_0, ARRAY_COUNT(s_Steps_HughWithChild_03_0) };

static const RouteEntry s_Route_HughWithChild_03_FestivalOrStorm[] = {
    {  6,  0, MAP_WALLY_HOUSE_BEDROOM, &s_Moves_HughWithChild_03_0 },
};

extern const ScheduleVariant s_Schedule_HughWithChild[] = {
    { s_Route_HughWithChild_00_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_DRY, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_HughWithChild_00_Any) },
    { s_Route_HughWithChild_01_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_WET, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_HughWithChild_01_Any) },
    { s_Route_HughWithChild_02_Friday,          SCHED_DAY_FRIDAY,            SCHED_WEATHER_ANY, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_HughWithChild_02_Friday) },
    { s_Route_HughWithChild_03_FestivalOrStorm, SCHED_DAY_FESTIVAL_OR_STORM, SCHED_WEATHER_ANY, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_HughWithChild_03_FestivalOrStorm) },
    { NULL },
};
