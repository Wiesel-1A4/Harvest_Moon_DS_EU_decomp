/*
 * Schedule of the child, third stage (ENTITY_CHILD, 0x01); see include/game/human_npc.h.
 */

#include "game/human_npc.h"

/* ---- Routine 0: any day, dry ---- */

static const NpcMoveStep s_Steps_ChildStage2_00_0[] = {
    {  104,   144, DIR_LEFT,  0,  15 },
    {  168,   144, DIR_RIGHT, 0,  15 },
};
static const NpcMoves s_Moves_ChildStage2_00_0 = { s_Steps_ChildStage2_00_0, ARRAY_COUNT(s_Steps_ChildStage2_00_0) };

static const NpcMoveStep s_Steps_ChildStage2_00_1[] = {
    {  404,   528, DIR_KEEP,  0,  -1 },
    {  404,   552, DIR_KEEP,  0,  -1 },
    {  616,   552, DIR_KEEP,  0,  -1 },
    {  616,   656, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_ChildStage2_00_1 = { s_Steps_ChildStage2_00_1, ARRAY_COUNT(s_Steps_ChildStage2_00_1) };

static const NpcMoveStep s_Steps_ChildStage2_00_2[] = {
    { 1128,     0, DIR_KEEP,  0,  -1 },
    { 1128,   280, DIR_KEEP,  0,  -1 },
    { 1296,   280, DIR_KEEP,  0,  -1 },
    { 1296,   608, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_ChildStage2_00_2 = { s_Steps_ChildStage2_00_2, ARRAY_COUNT(s_Steps_ChildStage2_00_2) };

static const NpcMoveStep s_Steps_ChildStage2_00_3[] = {
    { 1300,     0, DIR_KEEP,  0,  -1 },
    { 1300,    48, DIR_KEEP,  0,  -1 },
    { 1328,    48, DIR_KEEP,  0,  -1 },
    { 1328,   104, DIR_KEEP,  0,  -1 },
    { 1304,   104, DIR_KEEP,  0,  -1 },
    { 1304,   120, DIR_KEEP,  0,  -1 },
    { 1256,   120, DIR_KEEP,  0,  -1 },
    { 1256,   128, DIR_KEEP,  0,  -1 },
    { 1216,   128, DIR_KEEP,  0,  -1 },
    { 1216,   152, DIR_KEEP,  0,  -1 },
    { 1184,   152, DIR_KEEP,  0,  -1 },
    { 1184,   480, DIR_KEEP,  0,  -1 },
    { 1040,   480, DIR_KEEP,  0,  -1 },
    { 1040,   648, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_ChildStage2_00_3 = { s_Steps_ChildStage2_00_3, ARRAY_COUNT(s_Steps_ChildStage2_00_3) };

static const NpcMoveStep s_Steps_ChildStage2_00_4[] = {
    {  256,     0, DIR_KEEP,  0,  -1 },
    {  256,   456, DIR_KEEP,  0,  -1 },
    {  336,   456, DIR_KEEP,  0,  -1 },
    {  336,   464, DIR_KEEP,  0,  -1 },
    {  344,   464, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_ChildStage2_00_4 = { s_Steps_ChildStage2_00_4, ARRAY_COUNT(s_Steps_ChildStage2_00_4) };

static const NpcMoveStep s_Steps_ChildStage2_00_5[] = {
    {  344,   464, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_ChildStage2_00_5 = { s_Steps_ChildStage2_00_5, ARRAY_COUNT(s_Steps_ChildStage2_00_5) };

static const NpcMoveStep s_Steps_ChildStage2_00_6[] = {
    {  344,   464, DIR_KEEP,  0,  -1 },
    {  336,   464, DIR_KEEP,  0,  -1 },
    {  336,   456, DIR_KEEP,  0,  -1 },
    {  256,   456, DIR_KEEP,  0,  -1 },
    {  256,     0, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_ChildStage2_00_6 = { s_Steps_ChildStage2_00_6, ARRAY_COUNT(s_Steps_ChildStage2_00_6) };

static const NpcMoveStep s_Steps_ChildStage2_00_7[] = {
    { 1040,   648, DIR_KEEP,  0,  -1 },
    { 1040,   480, DIR_KEEP,  0,  -1 },
    { 1184,   480, DIR_KEEP,  0,  -1 },
    { 1184,   152, DIR_KEEP,  0,  -1 },
    { 1216,   152, DIR_KEEP,  0,  -1 },
    { 1216,   128, DIR_KEEP,  0,  -1 },
    { 1256,   128, DIR_KEEP,  0,  -1 },
    { 1256,   120, DIR_KEEP,  0,  -1 },
    { 1304,   120, DIR_KEEP,  0,  -1 },
    { 1304,   104, DIR_KEEP,  0,  -1 },
    { 1328,   104, DIR_KEEP,  0,  -1 },
    { 1328,    48, DIR_KEEP,  0,  -1 },
    { 1300,    48, DIR_KEEP,  0,  -1 },
    { 1300,     0, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_ChildStage2_00_7 = { s_Steps_ChildStage2_00_7, ARRAY_COUNT(s_Steps_ChildStage2_00_7) };

static const NpcMoveStep s_Steps_ChildStage2_00_8[] = {
    { 1296,   608, DIR_KEEP,  0,  -1 },
    { 1296,   280, DIR_KEEP,  0,  -1 },
    { 1128,   280, DIR_KEEP,  0,  -1 },
    { 1128,     0, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_ChildStage2_00_8 = { s_Steps_ChildStage2_00_8, ARRAY_COUNT(s_Steps_ChildStage2_00_8) };

static const NpcMoveStep s_Steps_ChildStage2_00_9[] = {
    {  616,   656, DIR_KEEP,  0,  -1 },
    {  616,   552, DIR_KEEP,  0,  -1 },
    {  404,   552, DIR_KEEP,  0,  -1 },
    {  404,   528, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_ChildStage2_00_9 = { s_Steps_ChildStage2_00_9, ARRAY_COUNT(s_Steps_ChildStage2_00_9) };

static const NpcMoveStep s_Steps_ChildStage2_00_10[] = {
    {  104,   144, DIR_LEFT,  0,  15 },
    {  168,   144, DIR_RIGHT, 0,  15 },
};
static const NpcMoves s_Moves_ChildStage2_00_10 = { s_Steps_ChildStage2_00_10, ARRAY_COUNT(s_Steps_ChildStage2_00_10) };

static const NpcMoveStep s_Steps_ChildStage2_00_11[] = {
    {   20,    72, DIR_DOWN,  3,  -1 },
};
static const NpcMoves s_Moves_ChildStage2_00_11 = { s_Steps_ChildStage2_00_11, ARRAY_COUNT(s_Steps_ChildStage2_00_11) };

static const RouteEntry s_Route_ChildStage2_00_Any[] = {
    {  6,  0, MAP_HOME,       &s_Moves_ChildStage2_00_0 },
    {  8,  5, MAP_FARM,       &s_Moves_ChildStage2_00_1 },
    { -1, -1, MAP_VILLAGE,    &s_Moves_ChildStage2_00_2 },
    { -1, -1, MAP_BEACH_ROAD, &s_Moves_ChildStage2_00_3 },
    { -1, -1, MAP_BEACH,      &s_Moves_ChildStage2_00_4 },
    { -1, -1, MAP_BEACH,      &s_Moves_ChildStage2_00_5 },
    { 17,  0, MAP_BEACH,      &s_Moves_ChildStage2_00_6 },
    { -1, -1, MAP_BEACH_ROAD, &s_Moves_ChildStage2_00_7 },
    { -1, -1, MAP_VILLAGE,    &s_Moves_ChildStage2_00_8 },
    { -1, -1, MAP_FARM,       &s_Moves_ChildStage2_00_9 },
    { -1, -1, MAP_HOME,       &s_Moves_ChildStage2_00_10 },
    { 22,  0, MAP_HOME,       &s_Moves_ChildStage2_00_11 },
};

/* ---- Routine 1: any day, rain or snow ---- */

static const NpcMoveStep s_Steps_ChildStage2_01_0[] = {
    {  104,   144, DIR_LEFT,  0,  15 },
    {  168,   144, DIR_RIGHT, 0,  15 },
};
static const NpcMoves s_Moves_ChildStage2_01_0 = { s_Steps_ChildStage2_01_0, ARRAY_COUNT(s_Steps_ChildStage2_01_0) };

static const NpcMoveStep s_Steps_ChildStage2_01_1[] = {
    {   20,    72, DIR_DOWN,  3,  -1 },
};
static const NpcMoves s_Moves_ChildStage2_01_1 = { s_Steps_ChildStage2_01_1, ARRAY_COUNT(s_Steps_ChildStage2_01_1) };

static const RouteEntry s_Route_ChildStage2_01_Any[] = {
    {  6,  0, MAP_HOME, &s_Moves_ChildStage2_01_0 },
    { 22,  0, MAP_HOME, &s_Moves_ChildStage2_01_1 },
};

/* ---- Routine 2: Wednesday ---- */

static const NpcMoveStep s_Steps_ChildStage2_02_0[] = {
    {  104,   144, DIR_LEFT,  0,  15 },
    {  168,   144, DIR_RIGHT, 0,  15 },
};
static const NpcMoves s_Moves_ChildStage2_02_0 = { s_Steps_ChildStage2_02_0, ARRAY_COUNT(s_Steps_ChildStage2_02_0) };

static const NpcMoveStep s_Steps_ChildStage2_02_1[] = {
    {  404,   528, DIR_KEEP,  0,  -1 },
    {  404,   552, DIR_KEEP,  0,  -1 },
    {  616,   552, DIR_KEEP,  0,  -1 },
    {  616,   656, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_ChildStage2_02_1 = { s_Steps_ChildStage2_02_1, ARRAY_COUNT(s_Steps_ChildStage2_02_1) };

static const NpcMoveStep s_Steps_ChildStage2_02_2[] = {
    { 1128,     0, DIR_KEEP,  0,  -1 },
    { 1128,   280, DIR_KEEP,  0,  -1 },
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
static const NpcMoves s_Moves_ChildStage2_02_2 = { s_Steps_ChildStage2_02_2, ARRAY_COUNT(s_Steps_ChildStage2_02_2) };

static const NpcMoveStep s_Steps_ChildStage2_02_3[] = {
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
    {  152,   192, DIR_KEEP,  0,  -1 },
    {  152,   168, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_ChildStage2_02_3 = { s_Steps_ChildStage2_02_3, ARRAY_COUNT(s_Steps_ChildStage2_02_3) };

static const NpcMoveStep s_Steps_ChildStage2_02_4[] = {
    {  152,   168, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_ChildStage2_02_4 = { s_Steps_ChildStage2_02_4, ARRAY_COUNT(s_Steps_ChildStage2_02_4) };

static const NpcMoveStep s_Steps_ChildStage2_02_5[] = {
    {  152,   168, DIR_KEEP,  0,  -1 },
    {  152,   192, DIR_KEEP,  0,  -1 },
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
static const NpcMoves s_Moves_ChildStage2_02_5 = { s_Steps_ChildStage2_02_5, ARRAY_COUNT(s_Steps_ChildStage2_02_5) };

static const NpcMoveStep s_Steps_ChildStage2_02_6[] = {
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
    { 1120,   280, DIR_KEEP,  0,  -1 },
    { 1120,   496, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
    { 1000,   472, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_ChildStage2_02_6 = { s_Steps_ChildStage2_02_6, ARRAY_COUNT(s_Steps_ChildStage2_02_6) };

static const NpcMoveStep s_Steps_ChildStage2_02_7[] = {
    {   96,   128, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_ChildStage2_02_7 = { s_Steps_ChildStage2_02_7, ARRAY_COUNT(s_Steps_ChildStage2_02_7) };

static const NpcMoveStep s_Steps_ChildStage2_02_8[] = {
    { 1000,   472, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
    { 1120,   496, DIR_KEEP,  0,  -1 },
    { 1120,   280, DIR_KEEP,  0,  -1 },
    { 1128,   280, DIR_KEEP,  0,  -1 },
    { 1128,     0, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_ChildStage2_02_8 = { s_Steps_ChildStage2_02_8, ARRAY_COUNT(s_Steps_ChildStage2_02_8) };

static const NpcMoveStep s_Steps_ChildStage2_02_9[] = {
    {  616,   656, DIR_KEEP,  0,  -1 },
    {  616,   552, DIR_KEEP,  0,  -1 },
    {  404,   552, DIR_KEEP,  0,  -1 },
    {  404,   528, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_ChildStage2_02_9 = { s_Steps_ChildStage2_02_9, ARRAY_COUNT(s_Steps_ChildStage2_02_9) };

static const NpcMoveStep s_Steps_ChildStage2_02_10[] = {
    {   20,    72, DIR_DOWN,  3,  -1 },
};
static const NpcMoves s_Moves_ChildStage2_02_10 = { s_Steps_ChildStage2_02_10, ARRAY_COUNT(s_Steps_ChildStage2_02_10) };

static const RouteEntry s_Route_ChildStage2_02_Wednesday[] = {
    {  6,  0, MAP_HOME,        &s_Moves_ChildStage2_02_0 },
    {  8,  5, MAP_FARM,        &s_Moves_ChildStage2_02_1 },
    { -1, -1, MAP_VILLAGE,     &s_Moves_ChildStage2_02_2 },
    { -1, -1, MAP_FOREST,      &s_Moves_ChildStage2_02_3 },
    { -1, -1, MAP_FOREST,      &s_Moves_ChildStage2_02_4 },
    { 15,  0, MAP_FOREST,      &s_Moves_ChildStage2_02_5 },
    { -1, -1, MAP_VILLAGE,     &s_Moves_ChildStage2_02_6 },
    { -1, -1, MAP_INN_KITCHEN, &s_Moves_ChildStage2_02_7 },
    { 22,  5, MAP_VILLAGE,     &s_Moves_ChildStage2_02_8 },
    { -1, -1, MAP_FARM,        &s_Moves_ChildStage2_02_9 },
    { -1, -1, MAP_HOME,        &s_Moves_ChildStage2_02_10 },
};

/* ---- Routine 3: Sunday ---- */

static const NpcMoveStep s_Steps_ChildStage2_03_0[] = {
    {  104,   144, DIR_LEFT,  0,  15 },
    {  168,   144, DIR_RIGHT, 0,  15 },
};
static const NpcMoves s_Moves_ChildStage2_03_0 = { s_Steps_ChildStage2_03_0, ARRAY_COUNT(s_Steps_ChildStage2_03_0) };

static const NpcMoveStep s_Steps_ChildStage2_03_1[] = {
    {  404,   528, DIR_KEEP,  0,  -1 },
    {  404,   552, DIR_KEEP,  0,  -1 },
    {  616,   552, DIR_KEEP,  0,  -1 },
    {  616,   656, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_ChildStage2_03_1 = { s_Steps_ChildStage2_03_1, ARRAY_COUNT(s_Steps_ChildStage2_03_1) };

static const NpcMoveStep s_Steps_ChildStage2_03_2[] = {
    { 1128,     0, DIR_KEEP,  0,  -1 },
    { 1128,   280, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1544,   296, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_ChildStage2_03_2 = { s_Steps_ChildStage2_03_2, ARRAY_COUNT(s_Steps_ChildStage2_03_2) };

static const NpcMoveStep s_Steps_ChildStage2_03_3[] = {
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
static const NpcMoves s_Moves_ChildStage2_03_3 = { s_Steps_ChildStage2_03_3, ARRAY_COUNT(s_Steps_ChildStage2_03_3) };

static const NpcMoveStep s_Steps_ChildStage2_03_4[] = {
    {-0x80, -0x80, DIR_KEEP,  3,  -1 },
};
static const NpcMoves s_Moves_ChildStage2_03_4 = { s_Steps_ChildStage2_03_4, ARRAY_COUNT(s_Steps_ChildStage2_03_4) };

static const NpcMoveStep s_Steps_ChildStage2_03_5[] = {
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
static const NpcMoves s_Moves_ChildStage2_03_5 = { s_Steps_ChildStage2_03_5, ARRAY_COUNT(s_Steps_ChildStage2_03_5) };

static const NpcMoveStep s_Steps_ChildStage2_03_6[] = {
    { 1544,   296, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1120,   280, DIR_KEEP,  0,  -1 },
    { 1120,   496, DIR_KEEP,  0,  -1 },
    {  656,   496, DIR_KEEP,  0,  -1 },
    {  656,   440, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_ChildStage2_03_6 = { s_Steps_ChildStage2_03_6, ARRAY_COUNT(s_Steps_ChildStage2_03_6) };

static const NpcMoveStep s_Steps_ChildStage2_03_7[] = {
    {  144,   128, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_ChildStage2_03_7 = { s_Steps_ChildStage2_03_7, ARRAY_COUNT(s_Steps_ChildStage2_03_7) };

static const NpcMoveStep s_Steps_ChildStage2_03_8[] = {
    {  656,   440, DIR_KEEP,  0,  -1 },
    {  656,   496, DIR_KEEP,  0,  -1 },
    { 1120,   496, DIR_KEEP,  0,  -1 },
    { 1120,   280, DIR_KEEP,  0,  -1 },
    { 1128,   280, DIR_KEEP,  0,  -1 },
    { 1128,     0, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_ChildStage2_03_8 = { s_Steps_ChildStage2_03_8, ARRAY_COUNT(s_Steps_ChildStage2_03_8) };

static const NpcMoveStep s_Steps_ChildStage2_03_9[] = {
    {  616,   656, DIR_KEEP,  0,  -1 },
    {  616,   552, DIR_KEEP,  0,  -1 },
    {  404,   552, DIR_KEEP,  0,  -1 },
    {  404,   528, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_ChildStage2_03_9 = { s_Steps_ChildStage2_03_9, ARRAY_COUNT(s_Steps_ChildStage2_03_9) };

static const NpcMoveStep s_Steps_ChildStage2_03_10[] = {
    {  104,   144, DIR_LEFT,  0,  15 },
    {  168,   144, DIR_RIGHT, 0,  15 },
};
static const NpcMoves s_Moves_ChildStage2_03_10 = { s_Steps_ChildStage2_03_10, ARRAY_COUNT(s_Steps_ChildStage2_03_10) };

static const NpcMoveStep s_Steps_ChildStage2_03_11[] = {
    {   20,    72, DIR_DOWN,  3,  -1 },
};
static const NpcMoves s_Moves_ChildStage2_03_11 = { s_Steps_ChildStage2_03_11, ARRAY_COUNT(s_Steps_ChildStage2_03_11) };

static const RouteEntry s_Route_ChildStage2_03_Sunday[] = {
    {  6,  0, MAP_HOME,       &s_Moves_ChildStage2_03_0 },
    {  9,  0, MAP_FARM,       &s_Moves_ChildStage2_03_1 },
    { -1, -1, MAP_VILLAGE,    &s_Moves_ChildStage2_03_2 },
    { -1, -1, MAP_VESTA_FARM, &s_Moves_ChildStage2_03_3 },
    { -1, -1, MAP_NONE,       &s_Moves_ChildStage2_03_4 },
    { 16, 30, MAP_VESTA_FARM, &s_Moves_ChildStage2_03_5 },
    { -1, -1, MAP_VILLAGE,    &s_Moves_ChildStage2_03_6 },
    { -1, -1, MAP_BLUE_BAR,   &s_Moves_ChildStage2_03_7 },
    { 22, 10, MAP_VILLAGE,    &s_Moves_ChildStage2_03_8 },
    { -1, -1, MAP_FARM,       &s_Moves_ChildStage2_03_9 },
    { -1, -1, MAP_HOME,       &s_Moves_ChildStage2_03_10 },
    { 23, 30, MAP_HOME,       &s_Moves_ChildStage2_03_11 },
};

/* ---- Routine 4: festival or storm ---- */

static const NpcMoveStep s_Steps_ChildStage2_04_0[] = {
    {  104,   144, DIR_LEFT,  0,  15 },
    {  168,   144, DIR_RIGHT, 0,  15 },
};
static const NpcMoves s_Moves_ChildStage2_04_0 = { s_Steps_ChildStage2_04_0, ARRAY_COUNT(s_Steps_ChildStage2_04_0) };

static const NpcMoveStep s_Steps_ChildStage2_04_1[] = {
    {   20,    72, DIR_DOWN,  3,  -1 },
};
static const NpcMoves s_Moves_ChildStage2_04_1 = { s_Steps_ChildStage2_04_1, ARRAY_COUNT(s_Steps_ChildStage2_04_1) };

static const RouteEntry s_Route_ChildStage2_04_FestivalOrStorm[] = {
    {  6,  0, MAP_HOME, &s_Moves_ChildStage2_04_0 },
    { 21,  0, MAP_HOME, &s_Moves_ChildStage2_04_1 },
};

extern const ScheduleVariant s_Schedule_ChildStage2[] = {
    { s_Route_ChildStage2_00_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_DRY, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_ChildStage2_00_Any) },
    { s_Route_ChildStage2_01_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_WET, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_ChildStage2_01_Any) },
    { s_Route_ChildStage2_02_Wednesday,       SCHED_DAY_WEDNESDAY,         SCHED_WEATHER_ANY, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_ChildStage2_02_Wednesday) },
    { s_Route_ChildStage2_03_Sunday,          SCHED_DAY_SUNDAY,            SCHED_WEATHER_ANY, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_ChildStage2_03_Sunday) },
    { s_Route_ChildStage2_04_FestivalOrStorm, SCHED_DAY_FESTIVAL_OR_STORM, SCHED_WEATHER_ANY, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_ChildStage2_04_FestivalOrStorm) },
    { NULL },
};
