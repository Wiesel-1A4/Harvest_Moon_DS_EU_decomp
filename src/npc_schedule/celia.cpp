/*
 * Schedule of Celia (ENTITY_CELIA, 0x02); see include/game/human_npc.h.
 */

#include "game/human_npc.h"

/* ---- Routine 0: any day, dry ---- */

static const NpcMoveStep s_Steps_Celia_00_0[] = {
    {  152,   144, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Celia_00_0 = { s_Steps_Celia_00_0, ARRAY_COUNT(s_Steps_Celia_00_0) };

static const NpcMoveStep s_Steps_Celia_00_1[] = {
    {   16,    80, DIR_UP,    0,  20 },
    {   72,    80, DIR_UP,    0,  20 },
};
static const NpcMoves s_Moves_Celia_00_1 = { s_Steps_Celia_00_1, ARRAY_COUNT(s_Steps_Celia_00_1) };

static const NpcMoveStep s_Steps_Celia_00_2[] = {
    {  608,   216, DIR_KEEP,  0,  -1 },
    {  608,   280, DIR_KEEP,  0,  -1 },
    {  864,   280, DIR_KEEP,  0,  -1 },
    {  864,   448, DIR_KEEP,  0,  -1 },
    {  736,   448, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Celia_00_2 = { s_Steps_Celia_00_2, ARRAY_COUNT(s_Steps_Celia_00_2) };

static const NpcMoveStep s_Steps_Celia_00_3[] = {
    {  736,   448, DIR_UP,    0,   5 },
    {  592,   448, DIR_UP,    0,   5 },
};
static const NpcMoves s_Moves_Celia_00_3 = { s_Steps_Celia_00_3, ARRAY_COUNT(s_Steps_Celia_00_3) };

static const NpcMoveStep s_Steps_Celia_00_4[] = {
    {  736,   448, DIR_KEEP,  0,  -1 },
    {  864,   448, DIR_KEEP,  0,  -1 },
    {  864,   280, DIR_KEEP,  0,  -1 },
    {  608,   280, DIR_KEEP,  0,  -1 },
    {  608,   264, DIR_KEEP,  0,  -1 },
    {  496,   264, DIR_KEEP,  0,  -1 },
    {  496,   216, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Celia_00_4 = { s_Steps_Celia_00_4, ARRAY_COUNT(s_Steps_Celia_00_4) };

static const NpcMoveStep s_Steps_Celia_00_5[] = {
    {   40,    96, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Celia_00_5 = { s_Steps_Celia_00_5, ARRAY_COUNT(s_Steps_Celia_00_5) };

static const NpcMoveStep s_Steps_Celia_00_6[] = {
    {  496,   216, DIR_KEEP,  0,  -1 },
    {  496,   264, DIR_KEEP,  0,  -1 },
    {  608,   264, DIR_KEEP,  0,  -1 },
    {  608,   216, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Celia_00_6 = { s_Steps_Celia_00_6, ARRAY_COUNT(s_Steps_Celia_00_6) };

static const NpcMoveStep s_Steps_Celia_00_7[] = {
    {   16,    80, DIR_UP,    0,  20 },
    {   72,    80, DIR_UP,    0,  20 },
};
static const NpcMoves s_Moves_Celia_00_7 = { s_Steps_Celia_00_7, ARRAY_COUNT(s_Steps_Celia_00_7) };

static const NpcMoveStep s_Steps_Celia_00_8[] = {
    {  152,   144, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Celia_00_8 = { s_Steps_Celia_00_8, ARRAY_COUNT(s_Steps_Celia_00_8) };

static const RouteEntry s_Route_Celia_00_Any[] = {
    {  6,  0, MAP_CELIA_ROOM,  &s_Moves_Celia_00_0 },
    {  7,  0, MAP_VESTA_HOUSE, &s_Moves_Celia_00_1 },
    {  8, 10, MAP_VESTA_FARM,  &s_Moves_Celia_00_2 },
    { -1, -1, MAP_VESTA_FARM,  &s_Moves_Celia_00_3 },
    { 15,  0, MAP_VESTA_FARM,  &s_Moves_Celia_00_4 },
    { -1, -1, MAP_VESTA_SHOP,  &s_Moves_Celia_00_5 },
    { 18,  0, MAP_VESTA_FARM,  &s_Moves_Celia_00_6 },
    { -1, -1, MAP_VESTA_HOUSE, &s_Moves_Celia_00_7 },
    { 22,  0, MAP_CELIA_ROOM,  &s_Moves_Celia_00_8 },
};

/* ---- Routine 1: any day, rain or snow ---- */

static const NpcMoveStep s_Steps_Celia_01_0[] = {
    {  152,   144, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Celia_01_0 = { s_Steps_Celia_01_0, ARRAY_COUNT(s_Steps_Celia_01_0) };

static const NpcMoveStep s_Steps_Celia_01_1[] = {
    {   16,    80, DIR_UP,    0,  20 },
    {   72,    80, DIR_UP,    0,  20 },
};
static const NpcMoves s_Moves_Celia_01_1 = { s_Steps_Celia_01_1, ARRAY_COUNT(s_Steps_Celia_01_1) };

static const NpcMoveStep s_Steps_Celia_01_2[] = {
    {  608,   216, DIR_KEEP,  0,  -1 },
    {  608,   264, DIR_KEEP,  0,  -1 },
    {  496,   264, DIR_KEEP,  0,  -1 },
    {  496,   216, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Celia_01_2 = { s_Steps_Celia_01_2, ARRAY_COUNT(s_Steps_Celia_01_2) };

static const NpcMoveStep s_Steps_Celia_01_3[] = {
    {   40,    96, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Celia_01_3 = { s_Steps_Celia_01_3, ARRAY_COUNT(s_Steps_Celia_01_3) };

static const NpcMoveStep s_Steps_Celia_01_4[] = {
    {  496,   216, DIR_KEEP,  0,  -1 },
    {  496,   264, DIR_KEEP,  0,  -1 },
    {  608,   264, DIR_KEEP,  0,  -1 },
    {  608,   216, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Celia_01_4 = { s_Steps_Celia_01_4, ARRAY_COUNT(s_Steps_Celia_01_4) };

static const NpcMoveStep s_Steps_Celia_01_5[] = {
    {   16,    80, DIR_UP,    0,  20 },
    {   72,    80, DIR_UP,    0,  20 },
};
static const NpcMoves s_Moves_Celia_01_5 = { s_Steps_Celia_01_5, ARRAY_COUNT(s_Steps_Celia_01_5) };

static const NpcMoveStep s_Steps_Celia_01_6[] = {
    {  152,   144, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Celia_01_6 = { s_Steps_Celia_01_6, ARRAY_COUNT(s_Steps_Celia_01_6) };

static const RouteEntry s_Route_Celia_01_Any[] = {
    {  6,  0, MAP_CELIA_ROOM,  &s_Moves_Celia_01_0 },
    {  7,  0, MAP_VESTA_HOUSE, &s_Moves_Celia_01_1 },
    { 12,  0, MAP_VESTA_FARM,  &s_Moves_Celia_01_2 },
    { -1, -1, MAP_VESTA_SHOP,  &s_Moves_Celia_01_3 },
    { 20,  0, MAP_VESTA_FARM,  &s_Moves_Celia_01_4 },
    { -1, -1, MAP_VESTA_HOUSE, &s_Moves_Celia_01_5 },
    { 22,  0, MAP_CELIA_ROOM,  &s_Moves_Celia_01_6 },
};

/* ---- Routine 2: Monday, dry ---- */

static const NpcMoveStep s_Steps_Celia_02_0[] = {
    {  152,   144, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Celia_02_0 = { s_Steps_Celia_02_0, ARRAY_COUNT(s_Steps_Celia_02_0) };

static const NpcMoveStep s_Steps_Celia_02_1[] = {
    {   16,    80, DIR_UP,    0,  20 },
    {   72,    80, DIR_UP,    0,  20 },
};
static const NpcMoves s_Moves_Celia_02_1 = { s_Steps_Celia_02_1, ARRAY_COUNT(s_Steps_Celia_02_1) };

static const NpcMoveStep s_Steps_Celia_02_2[] = {
    {  608,   216, DIR_KEEP,  0,  -1 },
    {  608,   264, DIR_KEEP,  0,  -1 },
    {  112,   264, DIR_KEEP,  0,  -1 },
    {  112,   296, DIR_KEEP,  0,  -1 },
    {  -16,   296, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Celia_02_2 = { s_Steps_Celia_02_2, ARRAY_COUNT(s_Steps_Celia_02_2) };

static const NpcMoveStep s_Steps_Celia_02_3[] = {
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
static const NpcMoves s_Moves_Celia_02_3 = { s_Steps_Celia_02_3, ARRAY_COUNT(s_Steps_Celia_02_3) };

static const NpcMoveStep s_Steps_Celia_02_4[] = {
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
static const NpcMoves s_Moves_Celia_02_4 = { s_Steps_Celia_02_4, ARRAY_COUNT(s_Steps_Celia_02_4) };

static const NpcMoveStep s_Steps_Celia_02_5[] = {
    {  152,   168, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Celia_02_5 = { s_Steps_Celia_02_5, ARRAY_COUNT(s_Steps_Celia_02_5) };

static const NpcMoveStep s_Steps_Celia_02_6[] = {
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
static const NpcMoves s_Moves_Celia_02_6 = { s_Steps_Celia_02_6, ARRAY_COUNT(s_Steps_Celia_02_6) };

static const NpcMoveStep s_Steps_Celia_02_7[] = {
    { 1480,     0, DIR_KEEP,  0,  -1 },
    { 1480,    40, DIR_KEEP,  0,  -1 },
    { 1456,    40, DIR_KEEP,  0,  -1 },
    { 1456,    72, DIR_KEEP,  0,  -1 },
    { 1440,    72, DIR_KEEP,  0,  -1 },
    { 1440,    96, DIR_KEEP,  0,  -1 },
    { 1424,    96, DIR_KEEP,  0,  -1 },
    { 1424,   136, DIR_KEEP,  0,  -1 },
    { 1400,   136, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1544,   296, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Celia_02_7 = { s_Steps_Celia_02_7, ARRAY_COUNT(s_Steps_Celia_02_7) };

static const NpcMoveStep s_Steps_Celia_02_8[] = {
    {  -16,   296, DIR_KEEP,  0,  -1 },
    {  112,   296, DIR_KEEP,  0,  -1 },
    {  112,   264, DIR_KEEP,  0,  -1 },
    {  608,   264, DIR_KEEP,  0,  -1 },
    {  608,   216, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Celia_02_8 = { s_Steps_Celia_02_8, ARRAY_COUNT(s_Steps_Celia_02_8) };

static const NpcMoveStep s_Steps_Celia_02_9[] = {
    {   16,    80, DIR_UP,    0,  20 },
    {   72,    80, DIR_UP,    0,  20 },
};
static const NpcMoves s_Moves_Celia_02_9 = { s_Steps_Celia_02_9, ARRAY_COUNT(s_Steps_Celia_02_9) };

static const NpcMoveStep s_Steps_Celia_02_10[] = {
    {  152,   144, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Celia_02_10 = { s_Steps_Celia_02_10, ARRAY_COUNT(s_Steps_Celia_02_10) };

static const RouteEntry s_Route_Celia_02_Monday[] = {
    {  6,  0, MAP_CELIA_ROOM,  &s_Moves_Celia_02_0 },
    {  7,  0, MAP_VESTA_HOUSE, &s_Moves_Celia_02_1 },
    {  8, 10, MAP_VESTA_FARM,  &s_Moves_Celia_02_2 },
    { -1, -1, MAP_VILLAGE,     &s_Moves_Celia_02_3 },
    { -1, -1, MAP_FOREST,      &s_Moves_Celia_02_4 },
    { -1, -1, MAP_FOREST,      &s_Moves_Celia_02_5 },
    { 16,  0, MAP_FOREST,      &s_Moves_Celia_02_6 },
    { -1, -1, MAP_VILLAGE,     &s_Moves_Celia_02_7 },
    { -1, -1, MAP_VESTA_FARM,  &s_Moves_Celia_02_8 },
    { -1, -1, MAP_VESTA_HOUSE, &s_Moves_Celia_02_9 },
    { 22,  0, MAP_CELIA_ROOM,  &s_Moves_Celia_02_10 },
};

/* ---- Routine 3: Monday, rain or snow ---- */

static const NpcMoveStep s_Steps_Celia_03_0[] = {
    {  152,   144, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Celia_03_0 = { s_Steps_Celia_03_0, ARRAY_COUNT(s_Steps_Celia_03_0) };

static const NpcMoveStep s_Steps_Celia_03_1[] = {
    {   16,    80, DIR_UP,    0,  20 },
    {   72,    80, DIR_UP,    0,  20 },
};
static const NpcMoves s_Moves_Celia_03_1 = { s_Steps_Celia_03_1, ARRAY_COUNT(s_Steps_Celia_03_1) };

static const NpcMoveStep s_Steps_Celia_03_2[] = {
    {  608,   216, DIR_KEEP,  0,  -1 },
    {  608,   264, DIR_KEEP,  0,  -1 },
    {  112,   264, DIR_KEEP,  0,  -1 },
    {  112,   296, DIR_KEEP,  0,  -1 },
    {  -16,   296, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Celia_03_2 = { s_Steps_Celia_03_2, ARRAY_COUNT(s_Steps_Celia_03_2) };

static const NpcMoveStep s_Steps_Celia_03_3[] = {
    { 1544,   296, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1120,   280, DIR_KEEP,  0,  -1 },
    { 1120,   496, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
    { 1000,   472, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Celia_03_3 = { s_Steps_Celia_03_3, ARRAY_COUNT(s_Steps_Celia_03_3) };

static const NpcMoveStep s_Steps_Celia_03_4[] = {
    {   64,   176, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_Celia_03_4 = { s_Steps_Celia_03_4, ARRAY_COUNT(s_Steps_Celia_03_4) };

static const NpcMoveStep s_Steps_Celia_03_5[] = {
    { 1000,   472, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
    { 1120,   496, DIR_KEEP,  0,  -1 },
    { 1120,   280, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1544,   296, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Celia_03_5 = { s_Steps_Celia_03_5, ARRAY_COUNT(s_Steps_Celia_03_5) };

static const NpcMoveStep s_Steps_Celia_03_6[] = {
    {  -16,   296, DIR_KEEP,  0,  -1 },
    {  112,   296, DIR_KEEP,  0,  -1 },
    {  112,   264, DIR_KEEP,  0,  -1 },
    {  608,   264, DIR_KEEP,  0,  -1 },
    {  608,   216, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Celia_03_6 = { s_Steps_Celia_03_6, ARRAY_COUNT(s_Steps_Celia_03_6) };

static const NpcMoveStep s_Steps_Celia_03_7[] = {
    {   16,    80, DIR_UP,    0,  20 },
    {   72,    80, DIR_UP,    0,  20 },
};
static const NpcMoves s_Moves_Celia_03_7 = { s_Steps_Celia_03_7, ARRAY_COUNT(s_Steps_Celia_03_7) };

static const NpcMoveStep s_Steps_Celia_03_8[] = {
    {  152,   144, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Celia_03_8 = { s_Steps_Celia_03_8, ARRAY_COUNT(s_Steps_Celia_03_8) };

static const RouteEntry s_Route_Celia_03_Monday[] = {
    {  6,  0, MAP_CELIA_ROOM,  &s_Moves_Celia_03_0 },
    {  7,  0, MAP_VESTA_HOUSE, &s_Moves_Celia_03_1 },
    {  8, 10, MAP_VESTA_FARM,  &s_Moves_Celia_03_2 },
    { -1, -1, MAP_VILLAGE,     &s_Moves_Celia_03_3 },
    { -1, -1, MAP_INN,         &s_Moves_Celia_03_4 },
    { 16,  5, MAP_VILLAGE,     &s_Moves_Celia_03_5 },
    { -1, -1, MAP_VESTA_FARM,  &s_Moves_Celia_03_6 },
    { -1, -1, MAP_VESTA_HOUSE, &s_Moves_Celia_03_7 },
    { 22,  0, MAP_CELIA_ROOM,  &s_Moves_Celia_03_8 },
};

/* ---- Routine 4: Tuesday, while the guests from Mineral Town are here ---- */

static const NpcMoveStep s_Steps_Celia_04_0[] = {
    {  152,   144, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Celia_04_0 = { s_Steps_Celia_04_0, ARRAY_COUNT(s_Steps_Celia_04_0) };

static const NpcMoveStep s_Steps_Celia_04_1[] = {
    {  608,   216, DIR_KEEP,  0,  -1 },
    {  608,   264, DIR_KEEP,  0,  -1 },
    {  496,   264, DIR_KEEP,  0,  -1 },
    {  496,   216, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Celia_04_1 = { s_Steps_Celia_04_1, ARRAY_COUNT(s_Steps_Celia_04_1) };

static const NpcMoveStep s_Steps_Celia_04_2[] = {
    {   40,    96, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Celia_04_2 = { s_Steps_Celia_04_2, ARRAY_COUNT(s_Steps_Celia_04_2) };

static const NpcMoveStep s_Steps_Celia_04_3[] = {
    {  496,   216, DIR_KEEP,  0,  -1 },
    {  496,   264, DIR_KEEP,  0,  -1 },
    {  608,   264, DIR_KEEP,  0,  -1 },
    {  608,   216, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Celia_04_3 = { s_Steps_Celia_04_3, ARRAY_COUNT(s_Steps_Celia_04_3) };

static const NpcMoveStep s_Steps_Celia_04_4[] = {
    {   16,    80, DIR_UP,    0,  20 },
    {   72,    80, DIR_UP,    0,  20 },
};
static const NpcMoves s_Moves_Celia_04_4 = { s_Steps_Celia_04_4, ARRAY_COUNT(s_Steps_Celia_04_4) };

static const NpcMoveStep s_Steps_Celia_04_5[] = {
    {  152,   144, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Celia_04_5 = { s_Steps_Celia_04_5, ARRAY_COUNT(s_Steps_Celia_04_5) };

static const RouteEntry s_Route_Celia_04_Tuesday[] = {
    {  6,  0, MAP_CELIA_ROOM,  &s_Moves_Celia_04_0 },
    { 17,  0, MAP_VESTA_FARM,  &s_Moves_Celia_04_1 },
    { -1, -1, MAP_VESTA_SHOP,  &s_Moves_Celia_04_2 },
    { 19, 10, MAP_VESTA_FARM,  &s_Moves_Celia_04_3 },
    { -1, -1, MAP_VESTA_HOUSE, &s_Moves_Celia_04_4 },
    { 23,  0, MAP_CELIA_ROOM,  &s_Moves_Celia_04_5 },
};

/* ---- Routine 5: festival or storm ---- */

static const NpcMoveStep s_Steps_Celia_05_0[] = {
    {  152,   144, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Celia_05_0 = { s_Steps_Celia_05_0, ARRAY_COUNT(s_Steps_Celia_05_0) };

static const RouteEntry s_Route_Celia_05_FestivalOrStorm[] = {
    {  6,  0, MAP_CELIA_ROOM, &s_Moves_Celia_05_0 },
};

/* ---- Routine 6: any day, the player's wife ---- */

static const NpcMoveStep s_Steps_Celia_06_0[] = {
    {  192,   112, DIR_DOWN,  0,   5 },
    {  248,   112, DIR_DOWN,  0,   5 },
};
static const NpcMoves s_Moves_Celia_06_0 = { s_Steps_Celia_06_0, ARRAY_COUNT(s_Steps_Celia_06_0) };

static const NpcMoveStep s_Steps_Celia_06_1[] = {
    {  288,    80, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Celia_06_1 = { s_Steps_Celia_06_1, ARRAY_COUNT(s_Steps_Celia_06_1) };

static const NpcMoveStep s_Steps_Celia_06_2[] = {
    {  192,   112, DIR_DOWN,  0,   5 },
    {  248,   112, DIR_DOWN,  0,   5 },
};
static const NpcMoves s_Moves_Celia_06_2 = { s_Steps_Celia_06_2, ARRAY_COUNT(s_Steps_Celia_06_2) };

static const NpcMoveStep s_Steps_Celia_06_3[] = {
    {   44,    72, DIR_DOWN,  3,  -1 },
};
static const NpcMoves s_Moves_Celia_06_3 = { s_Steps_Celia_06_3, ARRAY_COUNT(s_Steps_Celia_06_3) };

static const RouteEntry s_Route_Celia_06_Any[] = {
    {  6,  0, MAP_HOME, &s_Moves_Celia_06_0 },
    { 12,  0, MAP_HOME, &s_Moves_Celia_06_1 },
    { 19,  0, MAP_HOME, &s_Moves_Celia_06_2 },
    { 22,  0, MAP_HOME, &s_Moves_Celia_06_3 },
};

/* ---- Routine 7: Monday, the player's wife ---- */

static const NpcMoveStep s_Steps_Celia_07_0[] = {
    {  192,   112, DIR_DOWN,  0,   5 },
    {  248,   112, DIR_DOWN,  0,   5 },
};
static const NpcMoves s_Moves_Celia_07_0 = { s_Steps_Celia_07_0, ARRAY_COUNT(s_Steps_Celia_07_0) };

static const NpcMoveStep s_Steps_Celia_07_1[] = {
    {  404,   528, DIR_KEEP,  0,  -1 },
    {  404,   552, DIR_KEEP,  0,  -1 },
    {  616,   552, DIR_KEEP,  0,  -1 },
    {  616,   656, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Celia_07_1 = { s_Steps_Celia_07_1, ARRAY_COUNT(s_Steps_Celia_07_1) };

static const NpcMoveStep s_Steps_Celia_07_2[] = {
    { 1128,     0, DIR_KEEP,  0,  -1 },
    { 1128,   280, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1544,   296, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Celia_07_2 = { s_Steps_Celia_07_2, ARRAY_COUNT(s_Steps_Celia_07_2) };

static const NpcMoveStep s_Steps_Celia_07_3[] = {
    {  -16,   296, DIR_KEEP,  0,  -1 },
    {  112,   296, DIR_KEEP,  0,  -1 },
    {  112,   264, DIR_KEEP,  0,  -1 },
    {  608,   264, DIR_KEEP,  0,  -1 },
    {  608,   216, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Celia_07_3 = { s_Steps_Celia_07_3, ARRAY_COUNT(s_Steps_Celia_07_3) };

static const NpcMoveStep s_Steps_Celia_07_4[] = {
    {   16,    80, DIR_UP,    0,  20 },
    {   72,    80, DIR_UP,    0,  20 },
};
static const NpcMoves s_Moves_Celia_07_4 = { s_Steps_Celia_07_4, ARRAY_COUNT(s_Steps_Celia_07_4) };

static const NpcMoveStep s_Steps_Celia_07_5[] = {
    {  608,   216, DIR_KEEP,  0,  -1 },
    {  608,   264, DIR_KEEP,  0,  -1 },
    {  112,   264, DIR_KEEP,  0,  -1 },
    {  112,   296, DIR_KEEP,  0,  -1 },
    {  -16,   296, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Celia_07_5 = { s_Steps_Celia_07_5, ARRAY_COUNT(s_Steps_Celia_07_5) };

static const NpcMoveStep s_Steps_Celia_07_6[] = {
    { 1544,   296, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1128,   280, DIR_KEEP,  0,  -1 },
    { 1128,     0, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Celia_07_6 = { s_Steps_Celia_07_6, ARRAY_COUNT(s_Steps_Celia_07_6) };

static const NpcMoveStep s_Steps_Celia_07_7[] = {
    {  616,   656, DIR_KEEP,  0,  -1 },
    {  616,   552, DIR_KEEP,  0,  -1 },
    {  404,   552, DIR_KEEP,  0,  -1 },
    {  404,   528, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Celia_07_7 = { s_Steps_Celia_07_7, ARRAY_COUNT(s_Steps_Celia_07_7) };

static const NpcMoveStep s_Steps_Celia_07_8[] = {
    {  288,    80, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Celia_07_8 = { s_Steps_Celia_07_8, ARRAY_COUNT(s_Steps_Celia_07_8) };

static const NpcMoveStep s_Steps_Celia_07_9[] = {
    {  192,   112, DIR_DOWN,  0,   5 },
    {  248,   112, DIR_DOWN,  0,   5 },
};
static const NpcMoves s_Moves_Celia_07_9 = { s_Steps_Celia_07_9, ARRAY_COUNT(s_Steps_Celia_07_9) };

static const NpcMoveStep s_Steps_Celia_07_10[] = {
    {   44,    72, DIR_DOWN,  3,  -1 },
};
static const NpcMoves s_Moves_Celia_07_10 = { s_Steps_Celia_07_10, ARRAY_COUNT(s_Steps_Celia_07_10) };

static const RouteEntry s_Route_Celia_07_Monday[] = {
    {  6,  0, MAP_HOME,        &s_Moves_Celia_07_0 },
    {  9,  0, MAP_FARM,        &s_Moves_Celia_07_1 },
    { -1, -1, MAP_VILLAGE,     &s_Moves_Celia_07_2 },
    { -1, -1, MAP_VESTA_FARM,  &s_Moves_Celia_07_3 },
    { -1, -1, MAP_VESTA_HOUSE, &s_Moves_Celia_07_4 },
    { 16,  0, MAP_VESTA_FARM,  &s_Moves_Celia_07_5 },
    { -1, -1, MAP_VILLAGE,     &s_Moves_Celia_07_6 },
    { -1, -1, MAP_FARM,        &s_Moves_Celia_07_7 },
    { -1, -1, MAP_HOME,        &s_Moves_Celia_07_8 },
    { 20,  0, MAP_HOME,        &s_Moves_Celia_07_9 },
    { 22,  0, MAP_HOME,        &s_Moves_Celia_07_10 },
};

/* ---- Routine 8: ill in bed, the player's wife ---- */

static const NpcMoveStep s_Steps_Celia_08_0[] = {
    {   44,    72, DIR_DOWN,  3,  -1 },
};
static const NpcMoves s_Moves_Celia_08_0 = { s_Steps_Celia_08_0, ARRAY_COUNT(s_Steps_Celia_08_0) };

static const RouteEntry s_Route_Celia_08_WifeIsIll[] = {
    {  6,  0, MAP_HOME, &s_Moves_Celia_08_0 },
};

/* ---- Routine 9: Tuesday, the player's wife, while the guests from Mineral Town are here ---- */

static const NpcMoveStep s_Steps_Celia_09_0[] = {
    {  192,   112, DIR_DOWN,  0,   5 },
    {  248,   112, DIR_DOWN,  0,   5 },
};
static const NpcMoves s_Moves_Celia_09_0 = { s_Steps_Celia_09_0, ARRAY_COUNT(s_Steps_Celia_09_0) };

static const NpcMoveStep s_Steps_Celia_09_1[] = {
    {  404,   528, DIR_KEEP,  0,  -1 },
    {  404,   552, DIR_KEEP,  0,  -1 },
    {  616,   552, DIR_KEEP,  0,  -1 },
    {  616,   656, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Celia_09_1 = { s_Steps_Celia_09_1, ARRAY_COUNT(s_Steps_Celia_09_1) };

static const NpcMoveStep s_Steps_Celia_09_2[] = {
    { 1128,     0, DIR_KEEP,  0,  -1 },
    { 1128,   280, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1544,   296, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Celia_09_2 = { s_Steps_Celia_09_2, ARRAY_COUNT(s_Steps_Celia_09_2) };

static const NpcMoveStep s_Steps_Celia_09_3[] = {
    {  -16,   296, DIR_KEEP,  0,  -1 },
    {  112,   296, DIR_KEEP,  0,  -1 },
    {  112,   264, DIR_KEEP,  0,  -1 },
    {  608,   264, DIR_KEEP,  0,  -1 },
    {  608,   216, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Celia_09_3 = { s_Steps_Celia_09_3, ARRAY_COUNT(s_Steps_Celia_09_3) };

static const NpcMoveStep s_Steps_Celia_09_4[] = {
    {  152,   144, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Celia_09_4 = { s_Steps_Celia_09_4, ARRAY_COUNT(s_Steps_Celia_09_4) };

static const NpcMoveStep s_Steps_Celia_09_5[] = {
    {  608,   216, DIR_KEEP,  0,  -1 },
    {  608,   264, DIR_KEEP,  0,  -1 },
    {  112,   264, DIR_KEEP,  0,  -1 },
    {  112,   296, DIR_KEEP,  0,  -1 },
    {  -16,   296, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Celia_09_5 = { s_Steps_Celia_09_5, ARRAY_COUNT(s_Steps_Celia_09_5) };

static const NpcMoveStep s_Steps_Celia_09_6[] = {
    { 1544,   296, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1128,   280, DIR_KEEP,  0,  -1 },
    { 1128,     0, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Celia_09_6 = { s_Steps_Celia_09_6, ARRAY_COUNT(s_Steps_Celia_09_6) };

static const NpcMoveStep s_Steps_Celia_09_7[] = {
    {  616,   656, DIR_KEEP,  0,  -1 },
    {  616,   552, DIR_KEEP,  0,  -1 },
    {  404,   552, DIR_KEEP,  0,  -1 },
    {  404,   528, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Celia_09_7 = { s_Steps_Celia_09_7, ARRAY_COUNT(s_Steps_Celia_09_7) };

static const NpcMoveStep s_Steps_Celia_09_8[] = {
    {  288,    80, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Celia_09_8 = { s_Steps_Celia_09_8, ARRAY_COUNT(s_Steps_Celia_09_8) };

static const NpcMoveStep s_Steps_Celia_09_9[] = {
    {   44,    72, DIR_DOWN,  3,  -1 },
};
static const NpcMoves s_Moves_Celia_09_9 = { s_Steps_Celia_09_9, ARRAY_COUNT(s_Steps_Celia_09_9) };

static const RouteEntry s_Route_Celia_09_Tuesday[] = {
    {  6,  0, MAP_HOME,       &s_Moves_Celia_09_0 },
    {  7,  0, MAP_FARM,       &s_Moves_Celia_09_1 },
    { -1, -1, MAP_VILLAGE,    &s_Moves_Celia_09_2 },
    { -1, -1, MAP_VESTA_FARM, &s_Moves_Celia_09_3 },
    { -1, -1, MAP_CELIA_ROOM, &s_Moves_Celia_09_4 },
    { 18,  0, MAP_VESTA_FARM, &s_Moves_Celia_09_5 },
    { -1, -1, MAP_VILLAGE,    &s_Moves_Celia_09_6 },
    { -1, -1, MAP_FARM,       &s_Moves_Celia_09_7 },
    { -1, -1, MAP_HOME,       &s_Moves_Celia_09_8 },
    { 22,  0, MAP_HOME,       &s_Moves_Celia_09_9 },
};

/* ---- Routine 10: festival or storm, the player's wife ---- */

static const NpcMoveStep s_Steps_Celia_10_0[] = {
    {  192,   112, DIR_DOWN,  0,   5 },
    {  248,   112, DIR_DOWN,  0,   5 },
};
static const NpcMoves s_Moves_Celia_10_0 = { s_Steps_Celia_10_0, ARRAY_COUNT(s_Steps_Celia_10_0) };

static const NpcMoveStep s_Steps_Celia_10_1[] = {
    {  288,    80, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Celia_10_1 = { s_Steps_Celia_10_1, ARRAY_COUNT(s_Steps_Celia_10_1) };

static const NpcMoveStep s_Steps_Celia_10_2[] = {
    {  192,   112, DIR_DOWN,  0,   5 },
    {  248,   112, DIR_DOWN,  0,   5 },
};
static const NpcMoves s_Moves_Celia_10_2 = { s_Steps_Celia_10_2, ARRAY_COUNT(s_Steps_Celia_10_2) };

static const NpcMoveStep s_Steps_Celia_10_3[] = {
    {   44,    72, DIR_DOWN,  3,  -1 },
};
static const NpcMoves s_Moves_Celia_10_3 = { s_Steps_Celia_10_3, ARRAY_COUNT(s_Steps_Celia_10_3) };

static const RouteEntry s_Route_Celia_10_FestivalOrStorm[] = {
    {  6,  0, MAP_HOME, &s_Moves_Celia_10_0 },
    { 12,  0, MAP_HOME, &s_Moves_Celia_10_1 },
    { 19,  0, MAP_HOME, &s_Moves_Celia_10_2 },
    { 22,  0, MAP_HOME, &s_Moves_Celia_10_3 },
};

/* ---- Routine 11: any day, dry, married to Marlin ---- */

static const NpcMoveStep s_Steps_Celia_11_0[] = {
    {  152,   144, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Celia_11_0 = { s_Steps_Celia_11_0, ARRAY_COUNT(s_Steps_Celia_11_0) };

static const NpcMoveStep s_Steps_Celia_11_1[] = {
    {   16,    80, DIR_UP,    0,  20 },
    {   72,    80, DIR_UP,    0,  20 },
};
static const NpcMoves s_Moves_Celia_11_1 = { s_Steps_Celia_11_1, ARRAY_COUNT(s_Steps_Celia_11_1) };

static const NpcMoveStep s_Steps_Celia_11_2[] = {
    {  608,   216, DIR_KEEP,  0,  -1 },
    {  608,   280, DIR_KEEP,  0,  -1 },
    {  864,   280, DIR_KEEP,  0,  -1 },
    {  864,   448, DIR_KEEP,  0,  -1 },
    {  736,   448, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Celia_11_2 = { s_Steps_Celia_11_2, ARRAY_COUNT(s_Steps_Celia_11_2) };

static const NpcMoveStep s_Steps_Celia_11_3[] = {
    {  736,   448, DIR_UP,    0,   5 },
    {  592,   448, DIR_UP,    0,   5 },
};
static const NpcMoves s_Moves_Celia_11_3 = { s_Steps_Celia_11_3, ARRAY_COUNT(s_Steps_Celia_11_3) };

static const NpcMoveStep s_Steps_Celia_11_4[] = {
    {  736,   448, DIR_KEEP,  0,  -1 },
    {  864,   448, DIR_KEEP,  0,  -1 },
    {  864,   280, DIR_KEEP,  0,  -1 },
    {  608,   280, DIR_KEEP,  0,  -1 },
    {  608,   264, DIR_KEEP,  0,  -1 },
    {  496,   264, DIR_KEEP,  0,  -1 },
    {  496,   216, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Celia_11_4 = { s_Steps_Celia_11_4, ARRAY_COUNT(s_Steps_Celia_11_4) };

static const NpcMoveStep s_Steps_Celia_11_5[] = {
    {   40,    96, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Celia_11_5 = { s_Steps_Celia_11_5, ARRAY_COUNT(s_Steps_Celia_11_5) };

static const NpcMoveStep s_Steps_Celia_11_6[] = {
    {  496,   216, DIR_KEEP,  0,  -1 },
    {  496,   264, DIR_KEEP,  0,  -1 },
    {  608,   264, DIR_KEEP,  0,  -1 },
    {  608,   216, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Celia_11_6 = { s_Steps_Celia_11_6, ARRAY_COUNT(s_Steps_Celia_11_6) };

static const NpcMoveStep s_Steps_Celia_11_7[] = {
    {   16,    80, DIR_UP,    0,  20 },
    {   72,    80, DIR_UP,    0,  20 },
};
static const NpcMoves s_Moves_Celia_11_7 = { s_Steps_Celia_11_7, ARRAY_COUNT(s_Steps_Celia_11_7) };

static const NpcMoveStep s_Steps_Celia_11_8[] = {
    {  152,   144, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Celia_11_8 = { s_Steps_Celia_11_8, ARRAY_COUNT(s_Steps_Celia_11_8) };

static const RouteEntry s_Route_Celia_11_Any[] = {
    {  6,  0, MAP_CELIA_ROOM,  &s_Moves_Celia_11_0 },
    {  7,  0, MAP_VESTA_HOUSE, &s_Moves_Celia_11_1 },
    {  8, 10, MAP_VESTA_FARM,  &s_Moves_Celia_11_2 },
    { -1, -1, MAP_VESTA_FARM,  &s_Moves_Celia_11_3 },
    { 15,  0, MAP_VESTA_FARM,  &s_Moves_Celia_11_4 },
    { -1, -1, MAP_VESTA_SHOP,  &s_Moves_Celia_11_5 },
    { 18,  0, MAP_VESTA_FARM,  &s_Moves_Celia_11_6 },
    { -1, -1, MAP_VESTA_HOUSE, &s_Moves_Celia_11_7 },
    { 22,  0, MAP_CELIA_ROOM,  &s_Moves_Celia_11_8 },
};

/* ---- Routine 12: any day, rain or snow, married to Marlin ---- */

static const NpcMoveStep s_Steps_Celia_12_0[] = {
    {  152,   144, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Celia_12_0 = { s_Steps_Celia_12_0, ARRAY_COUNT(s_Steps_Celia_12_0) };

static const NpcMoveStep s_Steps_Celia_12_1[] = {
    {   16,    80, DIR_UP,    0,  20 },
    {   72,    80, DIR_UP,    0,  20 },
};
static const NpcMoves s_Moves_Celia_12_1 = { s_Steps_Celia_12_1, ARRAY_COUNT(s_Steps_Celia_12_1) };

static const NpcMoveStep s_Steps_Celia_12_2[] = {
    {  608,   216, DIR_KEEP,  0,  -1 },
    {  608,   264, DIR_KEEP,  0,  -1 },
    {  496,   264, DIR_KEEP,  0,  -1 },
    {  496,   216, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Celia_12_2 = { s_Steps_Celia_12_2, ARRAY_COUNT(s_Steps_Celia_12_2) };

static const NpcMoveStep s_Steps_Celia_12_3[] = {
    {   40,    96, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Celia_12_3 = { s_Steps_Celia_12_3, ARRAY_COUNT(s_Steps_Celia_12_3) };

static const NpcMoveStep s_Steps_Celia_12_4[] = {
    {  496,   216, DIR_KEEP,  0,  -1 },
    {  496,   264, DIR_KEEP,  0,  -1 },
    {  608,   264, DIR_KEEP,  0,  -1 },
    {  608,   216, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Celia_12_4 = { s_Steps_Celia_12_4, ARRAY_COUNT(s_Steps_Celia_12_4) };

static const NpcMoveStep s_Steps_Celia_12_5[] = {
    {   16,    80, DIR_UP,    0,  20 },
    {   72,    80, DIR_UP,    0,  20 },
};
static const NpcMoves s_Moves_Celia_12_5 = { s_Steps_Celia_12_5, ARRAY_COUNT(s_Steps_Celia_12_5) };

static const NpcMoveStep s_Steps_Celia_12_6[] = {
    {  152,   144, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Celia_12_6 = { s_Steps_Celia_12_6, ARRAY_COUNT(s_Steps_Celia_12_6) };

static const RouteEntry s_Route_Celia_12_Any[] = {
    {  6,  0, MAP_CELIA_ROOM,  &s_Moves_Celia_12_0 },
    {  7,  0, MAP_VESTA_HOUSE, &s_Moves_Celia_12_1 },
    { 12,  0, MAP_VESTA_FARM,  &s_Moves_Celia_12_2 },
    { -1, -1, MAP_VESTA_SHOP,  &s_Moves_Celia_12_3 },
    { 20,  0, MAP_VESTA_FARM,  &s_Moves_Celia_12_4 },
    { -1, -1, MAP_VESTA_HOUSE, &s_Moves_Celia_12_5 },
    { 22,  0, MAP_CELIA_ROOM,  &s_Moves_Celia_12_6 },
};

/* ---- Routine 13: Monday, dry, married to Marlin ---- */

static const NpcMoveStep s_Steps_Celia_13_0[] = {
    {  152,   144, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Celia_13_0 = { s_Steps_Celia_13_0, ARRAY_COUNT(s_Steps_Celia_13_0) };

static const NpcMoveStep s_Steps_Celia_13_1[] = {
    {   16,    80, DIR_UP,    0,  20 },
    {   72,    80, DIR_UP,    0,  20 },
};
static const NpcMoves s_Moves_Celia_13_1 = { s_Steps_Celia_13_1, ARRAY_COUNT(s_Steps_Celia_13_1) };

static const NpcMoveStep s_Steps_Celia_13_2[] = {
    {  608,   216, DIR_KEEP,  0,  -1 },
    {  608,   264, DIR_KEEP,  0,  -1 },
    {  112,   264, DIR_KEEP,  0,  -1 },
    {  112,   296, DIR_KEEP,  0,  -1 },
    {  -16,   296, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Celia_13_2 = { s_Steps_Celia_13_2, ARRAY_COUNT(s_Steps_Celia_13_2) };

static const NpcMoveStep s_Steps_Celia_13_3[] = {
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
static const NpcMoves s_Moves_Celia_13_3 = { s_Steps_Celia_13_3, ARRAY_COUNT(s_Steps_Celia_13_3) };

static const NpcMoveStep s_Steps_Celia_13_4[] = {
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
static const NpcMoves s_Moves_Celia_13_4 = { s_Steps_Celia_13_4, ARRAY_COUNT(s_Steps_Celia_13_4) };

static const NpcMoveStep s_Steps_Celia_13_5[] = {
    {  152,   168, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Celia_13_5 = { s_Steps_Celia_13_5, ARRAY_COUNT(s_Steps_Celia_13_5) };

static const NpcMoveStep s_Steps_Celia_13_6[] = {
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
static const NpcMoves s_Moves_Celia_13_6 = { s_Steps_Celia_13_6, ARRAY_COUNT(s_Steps_Celia_13_6) };

static const NpcMoveStep s_Steps_Celia_13_7[] = {
    { 1480,     0, DIR_KEEP,  0,  -1 },
    { 1480,    40, DIR_KEEP,  0,  -1 },
    { 1456,    40, DIR_KEEP,  0,  -1 },
    { 1456,    72, DIR_KEEP,  0,  -1 },
    { 1440,    72, DIR_KEEP,  0,  -1 },
    { 1440,    96, DIR_KEEP,  0,  -1 },
    { 1424,    96, DIR_KEEP,  0,  -1 },
    { 1424,   136, DIR_KEEP,  0,  -1 },
    { 1400,   136, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1544,   296, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Celia_13_7 = { s_Steps_Celia_13_7, ARRAY_COUNT(s_Steps_Celia_13_7) };

static const NpcMoveStep s_Steps_Celia_13_8[] = {
    {  -16,   296, DIR_KEEP,  0,  -1 },
    {  112,   296, DIR_KEEP,  0,  -1 },
    {  112,   264, DIR_KEEP,  0,  -1 },
    {  608,   264, DIR_KEEP,  0,  -1 },
    {  608,   216, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Celia_13_8 = { s_Steps_Celia_13_8, ARRAY_COUNT(s_Steps_Celia_13_8) };

static const NpcMoveStep s_Steps_Celia_13_9[] = {
    {   16,    80, DIR_UP,    0,  20 },
    {   72,    80, DIR_UP,    0,  20 },
};
static const NpcMoves s_Moves_Celia_13_9 = { s_Steps_Celia_13_9, ARRAY_COUNT(s_Steps_Celia_13_9) };

static const NpcMoveStep s_Steps_Celia_13_10[] = {
    {  152,   144, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Celia_13_10 = { s_Steps_Celia_13_10, ARRAY_COUNT(s_Steps_Celia_13_10) };

static const RouteEntry s_Route_Celia_13_Monday[] = {
    {  6,  0, MAP_CELIA_ROOM,  &s_Moves_Celia_13_0 },
    {  7,  0, MAP_VESTA_HOUSE, &s_Moves_Celia_13_1 },
    {  8, 10, MAP_VESTA_FARM,  &s_Moves_Celia_13_2 },
    { -1, -1, MAP_VILLAGE,     &s_Moves_Celia_13_3 },
    { -1, -1, MAP_FOREST,      &s_Moves_Celia_13_4 },
    { -1, -1, MAP_FOREST,      &s_Moves_Celia_13_5 },
    { 16,  0, MAP_FOREST,      &s_Moves_Celia_13_6 },
    { -1, -1, MAP_VILLAGE,     &s_Moves_Celia_13_7 },
    { -1, -1, MAP_VESTA_FARM,  &s_Moves_Celia_13_8 },
    { -1, -1, MAP_VESTA_HOUSE, &s_Moves_Celia_13_9 },
    { 22,  0, MAP_CELIA_ROOM,  &s_Moves_Celia_13_10 },
};

/* ---- Routine 14: Monday, rain or snow, married to Marlin ---- */

static const NpcMoveStep s_Steps_Celia_14_0[] = {
    {  152,   144, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Celia_14_0 = { s_Steps_Celia_14_0, ARRAY_COUNT(s_Steps_Celia_14_0) };

static const NpcMoveStep s_Steps_Celia_14_1[] = {
    {   16,    80, DIR_UP,    0,  20 },
    {   72,    80, DIR_UP,    0,  20 },
};
static const NpcMoves s_Moves_Celia_14_1 = { s_Steps_Celia_14_1, ARRAY_COUNT(s_Steps_Celia_14_1) };

static const NpcMoveStep s_Steps_Celia_14_2[] = {
    {  608,   216, DIR_KEEP,  0,  -1 },
    {  608,   264, DIR_KEEP,  0,  -1 },
    {  112,   264, DIR_KEEP,  0,  -1 },
    {  112,   296, DIR_KEEP,  0,  -1 },
    {  -16,   296, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Celia_14_2 = { s_Steps_Celia_14_2, ARRAY_COUNT(s_Steps_Celia_14_2) };

static const NpcMoveStep s_Steps_Celia_14_3[] = {
    { 1544,   296, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1120,   280, DIR_KEEP,  0,  -1 },
    { 1120,   496, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
    { 1000,   472, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Celia_14_3 = { s_Steps_Celia_14_3, ARRAY_COUNT(s_Steps_Celia_14_3) };

static const NpcMoveStep s_Steps_Celia_14_4[] = {
    {   64,   176, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_Celia_14_4 = { s_Steps_Celia_14_4, ARRAY_COUNT(s_Steps_Celia_14_4) };

static const NpcMoveStep s_Steps_Celia_14_5[] = {
    { 1000,   472, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
    { 1120,   496, DIR_KEEP,  0,  -1 },
    { 1120,   280, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1544,   296, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Celia_14_5 = { s_Steps_Celia_14_5, ARRAY_COUNT(s_Steps_Celia_14_5) };

static const NpcMoveStep s_Steps_Celia_14_6[] = {
    {  -16,   296, DIR_KEEP,  0,  -1 },
    {  112,   296, DIR_KEEP,  0,  -1 },
    {  112,   264, DIR_KEEP,  0,  -1 },
    {  608,   264, DIR_KEEP,  0,  -1 },
    {  608,   216, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Celia_14_6 = { s_Steps_Celia_14_6, ARRAY_COUNT(s_Steps_Celia_14_6) };

static const NpcMoveStep s_Steps_Celia_14_7[] = {
    {   16,    80, DIR_UP,    0,  20 },
    {   72,    80, DIR_UP,    0,  20 },
};
static const NpcMoves s_Moves_Celia_14_7 = { s_Steps_Celia_14_7, ARRAY_COUNT(s_Steps_Celia_14_7) };

static const NpcMoveStep s_Steps_Celia_14_8[] = {
    {  152,   144, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Celia_14_8 = { s_Steps_Celia_14_8, ARRAY_COUNT(s_Steps_Celia_14_8) };

static const RouteEntry s_Route_Celia_14_Monday[] = {
    {  6,  0, MAP_CELIA_ROOM,  &s_Moves_Celia_14_0 },
    {  7,  0, MAP_VESTA_HOUSE, &s_Moves_Celia_14_1 },
    {  8, 10, MAP_VESTA_FARM,  &s_Moves_Celia_14_2 },
    { -1, -1, MAP_VILLAGE,     &s_Moves_Celia_14_3 },
    { -1, -1, MAP_INN,         &s_Moves_Celia_14_4 },
    { 16,  5, MAP_VILLAGE,     &s_Moves_Celia_14_5 },
    { -1, -1, MAP_VESTA_FARM,  &s_Moves_Celia_14_6 },
    { -1, -1, MAP_VESTA_HOUSE, &s_Moves_Celia_14_7 },
    { 22,  0, MAP_CELIA_ROOM,  &s_Moves_Celia_14_8 },
};

/* ---- Routine 15: Tuesday, married to Marlin, while the guests from Mineral Town are here ---- */

static const NpcMoveStep s_Steps_Celia_15_0[] = {
    {  152,   144, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Celia_15_0 = { s_Steps_Celia_15_0, ARRAY_COUNT(s_Steps_Celia_15_0) };

static const NpcMoveStep s_Steps_Celia_15_1[] = {
    {  608,   216, DIR_KEEP,  0,  -1 },
    {  608,   264, DIR_KEEP,  0,  -1 },
    {  496,   264, DIR_KEEP,  0,  -1 },
    {  496,   216, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Celia_15_1 = { s_Steps_Celia_15_1, ARRAY_COUNT(s_Steps_Celia_15_1) };

static const NpcMoveStep s_Steps_Celia_15_2[] = {
    {   40,    96, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Celia_15_2 = { s_Steps_Celia_15_2, ARRAY_COUNT(s_Steps_Celia_15_2) };

static const NpcMoveStep s_Steps_Celia_15_3[] = {
    {  496,   216, DIR_KEEP,  0,  -1 },
    {  496,   264, DIR_KEEP,  0,  -1 },
    {  608,   264, DIR_KEEP,  0,  -1 },
    {  608,   216, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Celia_15_3 = { s_Steps_Celia_15_3, ARRAY_COUNT(s_Steps_Celia_15_3) };

static const NpcMoveStep s_Steps_Celia_15_4[] = {
    {   16,    80, DIR_UP,    0,  20 },
    {   72,    80, DIR_UP,    0,  20 },
};
static const NpcMoves s_Moves_Celia_15_4 = { s_Steps_Celia_15_4, ARRAY_COUNT(s_Steps_Celia_15_4) };

static const NpcMoveStep s_Steps_Celia_15_5[] = {
    {  152,   144, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Celia_15_5 = { s_Steps_Celia_15_5, ARRAY_COUNT(s_Steps_Celia_15_5) };

static const RouteEntry s_Route_Celia_15_Tuesday[] = {
    {  6,  0, MAP_CELIA_ROOM,  &s_Moves_Celia_15_0 },
    { 17,  0, MAP_VESTA_FARM,  &s_Moves_Celia_15_1 },
    { -1, -1, MAP_VESTA_SHOP,  &s_Moves_Celia_15_2 },
    { 19, 10, MAP_VESTA_FARM,  &s_Moves_Celia_15_3 },
    { -1, -1, MAP_VESTA_HOUSE, &s_Moves_Celia_15_4 },
    { 23,  0, MAP_CELIA_ROOM,  &s_Moves_Celia_15_5 },
};

/* ---- Routine 16: festival or storm, married to Marlin ---- */

static const NpcMoveStep s_Steps_Celia_16_0[] = {
    {  152,   144, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Celia_16_0 = { s_Steps_Celia_16_0, ARRAY_COUNT(s_Steps_Celia_16_0) };

static const RouteEntry s_Route_Celia_16_FestivalOrStorm[] = {
    {  6,  0, MAP_CELIA_ROOM, &s_Moves_Celia_16_0 },
};

extern const ScheduleVariant s_Schedule_Celia[] = {
    { s_Route_Celia_00_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_DRY, SCHED_NORMAL,            SCHED_FLAG_ANY,          ARRAY_COUNT(s_Route_Celia_00_Any) },
    { s_Route_Celia_01_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_WET, SCHED_NORMAL,            SCHED_FLAG_ANY,          ARRAY_COUNT(s_Route_Celia_01_Any) },
    { s_Route_Celia_02_Monday,          SCHED_DAY_MONDAY,            SCHED_WEATHER_DRY, SCHED_NORMAL,            SCHED_FLAG_ANY,          ARRAY_COUNT(s_Route_Celia_02_Monday) },
    { s_Route_Celia_03_Monday,          SCHED_DAY_MONDAY,            SCHED_WEATHER_WET, SCHED_NORMAL,            SCHED_FLAG_ANY,          ARRAY_COUNT(s_Route_Celia_03_Monday) },
    { s_Route_Celia_04_Tuesday,         SCHED_DAY_TUESDAY,           SCHED_WEATHER_ANY, SCHED_NORMAL,            SCHED_FLAG_MINERAL_TOWN, ARRAY_COUNT(s_Route_Celia_04_Tuesday) },
    { s_Route_Celia_05_FestivalOrStorm, SCHED_DAY_FESTIVAL_OR_STORM, SCHED_WEATHER_ANY, SCHED_NORMAL,            SCHED_FLAG_ANY,          ARRAY_COUNT(s_Route_Celia_05_FestivalOrStorm) },
    { s_Route_Celia_06_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_ANY, SCHED_PLAYERS_WIFE,      SCHED_FLAG_ANY,          ARRAY_COUNT(s_Route_Celia_06_Any) },
    { s_Route_Celia_07_Monday,          SCHED_DAY_MONDAY,            SCHED_WEATHER_ANY, SCHED_PLAYERS_WIFE,      SCHED_FLAG_ANY,          ARRAY_COUNT(s_Route_Celia_07_Monday) },
    { s_Route_Celia_08_WifeIsIll,       SCHED_DAY_CELIA_ILL,         SCHED_WEATHER_ANY, SCHED_PLAYERS_WIFE,      SCHED_FLAG_ANY,          ARRAY_COUNT(s_Route_Celia_08_WifeIsIll) },
    { s_Route_Celia_09_Tuesday,         SCHED_DAY_TUESDAY,           SCHED_WEATHER_ANY, SCHED_PLAYERS_WIFE,      SCHED_FLAG_MINERAL_TOWN, ARRAY_COUNT(s_Route_Celia_09_Tuesday) },
    { s_Route_Celia_10_FestivalOrStorm, SCHED_DAY_FESTIVAL_OR_STORM, SCHED_WEATHER_ANY, SCHED_PLAYERS_WIFE,      SCHED_FLAG_ANY,          ARRAY_COUNT(s_Route_Celia_10_FestivalOrStorm) },
    { s_Route_Celia_11_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_DRY, SCHED_CELIA_WITH_MARLIN, SCHED_FLAG_ANY,          ARRAY_COUNT(s_Route_Celia_11_Any) },
    { s_Route_Celia_12_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_WET, SCHED_CELIA_WITH_MARLIN, SCHED_FLAG_ANY,          ARRAY_COUNT(s_Route_Celia_12_Any) },
    { s_Route_Celia_13_Monday,          SCHED_DAY_MONDAY,            SCHED_WEATHER_DRY, SCHED_CELIA_WITH_MARLIN, SCHED_FLAG_ANY,          ARRAY_COUNT(s_Route_Celia_13_Monday) },
    { s_Route_Celia_14_Monday,          SCHED_DAY_MONDAY,            SCHED_WEATHER_WET, SCHED_CELIA_WITH_MARLIN, SCHED_FLAG_ANY,          ARRAY_COUNT(s_Route_Celia_14_Monday) },
    { s_Route_Celia_15_Tuesday,         SCHED_DAY_TUESDAY,           SCHED_WEATHER_ANY, SCHED_CELIA_WITH_MARLIN, SCHED_FLAG_MINERAL_TOWN, ARRAY_COUNT(s_Route_Celia_15_Tuesday) },
    { s_Route_Celia_16_FestivalOrStorm, SCHED_DAY_FESTIVAL_OR_STORM, SCHED_WEATHER_ANY, SCHED_CELIA_WITH_MARLIN, SCHED_FLAG_ANY,          ARRAY_COUNT(s_Route_Celia_16_FestivalOrStorm) },
    { NULL },
};
