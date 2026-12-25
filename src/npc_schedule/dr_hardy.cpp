/*
 * Schedule of Dr. Hardy (ENTITY_DR_HARDY, 0x13); see include/game/human_npc.h.
 */

#include "game/human_npc.h"

/* ---- Routine 0: any day ---- */

static const NpcMoveStep s_Steps_DrHardy_00_0[] = {
    {   80,   120, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_DrHardy_00_0 = { s_Steps_DrHardy_00_0, ARRAY_COUNT(s_Steps_DrHardy_00_0) };

static const NpcMoveStep s_Steps_DrHardy_00_1[] = {
    {  832,   192, DIR_KEEP,  0,  -1 },
    {  832,   264, DIR_KEEP,  0,  -1 },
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
static const NpcMoves s_Moves_DrHardy_00_1 = { s_Steps_DrHardy_00_1, ARRAY_COUNT(s_Steps_DrHardy_00_1) };

static const NpcMoveStep s_Steps_DrHardy_00_2[] = {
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
    {  688,   224, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_DrHardy_00_2 = { s_Steps_DrHardy_00_2, ARRAY_COUNT(s_Steps_DrHardy_00_2) };

static const NpcMoveStep s_Steps_DrHardy_00_3[] = {
    {  688,   224, DIR_UP,    0,  15 },
    {  688,   336, DIR_DOWN,  0,  15 },
};
static const NpcMoves s_Moves_DrHardy_00_3 = { s_Steps_DrHardy_00_3, ARRAY_COUNT(s_Steps_DrHardy_00_3) };

static const NpcMoveStep s_Steps_DrHardy_00_4[] = {
    {  688,   224, DIR_KEEP,  0,  -1 },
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
static const NpcMoves s_Moves_DrHardy_00_4 = { s_Steps_DrHardy_00_4, ARRAY_COUNT(s_Steps_DrHardy_00_4) };

static const NpcMoveStep s_Steps_DrHardy_00_5[] = {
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
    {  832,   264, DIR_KEEP,  0,  -1 },
    {  832,   192, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_DrHardy_00_5 = { s_Steps_DrHardy_00_5, ARRAY_COUNT(s_Steps_DrHardy_00_5) };

static const NpcMoveStep s_Steps_DrHardy_00_6[] = {
    {   80,   120, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_DrHardy_00_6 = { s_Steps_DrHardy_00_6, ARRAY_COUNT(s_Steps_DrHardy_00_6) };

static const RouteEntry s_Route_DrHardy_00_Any[] = {
    {  6,  0, MAP_DR_HARDY_HOUSE, &s_Moves_DrHardy_00_0 },
    { 12,  0, MAP_VILLAGE,        &s_Moves_DrHardy_00_1 },
    { -1, -1, MAP_FOREST,         &s_Moves_DrHardy_00_2 },
    { -1, -1, MAP_FOREST,         &s_Moves_DrHardy_00_3 },
    { 19,  0, MAP_FOREST,         &s_Moves_DrHardy_00_4 },
    { -1, -1, MAP_VILLAGE,        &s_Moves_DrHardy_00_5 },
    { -1, -1, MAP_DR_HARDY_HOUSE, &s_Moves_DrHardy_00_6 },
};

/* ---- Routine 1: Saturday ---- */

static const NpcMoveStep s_Steps_DrHardy_01_0[] = {
    {   80,   120, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_DrHardy_01_0 = { s_Steps_DrHardy_01_0, ARRAY_COUNT(s_Steps_DrHardy_01_0) };

static const NpcMoveStep s_Steps_DrHardy_01_1[] = {
    {  832,   192, DIR_KEEP,  0,  -1 },
    {  832,   264, DIR_KEEP,  0,  -1 },
    {  720,   264, DIR_KEEP,  0,  -1 },
    {  720,   288, DIR_KEEP,  0,  -1 },
    {  488,   288, DIR_KEEP,  0,  -1 },
    {  488,   256, DIR_KEEP,  0,  -1 },
    {  256,   256, DIR_KEEP,  0,  -1 },
    {  256,     0, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_DrHardy_01_1 = { s_Steps_DrHardy_01_1, ARRAY_COUNT(s_Steps_DrHardy_01_1) };

static const NpcMoveStep s_Steps_DrHardy_01_2[] = {
    {  256,   656, DIR_KEEP,  0,  -1 },
    {  256,   304, DIR_KEEP,  0,  -1 },
    {  300,   304, DIR_KEEP,  0,  -1 },
    {  300,   208, DIR_KEEP,  0,  -1 },
    {  256,   208, DIR_KEEP,  0,  -1 },
    {  256,   192, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_DrHardy_01_2 = { s_Steps_DrHardy_01_2, ARRAY_COUNT(s_Steps_DrHardy_01_2) };

static const NpcMoveStep s_Steps_DrHardy_01_3[] = {
    {  176,   112, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_DrHardy_01_3 = { s_Steps_DrHardy_01_3, ARRAY_COUNT(s_Steps_DrHardy_01_3) };

static const NpcMoveStep s_Steps_DrHardy_01_4[] = {
    {  256,   192, DIR_KEEP,  0,  -1 },
    {  256,   208, DIR_KEEP,  0,  -1 },
    {  300,   208, DIR_KEEP,  0,  -1 },
    {  300,   304, DIR_KEEP,  0,  -1 },
    {  256,   304, DIR_KEEP,  0,  -1 },
    {  256,   656, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_DrHardy_01_4 = { s_Steps_DrHardy_01_4, ARRAY_COUNT(s_Steps_DrHardy_01_4) };

static const NpcMoveStep s_Steps_DrHardy_01_5[] = {
    {  256,     0, DIR_KEEP,  0,  -1 },
    {  256,   256, DIR_KEEP,  0,  -1 },
    {  488,   256, DIR_KEEP,  0,  -1 },
    {  486,   288, DIR_KEEP,  0,  -1 },
    {  720,   288, DIR_KEEP,  0,  -1 },
    {  720,   264, DIR_KEEP,  0,  -1 },
    {  904,   264, DIR_KEEP,  0,  -1 },
    {  904,   280, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1544,   296, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_DrHardy_01_5 = { s_Steps_DrHardy_01_5, ARRAY_COUNT(s_Steps_DrHardy_01_5) };

static const NpcMoveStep s_Steps_DrHardy_01_6[] = {
    {  -16,   296, DIR_KEEP,  0,  -1 },
    {  112,   296, DIR_KEEP,  0,  -1 },
    {  112,   608, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_DrHardy_01_6 = { s_Steps_DrHardy_01_6, ARRAY_COUNT(s_Steps_DrHardy_01_6) };

static const NpcMoveStep s_Steps_DrHardy_01_7[] = {
    {  104,     0, DIR_KEEP,  0,  -1 },
    {  104,    80, DIR_KEEP,  0,  -1 },
    {  136,    80, DIR_KEEP,  0,  -1 },
    {  136,   152, DIR_KEEP,  0,  -1 },
    {  160,   152, DIR_KEEP,  0,  -1 },
    {  160,   216, DIR_KEEP,  0,  -1 },
    {  184,   216, DIR_KEEP,  0,  -1 },
    {  184,   368, DIR_KEEP,  0,  -1 },
    {  424,   368, DIR_KEEP,  0,  -1 },
    {  424,   200, DIR_KEEP,  0,  -1 },
    {  468,   200, DIR_KEEP,  0,  -1 },
    {  468,   264, DIR_KEEP,  0,  -1 },
    {  520,   264, DIR_KEEP,  0,  -1 },
    {  520,   240, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_DrHardy_01_7 = { s_Steps_DrHardy_01_7, ARRAY_COUNT(s_Steps_DrHardy_01_7) };

static const NpcMoveStep s_Steps_DrHardy_01_8[] = {
    {  176,    96, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_DrHardy_01_8 = { s_Steps_DrHardy_01_8, ARRAY_COUNT(s_Steps_DrHardy_01_8) };

static const NpcMoveStep s_Steps_DrHardy_01_9[] = {
    {  520,   240, DIR_KEEP,  0,  -1 },
    {  520,   264, DIR_KEEP,  0,  -1 },
    {  468,   264, DIR_KEEP,  0,  -1 },
    {  468,   200, DIR_KEEP,  0,  -1 },
    {  424,   200, DIR_KEEP,  0,  -1 },
    {  424,   368, DIR_KEEP,  0,  -1 },
    {  184,   368, DIR_KEEP,  0,  -1 },
    {  184,   216, DIR_KEEP,  0,  -1 },
    {  160,   216, DIR_KEEP,  0,  -1 },
    {  160,   152, DIR_KEEP,  0,  -1 },
    {  136,   152, DIR_KEEP,  0,  -1 },
    {  136,    80, DIR_KEEP,  0,  -1 },
    {  104,    80, DIR_KEEP,  0,  -1 },
    {  104,     0, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_DrHardy_01_9 = { s_Steps_DrHardy_01_9, ARRAY_COUNT(s_Steps_DrHardy_01_9) };

static const NpcMoveStep s_Steps_DrHardy_01_10[] = {
    {  112,   608, DIR_KEEP,  0,  -1 },
    {  112,   296, DIR_KEEP,  0,  -1 },
    {  -16,   296, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_DrHardy_01_10 = { s_Steps_DrHardy_01_10, ARRAY_COUNT(s_Steps_DrHardy_01_10) };

static const NpcMoveStep s_Steps_DrHardy_01_11[] = {
    { 1544,   296, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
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
static const NpcMoves s_Moves_DrHardy_01_11 = { s_Steps_DrHardy_01_11, ARRAY_COUNT(s_Steps_DrHardy_01_11) };

static const NpcMoveStep s_Steps_DrHardy_01_12[] = {
    {   72,   128, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_DrHardy_01_12 = { s_Steps_DrHardy_01_12, ARRAY_COUNT(s_Steps_DrHardy_01_12) };

static const NpcMoveStep s_Steps_DrHardy_01_13[] = {
    {  656,   440, DIR_KEEP,  0,  -1 },
    {  656,   496, DIR_KEEP,  0,  -1 },
    {  752,   496, DIR_KEEP,  0,  -1 },
    {  752,   432, DIR_KEEP,  0,  -1 },
    {  804,   432, DIR_KEEP,  0,  -1 },
    {  804,   264, DIR_KEEP,  0,  -1 },
    {  832,   264, DIR_KEEP,  0,  -1 },
    {  832,   192, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_DrHardy_01_13 = { s_Steps_DrHardy_01_13, ARRAY_COUNT(s_Steps_DrHardy_01_13) };

static const NpcMoveStep s_Steps_DrHardy_01_14[] = {
    {   80,   120, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_DrHardy_01_14 = { s_Steps_DrHardy_01_14, ARRAY_COUNT(s_Steps_DrHardy_01_14) };

static const RouteEntry s_Route_DrHardy_01_Saturday[] = {
    {  6,  0, MAP_DR_HARDY_HOUSE, &s_Moves_DrHardy_01_0 },
    {  8,  0, MAP_VILLAGE,        &s_Moves_DrHardy_01_1 },
    { -1, -1, MAP_VILLA_FRONT,    &s_Moves_DrHardy_01_2 },
    { -1, -1, MAP_ROMANA_ROOM,    &s_Moves_DrHardy_01_3 },
    { 13,  0, MAP_VILLA_FRONT,    &s_Moves_DrHardy_01_4 },
    { -1, -1, MAP_VILLAGE,        &s_Moves_DrHardy_01_5 },
    { -1, -1, MAP_VESTA_FARM,     &s_Moves_DrHardy_01_6 },
    { -1, -1, MAP_LAKE,           &s_Moves_DrHardy_01_7 },
    { -1, -1, MAP_GALEN_HOUSE,    &s_Moves_DrHardy_01_8 },
    { 19,  0, MAP_LAKE,           &s_Moves_DrHardy_01_9 },
    { -1, -1, MAP_VESTA_FARM,     &s_Moves_DrHardy_01_10 },
    { -1, -1, MAP_VILLAGE,        &s_Moves_DrHardy_01_11 },
    { -1, -1, MAP_BLUE_BAR,       &s_Moves_DrHardy_01_12 },
    { 23,  0, MAP_VILLAGE,        &s_Moves_DrHardy_01_13 },
    { -1, -1, MAP_DR_HARDY_HOUSE, &s_Moves_DrHardy_01_14 },
};

/* ---- Routine 2: Wednesday ---- */

static const NpcMoveStep s_Steps_DrHardy_02_0[] = {
    {   80,   120, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_DrHardy_02_0 = { s_Steps_DrHardy_02_0, ARRAY_COUNT(s_Steps_DrHardy_02_0) };

static const NpcMoveStep s_Steps_DrHardy_02_1[] = {
    {  832,   192, DIR_KEEP,  0,  -1 },
    {  832,   264, DIR_KEEP,  0,  -1 },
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
static const NpcMoves s_Moves_DrHardy_02_1 = { s_Steps_DrHardy_02_1, ARRAY_COUNT(s_Steps_DrHardy_02_1) };

static const NpcMoveStep s_Steps_DrHardy_02_2[] = {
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
    {  688,   224, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_DrHardy_02_2 = { s_Steps_DrHardy_02_2, ARRAY_COUNT(s_Steps_DrHardy_02_2) };

static const NpcMoveStep s_Steps_DrHardy_02_3[] = {
    {  688,   224, DIR_UP,    0,  15 },
    {  688,   336, DIR_DOWN,  0,  15 },
};
static const NpcMoves s_Moves_DrHardy_02_3 = { s_Steps_DrHardy_02_3, ARRAY_COUNT(s_Steps_DrHardy_02_3) };

static const NpcMoveStep s_Steps_DrHardy_02_4[] = {
    {  688,   224, DIR_KEEP,  0,  -1 },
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
static const NpcMoves s_Moves_DrHardy_02_4 = { s_Steps_DrHardy_02_4, ARRAY_COUNT(s_Steps_DrHardy_02_4) };

static const NpcMoveStep s_Steps_DrHardy_02_5[] = {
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
    {  832,   264, DIR_KEEP,  0,  -1 },
    {  832,   192, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_DrHardy_02_5 = { s_Steps_DrHardy_02_5, ARRAY_COUNT(s_Steps_DrHardy_02_5) };

static const NpcMoveStep s_Steps_DrHardy_02_6[] = {
    {   80,   120, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_DrHardy_02_6 = { s_Steps_DrHardy_02_6, ARRAY_COUNT(s_Steps_DrHardy_02_6) };

static const RouteEntry s_Route_DrHardy_02_Wednesday[] = {
    {  6,  0, MAP_DR_HARDY_HOUSE, &s_Moves_DrHardy_02_0 },
    { 14,  0, MAP_VILLAGE,        &s_Moves_DrHardy_02_1 },
    { -1, -1, MAP_FOREST,         &s_Moves_DrHardy_02_2 },
    { -1, -1, MAP_FOREST,         &s_Moves_DrHardy_02_3 },
    { 20,  0, MAP_FOREST,         &s_Moves_DrHardy_02_4 },
    { -1, -1, MAP_VILLAGE,        &s_Moves_DrHardy_02_5 },
    { -1, -1, MAP_DR_HARDY_HOUSE, &s_Moves_DrHardy_02_6 },
};

/* ---- Routine 3: festival or storm ---- */

static const NpcMoveStep s_Steps_DrHardy_03_0[] = {
    {   80,   120, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_DrHardy_03_0 = { s_Steps_DrHardy_03_0, ARRAY_COUNT(s_Steps_DrHardy_03_0) };

static const RouteEntry s_Route_DrHardy_03_FestivalOrStorm[] = {
    {  6,  0, MAP_DR_HARDY_HOUSE, &s_Moves_DrHardy_03_0 },
};

extern const ScheduleVariant s_Schedule_DrHardy[] = {
    { s_Route_DrHardy_00_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_ANY, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_DrHardy_00_Any) },
    { s_Route_DrHardy_01_Saturday,        SCHED_DAY_SATURDAY,          SCHED_WEATHER_ANY, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_DrHardy_01_Saturday) },
    { s_Route_DrHardy_02_Wednesday,       SCHED_DAY_WEDNESDAY,         SCHED_WEATHER_ANY, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_DrHardy_02_Wednesday) },
    { s_Route_DrHardy_03_FestivalOrStorm, SCHED_DAY_FESTIVAL_OR_STORM, SCHED_WEATHER_ANY, SCHED_NORMAL, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_DrHardy_03_FestivalOrStorm) },
    { NULL },
};
