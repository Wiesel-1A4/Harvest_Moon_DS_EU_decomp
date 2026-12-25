/*
 * Schedule of Rock (ENTITY_ROCK, 0x12); see include/game/human_npc.h.
 */

#include "game/human_npc.h"

/* ---- Routine 0: any day ---- */

static const NpcMoveStep s_Steps_Rock_00_0[] = {
    {  104,   112, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Rock_00_0 = { s_Steps_Rock_00_0, ARRAY_COUNT(s_Steps_Rock_00_0) };

static const NpcMoveStep s_Steps_Rock_00_1[] = {
    { 1000,   472, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
    {  656,   496, DIR_KEEP,  0,  -1 },
    {  656,   608, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Rock_00_1 = { s_Steps_Rock_00_1, ARRAY_COUNT(s_Steps_Rock_00_1) };

static const NpcMoveStep s_Steps_Rock_00_2[] = {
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
static const NpcMoves s_Moves_Rock_00_2 = { s_Steps_Rock_00_2, ARRAY_COUNT(s_Steps_Rock_00_2) };

static const NpcMoveStep s_Steps_Rock_00_3[] = {
    {  256,     0, DIR_KEEP,  0,  -1 },
    {  256,   152, DIR_KEEP,  0,  -1 },
    {  384,   152, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Rock_00_3 = { s_Steps_Rock_00_3, ARRAY_COUNT(s_Steps_Rock_00_3) };

static const NpcMoveStep s_Steps_Rock_00_4[] = {
    {  384,   152, DIR_RIGHT, 0,  10 },
    {  312,   152, DIR_LEFT,  0,  10 },
};
static const NpcMoves s_Moves_Rock_00_4 = { s_Steps_Rock_00_4, ARRAY_COUNT(s_Steps_Rock_00_4) };

static const NpcMoveStep s_Steps_Rock_00_5[] = {
    {  384,   152, DIR_KEEP,  0,  -1 },
    {  256,   152, DIR_KEEP,  0,  -1 },
    {  256,     0, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Rock_00_5 = { s_Steps_Rock_00_5, ARRAY_COUNT(s_Steps_Rock_00_5) };

static const NpcMoveStep s_Steps_Rock_00_6[] = {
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
static const NpcMoves s_Moves_Rock_00_6 = { s_Steps_Rock_00_6, ARRAY_COUNT(s_Steps_Rock_00_6) };

static const NpcMoveStep s_Steps_Rock_00_7[] = {
    {  656,   608, DIR_KEEP,  0,  -1 },
    {  656,   496, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
    { 1000,   472, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Rock_00_7 = { s_Steps_Rock_00_7, ARRAY_COUNT(s_Steps_Rock_00_7) };

static const NpcMoveStep s_Steps_Rock_00_8[] = {
    {  272,   168, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Rock_00_8 = { s_Steps_Rock_00_8, ARRAY_COUNT(s_Steps_Rock_00_8) };

static const NpcMoveStep s_Steps_Rock_00_9[] = {
    {  104,   112, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Rock_00_9 = { s_Steps_Rock_00_9, ARRAY_COUNT(s_Steps_Rock_00_9) };

static const RouteEntry s_Route_Rock_00_Any[] = {
    {  6,  0, MAP_ROCK_ROOM,  &s_Moves_Rock_00_0 },
    { 10,  0, MAP_VILLAGE,    &s_Moves_Rock_00_1 },
    { -1, -1, MAP_BEACH_ROAD, &s_Moves_Rock_00_2 },
    { -1, -1, MAP_BEACH,      &s_Moves_Rock_00_3 },
    { -1, -1, MAP_BEACH,      &s_Moves_Rock_00_4 },
    { 17,  0, MAP_BEACH,      &s_Moves_Rock_00_5 },
    { -1, -1, MAP_BEACH_ROAD, &s_Moves_Rock_00_6 },
    { -1, -1, MAP_VILLAGE,    &s_Moves_Rock_00_7 },
    { -1, -1, MAP_INN,        &s_Moves_Rock_00_8 },
    { 22,  0, MAP_ROCK_ROOM,  &s_Moves_Rock_00_9 },
};

/* ---- Routine 1: Tuesday ---- */

static const NpcMoveStep s_Steps_Rock_01_0[] = {
    {  104,   112, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Rock_01_0 = { s_Steps_Rock_01_0, ARRAY_COUNT(s_Steps_Rock_01_0) };

static const NpcMoveStep s_Steps_Rock_01_1[] = {
    { 1000,   472, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
    { 1120,   496, DIR_KEEP,  0,  -1 },
    { 1120,   280, DIR_KEEP,  0,  -1 },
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
static const NpcMoves s_Moves_Rock_01_1 = { s_Steps_Rock_01_1, ARRAY_COUNT(s_Steps_Rock_01_1) };

static const NpcMoveStep s_Steps_Rock_01_2[] = {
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
static const NpcMoves s_Moves_Rock_01_2 = { s_Steps_Rock_01_2, ARRAY_COUNT(s_Steps_Rock_01_2) };

static const NpcMoveStep s_Steps_Rock_01_3[] = {
    {  152,   168, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Rock_01_3 = { s_Steps_Rock_01_3, ARRAY_COUNT(s_Steps_Rock_01_3) };

static const NpcMoveStep s_Steps_Rock_01_4[] = {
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
static const NpcMoves s_Moves_Rock_01_4 = { s_Steps_Rock_01_4, ARRAY_COUNT(s_Steps_Rock_01_4) };

static const NpcMoveStep s_Steps_Rock_01_5[] = {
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
    {  656,   496, DIR_KEEP,  0,  -1 },
    {  656,   440, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Rock_01_5 = { s_Steps_Rock_01_5, ARRAY_COUNT(s_Steps_Rock_01_5) };

static const NpcMoveStep s_Steps_Rock_01_6[] = {
    {   72,   128, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Rock_01_6 = { s_Steps_Rock_01_6, ARRAY_COUNT(s_Steps_Rock_01_6) };

static const NpcMoveStep s_Steps_Rock_01_7[] = {
    {  656,   440, DIR_KEEP,  0,  -1 },
    {  656,   496, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
    { 1000,   472, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Rock_01_7 = { s_Steps_Rock_01_7, ARRAY_COUNT(s_Steps_Rock_01_7) };

static const NpcMoveStep s_Steps_Rock_01_8[] = {
    {  104,   112, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Rock_01_8 = { s_Steps_Rock_01_8, ARRAY_COUNT(s_Steps_Rock_01_8) };

static const RouteEntry s_Route_Rock_01_Tuesday[] = {
    {  6,  0, MAP_ROCK_ROOM, &s_Moves_Rock_01_0 },
    { 10,  0, MAP_VILLAGE,   &s_Moves_Rock_01_1 },
    { -1, -1, MAP_FOREST,    &s_Moves_Rock_01_2 },
    { -1, -1, MAP_FOREST,    &s_Moves_Rock_01_3 },
    { 17,  0, MAP_FOREST,    &s_Moves_Rock_01_4 },
    { -1, -1, MAP_VILLAGE,   &s_Moves_Rock_01_5 },
    { -1, -1, MAP_BLUE_BAR,  &s_Moves_Rock_01_6 },
    { 22,  5, MAP_VILLAGE,   &s_Moves_Rock_01_7 },
    { -1, -1, MAP_ROCK_ROOM, &s_Moves_Rock_01_8 },
};

/* ---- Routine 2: festival or storm ---- */

static const NpcMoveStep s_Steps_Rock_02_0[] = {
    {  104,   112, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Rock_02_0 = { s_Steps_Rock_02_0, ARRAY_COUNT(s_Steps_Rock_02_0) };

static const RouteEntry s_Route_Rock_02_FestivalOrStorm[] = {
    { -1, -1, MAP_ROCK_ROOM, &s_Moves_Rock_02_0 },
};

/* ---- Routine 3: any day, married to Lumina ---- */

static const NpcMoveStep s_Steps_Rock_03_0[] = {
    {   96,   184, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Rock_03_0 = { s_Steps_Rock_03_0, ARRAY_COUNT(s_Steps_Rock_03_0) };

static const NpcMoveStep s_Steps_Rock_03_1[] = {
    {  256,   192, DIR_KEEP,  0,  -1 },
    {  256,   208, DIR_KEEP,  0,  -1 },
    {  300,   208, DIR_KEEP,  0,  -1 },
    {  300,   304, DIR_KEEP,  0,  -1 },
    {  256,   304, DIR_KEEP,  0,  -1 },
    {  256,   656, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Rock_03_1 = { s_Steps_Rock_03_1, ARRAY_COUNT(s_Steps_Rock_03_1) };

static const NpcMoveStep s_Steps_Rock_03_2[] = {
    {  256,     0, DIR_KEEP,  0,  -1 },
    {  256,   256, DIR_KEEP,  0,  -1 },
    {  488,   256, DIR_KEEP,  0,  -1 },
    {  488,   288, DIR_KEEP,  0,  -1 },
    {  720,   288, DIR_KEEP,  0,  -1 },
    {  720,   264, DIR_KEEP,  0,  -1 },
    {  804,   264, DIR_KEEP,  0,  -1 },
    {  804,   432, DIR_KEEP,  0,  -1 },
    {  752,   432, DIR_KEEP,  0,  -1 },
    {  752,   496, DIR_KEEP,  0,  -1 },
    {  656,   496, DIR_KEEP,  0,  -1 },
    {  656,   608, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Rock_03_2 = { s_Steps_Rock_03_2, ARRAY_COUNT(s_Steps_Rock_03_2) };

static const NpcMoveStep s_Steps_Rock_03_3[] = {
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
static const NpcMoves s_Moves_Rock_03_3 = { s_Steps_Rock_03_3, ARRAY_COUNT(s_Steps_Rock_03_3) };

static const NpcMoveStep s_Steps_Rock_03_4[] = {
    {  256,     0, DIR_KEEP,  0,  -1 },
    {  256,   152, DIR_KEEP,  0,  -1 },
    {  384,   152, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Rock_03_4 = { s_Steps_Rock_03_4, ARRAY_COUNT(s_Steps_Rock_03_4) };

static const NpcMoveStep s_Steps_Rock_03_5[] = {
    {  384,   152, DIR_RIGHT, 0,  10 },
    {  312,   152, DIR_LEFT,  0,  10 },
};
static const NpcMoves s_Moves_Rock_03_5 = { s_Steps_Rock_03_5, ARRAY_COUNT(s_Steps_Rock_03_5) };

static const NpcMoveStep s_Steps_Rock_03_6[] = {
    {  384,   152, DIR_KEEP,  0,  -1 },
    {  256,   152, DIR_KEEP,  0,  -1 },
    {  256,     0, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Rock_03_6 = { s_Steps_Rock_03_6, ARRAY_COUNT(s_Steps_Rock_03_6) };

static const NpcMoveStep s_Steps_Rock_03_7[] = {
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
static const NpcMoves s_Moves_Rock_03_7 = { s_Steps_Rock_03_7, ARRAY_COUNT(s_Steps_Rock_03_7) };

static const NpcMoveStep s_Steps_Rock_03_8[] = {
    {  656,   608, DIR_KEEP,  0,  -1 },
    {  656,   496, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
    { 1000,   472, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Rock_03_8 = { s_Steps_Rock_03_8, ARRAY_COUNT(s_Steps_Rock_03_8) };

static const NpcMoveStep s_Steps_Rock_03_9[] = {
    {  272,   168, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Rock_03_9 = { s_Steps_Rock_03_9, ARRAY_COUNT(s_Steps_Rock_03_9) };

static const NpcMoveStep s_Steps_Rock_03_10[] = {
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
static const NpcMoves s_Moves_Rock_03_10 = { s_Steps_Rock_03_10, ARRAY_COUNT(s_Steps_Rock_03_10) };

static const NpcMoveStep s_Steps_Rock_03_11[] = {
    {  256,   656, DIR_KEEP,  0,  -1 },
    {  256,   304, DIR_KEEP,  0,  -1 },
    {  300,   304, DIR_KEEP,  0,  -1 },
    {  300,   208, DIR_KEEP,  0,  -1 },
    {  256,   208, DIR_KEEP,  0,  -1 },
    {  256,   192, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Rock_03_11 = { s_Steps_Rock_03_11, ARRAY_COUNT(s_Steps_Rock_03_11) };

static const NpcMoveStep s_Steps_Rock_03_12[] = {
    {   96,   184, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Rock_03_12 = { s_Steps_Rock_03_12, ARRAY_COUNT(s_Steps_Rock_03_12) };

static const RouteEntry s_Route_Rock_03_Any[] = {
    {  6,  0, MAP_LUMINA_ROOM, &s_Moves_Rock_03_0 },
    {  8,  5, MAP_VILLA_FRONT, &s_Moves_Rock_03_1 },
    { -1, -1, MAP_VILLAGE,     &s_Moves_Rock_03_2 },
    { -1, -1, MAP_BEACH_ROAD,  &s_Moves_Rock_03_3 },
    { -1, -1, MAP_BEACH,       &s_Moves_Rock_03_4 },
    { -1, -1, MAP_BEACH,       &s_Moves_Rock_03_5 },
    { 17,  0, MAP_BEACH,       &s_Moves_Rock_03_6 },
    { -1, -1, MAP_BEACH_ROAD,  &s_Moves_Rock_03_7 },
    { -1, -1, MAP_VILLAGE,     &s_Moves_Rock_03_8 },
    { -1, -1, MAP_INN,         &s_Moves_Rock_03_9 },
    { 22,  0, MAP_VILLAGE,     &s_Moves_Rock_03_10 },
    { -1, -1, MAP_VILLA_FRONT, &s_Moves_Rock_03_11 },
    { -1, -1, MAP_LUMINA_ROOM, &s_Moves_Rock_03_12 },
};

/* ---- Routine 4: Tuesday, married to Lumina ---- */

static const NpcMoveStep s_Steps_Rock_04_0[] = {
    {   96,   184, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Rock_04_0 = { s_Steps_Rock_04_0, ARRAY_COUNT(s_Steps_Rock_04_0) };

static const NpcMoveStep s_Steps_Rock_04_1[] = {
    {  256,   192, DIR_KEEP,  0,  -1 },
    {  256,   208, DIR_KEEP,  0,  -1 },
    {  300,   208, DIR_KEEP,  0,  -1 },
    {  300,   304, DIR_KEEP,  0,  -1 },
    {  256,   304, DIR_KEEP,  0,  -1 },
    {  256,   656, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Rock_04_1 = { s_Steps_Rock_04_1, ARRAY_COUNT(s_Steps_Rock_04_1) };

static const NpcMoveStep s_Steps_Rock_04_2[] = {
    {  256,     0, DIR_KEEP,  0,  -1 },
    {  256,   256, DIR_KEEP,  0,  -1 },
    {  488,   256, DIR_KEEP,  0,  -1 },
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
static const NpcMoves s_Moves_Rock_04_2 = { s_Steps_Rock_04_2, ARRAY_COUNT(s_Steps_Rock_04_2) };

static const NpcMoveStep s_Steps_Rock_04_3[] = {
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
static const NpcMoves s_Moves_Rock_04_3 = { s_Steps_Rock_04_3, ARRAY_COUNT(s_Steps_Rock_04_3) };

static const NpcMoveStep s_Steps_Rock_04_4[] = {
    {  152,   168, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Rock_04_4 = { s_Steps_Rock_04_4, ARRAY_COUNT(s_Steps_Rock_04_4) };

static const NpcMoveStep s_Steps_Rock_04_5[] = {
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
static const NpcMoves s_Moves_Rock_04_5 = { s_Steps_Rock_04_5, ARRAY_COUNT(s_Steps_Rock_04_5) };

static const NpcMoveStep s_Steps_Rock_04_6[] = {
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
    {  656,   496, DIR_KEEP,  0,  -1 },
    {  656,   440, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Rock_04_6 = { s_Steps_Rock_04_6, ARRAY_COUNT(s_Steps_Rock_04_6) };

static const NpcMoveStep s_Steps_Rock_04_7[] = {
    {   72,   128, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Rock_04_7 = { s_Steps_Rock_04_7, ARRAY_COUNT(s_Steps_Rock_04_7) };

static const NpcMoveStep s_Steps_Rock_04_8[] = {
    {  656,   440, DIR_KEEP,  0,  -1 },
    {  656,   496, DIR_KEEP,  0,  -1 },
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
static const NpcMoves s_Moves_Rock_04_8 = { s_Steps_Rock_04_8, ARRAY_COUNT(s_Steps_Rock_04_8) };

static const NpcMoveStep s_Steps_Rock_04_9[] = {
    {  256,   656, DIR_KEEP,  0,  -1 },
    {  256,   304, DIR_KEEP,  0,  -1 },
    {  300,   304, DIR_KEEP,  0,  -1 },
    {  300,   208, DIR_KEEP,  0,  -1 },
    {  256,   208, DIR_KEEP,  0,  -1 },
    {  256,   192, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Rock_04_9 = { s_Steps_Rock_04_9, ARRAY_COUNT(s_Steps_Rock_04_9) };

static const NpcMoveStep s_Steps_Rock_04_10[] = {
    {   96,   184, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Rock_04_10 = { s_Steps_Rock_04_10, ARRAY_COUNT(s_Steps_Rock_04_10) };

static const RouteEntry s_Route_Rock_04_Tuesday[] = {
    {  6,  0, MAP_LUMINA_ROOM, &s_Moves_Rock_04_0 },
    {  8,  5, MAP_VILLA_FRONT, &s_Moves_Rock_04_1 },
    { -1, -1, MAP_VILLAGE,     &s_Moves_Rock_04_2 },
    { -1, -1, MAP_FOREST,      &s_Moves_Rock_04_3 },
    { -1, -1, MAP_FOREST,      &s_Moves_Rock_04_4 },
    { 17,  0, MAP_FOREST,      &s_Moves_Rock_04_5 },
    { -1, -1, MAP_VILLAGE,     &s_Moves_Rock_04_6 },
    { -1, -1, MAP_BLUE_BAR,    &s_Moves_Rock_04_7 },
    { 22,  5, MAP_VILLAGE,     &s_Moves_Rock_04_8 },
    { -1, -1, MAP_VILLA_FRONT, &s_Moves_Rock_04_9 },
    { -1, -1, MAP_LUMINA_ROOM, &s_Moves_Rock_04_10 },
};

/* ---- Routine 5: festival or storm, married to Lumina ---- */

static const NpcMoveStep s_Steps_Rock_05_0[] = {
    {   96,   184, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Rock_05_0 = { s_Steps_Rock_05_0, ARRAY_COUNT(s_Steps_Rock_05_0) };

static const RouteEntry s_Route_Rock_05_FestivalOrStorm[] = {
    { -1, -1, MAP_LUMINA_ROOM, &s_Moves_Rock_05_0 },
};

extern const ScheduleVariant s_Schedule_Rock[] = {
    { s_Route_Rock_00_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_ANY, SCHED_NORMAL,           SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Rock_00_Any) },
    { s_Route_Rock_01_Tuesday,         SCHED_DAY_TUESDAY,           SCHED_WEATHER_ANY, SCHED_NORMAL,           SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Rock_01_Tuesday) },
    { s_Route_Rock_02_FestivalOrStorm, SCHED_DAY_FESTIVAL_OR_STORM, SCHED_WEATHER_ANY, SCHED_NORMAL,           SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Rock_02_FestivalOrStorm) },
    { s_Route_Rock_03_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_ANY, SCHED_ROCK_WITH_LUMINA, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Rock_03_Any) },
    { s_Route_Rock_04_Tuesday,         SCHED_DAY_TUESDAY,           SCHED_WEATHER_ANY, SCHED_ROCK_WITH_LUMINA, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Rock_04_Tuesday) },
    { s_Route_Rock_05_FestivalOrStorm, SCHED_DAY_FESTIVAL_OR_STORM, SCHED_WEATHER_ANY, SCHED_ROCK_WITH_LUMINA, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Rock_05_FestivalOrStorm) },
    { NULL },
};
