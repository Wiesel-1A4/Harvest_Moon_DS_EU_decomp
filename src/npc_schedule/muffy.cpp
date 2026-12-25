/*
 * Schedule of Muffy (ENTITY_MUFFY, 0x03); see include/game/human_npc.h.
 */

#include "game/human_npc.h"

/* ---- Routine 0: any day, dry ---- */

static const NpcMoveStep s_Steps_Muffy_00_0[] = {
    {  168,   128, DIR_UP,    0,  10 },
    {  168,    64, DIR_DOWN,  0,  10 },
};
static const NpcMoves s_Moves_Muffy_00_0 = { s_Steps_Muffy_00_0, ARRAY_COUNT(s_Steps_Muffy_00_0) };

static const NpcMoveStep s_Steps_Muffy_00_1[] = {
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
    { 1496,   296, DIR_KEEP,  0,  -1 },
    { 1496,   280, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Muffy_00_1 = { s_Steps_Muffy_00_1, ARRAY_COUNT(s_Steps_Muffy_00_1) };

static const NpcMoveStep s_Steps_Muffy_00_2[] = {
    { 1496,   280, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Muffy_00_2 = { s_Steps_Muffy_00_2, ARRAY_COUNT(s_Steps_Muffy_00_2) };

static const NpcMoveStep s_Steps_Muffy_00_3[] = {
    { 1496,   280, DIR_KEEP,  0,  -1 },
    { 1496,   296, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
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
static const NpcMoves s_Moves_Muffy_00_3 = { s_Steps_Muffy_00_3, ARRAY_COUNT(s_Steps_Muffy_00_3) };

static const NpcMoveStep s_Steps_Muffy_00_4[] = {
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
    {  272,   216, DIR_KEEP,  0,  -1 },
    {  248,   216, DIR_KEEP,  0,  -1 },
    {  248,   192, DIR_KEEP,  0,  -1 },
    {  232,   192, DIR_KEEP,  0,  -1 },
    {  232,   168, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Muffy_00_4 = { s_Steps_Muffy_00_4, ARRAY_COUNT(s_Steps_Muffy_00_4) };

static const NpcMoveStep s_Steps_Muffy_00_5[] = {
    {  232,   168, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Muffy_00_5 = { s_Steps_Muffy_00_5, ARRAY_COUNT(s_Steps_Muffy_00_5) };

static const NpcMoveStep s_Steps_Muffy_00_6[] = {
    {  232,   168, DIR_KEEP,  0,  -1 },
    {  232,   192, DIR_KEEP,  0,  -1 },
    {  248,   192, DIR_KEEP,  0,  -1 },
    {  248,   216, DIR_KEEP,  0,  -1 },
    {  272,   216, DIR_KEEP,  0,  -1 },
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
static const NpcMoves s_Moves_Muffy_00_6 = { s_Steps_Muffy_00_6, ARRAY_COUNT(s_Steps_Muffy_00_6) };

static const NpcMoveStep s_Steps_Muffy_00_7[] = {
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
    {  804,   264, DIR_KEEP,  0,  -1 },
    {  804,   432, DIR_KEEP,  0,  -1 },
    {  752,   432, DIR_KEEP,  0,  -1 },
    {  752,   496, DIR_KEEP,  0,  -1 },
    {  656,   496, DIR_KEEP,  0,  -1 },
    {  656,   440, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Muffy_00_7 = { s_Steps_Muffy_00_7, ARRAY_COUNT(s_Steps_Muffy_00_7) };

static const NpcMoveStep s_Steps_Muffy_00_8[] = {
    {  128,    88, DIR_DOWN,  0,   5 },
    {  160,    88, DIR_DOWN,  0,   5 },
};
static const NpcMoves s_Moves_Muffy_00_8 = { s_Steps_Muffy_00_8, ARRAY_COUNT(s_Steps_Muffy_00_8) };

static const NpcMoveStep s_Steps_Muffy_00_9[] = {
    {  168,   128, DIR_UP,    0,  10 },
    {  168,    64, DIR_DOWN,  0,  10 },
};
static const NpcMoves s_Moves_Muffy_00_9 = { s_Steps_Muffy_00_9, ARRAY_COUNT(s_Steps_Muffy_00_9) };

static const RouteEntry s_Route_Muffy_00_Any[] = {
    {  6,  0, MAP_MUFFY_ROOM, &s_Moves_Muffy_00_0 },
    {  8,  0, MAP_VILLAGE,    &s_Moves_Muffy_00_1 },
    { -1, -1, MAP_VILLAGE,    &s_Moves_Muffy_00_2 },
    { 11,  0, MAP_VILLAGE,    &s_Moves_Muffy_00_3 },
    { -1, -1, MAP_FOREST,     &s_Moves_Muffy_00_4 },
    { -1, -1, MAP_FOREST,     &s_Moves_Muffy_00_5 },
    { 15,  0, MAP_FOREST,     &s_Moves_Muffy_00_6 },
    { -1, -1, MAP_VILLAGE,    &s_Moves_Muffy_00_7 },
    { -1, -1, MAP_BLUE_BAR,   &s_Moves_Muffy_00_8 },
    { 23,  0, MAP_MUFFY_ROOM, &s_Moves_Muffy_00_9 },
};

/* ---- Routine 1: any day, rain or snow ---- */

static const NpcMoveStep s_Steps_Muffy_01_0[] = {
    {  168,   128, DIR_UP,    0,  10 },
    {  168,    64, DIR_DOWN,  0,  10 },
};
static const NpcMoves s_Moves_Muffy_01_0 = { s_Steps_Muffy_01_0, ARRAY_COUNT(s_Steps_Muffy_01_0) };

static const NpcMoveStep s_Steps_Muffy_01_1[] = {
    {  656,   440, DIR_KEEP,  0,  -1 },
    {  656,   496, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
    { 1000,   472, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Muffy_01_1 = { s_Steps_Muffy_01_1, ARRAY_COUNT(s_Steps_Muffy_01_1) };

static const NpcMoveStep s_Steps_Muffy_01_2[] = {
    {   80,   184, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Muffy_01_2 = { s_Steps_Muffy_01_2, ARRAY_COUNT(s_Steps_Muffy_01_2) };

static const NpcMoveStep s_Steps_Muffy_01_3[] = {
    { 1000,   472, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
    {  656,   496, DIR_KEEP,  0,  -1 },
    {  656,   440, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Muffy_01_3 = { s_Steps_Muffy_01_3, ARRAY_COUNT(s_Steps_Muffy_01_3) };

static const NpcMoveStep s_Steps_Muffy_01_4[] = {
    {  128,    88, DIR_DOWN,  0,   5 },
    {  160,    88, DIR_DOWN,  0,   5 },
};
static const NpcMoves s_Moves_Muffy_01_4 = { s_Steps_Muffy_01_4, ARRAY_COUNT(s_Steps_Muffy_01_4) };

static const NpcMoveStep s_Steps_Muffy_01_5[] = {
    {  168,   128, DIR_UP,    0,  10 },
    {  168,    64, DIR_DOWN,  0,  10 },
};
static const NpcMoves s_Moves_Muffy_01_5 = { s_Steps_Muffy_01_5, ARRAY_COUNT(s_Steps_Muffy_01_5) };

static const RouteEntry s_Route_Muffy_01_Any[] = {
    {  6,  0, MAP_MUFFY_ROOM, &s_Moves_Muffy_01_0 },
    { 11,  0, MAP_VILLAGE,    &s_Moves_Muffy_01_1 },
    { -1, -1, MAP_INN,        &s_Moves_Muffy_01_2 },
    { 16,  0, MAP_VILLAGE,    &s_Moves_Muffy_01_3 },
    { -1, -1, MAP_BLUE_BAR,   &s_Moves_Muffy_01_4 },
    { 23,  0, MAP_MUFFY_ROOM, &s_Moves_Muffy_01_5 },
};

/* ---- Routine 2: Wednesday, dry ---- */

static const NpcMoveStep s_Steps_Muffy_02_0[] = {
    {  168,   128, DIR_UP,    0,  10 },
    {  168,    64, DIR_DOWN,  0,  10 },
};
static const NpcMoves s_Moves_Muffy_02_0 = { s_Steps_Muffy_02_0, ARRAY_COUNT(s_Steps_Muffy_02_0) };

static const NpcMoveStep s_Steps_Muffy_02_1[] = {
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
static const NpcMoves s_Moves_Muffy_02_1 = { s_Steps_Muffy_02_1, ARRAY_COUNT(s_Steps_Muffy_02_1) };

static const NpcMoveStep s_Steps_Muffy_02_2[] = {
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
static const NpcMoves s_Moves_Muffy_02_2 = { s_Steps_Muffy_02_2, ARRAY_COUNT(s_Steps_Muffy_02_2) };

static const NpcMoveStep s_Steps_Muffy_02_3[] = {
    {-0x80, -0x80, DIR_KEEP,  3,  -1 },
};
static const NpcMoves s_Moves_Muffy_02_3 = { s_Steps_Muffy_02_3, ARRAY_COUNT(s_Steps_Muffy_02_3) };

static const NpcMoveStep s_Steps_Muffy_02_4[] = {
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
static const NpcMoves s_Moves_Muffy_02_4 = { s_Steps_Muffy_02_4, ARRAY_COUNT(s_Steps_Muffy_02_4) };

static const NpcMoveStep s_Steps_Muffy_02_5[] = {
    { 1544,   296, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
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
static const NpcMoves s_Moves_Muffy_02_5 = { s_Steps_Muffy_02_5, ARRAY_COUNT(s_Steps_Muffy_02_5) };

static const NpcMoveStep s_Steps_Muffy_02_6[] = {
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
    {  272,   216, DIR_KEEP,  0,  -1 },
    {  248,   216, DIR_KEEP,  0,  -1 },
    {  248,   192, DIR_KEEP,  0,  -1 },
    {  232,   192, DIR_KEEP,  0,  -1 },
    {  232,   168, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Muffy_02_6 = { s_Steps_Muffy_02_6, ARRAY_COUNT(s_Steps_Muffy_02_6) };

static const NpcMoveStep s_Steps_Muffy_02_7[] = {
    {  232,   168, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Muffy_02_7 = { s_Steps_Muffy_02_7, ARRAY_COUNT(s_Steps_Muffy_02_7) };

static const NpcMoveStep s_Steps_Muffy_02_8[] = {
    {  232,   168, DIR_KEEP,  0,  -1 },
    {  232,   192, DIR_KEEP,  0,  -1 },
    {  248,   192, DIR_KEEP,  0,  -1 },
    {  248,   216, DIR_KEEP,  0,  -1 },
    {  272,   216, DIR_KEEP,  0,  -1 },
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
static const NpcMoves s_Moves_Muffy_02_8 = { s_Steps_Muffy_02_8, ARRAY_COUNT(s_Steps_Muffy_02_8) };

static const NpcMoveStep s_Steps_Muffy_02_9[] = {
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
    {  804,   264, DIR_KEEP,  0,  -1 },
    {  804,   432, DIR_KEEP,  0,  -1 },
    {  752,   432, DIR_KEEP,  0,  -1 },
    {  752,   496, DIR_KEEP,  0,  -1 },
    {  656,   496, DIR_KEEP,  0,  -1 },
    {  656,   440, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Muffy_02_9 = { s_Steps_Muffy_02_9, ARRAY_COUNT(s_Steps_Muffy_02_9) };

static const NpcMoveStep s_Steps_Muffy_02_10[] = {
    {  168,   128, DIR_UP,    0,  10 },
    {  168,    64, DIR_DOWN,  0,  10 },
};
static const NpcMoves s_Moves_Muffy_02_10 = { s_Steps_Muffy_02_10, ARRAY_COUNT(s_Steps_Muffy_02_10) };

static const RouteEntry s_Route_Muffy_02_Wednesday[] = {
    {  6,  0, MAP_MUFFY_ROOM, &s_Moves_Muffy_02_0 },
    {  8,  0, MAP_VILLAGE,    &s_Moves_Muffy_02_1 },
    { -1, -1, MAP_VESTA_FARM, &s_Moves_Muffy_02_2 },
    { -1, -1, MAP_NONE,       &s_Moves_Muffy_02_3 },
    { 16,  0, MAP_VESTA_FARM, &s_Moves_Muffy_02_4 },
    { -1, -1, MAP_VILLAGE,    &s_Moves_Muffy_02_5 },
    { -1, -1, MAP_FOREST,     &s_Moves_Muffy_02_6 },
    { -1, -1, MAP_FOREST,     &s_Moves_Muffy_02_7 },
    { 21,  0, MAP_FOREST,     &s_Moves_Muffy_02_8 },
    { -1, -1, MAP_VILLAGE,    &s_Moves_Muffy_02_9 },
    { -1, -1, MAP_MUFFY_ROOM, &s_Moves_Muffy_02_10 },
};

/* ---- Routine 3: Wednesday, rain or snow ---- */

static const NpcMoveStep s_Steps_Muffy_03_0[] = {
    {  168,   128, DIR_UP,    0,  10 },
    {  168,    64, DIR_DOWN,  0,  10 },
};
static const NpcMoves s_Moves_Muffy_03_0 = { s_Steps_Muffy_03_0, ARRAY_COUNT(s_Steps_Muffy_03_0) };

static const NpcMoveStep s_Steps_Muffy_03_1[] = {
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
static const NpcMoves s_Moves_Muffy_03_1 = { s_Steps_Muffy_03_1, ARRAY_COUNT(s_Steps_Muffy_03_1) };

static const NpcMoveStep s_Steps_Muffy_03_2[] = {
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
static const NpcMoves s_Moves_Muffy_03_2 = { s_Steps_Muffy_03_2, ARRAY_COUNT(s_Steps_Muffy_03_2) };

static const NpcMoveStep s_Steps_Muffy_03_3[] = {
    {-0x80, -0x80, DIR_KEEP,  3,  -1 },
};
static const NpcMoves s_Moves_Muffy_03_3 = { s_Steps_Muffy_03_3, ARRAY_COUNT(s_Steps_Muffy_03_3) };

static const NpcMoveStep s_Steps_Muffy_03_4[] = {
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
static const NpcMoves s_Moves_Muffy_03_4 = { s_Steps_Muffy_03_4, ARRAY_COUNT(s_Steps_Muffy_03_4) };

static const NpcMoveStep s_Steps_Muffy_03_5[] = {
    { 1544,   296, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1120,   280, DIR_KEEP,  0,  -1 },
    { 1120,   496, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
    { 1000,   472, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Muffy_03_5 = { s_Steps_Muffy_03_5, ARRAY_COUNT(s_Steps_Muffy_03_5) };

static const NpcMoveStep s_Steps_Muffy_03_6[] = {
    {   80,   184, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Muffy_03_6 = { s_Steps_Muffy_03_6, ARRAY_COUNT(s_Steps_Muffy_03_6) };

static const NpcMoveStep s_Steps_Muffy_03_7[] = {
    { 1000,   472, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
    {  656,   496, DIR_KEEP,  0,  -1 },
    {  656,   440, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Muffy_03_7 = { s_Steps_Muffy_03_7, ARRAY_COUNT(s_Steps_Muffy_03_7) };

static const NpcMoveStep s_Steps_Muffy_03_8[] = {
    {  168,   128, DIR_UP,    0,  10 },
    {  168,    64, DIR_DOWN,  0,  10 },
};
static const NpcMoves s_Moves_Muffy_03_8 = { s_Steps_Muffy_03_8, ARRAY_COUNT(s_Steps_Muffy_03_8) };

static const RouteEntry s_Route_Muffy_03_Wednesday[] = {
    {  6,  0, MAP_MUFFY_ROOM, &s_Moves_Muffy_03_0 },
    {  8,  0, MAP_VILLAGE,    &s_Moves_Muffy_03_1 },
    { -1, -1, MAP_VESTA_FARM, &s_Moves_Muffy_03_2 },
    { -1, -1, MAP_NONE,       &s_Moves_Muffy_03_3 },
    { 16,  0, MAP_VESTA_FARM, &s_Moves_Muffy_03_4 },
    { -1, -1, MAP_VILLAGE,    &s_Moves_Muffy_03_5 },
    { -1, -1, MAP_INN,        &s_Moves_Muffy_03_6 },
    { 21,  0, MAP_VILLAGE,    &s_Moves_Muffy_03_7 },
    { -1, -1, MAP_MUFFY_ROOM, &s_Moves_Muffy_03_8 },
};

/* ---- Routine 4: festival or storm ---- */

static const NpcMoveStep s_Steps_Muffy_04_0[] = {
    {  168,   128, DIR_UP,    0,  10 },
    {  168,    64, DIR_DOWN,  0,  10 },
};
static const NpcMoves s_Moves_Muffy_04_0 = { s_Steps_Muffy_04_0, ARRAY_COUNT(s_Steps_Muffy_04_0) };

static const RouteEntry s_Route_Muffy_04_FestivalOrStorm[] = {
    { -1, -1, MAP_MUFFY_ROOM, &s_Moves_Muffy_04_0 },
};

/* ---- Routine 5: any day, the player's wife ---- */

static const NpcMoveStep s_Steps_Muffy_05_0[] = {
    {  192,   112, DIR_DOWN,  0,   5 },
    {  248,   112, DIR_DOWN,  0,   5 },
};
static const NpcMoves s_Moves_Muffy_05_0 = { s_Steps_Muffy_05_0, ARRAY_COUNT(s_Steps_Muffy_05_0) };

static const NpcMoveStep s_Steps_Muffy_05_1[] = {
    {  288,    80, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Muffy_05_1 = { s_Steps_Muffy_05_1, ARRAY_COUNT(s_Steps_Muffy_05_1) };

static const NpcMoveStep s_Steps_Muffy_05_2[] = {
    {  192,   112, DIR_DOWN,  0,   5 },
    {  248,   112, DIR_DOWN,  0,   5 },
};
static const NpcMoves s_Moves_Muffy_05_2 = { s_Steps_Muffy_05_2, ARRAY_COUNT(s_Steps_Muffy_05_2) };

static const NpcMoveStep s_Steps_Muffy_05_3[] = {
    {   44,    72, DIR_DOWN,  3,  -1 },
};
static const NpcMoves s_Moves_Muffy_05_3 = { s_Steps_Muffy_05_3, ARRAY_COUNT(s_Steps_Muffy_05_3) };

static const RouteEntry s_Route_Muffy_05_Any[] = {
    {  6,  0, MAP_HOME, &s_Moves_Muffy_05_0 },
    { 12,  0, MAP_HOME, &s_Moves_Muffy_05_1 },
    { 19,  0, MAP_HOME, &s_Moves_Muffy_05_2 },
    { 22,  0, MAP_HOME, &s_Moves_Muffy_05_3 },
};

/* ---- Routine 6: Wednesday, the player's wife ---- */

static const NpcMoveStep s_Steps_Muffy_06_0[] = {
    {  192,   112, DIR_DOWN,  0,   5 },
    {  248,   112, DIR_DOWN,  0,   5 },
};
static const NpcMoves s_Moves_Muffy_06_0 = { s_Steps_Muffy_06_0, ARRAY_COUNT(s_Steps_Muffy_06_0) };

static const NpcMoveStep s_Steps_Muffy_06_1[] = {
    {  404,   528, DIR_KEEP,  0,  -1 },
    {  404,   552, DIR_KEEP,  0,  -1 },
    {  616,   552, DIR_KEEP,  0,  -1 },
    {  616,   656, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Muffy_06_1 = { s_Steps_Muffy_06_1, ARRAY_COUNT(s_Steps_Muffy_06_1) };

static const NpcMoveStep s_Steps_Muffy_06_2[] = {
    { 1128,     0, DIR_KEEP,  0,  -1 },
    { 1128,   280, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1544,   296, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Muffy_06_2 = { s_Steps_Muffy_06_2, ARRAY_COUNT(s_Steps_Muffy_06_2) };

static const NpcMoveStep s_Steps_Muffy_06_3[] = {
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
static const NpcMoves s_Moves_Muffy_06_3 = { s_Steps_Muffy_06_3, ARRAY_COUNT(s_Steps_Muffy_06_3) };

static const NpcMoveStep s_Steps_Muffy_06_4[] = {
    {-0x80, -0x80, DIR_KEEP,  3,  -1 },
};
static const NpcMoves s_Moves_Muffy_06_4 = { s_Steps_Muffy_06_4, ARRAY_COUNT(s_Steps_Muffy_06_4) };

static const NpcMoveStep s_Steps_Muffy_06_5[] = {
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
static const NpcMoves s_Moves_Muffy_06_5 = { s_Steps_Muffy_06_5, ARRAY_COUNT(s_Steps_Muffy_06_5) };

static const NpcMoveStep s_Steps_Muffy_06_6[] = {
    { 1544,   296, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1128,   280, DIR_KEEP,  0,  -1 },
    { 1128,     0, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Muffy_06_6 = { s_Steps_Muffy_06_6, ARRAY_COUNT(s_Steps_Muffy_06_6) };

static const NpcMoveStep s_Steps_Muffy_06_7[] = {
    {  616,   656, DIR_KEEP,  0,  -1 },
    {  616,   552, DIR_KEEP,  0,  -1 },
    {  404,   552, DIR_KEEP,  0,  -1 },
    {  404,   528, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Muffy_06_7 = { s_Steps_Muffy_06_7, ARRAY_COUNT(s_Steps_Muffy_06_7) };

static const NpcMoveStep s_Steps_Muffy_06_8[] = {
    {  192,   112, DIR_DOWN,  0,   5 },
    {  248,   112, DIR_DOWN,  0,   5 },
};
static const NpcMoves s_Moves_Muffy_06_8 = { s_Steps_Muffy_06_8, ARRAY_COUNT(s_Steps_Muffy_06_8) };

static const NpcMoveStep s_Steps_Muffy_06_9[] = {
    {   44,    72, DIR_DOWN,  3,  -1 },
};
static const NpcMoves s_Moves_Muffy_06_9 = { s_Steps_Muffy_06_9, ARRAY_COUNT(s_Steps_Muffy_06_9) };

static const RouteEntry s_Route_Muffy_06_Wednesday[] = {
    {  6,  0, MAP_HOME,       &s_Moves_Muffy_06_0 },
    {  9,  0, MAP_FARM,       &s_Moves_Muffy_06_1 },
    { -1, -1, MAP_VILLAGE,    &s_Moves_Muffy_06_2 },
    { -1, -1, MAP_VESTA_FARM, &s_Moves_Muffy_06_3 },
    { -1, -1, MAP_NONE,       &s_Moves_Muffy_06_4 },
    { 17,  0, MAP_VESTA_FARM, &s_Moves_Muffy_06_5 },
    { -1, -1, MAP_VILLAGE,    &s_Moves_Muffy_06_6 },
    { -1, -1, MAP_FARM,       &s_Moves_Muffy_06_7 },
    { -1, -1, MAP_HOME,       &s_Moves_Muffy_06_8 },
    { 22,  0, MAP_HOME,       &s_Moves_Muffy_06_9 },
};

/* ---- Routine 7: ill in bed, the player's wife ---- */

static const NpcMoveStep s_Steps_Muffy_07_0[] = {
    {   44,    72, DIR_DOWN,  3,  -1 },
};
static const NpcMoves s_Moves_Muffy_07_0 = { s_Steps_Muffy_07_0, ARRAY_COUNT(s_Steps_Muffy_07_0) };

static const RouteEntry s_Route_Muffy_07_WifeIsIll[] = {
    {  6,  0, MAP_HOME, &s_Moves_Muffy_07_0 },
};

/* ---- Routine 8: festival or storm, the player's wife ---- */

static const NpcMoveStep s_Steps_Muffy_08_0[] = {
    {  192,   112, DIR_DOWN,  0,   5 },
    {  248,   112, DIR_DOWN,  0,   5 },
};
static const NpcMoves s_Moves_Muffy_08_0 = { s_Steps_Muffy_08_0, ARRAY_COUNT(s_Steps_Muffy_08_0) };

static const NpcMoveStep s_Steps_Muffy_08_1[] = {
    {  288,    80, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Muffy_08_1 = { s_Steps_Muffy_08_1, ARRAY_COUNT(s_Steps_Muffy_08_1) };

static const NpcMoveStep s_Steps_Muffy_08_2[] = {
    {  192,   112, DIR_DOWN,  0,   5 },
    {  248,   112, DIR_DOWN,  0,   5 },
};
static const NpcMoves s_Moves_Muffy_08_2 = { s_Steps_Muffy_08_2, ARRAY_COUNT(s_Steps_Muffy_08_2) };

static const NpcMoveStep s_Steps_Muffy_08_3[] = {
    {   44,    72, DIR_DOWN,  3,  -1 },
};
static const NpcMoves s_Moves_Muffy_08_3 = { s_Steps_Muffy_08_3, ARRAY_COUNT(s_Steps_Muffy_08_3) };

static const RouteEntry s_Route_Muffy_08_FestivalOrStorm[] = {
    {  6,  0, MAP_HOME, &s_Moves_Muffy_08_0 },
    { 12,  0, MAP_HOME, &s_Moves_Muffy_08_1 },
    { 19,  0, MAP_HOME, &s_Moves_Muffy_08_2 },
    { 22,  0, MAP_HOME, &s_Moves_Muffy_08_3 },
};

/* ---- Routine 9: any day, dry, married to Griffin ---- */

static const NpcMoveStep s_Steps_Muffy_09_0[] = {
    {  168,   128, DIR_UP,    0,  10 },
    {  168,    64, DIR_DOWN,  0,  10 },
};
static const NpcMoves s_Moves_Muffy_09_0 = { s_Steps_Muffy_09_0, ARRAY_COUNT(s_Steps_Muffy_09_0) };

static const NpcMoveStep s_Steps_Muffy_09_1[] = {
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
    { 1496,   296, DIR_KEEP,  0,  -1 },
    { 1496,   280, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Muffy_09_1 = { s_Steps_Muffy_09_1, ARRAY_COUNT(s_Steps_Muffy_09_1) };

static const NpcMoveStep s_Steps_Muffy_09_2[] = {
    { 1496,   280, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Muffy_09_2 = { s_Steps_Muffy_09_2, ARRAY_COUNT(s_Steps_Muffy_09_2) };

static const NpcMoveStep s_Steps_Muffy_09_3[] = {
    { 1496,   280, DIR_KEEP,  0,  -1 },
    { 1496,   296, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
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
static const NpcMoves s_Moves_Muffy_09_3 = { s_Steps_Muffy_09_3, ARRAY_COUNT(s_Steps_Muffy_09_3) };

static const NpcMoveStep s_Steps_Muffy_09_4[] = {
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
    {  272,   216, DIR_KEEP,  0,  -1 },
    {  248,   216, DIR_KEEP,  0,  -1 },
    {  248,   192, DIR_KEEP,  0,  -1 },
    {  232,   192, DIR_KEEP,  0,  -1 },
    {  232,   168, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Muffy_09_4 = { s_Steps_Muffy_09_4, ARRAY_COUNT(s_Steps_Muffy_09_4) };

static const NpcMoveStep s_Steps_Muffy_09_5[] = {
    {  232,   168, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Muffy_09_5 = { s_Steps_Muffy_09_5, ARRAY_COUNT(s_Steps_Muffy_09_5) };

static const NpcMoveStep s_Steps_Muffy_09_6[] = {
    {  232,   168, DIR_KEEP,  0,  -1 },
    {  232,   192, DIR_KEEP,  0,  -1 },
    {  248,   192, DIR_KEEP,  0,  -1 },
    {  248,   216, DIR_KEEP,  0,  -1 },
    {  272,   216, DIR_KEEP,  0,  -1 },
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
static const NpcMoves s_Moves_Muffy_09_6 = { s_Steps_Muffy_09_6, ARRAY_COUNT(s_Steps_Muffy_09_6) };

static const NpcMoveStep s_Steps_Muffy_09_7[] = {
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
    {  804,   264, DIR_KEEP,  0,  -1 },
    {  804,   432, DIR_KEEP,  0,  -1 },
    {  752,   432, DIR_KEEP,  0,  -1 },
    {  752,   496, DIR_KEEP,  0,  -1 },
    {  656,   496, DIR_KEEP,  0,  -1 },
    {  656,   440, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Muffy_09_7 = { s_Steps_Muffy_09_7, ARRAY_COUNT(s_Steps_Muffy_09_7) };

static const NpcMoveStep s_Steps_Muffy_09_8[] = {
    {  128,    88, DIR_DOWN,  0,   5 },
    {  160,    88, DIR_DOWN,  0,   5 },
};
static const NpcMoves s_Moves_Muffy_09_8 = { s_Steps_Muffy_09_8, ARRAY_COUNT(s_Steps_Muffy_09_8) };

static const NpcMoveStep s_Steps_Muffy_09_9[] = {
    {  168,   128, DIR_UP,    0,  10 },
    {  168,    64, DIR_DOWN,  0,  10 },
};
static const NpcMoves s_Moves_Muffy_09_9 = { s_Steps_Muffy_09_9, ARRAY_COUNT(s_Steps_Muffy_09_9) };

static const RouteEntry s_Route_Muffy_09_Any[] = {
    {  6,  0, MAP_MUFFY_ROOM, &s_Moves_Muffy_09_0 },
    {  8,  0, MAP_VILLAGE,    &s_Moves_Muffy_09_1 },
    { -1, -1, MAP_VILLAGE,    &s_Moves_Muffy_09_2 },
    { 11,  0, MAP_VILLAGE,    &s_Moves_Muffy_09_3 },
    { -1, -1, MAP_FOREST,     &s_Moves_Muffy_09_4 },
    { -1, -1, MAP_FOREST,     &s_Moves_Muffy_09_5 },
    { 15,  0, MAP_FOREST,     &s_Moves_Muffy_09_6 },
    { -1, -1, MAP_VILLAGE,    &s_Moves_Muffy_09_7 },
    { -1, -1, MAP_BLUE_BAR,   &s_Moves_Muffy_09_8 },
    { 23,  0, MAP_MUFFY_ROOM, &s_Moves_Muffy_09_9 },
};

/* ---- Routine 10: any day, rain or snow, married to Griffin ---- */

static const NpcMoveStep s_Steps_Muffy_10_0[] = {
    {  168,   128, DIR_UP,    0,  10 },
    {  168,    64, DIR_DOWN,  0,  10 },
};
static const NpcMoves s_Moves_Muffy_10_0 = { s_Steps_Muffy_10_0, ARRAY_COUNT(s_Steps_Muffy_10_0) };

static const NpcMoveStep s_Steps_Muffy_10_1[] = {
    {  656,   440, DIR_KEEP,  0,  -1 },
    {  656,   496, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
    { 1000,   472, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Muffy_10_1 = { s_Steps_Muffy_10_1, ARRAY_COUNT(s_Steps_Muffy_10_1) };

static const NpcMoveStep s_Steps_Muffy_10_2[] = {
    {   80,   184, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Muffy_10_2 = { s_Steps_Muffy_10_2, ARRAY_COUNT(s_Steps_Muffy_10_2) };

static const NpcMoveStep s_Steps_Muffy_10_3[] = {
    { 1000,   472, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
    {  656,   496, DIR_KEEP,  0,  -1 },
    {  656,   440, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Muffy_10_3 = { s_Steps_Muffy_10_3, ARRAY_COUNT(s_Steps_Muffy_10_3) };

static const NpcMoveStep s_Steps_Muffy_10_4[] = {
    {  128,    88, DIR_DOWN,  0,   5 },
    {  160,    88, DIR_DOWN,  0,   5 },
};
static const NpcMoves s_Moves_Muffy_10_4 = { s_Steps_Muffy_10_4, ARRAY_COUNT(s_Steps_Muffy_10_4) };

static const NpcMoveStep s_Steps_Muffy_10_5[] = {
    {  168,   128, DIR_UP,    0,  10 },
    {  168,    64, DIR_DOWN,  0,  10 },
};
static const NpcMoves s_Moves_Muffy_10_5 = { s_Steps_Muffy_10_5, ARRAY_COUNT(s_Steps_Muffy_10_5) };

static const RouteEntry s_Route_Muffy_10_Any[] = {
    {  6,  0, MAP_MUFFY_ROOM, &s_Moves_Muffy_10_0 },
    { 11,  0, MAP_VILLAGE,    &s_Moves_Muffy_10_1 },
    { -1, -1, MAP_INN,        &s_Moves_Muffy_10_2 },
    { 16,  0, MAP_VILLAGE,    &s_Moves_Muffy_10_3 },
    { -1, -1, MAP_BLUE_BAR,   &s_Moves_Muffy_10_4 },
    { 23,  0, MAP_MUFFY_ROOM, &s_Moves_Muffy_10_5 },
};

/* ---- Routine 11: Wednesday, dry, married to Griffin ---- */

static const NpcMoveStep s_Steps_Muffy_11_0[] = {
    {  168,   128, DIR_UP,    0,  10 },
    {  168,    64, DIR_DOWN,  0,  10 },
};
static const NpcMoves s_Moves_Muffy_11_0 = { s_Steps_Muffy_11_0, ARRAY_COUNT(s_Steps_Muffy_11_0) };

static const NpcMoveStep s_Steps_Muffy_11_1[] = {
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
static const NpcMoves s_Moves_Muffy_11_1 = { s_Steps_Muffy_11_1, ARRAY_COUNT(s_Steps_Muffy_11_1) };

static const NpcMoveStep s_Steps_Muffy_11_2[] = {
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
static const NpcMoves s_Moves_Muffy_11_2 = { s_Steps_Muffy_11_2, ARRAY_COUNT(s_Steps_Muffy_11_2) };

static const NpcMoveStep s_Steps_Muffy_11_3[] = {
    {-0x80, -0x80, DIR_KEEP,  3,  -1 },
};
static const NpcMoves s_Moves_Muffy_11_3 = { s_Steps_Muffy_11_3, ARRAY_COUNT(s_Steps_Muffy_11_3) };

static const NpcMoveStep s_Steps_Muffy_11_4[] = {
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
static const NpcMoves s_Moves_Muffy_11_4 = { s_Steps_Muffy_11_4, ARRAY_COUNT(s_Steps_Muffy_11_4) };

static const NpcMoveStep s_Steps_Muffy_11_5[] = {
    { 1544,   296, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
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
static const NpcMoves s_Moves_Muffy_11_5 = { s_Steps_Muffy_11_5, ARRAY_COUNT(s_Steps_Muffy_11_5) };

static const NpcMoveStep s_Steps_Muffy_11_6[] = {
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
    {  272,   216, DIR_KEEP,  0,  -1 },
    {  248,   216, DIR_KEEP,  0,  -1 },
    {  248,   192, DIR_KEEP,  0,  -1 },
    {  232,   192, DIR_KEEP,  0,  -1 },
    {  232,   168, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Muffy_11_6 = { s_Steps_Muffy_11_6, ARRAY_COUNT(s_Steps_Muffy_11_6) };

static const NpcMoveStep s_Steps_Muffy_11_7[] = {
    {  232,   168, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Muffy_11_7 = { s_Steps_Muffy_11_7, ARRAY_COUNT(s_Steps_Muffy_11_7) };

static const NpcMoveStep s_Steps_Muffy_11_8[] = {
    {  232,   168, DIR_KEEP,  0,  -1 },
    {  232,   192, DIR_KEEP,  0,  -1 },
    {  248,   192, DIR_KEEP,  0,  -1 },
    {  248,   216, DIR_KEEP,  0,  -1 },
    {  272,   216, DIR_KEEP,  0,  -1 },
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
static const NpcMoves s_Moves_Muffy_11_8 = { s_Steps_Muffy_11_8, ARRAY_COUNT(s_Steps_Muffy_11_8) };

static const NpcMoveStep s_Steps_Muffy_11_9[] = {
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
    {  804,   264, DIR_KEEP,  0,  -1 },
    {  804,   432, DIR_KEEP,  0,  -1 },
    {  752,   432, DIR_KEEP,  0,  -1 },
    {  752,   496, DIR_KEEP,  0,  -1 },
    {  656,   496, DIR_KEEP,  0,  -1 },
    {  656,   440, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Muffy_11_9 = { s_Steps_Muffy_11_9, ARRAY_COUNT(s_Steps_Muffy_11_9) };

static const NpcMoveStep s_Steps_Muffy_11_10[] = {
    {  168,   128, DIR_UP,    0,  10 },
    {  168,    64, DIR_DOWN,  0,  10 },
};
static const NpcMoves s_Moves_Muffy_11_10 = { s_Steps_Muffy_11_10, ARRAY_COUNT(s_Steps_Muffy_11_10) };

static const RouteEntry s_Route_Muffy_11_Wednesday[] = {
    {  6,  0, MAP_MUFFY_ROOM, &s_Moves_Muffy_11_0 },
    {  8,  0, MAP_VILLAGE,    &s_Moves_Muffy_11_1 },
    { -1, -1, MAP_VESTA_FARM, &s_Moves_Muffy_11_2 },
    { -1, -1, MAP_NONE,       &s_Moves_Muffy_11_3 },
    { 16,  0, MAP_VESTA_FARM, &s_Moves_Muffy_11_4 },
    { -1, -1, MAP_VILLAGE,    &s_Moves_Muffy_11_5 },
    { -1, -1, MAP_FOREST,     &s_Moves_Muffy_11_6 },
    { -1, -1, MAP_FOREST,     &s_Moves_Muffy_11_7 },
    { 21,  0, MAP_FOREST,     &s_Moves_Muffy_11_8 },
    { -1, -1, MAP_VILLAGE,    &s_Moves_Muffy_11_9 },
    { -1, -1, MAP_MUFFY_ROOM, &s_Moves_Muffy_11_10 },
};

/* ---- Routine 12: Wednesday, rain or snow, married to Griffin ---- */

static const NpcMoveStep s_Steps_Muffy_12_0[] = {
    {  168,   128, DIR_UP,    0,  10 },
    {  168,    64, DIR_DOWN,  0,  10 },
};
static const NpcMoves s_Moves_Muffy_12_0 = { s_Steps_Muffy_12_0, ARRAY_COUNT(s_Steps_Muffy_12_0) };

static const NpcMoveStep s_Steps_Muffy_12_1[] = {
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
static const NpcMoves s_Moves_Muffy_12_1 = { s_Steps_Muffy_12_1, ARRAY_COUNT(s_Steps_Muffy_12_1) };

static const NpcMoveStep s_Steps_Muffy_12_2[] = {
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
static const NpcMoves s_Moves_Muffy_12_2 = { s_Steps_Muffy_12_2, ARRAY_COUNT(s_Steps_Muffy_12_2) };

static const NpcMoveStep s_Steps_Muffy_12_3[] = {
    {-0x80, -0x80, DIR_KEEP,  3,  -1 },
};
static const NpcMoves s_Moves_Muffy_12_3 = { s_Steps_Muffy_12_3, ARRAY_COUNT(s_Steps_Muffy_12_3) };

static const NpcMoveStep s_Steps_Muffy_12_4[] = {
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
static const NpcMoves s_Moves_Muffy_12_4 = { s_Steps_Muffy_12_4, ARRAY_COUNT(s_Steps_Muffy_12_4) };

static const NpcMoveStep s_Steps_Muffy_12_5[] = {
    { 1544,   296, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1120,   280, DIR_KEEP,  0,  -1 },
    { 1120,   496, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
    { 1000,   472, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Muffy_12_5 = { s_Steps_Muffy_12_5, ARRAY_COUNT(s_Steps_Muffy_12_5) };

static const NpcMoveStep s_Steps_Muffy_12_6[] = {
    {   80,   184, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Muffy_12_6 = { s_Steps_Muffy_12_6, ARRAY_COUNT(s_Steps_Muffy_12_6) };

static const NpcMoveStep s_Steps_Muffy_12_7[] = {
    { 1000,   472, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
    {  656,   496, DIR_KEEP,  0,  -1 },
    {  656,   440, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Muffy_12_7 = { s_Steps_Muffy_12_7, ARRAY_COUNT(s_Steps_Muffy_12_7) };

static const NpcMoveStep s_Steps_Muffy_12_8[] = {
    {  168,   128, DIR_UP,    0,  10 },
    {  168,    64, DIR_DOWN,  0,  10 },
};
static const NpcMoves s_Moves_Muffy_12_8 = { s_Steps_Muffy_12_8, ARRAY_COUNT(s_Steps_Muffy_12_8) };

static const RouteEntry s_Route_Muffy_12_Wednesday[] = {
    {  6,  0, MAP_MUFFY_ROOM, &s_Moves_Muffy_12_0 },
    {  8,  0, MAP_VILLAGE,    &s_Moves_Muffy_12_1 },
    { -1, -1, MAP_VESTA_FARM, &s_Moves_Muffy_12_2 },
    { -1, -1, MAP_NONE,       &s_Moves_Muffy_12_3 },
    { 16,  0, MAP_VESTA_FARM, &s_Moves_Muffy_12_4 },
    { -1, -1, MAP_VILLAGE,    &s_Moves_Muffy_12_5 },
    { -1, -1, MAP_INN,        &s_Moves_Muffy_12_6 },
    { 21,  0, MAP_VILLAGE,    &s_Moves_Muffy_12_7 },
    { -1, -1, MAP_MUFFY_ROOM, &s_Moves_Muffy_12_8 },
};

/* ---- Routine 13: festival or storm, married to Griffin ---- */

static const NpcMoveStep s_Steps_Muffy_13_0[] = {
    {  168,   128, DIR_UP,    0,  10 },
    {  168,    64, DIR_DOWN,  0,  10 },
};
static const NpcMoves s_Moves_Muffy_13_0 = { s_Steps_Muffy_13_0, ARRAY_COUNT(s_Steps_Muffy_13_0) };

static const RouteEntry s_Route_Muffy_13_FestivalOrStorm[] = {
    { -1, -1, MAP_MUFFY_ROOM, &s_Moves_Muffy_13_0 },
};

extern const ScheduleVariant s_Schedule_Muffy[] = {
    { s_Route_Muffy_00_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_DRY, SCHED_NORMAL,             SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Muffy_00_Any) },
    { s_Route_Muffy_01_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_WET, SCHED_NORMAL,             SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Muffy_01_Any) },
    { s_Route_Muffy_02_Wednesday,       SCHED_DAY_WEDNESDAY,         SCHED_WEATHER_DRY, SCHED_NORMAL,             SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Muffy_02_Wednesday) },
    { s_Route_Muffy_03_Wednesday,       SCHED_DAY_WEDNESDAY,         SCHED_WEATHER_WET, SCHED_NORMAL,             SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Muffy_03_Wednesday) },
    { s_Route_Muffy_04_FestivalOrStorm, SCHED_DAY_FESTIVAL_OR_STORM, SCHED_WEATHER_ANY, SCHED_NORMAL,             SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Muffy_04_FestivalOrStorm) },
    { s_Route_Muffy_05_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_ANY, SCHED_PLAYERS_WIFE,       SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Muffy_05_Any) },
    { s_Route_Muffy_06_Wednesday,       SCHED_DAY_WEDNESDAY,         SCHED_WEATHER_ANY, SCHED_PLAYERS_WIFE,       SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Muffy_06_Wednesday) },
    { s_Route_Muffy_07_WifeIsIll,       SCHED_DAY_MUFFY_ILL,         SCHED_WEATHER_ANY, SCHED_PLAYERS_WIFE,       SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Muffy_07_WifeIsIll) },
    { s_Route_Muffy_08_FestivalOrStorm, SCHED_DAY_FESTIVAL_OR_STORM, SCHED_WEATHER_ANY, SCHED_PLAYERS_WIFE,       SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Muffy_08_FestivalOrStorm) },
    { s_Route_Muffy_09_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_DRY, SCHED_MUFFY_WITH_GRIFFIN, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Muffy_09_Any) },
    { s_Route_Muffy_10_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_WET, SCHED_MUFFY_WITH_GRIFFIN, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Muffy_10_Any) },
    { s_Route_Muffy_11_Wednesday,       SCHED_DAY_WEDNESDAY,         SCHED_WEATHER_DRY, SCHED_MUFFY_WITH_GRIFFIN, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Muffy_11_Wednesday) },
    { s_Route_Muffy_12_Wednesday,       SCHED_DAY_WEDNESDAY,         SCHED_WEATHER_WET, SCHED_MUFFY_WITH_GRIFFIN, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Muffy_12_Wednesday) },
    { s_Route_Muffy_13_FestivalOrStorm, SCHED_DAY_FESTIVAL_OR_STORM, SCHED_WEATHER_ANY, SCHED_MUFFY_WITH_GRIFFIN, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Muffy_13_FestivalOrStorm) },
    { NULL },
};
