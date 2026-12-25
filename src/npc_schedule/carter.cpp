/*
 * Schedule of Carter (ENTITY_CARTER, 0x0D); see include/game/human_npc.h.
 */

#include "game/human_npc.h"

/* ---- Routine 0: any day ---- */

static const NpcMoveStep s_Steps_Carter_00_0[] = {
    {  152,   128, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Carter_00_0 = { s_Steps_Carter_00_0, ARRAY_COUNT(s_Steps_Carter_00_0) };

static const NpcMoveStep s_Steps_Carter_00_1[] = {
    {  424,   200, DIR_KEEP,  0,  -1 },
    {  424,   216, DIR_KEEP,  0,  -1 },
    {  360,   216, DIR_KEEP,  0,  -1 },
    {  360,   184, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Carter_00_1 = { s_Steps_Carter_00_1, ARRAY_COUNT(s_Steps_Carter_00_1) };

static const NpcMoveStep s_Steps_Carter_00_2[] = {
    {  360,   184, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Carter_00_2 = { s_Steps_Carter_00_2, ARRAY_COUNT(s_Steps_Carter_00_2) };

static const NpcMoveStep s_Steps_Carter_00_3[] = {
    {  360,   184, DIR_KEEP,  0,  -1 },
    {  360,   216, DIR_KEEP,  0,  -1 },
    {  640,   216, DIR_KEEP,  0,  -1 },
    {  640,   128, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Carter_00_3 = { s_Steps_Carter_00_3, ARRAY_COUNT(s_Steps_Carter_00_3) };

static const NpcMoveStep s_Steps_Carter_00_4[] = {
    {  152,   144, DIR_LEFT,  0,   5 },
    {  224,   144, DIR_RIGHT, 0,   5 },
};
static const NpcMoves s_Moves_Carter_00_4 = { s_Steps_Carter_00_4, ARRAY_COUNT(s_Steps_Carter_00_4) };

static const NpcMoveStep s_Steps_Carter_00_5[] = {
    {  640,   128, DIR_KEEP,  0,  -1 },
    {  640,   216, DIR_KEEP,  0,  -1 },
    {  424,   216, DIR_KEEP,  0,  -1 },
    {  424,   200, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Carter_00_5 = { s_Steps_Carter_00_5, ARRAY_COUNT(s_Steps_Carter_00_5) };

static const NpcMoveStep s_Steps_Carter_00_6[] = {
    {  152,   128, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Carter_00_6 = { s_Steps_Carter_00_6, ARRAY_COUNT(s_Steps_Carter_00_6) };

static const RouteEntry s_Route_Carter_00_Any[] = {
    {  6,  0, MAP_CARTER_TENT,     &s_Moves_Carter_00_0 },
    {  7,  0, MAP_MOUNTAIN_PATH,   &s_Moves_Carter_00_1 },
    { -1, -1, MAP_MOUNTAIN_PATH,   &s_Moves_Carter_00_2 },
    {  8,  0, MAP_MOUNTAIN_PATH,   &s_Moves_Carter_00_3 },
    { -1, -1, MAP_EXCAVATION_SITE, &s_Moves_Carter_00_4 },
    { 18,  0, MAP_MOUNTAIN_PATH,   &s_Moves_Carter_00_5 },
    { -1, -1, MAP_CARTER_TENT,     &s_Moves_Carter_00_6 },
};

/* ---- Routine 1: Sunday ---- */

static const NpcMoveStep s_Steps_Carter_01_0[] = {
    {  152,   128, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Carter_01_0 = { s_Steps_Carter_01_0, ARRAY_COUNT(s_Steps_Carter_01_0) };

static const NpcMoveStep s_Steps_Carter_01_1[] = {
    {  424,   200, DIR_KEEP,  0,  -1 },
    {  424,   216, DIR_KEEP,  0,  -1 },
    {  360,   216, DIR_KEEP,  0,  -1 },
    {  360,   184, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Carter_01_1 = { s_Steps_Carter_01_1, ARRAY_COUNT(s_Steps_Carter_01_1) };

static const NpcMoveStep s_Steps_Carter_01_2[] = {
    {  360,   184, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Carter_01_2 = { s_Steps_Carter_01_2, ARRAY_COUNT(s_Steps_Carter_01_2) };

static const NpcMoveStep s_Steps_Carter_01_3[] = {
    {  360,   184, DIR_KEEP,  0,  -1 },
    {  360,   216, DIR_KEEP,  0,  -1 },
    {  640,   216, DIR_KEEP,  0,  -1 },
    {  640,   128, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Carter_01_3 = { s_Steps_Carter_01_3, ARRAY_COUNT(s_Steps_Carter_01_3) };

static const NpcMoveStep s_Steps_Carter_01_4[] = {
    {  152,   144, DIR_LEFT,  0,   5 },
    {  224,   144, DIR_RIGHT, 0,   5 },
};
static const NpcMoves s_Moves_Carter_01_4 = { s_Steps_Carter_01_4, ARRAY_COUNT(s_Steps_Carter_01_4) };

static const NpcMoveStep s_Steps_Carter_01_5[] = {
    {  640,   128, DIR_KEEP,  0,  -1 },
    {  640,   216, DIR_KEEP,  0,  -1 },
    {  424,   216, DIR_KEEP,  0,  -1 },
    {  424,   232, DIR_KEEP,  0,  -1 },
    {  400,   232, DIR_KEEP,  0,  -1 },
    {  400,   376, DIR_KEEP,  0,  -1 },
    {  392,   376, DIR_KEEP,  0,  -1 },
    {  392,   400, DIR_KEEP,  0,  -1 },
    {  392,   512, DIR_KEEP,  0,  -1 },
    {  352,   512, DIR_KEEP,  0,  -1 },
    {  352,   544, DIR_KEEP,  0,  -1 },
    {  312,   544, DIR_KEEP,  0,  -1 },
    {  312,   656, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Carter_01_5 = { s_Steps_Carter_01_5, ARRAY_COUNT(s_Steps_Carter_01_5) };

static const NpcMoveStep s_Steps_Carter_01_6[] = {
    {  824,     0, DIR_KEEP,  0,  -1 },
    {  824,   152, DIR_KEEP,  0,  -1 },
    {  832,   152, DIR_KEEP,  0,  -1 },
    {  832,   280, DIR_KEEP,  0,  -1 },
    {  608,   280, DIR_KEEP,  0,  -1 },
    {  608,   264, DIR_KEEP,  0,  -1 },
    {  112,   264, DIR_KEEP,  0,  -1 },
    {  112,   296, DIR_KEEP,  0,  -1 },
    {  -16,   296, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Carter_01_6 = { s_Steps_Carter_01_6, ARRAY_COUNT(s_Steps_Carter_01_6) };

static const NpcMoveStep s_Steps_Carter_01_7[] = {
    { 1544,   296, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1120,   280, DIR_KEEP,  0,  -1 },
    { 1120,   496, DIR_KEEP,  0,  -1 },
    {  656,   496, DIR_KEEP,  0,  -1 },
    {  656,   440, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Carter_01_7 = { s_Steps_Carter_01_7, ARRAY_COUNT(s_Steps_Carter_01_7) };

static const NpcMoveStep s_Steps_Carter_01_8[] = {
    {   72,   128, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Carter_01_8 = { s_Steps_Carter_01_8, ARRAY_COUNT(s_Steps_Carter_01_8) };

static const NpcMoveStep s_Steps_Carter_01_9[] = {
    {  656,   440, DIR_KEEP,  0,  -1 },
    {  656,   496, DIR_KEEP,  0,  -1 },
    { 1120,   496, DIR_KEEP,  0,  -1 },
    { 1120,   280, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1544,   296, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Carter_01_9 = { s_Steps_Carter_01_9, ARRAY_COUNT(s_Steps_Carter_01_9) };

static const NpcMoveStep s_Steps_Carter_01_10[] = {
    {  -16,   296, DIR_KEEP,  0,  -1 },
    {  112,   296, DIR_KEEP,  0,  -1 },
    {  112,   264, DIR_KEEP,  0,  -1 },
    {  608,   264, DIR_KEEP,  0,  -1 },
    {  608,   280, DIR_KEEP,  0,  -1 },
    {  832,   280, DIR_KEEP,  0,  -1 },
    {  832,   152, DIR_KEEP,  0,  -1 },
    {  824,   152, DIR_KEEP,  0,  -1 },
    {  824,     0, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Carter_01_10 = { s_Steps_Carter_01_10, ARRAY_COUNT(s_Steps_Carter_01_10) };

static const NpcMoveStep s_Steps_Carter_01_11[] = {
    {  312,   656, DIR_KEEP,  0,  -1 },
    {  312,   544, DIR_KEEP,  0,  -1 },
    {  352,   544, DIR_KEEP,  0,  -1 },
    {  352,   512, DIR_KEEP,  0,  -1 },
    {  392,   512, DIR_KEEP,  0,  -1 },
    {  392,   400, DIR_KEEP,  0,  -1 },
    {  392,   376, DIR_KEEP,  0,  -1 },
    {  400,   376, DIR_KEEP,  0,  -1 },
    {  400,   232, DIR_KEEP,  0,  -1 },
    {  424,   232, DIR_KEEP,  0,  -1 },
    {  424,   200, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Carter_01_11 = { s_Steps_Carter_01_11, ARRAY_COUNT(s_Steps_Carter_01_11) };

static const NpcMoveStep s_Steps_Carter_01_12[] = {
    {  152,   128, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Carter_01_12 = { s_Steps_Carter_01_12, ARRAY_COUNT(s_Steps_Carter_01_12) };

static const RouteEntry s_Route_Carter_01_Sunday[] = {
    {  6,  0, MAP_CARTER_TENT,     &s_Moves_Carter_01_0 },
    {  7,  0, MAP_MOUNTAIN_PATH,   &s_Moves_Carter_01_1 },
    { -1, -1, MAP_MOUNTAIN_PATH,   &s_Moves_Carter_01_2 },
    {  8,  0, MAP_MOUNTAIN_PATH,   &s_Moves_Carter_01_3 },
    { -1, -1, MAP_EXCAVATION_SITE, &s_Moves_Carter_01_4 },
    { 17,  0, MAP_MOUNTAIN_PATH,   &s_Moves_Carter_01_5 },
    { -1, -1, MAP_VESTA_FARM,      &s_Moves_Carter_01_6 },
    { -1, -1, MAP_VILLAGE,         &s_Moves_Carter_01_7 },
    { -1, -1, MAP_BLUE_BAR,        &s_Moves_Carter_01_8 },
    { 22,  5, MAP_VILLAGE,         &s_Moves_Carter_01_9 },
    { -1, -1, MAP_VESTA_FARM,      &s_Moves_Carter_01_10 },
    { -1, -1, MAP_MOUNTAIN_PATH,   &s_Moves_Carter_01_11 },
    { -1, -1, MAP_CARTER_TENT,     &s_Moves_Carter_01_12 },
};

/* ---- Routine 2: festival or storm ---- */

static const NpcMoveStep s_Steps_Carter_02_0[] = {
    {  152,   128, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Carter_02_0 = { s_Steps_Carter_02_0, ARRAY_COUNT(s_Steps_Carter_02_0) };

static const RouteEntry s_Route_Carter_02_FestivalOrStorm[] = {
    { -1, -1, MAP_CARTER_TENT, &s_Moves_Carter_02_0 },
};

/* ---- Routine 3: any day, married to Flora ---- */

static const NpcMoveStep s_Steps_Carter_03_0[] = {
    {  152,   128, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Carter_03_0 = { s_Steps_Carter_03_0, ARRAY_COUNT(s_Steps_Carter_03_0) };

static const NpcMoveStep s_Steps_Carter_03_1[] = {
    {  424,   200, DIR_KEEP,  0,  -1 },
    {  424,   216, DIR_KEEP,  0,  -1 },
    {  360,   216, DIR_KEEP,  0,  -1 },
    {  360,   184, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Carter_03_1 = { s_Steps_Carter_03_1, ARRAY_COUNT(s_Steps_Carter_03_1) };

static const NpcMoveStep s_Steps_Carter_03_2[] = {
    {  360,   184, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Carter_03_2 = { s_Steps_Carter_03_2, ARRAY_COUNT(s_Steps_Carter_03_2) };

static const NpcMoveStep s_Steps_Carter_03_3[] = {
    {  360,   184, DIR_KEEP,  0,  -1 },
    {  360,   216, DIR_KEEP,  0,  -1 },
    {  640,   216, DIR_KEEP,  0,  -1 },
    {  640,   128, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Carter_03_3 = { s_Steps_Carter_03_3, ARRAY_COUNT(s_Steps_Carter_03_3) };

static const NpcMoveStep s_Steps_Carter_03_4[] = {
    {  152,   144, DIR_LEFT,  0,   5 },
    {  224,   144, DIR_RIGHT, 0,   5 },
};
static const NpcMoves s_Moves_Carter_03_4 = { s_Steps_Carter_03_4, ARRAY_COUNT(s_Steps_Carter_03_4) };

static const NpcMoveStep s_Steps_Carter_03_5[] = {
    {  640,   128, DIR_KEEP,  0,  -1 },
    {  640,   216, DIR_KEEP,  0,  -1 },
    {  424,   216, DIR_KEEP,  0,  -1 },
    {  424,   200, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Carter_03_5 = { s_Steps_Carter_03_5, ARRAY_COUNT(s_Steps_Carter_03_5) };

static const NpcMoveStep s_Steps_Carter_03_6[] = {
    {  152,   128, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Carter_03_6 = { s_Steps_Carter_03_6, ARRAY_COUNT(s_Steps_Carter_03_6) };

static const RouteEntry s_Route_Carter_03_Any[] = {
    {  6,  0, MAP_CARTER_TENT,     &s_Moves_Carter_03_0 },
    {  7,  0, MAP_MOUNTAIN_PATH,   &s_Moves_Carter_03_1 },
    { -1, -1, MAP_MOUNTAIN_PATH,   &s_Moves_Carter_03_2 },
    {  8,  0, MAP_MOUNTAIN_PATH,   &s_Moves_Carter_03_3 },
    { -1, -1, MAP_EXCAVATION_SITE, &s_Moves_Carter_03_4 },
    { 18,  0, MAP_MOUNTAIN_PATH,   &s_Moves_Carter_03_5 },
    { -1, -1, MAP_CARTER_TENT,     &s_Moves_Carter_03_6 },
};

/* ---- Routine 4: Sunday, married to Flora ---- */

static const NpcMoveStep s_Steps_Carter_04_0[] = {
    {  152,   128, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Carter_04_0 = { s_Steps_Carter_04_0, ARRAY_COUNT(s_Steps_Carter_04_0) };

static const NpcMoveStep s_Steps_Carter_04_1[] = {
    {  424,   200, DIR_KEEP,  0,  -1 },
    {  424,   216, DIR_KEEP,  0,  -1 },
    {  360,   216, DIR_KEEP,  0,  -1 },
    {  360,   184, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Carter_04_1 = { s_Steps_Carter_04_1, ARRAY_COUNT(s_Steps_Carter_04_1) };

static const NpcMoveStep s_Steps_Carter_04_2[] = {
    {  360,   184, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Carter_04_2 = { s_Steps_Carter_04_2, ARRAY_COUNT(s_Steps_Carter_04_2) };

static const NpcMoveStep s_Steps_Carter_04_3[] = {
    {  360,   184, DIR_KEEP,  0,  -1 },
    {  360,   216, DIR_KEEP,  0,  -1 },
    {  640,   216, DIR_KEEP,  0,  -1 },
    {  640,   128, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Carter_04_3 = { s_Steps_Carter_04_3, ARRAY_COUNT(s_Steps_Carter_04_3) };

static const NpcMoveStep s_Steps_Carter_04_4[] = {
    {  152,   144, DIR_LEFT,  0,   5 },
    {  224,   144, DIR_RIGHT, 0,   5 },
};
static const NpcMoves s_Moves_Carter_04_4 = { s_Steps_Carter_04_4, ARRAY_COUNT(s_Steps_Carter_04_4) };

static const NpcMoveStep s_Steps_Carter_04_5[] = {
    {  640,   128, DIR_KEEP,  0,  -1 },
    {  640,   216, DIR_KEEP,  0,  -1 },
    {  424,   216, DIR_KEEP,  0,  -1 },
    {  424,   232, DIR_KEEP,  0,  -1 },
    {  400,   232, DIR_KEEP,  0,  -1 },
    {  400,   376, DIR_KEEP,  0,  -1 },
    {  392,   376, DIR_KEEP,  0,  -1 },
    {  392,   400, DIR_KEEP,  0,  -1 },
    {  392,   512, DIR_KEEP,  0,  -1 },
    {  352,   512, DIR_KEEP,  0,  -1 },
    {  352,   544, DIR_KEEP,  0,  -1 },
    {  312,   544, DIR_KEEP,  0,  -1 },
    {  312,   656, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Carter_04_5 = { s_Steps_Carter_04_5, ARRAY_COUNT(s_Steps_Carter_04_5) };

static const NpcMoveStep s_Steps_Carter_04_6[] = {
    {  824,     0, DIR_KEEP,  0,  -1 },
    {  824,   152, DIR_KEEP,  0,  -1 },
    {  832,   152, DIR_KEEP,  0,  -1 },
    {  832,   280, DIR_KEEP,  0,  -1 },
    {  608,   280, DIR_KEEP,  0,  -1 },
    {  608,   264, DIR_KEEP,  0,  -1 },
    {  112,   264, DIR_KEEP,  0,  -1 },
    {  112,   296, DIR_KEEP,  0,  -1 },
    {  -16,   296, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Carter_04_6 = { s_Steps_Carter_04_6, ARRAY_COUNT(s_Steps_Carter_04_6) };

static const NpcMoveStep s_Steps_Carter_04_7[] = {
    { 1544,   296, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1120,   280, DIR_KEEP,  0,  -1 },
    { 1120,   496, DIR_KEEP,  0,  -1 },
    {  656,   496, DIR_KEEP,  0,  -1 },
    {  656,   440, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Carter_04_7 = { s_Steps_Carter_04_7, ARRAY_COUNT(s_Steps_Carter_04_7) };

static const NpcMoveStep s_Steps_Carter_04_8[] = {
    {   72,   128, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Carter_04_8 = { s_Steps_Carter_04_8, ARRAY_COUNT(s_Steps_Carter_04_8) };

static const NpcMoveStep s_Steps_Carter_04_9[] = {
    {  656,   440, DIR_KEEP,  0,  -1 },
    {  656,   496, DIR_KEEP,  0,  -1 },
    { 1120,   496, DIR_KEEP,  0,  -1 },
    { 1120,   280, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1544,   296, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Carter_04_9 = { s_Steps_Carter_04_9, ARRAY_COUNT(s_Steps_Carter_04_9) };

static const NpcMoveStep s_Steps_Carter_04_10[] = {
    {  -16,   296, DIR_KEEP,  0,  -1 },
    {  112,   296, DIR_KEEP,  0,  -1 },
    {  112,   264, DIR_KEEP,  0,  -1 },
    {  608,   264, DIR_KEEP,  0,  -1 },
    {  608,   280, DIR_KEEP,  0,  -1 },
    {  832,   280, DIR_KEEP,  0,  -1 },
    {  832,   152, DIR_KEEP,  0,  -1 },
    {  824,   152, DIR_KEEP,  0,  -1 },
    {  824,     0, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Carter_04_10 = { s_Steps_Carter_04_10, ARRAY_COUNT(s_Steps_Carter_04_10) };

static const NpcMoveStep s_Steps_Carter_04_11[] = {
    {  312,   656, DIR_KEEP,  0,  -1 },
    {  312,   544, DIR_KEEP,  0,  -1 },
    {  352,   544, DIR_KEEP,  0,  -1 },
    {  352,   512, DIR_KEEP,  0,  -1 },
    {  392,   512, DIR_KEEP,  0,  -1 },
    {  392,   400, DIR_KEEP,  0,  -1 },
    {  392,   376, DIR_KEEP,  0,  -1 },
    {  400,   376, DIR_KEEP,  0,  -1 },
    {  400,   232, DIR_KEEP,  0,  -1 },
    {  424,   232, DIR_KEEP,  0,  -1 },
    {  424,   200, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Carter_04_11 = { s_Steps_Carter_04_11, ARRAY_COUNT(s_Steps_Carter_04_11) };

static const NpcMoveStep s_Steps_Carter_04_12[] = {
    {  152,   128, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Carter_04_12 = { s_Steps_Carter_04_12, ARRAY_COUNT(s_Steps_Carter_04_12) };

static const RouteEntry s_Route_Carter_04_Sunday[] = {
    {  6,  0, MAP_CARTER_TENT,     &s_Moves_Carter_04_0 },
    {  7,  0, MAP_MOUNTAIN_PATH,   &s_Moves_Carter_04_1 },
    { -1, -1, MAP_MOUNTAIN_PATH,   &s_Moves_Carter_04_2 },
    {  8,  0, MAP_MOUNTAIN_PATH,   &s_Moves_Carter_04_3 },
    { -1, -1, MAP_EXCAVATION_SITE, &s_Moves_Carter_04_4 },
    { 17,  0, MAP_MOUNTAIN_PATH,   &s_Moves_Carter_04_5 },
    { -1, -1, MAP_VESTA_FARM,      &s_Moves_Carter_04_6 },
    { -1, -1, MAP_VILLAGE,         &s_Moves_Carter_04_7 },
    { -1, -1, MAP_BLUE_BAR,        &s_Moves_Carter_04_8 },
    { 22,  5, MAP_VILLAGE,         &s_Moves_Carter_04_9 },
    { -1, -1, MAP_VESTA_FARM,      &s_Moves_Carter_04_10 },
    { -1, -1, MAP_MOUNTAIN_PATH,   &s_Moves_Carter_04_11 },
    { -1, -1, MAP_CARTER_TENT,     &s_Moves_Carter_04_12 },
};

/* ---- Routine 5: festival or storm, married to Flora ---- */

static const NpcMoveStep s_Steps_Carter_05_0[] = {
    {  152,   128, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Carter_05_0 = { s_Steps_Carter_05_0, ARRAY_COUNT(s_Steps_Carter_05_0) };

static const RouteEntry s_Route_Carter_05_FestivalOrStorm[] = {
    { -1, -1, MAP_CARTER_TENT, &s_Moves_Carter_05_0 },
};

extern const ScheduleVariant s_Schedule_Carter[] = {
    { s_Route_Carter_00_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_ANY, SCHED_NORMAL,            SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Carter_00_Any) },
    { s_Route_Carter_01_Sunday,          SCHED_DAY_SUNDAY,            SCHED_WEATHER_ANY, SCHED_NORMAL,            SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Carter_01_Sunday) },
    { s_Route_Carter_02_FestivalOrStorm, SCHED_DAY_FESTIVAL_OR_STORM, SCHED_WEATHER_ANY, SCHED_NORMAL,            SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Carter_02_FestivalOrStorm) },
    { s_Route_Carter_03_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_ANY, SCHED_CARTER_WITH_FLORA, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Carter_03_Any) },
    { s_Route_Carter_04_Sunday,          SCHED_DAY_SUNDAY,            SCHED_WEATHER_ANY, SCHED_CARTER_WITH_FLORA, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Carter_04_Sunday) },
    { s_Route_Carter_05_FestivalOrStorm, SCHED_DAY_FESTIVAL_OR_STORM, SCHED_WEATHER_ANY, SCHED_CARTER_WITH_FLORA, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Carter_05_FestivalOrStorm) },
    { NULL },
};
