/*
 * Schedule of Marlin (ENTITY_MARLIN, 0x10); see include/game/human_npc.h.
 */

#include "game/human_npc.h"

/* ---- Routine 0: any day, dry ---- */

static const NpcMoveStep s_Steps_Marlin_00_0[] = {
    {  176,   136, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Marlin_00_0 = { s_Steps_Marlin_00_0, ARRAY_COUNT(s_Steps_Marlin_00_0) };

static const NpcMoveStep s_Steps_Marlin_00_1[] = {
    {  608,   216, DIR_KEEP,  0,  -1 },
    {  608,   280, DIR_KEEP,  0,  -1 },
    {  864,   280, DIR_KEEP,  0,  -1 },
    {  864,   448, DIR_KEEP,  0,  -1 },
    {  408,   448, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Marlin_00_1 = { s_Steps_Marlin_00_1, ARRAY_COUNT(s_Steps_Marlin_00_1) };

static const NpcMoveStep s_Steps_Marlin_00_2[] = {
    {  408,   448, DIR_UP,    0,   3 },
    {  520,   448, DIR_UP,    0,   3 },
};
static const NpcMoves s_Moves_Marlin_00_2 = { s_Steps_Marlin_00_2, ARRAY_COUNT(s_Steps_Marlin_00_2) };

static const NpcMoveStep s_Steps_Marlin_00_3[] = {
    {  408,   448, DIR_KEEP,  0,  -1 },
    {  864,   448, DIR_KEEP,  0,  -1 },
    {  864,   280, DIR_KEEP,  0,  -1 },
    {  608,   280, DIR_KEEP,  0,  -1 },
    {  608,   264, DIR_KEEP,  0,  -1 },
    {  496,   264, DIR_KEEP,  0,  -1 },
    {  496,   216, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Marlin_00_3 = { s_Steps_Marlin_00_3, ARRAY_COUNT(s_Steps_Marlin_00_3) };

static const NpcMoveStep s_Steps_Marlin_00_4[] = {
    {  200,    96, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Marlin_00_4 = { s_Steps_Marlin_00_4, ARRAY_COUNT(s_Steps_Marlin_00_4) };

static const NpcMoveStep s_Steps_Marlin_00_5[] = {
    {  496,   216, DIR_KEEP,  0,  -1 },
    {  496,   264, DIR_KEEP,  0,  -1 },
    {  608,   264, DIR_KEEP,  0,  -1 },
    {  608,   216, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Marlin_00_5 = { s_Steps_Marlin_00_5, ARRAY_COUNT(s_Steps_Marlin_00_5) };

static const NpcMoveStep s_Steps_Marlin_00_6[] = {
    {  176,   136, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Marlin_00_6 = { s_Steps_Marlin_00_6, ARRAY_COUNT(s_Steps_Marlin_00_6) };

static const RouteEntry s_Route_Marlin_00_Any[] = {
    {  6,  0, MAP_VESTA_HOUSE, &s_Moves_Marlin_00_0 },
    {  8,  5, MAP_VESTA_FARM,  &s_Moves_Marlin_00_1 },
    { -1, -1, MAP_VESTA_FARM,  &s_Moves_Marlin_00_2 },
    { 16,  0, MAP_VESTA_FARM,  &s_Moves_Marlin_00_3 },
    { -1, -1, MAP_VESTA_SHOP,  &s_Moves_Marlin_00_4 },
    { 21,  0, MAP_VESTA_FARM,  &s_Moves_Marlin_00_5 },
    { -1, -1, MAP_VESTA_HOUSE, &s_Moves_Marlin_00_6 },
};

/* ---- Routine 1: any day, rain or snow ---- */

static const NpcMoveStep s_Steps_Marlin_01_0[] = {
    {  176,   136, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Marlin_01_0 = { s_Steps_Marlin_01_0, ARRAY_COUNT(s_Steps_Marlin_01_0) };

static const NpcMoveStep s_Steps_Marlin_01_1[] = {
    {  608,   216, DIR_KEEP,  0,  -1 },
    {  608,   264, DIR_KEEP,  0,  -1 },
    {  496,   264, DIR_KEEP,  0,  -1 },
    {  496,   216, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Marlin_01_1 = { s_Steps_Marlin_01_1, ARRAY_COUNT(s_Steps_Marlin_01_1) };

static const NpcMoveStep s_Steps_Marlin_01_2[] = {
    {  200,    96, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Marlin_01_2 = { s_Steps_Marlin_01_2, ARRAY_COUNT(s_Steps_Marlin_01_2) };

static const NpcMoveStep s_Steps_Marlin_01_3[] = {
    {  496,   216, DIR_KEEP,  0,  -1 },
    {  496,   264, DIR_KEEP,  0,  -1 },
    {  608,   264, DIR_KEEP,  0,  -1 },
    {  608,   216, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Marlin_01_3 = { s_Steps_Marlin_01_3, ARRAY_COUNT(s_Steps_Marlin_01_3) };

static const NpcMoveStep s_Steps_Marlin_01_4[] = {
    {  176,   136, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Marlin_01_4 = { s_Steps_Marlin_01_4, ARRAY_COUNT(s_Steps_Marlin_01_4) };

static const RouteEntry s_Route_Marlin_01_Any[] = {
    {  6,  0, MAP_VESTA_HOUSE, &s_Moves_Marlin_01_0 },
    {  8,  5, MAP_VESTA_FARM,  &s_Moves_Marlin_01_1 },
    { -1, -1, MAP_VESTA_SHOP,  &s_Moves_Marlin_01_2 },
    { 19,  5, MAP_VESTA_FARM,  &s_Moves_Marlin_01_3 },
    { -1, -1, MAP_VESTA_HOUSE, &s_Moves_Marlin_01_4 },
};

/* ---- Routine 2: Monday ---- */

static const NpcMoveStep s_Steps_Marlin_02_0[] = {
    {  176,   136, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Marlin_02_0 = { s_Steps_Marlin_02_0, ARRAY_COUNT(s_Steps_Marlin_02_0) };

static const NpcMoveStep s_Steps_Marlin_02_1[] = {
    {  608,   216, DIR_KEEP,  0,  -1 },
    {  608,   264, DIR_KEEP,  0,  -1 },
    {  496,   264, DIR_KEEP,  0,  -1 },
    {  496,   216, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Marlin_02_1 = { s_Steps_Marlin_02_1, ARRAY_COUNT(s_Steps_Marlin_02_1) };

static const NpcMoveStep s_Steps_Marlin_02_2[] = {
    {  200,    96, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Marlin_02_2 = { s_Steps_Marlin_02_2, ARRAY_COUNT(s_Steps_Marlin_02_2) };

static const NpcMoveStep s_Steps_Marlin_02_3[] = {
    {  496,   216, DIR_KEEP,  0,  -1 },
    {  496,   264, DIR_KEEP,  0,  -1 },
    {  112,   264, DIR_KEEP,  0,  -1 },
    {  112,   296, DIR_KEEP,  0,  -1 },
    {  -16,   296, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Marlin_02_3 = { s_Steps_Marlin_02_3, ARRAY_COUNT(s_Steps_Marlin_02_3) };

static const NpcMoveStep s_Steps_Marlin_02_4[] = {
    { 1544,   296, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1120,   280, DIR_KEEP,  0,  -1 },
    { 1120,   496, DIR_KEEP,  0,  -1 },
    {  656,   496, DIR_KEEP,  0,  -1 },
    {  656,   440, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Marlin_02_4 = { s_Steps_Marlin_02_4, ARRAY_COUNT(s_Steps_Marlin_02_4) };

static const NpcMoveStep s_Steps_Marlin_02_5[] = {
    {   72,   128, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Marlin_02_5 = { s_Steps_Marlin_02_5, ARRAY_COUNT(s_Steps_Marlin_02_5) };

static const NpcMoveStep s_Steps_Marlin_02_6[] = {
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
static const NpcMoves s_Moves_Marlin_02_6 = { s_Steps_Marlin_02_6, ARRAY_COUNT(s_Steps_Marlin_02_6) };

static const NpcMoveStep s_Steps_Marlin_02_7[] = {
    {  -16,   296, DIR_KEEP,  0,  -1 },
    {  112,   296, DIR_KEEP,  0,  -1 },
    {  112,   264, DIR_KEEP,  0,  -1 },
    {  608,   264, DIR_KEEP,  0,  -1 },
    {  608,   216, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Marlin_02_7 = { s_Steps_Marlin_02_7, ARRAY_COUNT(s_Steps_Marlin_02_7) };

static const NpcMoveStep s_Steps_Marlin_02_8[] = {
    {  176,   136, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Marlin_02_8 = { s_Steps_Marlin_02_8, ARRAY_COUNT(s_Steps_Marlin_02_8) };

static const RouteEntry s_Route_Marlin_02_Monday[] = {
    {  6,  0, MAP_VESTA_HOUSE, &s_Moves_Marlin_02_0 },
    { 12,  0, MAP_VESTA_FARM,  &s_Moves_Marlin_02_1 },
    { -1, -1, MAP_VESTA_SHOP,  &s_Moves_Marlin_02_2 },
    { 17, 15, MAP_VESTA_FARM,  &s_Moves_Marlin_02_3 },
    { -1, -1, MAP_VILLAGE,     &s_Moves_Marlin_02_4 },
    { -1, -1, MAP_BLUE_BAR,    &s_Moves_Marlin_02_5 },
    { 22,  5, MAP_VILLAGE,     &s_Moves_Marlin_02_6 },
    { -1, -1, MAP_VESTA_FARM,  &s_Moves_Marlin_02_7 },
    { -1, -1, MAP_VESTA_HOUSE, &s_Moves_Marlin_02_8 },
};

/* ---- Routine 3: festival or storm ---- */

static const NpcMoveStep s_Steps_Marlin_03_0[] = {
    {  176,   136, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Marlin_03_0 = { s_Steps_Marlin_03_0, ARRAY_COUNT(s_Steps_Marlin_03_0) };

static const RouteEntry s_Route_Marlin_03_FestivalOrStorm[] = {
    { -1, -1, MAP_VESTA_HOUSE, &s_Moves_Marlin_03_0 },
};

/* ---- Routine 4: any day, dry, married to Celia ---- */

static const NpcMoveStep s_Steps_Marlin_04_0[] = {
    {  176,   136, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Marlin_04_0 = { s_Steps_Marlin_04_0, ARRAY_COUNT(s_Steps_Marlin_04_0) };

static const NpcMoveStep s_Steps_Marlin_04_1[] = {
    {  608,   216, DIR_KEEP,  0,  -1 },
    {  608,   280, DIR_KEEP,  0,  -1 },
    {  864,   280, DIR_KEEP,  0,  -1 },
    {  864,   448, DIR_KEEP,  0,  -1 },
    {  408,   448, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Marlin_04_1 = { s_Steps_Marlin_04_1, ARRAY_COUNT(s_Steps_Marlin_04_1) };

static const NpcMoveStep s_Steps_Marlin_04_2[] = {
    {  408,   448, DIR_UP,    0,   3 },
    {  520,   448, DIR_UP,    0,   3 },
};
static const NpcMoves s_Moves_Marlin_04_2 = { s_Steps_Marlin_04_2, ARRAY_COUNT(s_Steps_Marlin_04_2) };

static const NpcMoveStep s_Steps_Marlin_04_3[] = {
    {  408,   448, DIR_KEEP,  0,  -1 },
    {  864,   448, DIR_KEEP,  0,  -1 },
    {  864,   280, DIR_KEEP,  0,  -1 },
    {  608,   280, DIR_KEEP,  0,  -1 },
    {  608,   264, DIR_KEEP,  0,  -1 },
    {  496,   264, DIR_KEEP,  0,  -1 },
    {  496,   216, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Marlin_04_3 = { s_Steps_Marlin_04_3, ARRAY_COUNT(s_Steps_Marlin_04_3) };

static const NpcMoveStep s_Steps_Marlin_04_4[] = {
    {  200,    96, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Marlin_04_4 = { s_Steps_Marlin_04_4, ARRAY_COUNT(s_Steps_Marlin_04_4) };

static const NpcMoveStep s_Steps_Marlin_04_5[] = {
    {  496,   216, DIR_KEEP,  0,  -1 },
    {  496,   264, DIR_KEEP,  0,  -1 },
    {  608,   264, DIR_KEEP,  0,  -1 },
    {  608,   216, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Marlin_04_5 = { s_Steps_Marlin_04_5, ARRAY_COUNT(s_Steps_Marlin_04_5) };

static const NpcMoveStep s_Steps_Marlin_04_6[] = {
    {  176,   136, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Marlin_04_6 = { s_Steps_Marlin_04_6, ARRAY_COUNT(s_Steps_Marlin_04_6) };

static const RouteEntry s_Route_Marlin_04_Any[] = {
    {  6,  0, MAP_VESTA_HOUSE, &s_Moves_Marlin_04_0 },
    {  8,  5, MAP_VESTA_FARM,  &s_Moves_Marlin_04_1 },
    { -1, -1, MAP_VESTA_FARM,  &s_Moves_Marlin_04_2 },
    { 16,  0, MAP_VESTA_FARM,  &s_Moves_Marlin_04_3 },
    { -1, -1, MAP_VESTA_SHOP,  &s_Moves_Marlin_04_4 },
    { 21,  0, MAP_VESTA_FARM,  &s_Moves_Marlin_04_5 },
    { -1, -1, MAP_VESTA_HOUSE, &s_Moves_Marlin_04_6 },
};

/* ---- Routine 5: any day, rain or snow, married to Celia ---- */

static const NpcMoveStep s_Steps_Marlin_05_0[] = {
    {  176,   136, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Marlin_05_0 = { s_Steps_Marlin_05_0, ARRAY_COUNT(s_Steps_Marlin_05_0) };

static const NpcMoveStep s_Steps_Marlin_05_1[] = {
    {  608,   216, DIR_KEEP,  0,  -1 },
    {  608,   264, DIR_KEEP,  0,  -1 },
    {  496,   264, DIR_KEEP,  0,  -1 },
    {  496,   216, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Marlin_05_1 = { s_Steps_Marlin_05_1, ARRAY_COUNT(s_Steps_Marlin_05_1) };

static const NpcMoveStep s_Steps_Marlin_05_2[] = {
    {  200,    96, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Marlin_05_2 = { s_Steps_Marlin_05_2, ARRAY_COUNT(s_Steps_Marlin_05_2) };

static const NpcMoveStep s_Steps_Marlin_05_3[] = {
    {  496,   216, DIR_KEEP,  0,  -1 },
    {  496,   264, DIR_KEEP,  0,  -1 },
    {  608,   264, DIR_KEEP,  0,  -1 },
    {  608,   216, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Marlin_05_3 = { s_Steps_Marlin_05_3, ARRAY_COUNT(s_Steps_Marlin_05_3) };

static const NpcMoveStep s_Steps_Marlin_05_4[] = {
    {  176,   136, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Marlin_05_4 = { s_Steps_Marlin_05_4, ARRAY_COUNT(s_Steps_Marlin_05_4) };

static const RouteEntry s_Route_Marlin_05_Any[] = {
    {  6,  0, MAP_VESTA_HOUSE, &s_Moves_Marlin_05_0 },
    {  8,  5, MAP_VESTA_FARM,  &s_Moves_Marlin_05_1 },
    { -1, -1, MAP_VESTA_SHOP,  &s_Moves_Marlin_05_2 },
    { 19,  5, MAP_VESTA_FARM,  &s_Moves_Marlin_05_3 },
    { -1, -1, MAP_VESTA_HOUSE, &s_Moves_Marlin_05_4 },
};

/* ---- Routine 6: Monday, married to Celia ---- */

static const NpcMoveStep s_Steps_Marlin_06_0[] = {
    {  176,   136, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Marlin_06_0 = { s_Steps_Marlin_06_0, ARRAY_COUNT(s_Steps_Marlin_06_0) };

static const NpcMoveStep s_Steps_Marlin_06_1[] = {
    {  608,   216, DIR_KEEP,  0,  -1 },
    {  608,   264, DIR_KEEP,  0,  -1 },
    {  496,   264, DIR_KEEP,  0,  -1 },
    {  496,   216, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Marlin_06_1 = { s_Steps_Marlin_06_1, ARRAY_COUNT(s_Steps_Marlin_06_1) };

static const NpcMoveStep s_Steps_Marlin_06_2[] = {
    {  200,    96, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Marlin_06_2 = { s_Steps_Marlin_06_2, ARRAY_COUNT(s_Steps_Marlin_06_2) };

static const NpcMoveStep s_Steps_Marlin_06_3[] = {
    {  496,   216, DIR_KEEP,  0,  -1 },
    {  496,   264, DIR_KEEP,  0,  -1 },
    {  112,   264, DIR_KEEP,  0,  -1 },
    {  112,   296, DIR_KEEP,  0,  -1 },
    {  -16,   296, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Marlin_06_3 = { s_Steps_Marlin_06_3, ARRAY_COUNT(s_Steps_Marlin_06_3) };

static const NpcMoveStep s_Steps_Marlin_06_4[] = {
    { 1544,   296, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1120,   280, DIR_KEEP,  0,  -1 },
    { 1120,   496, DIR_KEEP,  0,  -1 },
    {  656,   496, DIR_KEEP,  0,  -1 },
    {  656,   440, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Marlin_06_4 = { s_Steps_Marlin_06_4, ARRAY_COUNT(s_Steps_Marlin_06_4) };

static const NpcMoveStep s_Steps_Marlin_06_5[] = {
    {   72,   128, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Marlin_06_5 = { s_Steps_Marlin_06_5, ARRAY_COUNT(s_Steps_Marlin_06_5) };

static const NpcMoveStep s_Steps_Marlin_06_6[] = {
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
static const NpcMoves s_Moves_Marlin_06_6 = { s_Steps_Marlin_06_6, ARRAY_COUNT(s_Steps_Marlin_06_6) };

static const NpcMoveStep s_Steps_Marlin_06_7[] = {
    {  -16,   296, DIR_KEEP,  0,  -1 },
    {  112,   296, DIR_KEEP,  0,  -1 },
    {  112,   264, DIR_KEEP,  0,  -1 },
    {  608,   264, DIR_KEEP,  0,  -1 },
    {  608,   216, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Marlin_06_7 = { s_Steps_Marlin_06_7, ARRAY_COUNT(s_Steps_Marlin_06_7) };

static const NpcMoveStep s_Steps_Marlin_06_8[] = {
    {  176,   136, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Marlin_06_8 = { s_Steps_Marlin_06_8, ARRAY_COUNT(s_Steps_Marlin_06_8) };

static const RouteEntry s_Route_Marlin_06_Monday[] = {
    {  6,  0, MAP_VESTA_HOUSE, &s_Moves_Marlin_06_0 },
    { 12,  0, MAP_VESTA_FARM,  &s_Moves_Marlin_06_1 },
    { -1, -1, MAP_VESTA_SHOP,  &s_Moves_Marlin_06_2 },
    { 17, 15, MAP_VESTA_FARM,  &s_Moves_Marlin_06_3 },
    { -1, -1, MAP_VILLAGE,     &s_Moves_Marlin_06_4 },
    { -1, -1, MAP_BLUE_BAR,    &s_Moves_Marlin_06_5 },
    { 22,  5, MAP_VILLAGE,     &s_Moves_Marlin_06_6 },
    { -1, -1, MAP_VESTA_FARM,  &s_Moves_Marlin_06_7 },
    { -1, -1, MAP_VESTA_HOUSE, &s_Moves_Marlin_06_8 },
};

/* ---- Routine 7: festival or storm, married to Celia ---- */

static const NpcMoveStep s_Steps_Marlin_07_0[] = {
    {  176,   136, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Marlin_07_0 = { s_Steps_Marlin_07_0, ARRAY_COUNT(s_Steps_Marlin_07_0) };

static const RouteEntry s_Route_Marlin_07_FestivalOrStorm[] = {
    { -1, -1, MAP_VESTA_HOUSE, &s_Moves_Marlin_07_0 },
};

extern const ScheduleVariant s_Schedule_Marlin[] = {
    { s_Route_Marlin_00_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_DRY, SCHED_NORMAL,            SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Marlin_00_Any) },
    { s_Route_Marlin_01_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_WET, SCHED_NORMAL,            SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Marlin_01_Any) },
    { s_Route_Marlin_02_Monday,          SCHED_DAY_MONDAY,            SCHED_WEATHER_ANY, SCHED_NORMAL,            SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Marlin_02_Monday) },
    { s_Route_Marlin_03_FestivalOrStorm, SCHED_DAY_FESTIVAL_OR_STORM, SCHED_WEATHER_ANY, SCHED_NORMAL,            SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Marlin_03_FestivalOrStorm) },
    { s_Route_Marlin_04_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_DRY, SCHED_MARLIN_WITH_CELIA, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Marlin_04_Any) },
    { s_Route_Marlin_05_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_WET, SCHED_MARLIN_WITH_CELIA, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Marlin_05_Any) },
    { s_Route_Marlin_06_Monday,          SCHED_DAY_MONDAY,            SCHED_WEATHER_ANY, SCHED_MARLIN_WITH_CELIA, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Marlin_06_Monday) },
    { s_Route_Marlin_07_FestivalOrStorm, SCHED_DAY_FESTIVAL_OR_STORM, SCHED_WEATHER_ANY, SCHED_MARLIN_WITH_CELIA, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Marlin_07_FestivalOrStorm) },
    { NULL },
};
