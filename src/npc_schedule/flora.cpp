/*
 * Schedule of Flora (ENTITY_FLORA, 0x0E); see include/game/human_npc.h.
 */

#include "game/human_npc.h"

/* ---- Routine 0: any day, dry ---- */

static const NpcMoveStep s_Steps_Flora_00_0[] = {
    {  104,   160, DIR_DOWN,  0,  10 },
    {  104,   104, DIR_UP,    0,  10 },
};
static const NpcMoves s_Moves_Flora_00_0 = { s_Steps_Flora_00_0, ARRAY_COUNT(s_Steps_Flora_00_0) };

static const NpcMoveStep s_Steps_Flora_00_1[] = {
    {  424,   200, DIR_KEEP,  0,  -1 },
    {  424,   216, DIR_KEEP,  0,  -1 },
    {  640,   216, DIR_KEEP,  0,  -1 },
    {  640,   120, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Flora_00_1 = { s_Steps_Flora_00_1, ARRAY_COUNT(s_Steps_Flora_00_1) };

static const NpcMoveStep s_Steps_Flora_00_2[] = {
    {   64,   176, DIR_DOWN,  0,   5 },
    {   64,    96, DIR_UP,    0,   5 },
};
static const NpcMoves s_Moves_Flora_00_2 = { s_Steps_Flora_00_2, ARRAY_COUNT(s_Steps_Flora_00_2) };

static const NpcMoveStep s_Steps_Flora_00_3[] = {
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
static const NpcMoves s_Moves_Flora_00_3 = { s_Steps_Flora_00_3, ARRAY_COUNT(s_Steps_Flora_00_3) };

static const NpcMoveStep s_Steps_Flora_00_4[] = {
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
static const NpcMoves s_Moves_Flora_00_4 = { s_Steps_Flora_00_4, ARRAY_COUNT(s_Steps_Flora_00_4) };

static const NpcMoveStep s_Steps_Flora_00_5[] = {
    { 1544,   296, DIR_KEEP,  0,  -1 },
    { 1496,   296, DIR_KEEP,  0,  -1 },
    { 1496,   280, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Flora_00_5 = { s_Steps_Flora_00_5, ARRAY_COUNT(s_Steps_Flora_00_5) };

static const NpcMoveStep s_Steps_Flora_00_6[] = {
    { 1496,   280, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Flora_00_6 = { s_Steps_Flora_00_6, ARRAY_COUNT(s_Steps_Flora_00_6) };

static const NpcMoveStep s_Steps_Flora_00_7[] = {
    { 1496,   280, DIR_KEEP,  0,  -1 },
    { 1496,   296, DIR_KEEP,  0,  -1 },
    { 1544,   296, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Flora_00_7 = { s_Steps_Flora_00_7, ARRAY_COUNT(s_Steps_Flora_00_7) };

static const NpcMoveStep s_Steps_Flora_00_8[] = {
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
static const NpcMoves s_Moves_Flora_00_8 = { s_Steps_Flora_00_8, ARRAY_COUNT(s_Steps_Flora_00_8) };

static const NpcMoveStep s_Steps_Flora_00_9[] = {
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
static const NpcMoves s_Moves_Flora_00_9 = { s_Steps_Flora_00_9, ARRAY_COUNT(s_Steps_Flora_00_9) };

static const NpcMoveStep s_Steps_Flora_00_10[] = {
    {  104,   160, DIR_DOWN,  0,  10 },
    {  104,   104, DIR_UP,    0,  10 },
};
static const NpcMoves s_Moves_Flora_00_10 = { s_Steps_Flora_00_10, ARRAY_COUNT(s_Steps_Flora_00_10) };

static const RouteEntry s_Route_Flora_00_Any[] = {
    {  6,  0, MAP_CARTER_TENT,     &s_Moves_Flora_00_0 },
    {  7,  5, MAP_MOUNTAIN_PATH,   &s_Moves_Flora_00_1 },
    { -1, -1, MAP_EXCAVATION_SITE, &s_Moves_Flora_00_2 },
    { 20,  0, MAP_MOUNTAIN_PATH,   &s_Moves_Flora_00_3 },
    { -1, -1, MAP_VESTA_FARM,      &s_Moves_Flora_00_4 },
    { -1, -1, MAP_VILLAGE,         &s_Moves_Flora_00_5 },
    { -1, -1, MAP_VILLAGE,         &s_Moves_Flora_00_6 },
    { 22,  0, MAP_VILLAGE,         &s_Moves_Flora_00_7 },
    { -1, -1, MAP_VESTA_FARM,      &s_Moves_Flora_00_8 },
    { -1, -1, MAP_MOUNTAIN_PATH,   &s_Moves_Flora_00_9 },
    { -1, -1, MAP_CARTER_TENT,     &s_Moves_Flora_00_10 },
};

/* ---- Routine 1: any day, rain or snow ---- */

static const NpcMoveStep s_Steps_Flora_01_0[] = {
    {  104,   160, DIR_DOWN,  0,  10 },
    {  104,   104, DIR_UP,    0,  10 },
};
static const NpcMoves s_Moves_Flora_01_0 = { s_Steps_Flora_01_0, ARRAY_COUNT(s_Steps_Flora_01_0) };

static const NpcMoveStep s_Steps_Flora_01_1[] = {
    {  424,   200, DIR_KEEP,  0,  -1 },
    {  424,   216, DIR_KEEP,  0,  -1 },
    {  640,   216, DIR_KEEP,  0,  -1 },
    {  640,   120, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Flora_01_1 = { s_Steps_Flora_01_1, ARRAY_COUNT(s_Steps_Flora_01_1) };

static const NpcMoveStep s_Steps_Flora_01_2[] = {
    {   64,   176, DIR_DOWN,  0,   5 },
    {   64,    96, DIR_UP,    0,   5 },
};
static const NpcMoves s_Moves_Flora_01_2 = { s_Steps_Flora_01_2, ARRAY_COUNT(s_Steps_Flora_01_2) };

static const NpcMoveStep s_Steps_Flora_01_3[] = {
    {  640,   128, DIR_KEEP,  0,  -1 },
    {  640,   216, DIR_KEEP,  0,  -1 },
    {  424,   216, DIR_KEEP,  0,  -1 },
    {  424,   200, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Flora_01_3 = { s_Steps_Flora_01_3, ARRAY_COUNT(s_Steps_Flora_01_3) };

static const NpcMoveStep s_Steps_Flora_01_4[] = {
    {  104,   160, DIR_DOWN,  0,  10 },
    {  104,   104, DIR_UP,    0,  10 },
};
static const NpcMoves s_Moves_Flora_01_4 = { s_Steps_Flora_01_4, ARRAY_COUNT(s_Steps_Flora_01_4) };

static const RouteEntry s_Route_Flora_01_Any[] = {
    {  6,  0, MAP_CARTER_TENT,     &s_Moves_Flora_01_0 },
    {  7,  5, MAP_MOUNTAIN_PATH,   &s_Moves_Flora_01_1 },
    { -1, -1, MAP_EXCAVATION_SITE, &s_Moves_Flora_01_2 },
    { 20,  0, MAP_MOUNTAIN_PATH,   &s_Moves_Flora_01_3 },
    { -1, -1, MAP_CARTER_TENT,     &s_Moves_Flora_01_4 },
};

/* ---- Routine 2: Tuesday, dry ---- */

static const NpcMoveStep s_Steps_Flora_02_0[] = {
    {  104,   160, DIR_DOWN,  0,  10 },
    {  104,   104, DIR_UP,    0,  10 },
};
static const NpcMoves s_Moves_Flora_02_0 = { s_Steps_Flora_02_0, ARRAY_COUNT(s_Steps_Flora_02_0) };

static const NpcMoveStep s_Steps_Flora_02_1[] = {
    {  424,   200, DIR_KEEP,  0,  -1 },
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
static const NpcMoves s_Moves_Flora_02_1 = { s_Steps_Flora_02_1, ARRAY_COUNT(s_Steps_Flora_02_1) };

static const NpcMoveStep s_Steps_Flora_02_2[] = {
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
static const NpcMoves s_Moves_Flora_02_2 = { s_Steps_Flora_02_2, ARRAY_COUNT(s_Steps_Flora_02_2) };

static const NpcMoveStep s_Steps_Flora_02_3[] = {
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
static const NpcMoves s_Moves_Flora_02_3 = { s_Steps_Flora_02_3, ARRAY_COUNT(s_Steps_Flora_02_3) };

static const NpcMoveStep s_Steps_Flora_02_4[] = {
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
    {  232,   384, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Flora_02_4 = { s_Steps_Flora_02_4, ARRAY_COUNT(s_Steps_Flora_02_4) };

static const NpcMoveStep s_Steps_Flora_02_5[] = {
    {  232,   384, DIR_LEFT,  0,   5 },
    {  264,   384, DIR_RIGHT, 0,   5 },
};
static const NpcMoves s_Moves_Flora_02_5 = { s_Steps_Flora_02_5, ARRAY_COUNT(s_Steps_Flora_02_5) };

static const NpcMoveStep s_Steps_Flora_02_6[] = {
    {  232,   384, DIR_KEEP,  0,  -1 },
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
static const NpcMoves s_Moves_Flora_02_6 = { s_Steps_Flora_02_6, ARRAY_COUNT(s_Steps_Flora_02_6) };

static const NpcMoveStep s_Steps_Flora_02_7[] = {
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
    { 1496,   296, DIR_KEEP,  0,  -1 },
    { 1496,   312, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Flora_02_7 = { s_Steps_Flora_02_7, ARRAY_COUNT(s_Steps_Flora_02_7) };

static const NpcMoveStep s_Steps_Flora_02_8[] = {
    { 1496,   312, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Flora_02_8 = { s_Steps_Flora_02_8, ARRAY_COUNT(s_Steps_Flora_02_8) };

static const NpcMoveStep s_Steps_Flora_02_9[] = {
    { 1496,   312, DIR_KEEP,  0,  -1 },
    { 1496,   296, DIR_KEEP,  0,  -1 },
    { 1544,   296, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Flora_02_9 = { s_Steps_Flora_02_9, ARRAY_COUNT(s_Steps_Flora_02_9) };

static const NpcMoveStep s_Steps_Flora_02_10[] = {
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
static const NpcMoves s_Moves_Flora_02_10 = { s_Steps_Flora_02_10, ARRAY_COUNT(s_Steps_Flora_02_10) };

static const NpcMoveStep s_Steps_Flora_02_11[] = {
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
static const NpcMoves s_Moves_Flora_02_11 = { s_Steps_Flora_02_11, ARRAY_COUNT(s_Steps_Flora_02_11) };

static const NpcMoveStep s_Steps_Flora_02_12[] = {
    {  104,   160, DIR_DOWN,  0,  10 },
    {  104,   104, DIR_UP,    0,  10 },
};
static const NpcMoves s_Moves_Flora_02_12 = { s_Steps_Flora_02_12, ARRAY_COUNT(s_Steps_Flora_02_12) };

static const RouteEntry s_Route_Flora_02_Tuesday[] = {
    {  6,  0, MAP_CARTER_TENT,   &s_Moves_Flora_02_0 },
    {  8,  0, MAP_MOUNTAIN_PATH, &s_Moves_Flora_02_1 },
    { -1, -1, MAP_VESTA_FARM,    &s_Moves_Flora_02_2 },
    { -1, -1, MAP_VILLAGE,       &s_Moves_Flora_02_3 },
    { -1, -1, MAP_FOREST,        &s_Moves_Flora_02_4 },
    { -1, -1, MAP_FOREST,        &s_Moves_Flora_02_5 },
    { 13,  0, MAP_FOREST,        &s_Moves_Flora_02_6 },
    { -1, -1, MAP_VILLAGE,       &s_Moves_Flora_02_7 },
    { -1, -1, MAP_VILLAGE,       &s_Moves_Flora_02_8 },
    { 19,  0, MAP_VILLAGE,       &s_Moves_Flora_02_9 },
    { -1, -1, MAP_VESTA_FARM,    &s_Moves_Flora_02_10 },
    { -1, -1, MAP_MOUNTAIN_PATH, &s_Moves_Flora_02_11 },
    { -1, -1, MAP_CARTER_TENT,   &s_Moves_Flora_02_12 },
};

/* ---- Routine 3: Tuesday, rain or snow ---- */

static const NpcMoveStep s_Steps_Flora_03_0[] = {
    {  104,   160, DIR_DOWN,  0,  10 },
    {  104,   104, DIR_UP,    0,  10 },
};
static const NpcMoves s_Moves_Flora_03_0 = { s_Steps_Flora_03_0, ARRAY_COUNT(s_Steps_Flora_03_0) };

static const NpcMoveStep s_Steps_Flora_03_1[] = {
    {  424,   200, DIR_KEEP,  0,  -1 },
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
static const NpcMoves s_Moves_Flora_03_1 = { s_Steps_Flora_03_1, ARRAY_COUNT(s_Steps_Flora_03_1) };

static const NpcMoveStep s_Steps_Flora_03_2[] = {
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
static const NpcMoves s_Moves_Flora_03_2 = { s_Steps_Flora_03_2, ARRAY_COUNT(s_Steps_Flora_03_2) };

static const NpcMoveStep s_Steps_Flora_03_3[] = {
    { 1544,   296, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1120,   280, DIR_KEEP,  0,  -1 },
    { 1120,   496, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
    { 1000,   472, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Flora_03_3 = { s_Steps_Flora_03_3, ARRAY_COUNT(s_Steps_Flora_03_3) };

static const NpcMoveStep s_Steps_Flora_03_4[] = {
    {  296,    96, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Flora_03_4 = { s_Steps_Flora_03_4, ARRAY_COUNT(s_Steps_Flora_03_4) };

static const NpcMoveStep s_Steps_Flora_03_5[] = {
    { 1000,   472, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
    { 1120,   496, DIR_KEEP,  0,  -1 },
    { 1120,   280, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1544,   296, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Flora_03_5 = { s_Steps_Flora_03_5, ARRAY_COUNT(s_Steps_Flora_03_5) };

static const NpcMoveStep s_Steps_Flora_03_6[] = {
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
static const NpcMoves s_Moves_Flora_03_6 = { s_Steps_Flora_03_6, ARRAY_COUNT(s_Steps_Flora_03_6) };

static const NpcMoveStep s_Steps_Flora_03_7[] = {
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
static const NpcMoves s_Moves_Flora_03_7 = { s_Steps_Flora_03_7, ARRAY_COUNT(s_Steps_Flora_03_7) };

static const NpcMoveStep s_Steps_Flora_03_8[] = {
    {  104,   160, DIR_DOWN,  0,  10 },
    {  104,   104, DIR_UP,    0,  10 },
};
static const NpcMoves s_Moves_Flora_03_8 = { s_Steps_Flora_03_8, ARRAY_COUNT(s_Steps_Flora_03_8) };

static const RouteEntry s_Route_Flora_03_Tuesday[] = {
    {  6,  0, MAP_CARTER_TENT,   &s_Moves_Flora_03_0 },
    {  8,  0, MAP_MOUNTAIN_PATH, &s_Moves_Flora_03_1 },
    { -1, -1, MAP_VESTA_FARM,    &s_Moves_Flora_03_2 },
    { -1, -1, MAP_VILLAGE,       &s_Moves_Flora_03_3 },
    { -1, -1, MAP_INN,           &s_Moves_Flora_03_4 },
    { 18,  0, MAP_VILLAGE,       &s_Moves_Flora_03_5 },
    { -1, -1, MAP_VESTA_FARM,    &s_Moves_Flora_03_6 },
    { -1, -1, MAP_MOUNTAIN_PATH, &s_Moves_Flora_03_7 },
    { -1, -1, MAP_CARTER_TENT,   &s_Moves_Flora_03_8 },
};

/* ---- Routine 4: festival or storm ---- */

static const NpcMoveStep s_Steps_Flora_04_0[] = {
    {  104,   160, DIR_DOWN,  0,  10 },
    {  104,   104, DIR_UP,    0,  10 },
};
static const NpcMoves s_Moves_Flora_04_0 = { s_Steps_Flora_04_0, ARRAY_COUNT(s_Steps_Flora_04_0) };

static const RouteEntry s_Route_Flora_04_FestivalOrStorm[] = {
    { -1, -1, MAP_CARTER_TENT, &s_Moves_Flora_04_0 },
};

/* ---- Routine 5: any day, the player's wife ---- */

static const NpcMoveStep s_Steps_Flora_05_0[] = {
    {  192,   112, DIR_DOWN,  0,   5 },
    {  248,   112, DIR_DOWN,  0,   5 },
};
static const NpcMoves s_Moves_Flora_05_0 = { s_Steps_Flora_05_0, ARRAY_COUNT(s_Steps_Flora_05_0) };

static const NpcMoveStep s_Steps_Flora_05_1[] = {
    {  288,    80, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Flora_05_1 = { s_Steps_Flora_05_1, ARRAY_COUNT(s_Steps_Flora_05_1) };

static const NpcMoveStep s_Steps_Flora_05_2[] = {
    {  192,   112, DIR_DOWN,  0,   5 },
    {  248,   112, DIR_DOWN,  0,   5 },
};
static const NpcMoves s_Moves_Flora_05_2 = { s_Steps_Flora_05_2, ARRAY_COUNT(s_Steps_Flora_05_2) };

static const NpcMoveStep s_Steps_Flora_05_3[] = {
    {   44,    72, DIR_DOWN,  3,  -1 },
};
static const NpcMoves s_Moves_Flora_05_3 = { s_Steps_Flora_05_3, ARRAY_COUNT(s_Steps_Flora_05_3) };

static const RouteEntry s_Route_Flora_05_Any[] = {
    {  6,  0, MAP_HOME, &s_Moves_Flora_05_0 },
    { 12,  0, MAP_HOME, &s_Moves_Flora_05_1 },
    { 19,  0, MAP_HOME, &s_Moves_Flora_05_2 },
    { 22,  0, MAP_HOME, &s_Moves_Flora_05_3 },
};

/* ---- Routine 6: Tuesday, the player's wife ---- */

static const NpcMoveStep s_Steps_Flora_06_0[] = {
    {  192,   112, DIR_DOWN,  0,   5 },
    {  248,   112, DIR_DOWN,  0,   5 },
};
static const NpcMoves s_Moves_Flora_06_0 = { s_Steps_Flora_06_0, ARRAY_COUNT(s_Steps_Flora_06_0) };

static const NpcMoveStep s_Steps_Flora_06_1[] = {
    {  404,   528, DIR_KEEP,  0,  -1 },
    {  404,   552, DIR_KEEP,  0,  -1 },
    {  616,   552, DIR_KEEP,  0,  -1 },
    {  616,   656, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Flora_06_1 = { s_Steps_Flora_06_1, ARRAY_COUNT(s_Steps_Flora_06_1) };

static const NpcMoveStep s_Steps_Flora_06_2[] = {
    { 1128,     0, DIR_KEEP,  0,  -1 },
    { 1128,   280, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1544,   296, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Flora_06_2 = { s_Steps_Flora_06_2, ARRAY_COUNT(s_Steps_Flora_06_2) };

static const NpcMoveStep s_Steps_Flora_06_3[] = {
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
static const NpcMoves s_Moves_Flora_06_3 = { s_Steps_Flora_06_3, ARRAY_COUNT(s_Steps_Flora_06_3) };

static const NpcMoveStep s_Steps_Flora_06_4[] = {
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
    {  424,   216, DIR_KEEP,  0,  -1 },
    {  640,   216, DIR_KEEP,  0,  -1 },
    {  640,   128, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Flora_06_4 = { s_Steps_Flora_06_4, ARRAY_COUNT(s_Steps_Flora_06_4) };

static const NpcMoveStep s_Steps_Flora_06_5[] = {
    {   64,   176, DIR_DOWN,  0,   5 },
    {   64,    96, DIR_UP,    0,   5 },
};
static const NpcMoves s_Moves_Flora_06_5 = { s_Steps_Flora_06_5, ARRAY_COUNT(s_Steps_Flora_06_5) };

static const NpcMoveStep s_Steps_Flora_06_6[] = {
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
static const NpcMoves s_Moves_Flora_06_6 = { s_Steps_Flora_06_6, ARRAY_COUNT(s_Steps_Flora_06_6) };

static const NpcMoveStep s_Steps_Flora_06_7[] = {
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
static const NpcMoves s_Moves_Flora_06_7 = { s_Steps_Flora_06_7, ARRAY_COUNT(s_Steps_Flora_06_7) };

static const NpcMoveStep s_Steps_Flora_06_8[] = {
    { 1544,   296, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1128,   280, DIR_KEEP,  0,  -1 },
    { 1128,     0, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Flora_06_8 = { s_Steps_Flora_06_8, ARRAY_COUNT(s_Steps_Flora_06_8) };

static const NpcMoveStep s_Steps_Flora_06_9[] = {
    {  616,   656, DIR_KEEP,  0,  -1 },
    {  616,   552, DIR_KEEP,  0,  -1 },
    {  404,   552, DIR_KEEP,  0,  -1 },
    {  404,   528, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Flora_06_9 = { s_Steps_Flora_06_9, ARRAY_COUNT(s_Steps_Flora_06_9) };

static const NpcMoveStep s_Steps_Flora_06_10[] = {
    {  192,   112, DIR_DOWN,  0,   5 },
    {  248,   112, DIR_DOWN,  0,   5 },
};
static const NpcMoves s_Moves_Flora_06_10 = { s_Steps_Flora_06_10, ARRAY_COUNT(s_Steps_Flora_06_10) };

static const NpcMoveStep s_Steps_Flora_06_11[] = {
    {   44,    72, DIR_DOWN,  3,  -1 },
};
static const NpcMoves s_Moves_Flora_06_11 = { s_Steps_Flora_06_11, ARRAY_COUNT(s_Steps_Flora_06_11) };

static const RouteEntry s_Route_Flora_06_Tuesday[] = {
    {  6,  0, MAP_HOME,            &s_Moves_Flora_06_0 },
    { 10,  0, MAP_FARM,            &s_Moves_Flora_06_1 },
    { -1, -1, MAP_VILLAGE,         &s_Moves_Flora_06_2 },
    { -1, -1, MAP_VESTA_FARM,      &s_Moves_Flora_06_3 },
    { -1, -1, MAP_MOUNTAIN_PATH,   &s_Moves_Flora_06_4 },
    { -1, -1, MAP_EXCAVATION_SITE, &s_Moves_Flora_06_5 },
    { 19,  0, MAP_MOUNTAIN_PATH,   &s_Moves_Flora_06_6 },
    { -1, -1, MAP_VESTA_FARM,      &s_Moves_Flora_06_7 },
    { -1, -1, MAP_VILLAGE,         &s_Moves_Flora_06_8 },
    { -1, -1, MAP_FARM,            &s_Moves_Flora_06_9 },
    { -1, -1, MAP_HOME,            &s_Moves_Flora_06_10 },
    { 22,  0, MAP_HOME,            &s_Moves_Flora_06_11 },
};

/* ---- Routine 7: ill in bed, the player's wife ---- */

static const NpcMoveStep s_Steps_Flora_07_0[] = {
    {   44,    72, DIR_DOWN,  3,  -1 },
};
static const NpcMoves s_Moves_Flora_07_0 = { s_Steps_Flora_07_0, ARRAY_COUNT(s_Steps_Flora_07_0) };

static const RouteEntry s_Route_Flora_07_WifeIsIll[] = {
    {  6,  0, MAP_HOME, &s_Moves_Flora_07_0 },
};

/* ---- Routine 8: festival or storm, the player's wife ---- */

static const NpcMoveStep s_Steps_Flora_08_0[] = {
    {  192,   112, DIR_DOWN,  0,   5 },
    {  248,   112, DIR_DOWN,  0,   5 },
};
static const NpcMoves s_Moves_Flora_08_0 = { s_Steps_Flora_08_0, ARRAY_COUNT(s_Steps_Flora_08_0) };

static const NpcMoveStep s_Steps_Flora_08_1[] = {
    {  288,    80, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Flora_08_1 = { s_Steps_Flora_08_1, ARRAY_COUNT(s_Steps_Flora_08_1) };

static const NpcMoveStep s_Steps_Flora_08_2[] = {
    {  192,   112, DIR_DOWN,  0,   5 },
    {  248,   112, DIR_DOWN,  0,   5 },
};
static const NpcMoves s_Moves_Flora_08_2 = { s_Steps_Flora_08_2, ARRAY_COUNT(s_Steps_Flora_08_2) };

static const NpcMoveStep s_Steps_Flora_08_3[] = {
    {   44,    72, DIR_DOWN,  3,  -1 },
};
static const NpcMoves s_Moves_Flora_08_3 = { s_Steps_Flora_08_3, ARRAY_COUNT(s_Steps_Flora_08_3) };

static const RouteEntry s_Route_Flora_08_FestivalOrStorm[] = {
    {  6,  0, MAP_HOME, &s_Moves_Flora_08_0 },
    { 12,  0, MAP_HOME, &s_Moves_Flora_08_1 },
    { 19,  0, MAP_HOME, &s_Moves_Flora_08_2 },
    { 22,  0, MAP_HOME, &s_Moves_Flora_08_3 },
};

/* ---- Routine 9: any day, dry, married to Carter ---- */

static const NpcMoveStep s_Steps_Flora_09_0[] = {
    {  104,   160, DIR_DOWN,  0,  10 },
    {  104,   104, DIR_UP,    0,  10 },
};
static const NpcMoves s_Moves_Flora_09_0 = { s_Steps_Flora_09_0, ARRAY_COUNT(s_Steps_Flora_09_0) };

static const NpcMoveStep s_Steps_Flora_09_1[] = {
    {  424,   200, DIR_KEEP,  0,  -1 },
    {  424,   216, DIR_KEEP,  0,  -1 },
    {  640,   216, DIR_KEEP,  0,  -1 },
    {  640,   120, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Flora_09_1 = { s_Steps_Flora_09_1, ARRAY_COUNT(s_Steps_Flora_09_1) };

static const NpcMoveStep s_Steps_Flora_09_2[] = {
    {   64,   176, DIR_DOWN,  0,   5 },
    {   64,    96, DIR_UP,    0,   5 },
};
static const NpcMoves s_Moves_Flora_09_2 = { s_Steps_Flora_09_2, ARRAY_COUNT(s_Steps_Flora_09_2) };

static const NpcMoveStep s_Steps_Flora_09_3[] = {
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
static const NpcMoves s_Moves_Flora_09_3 = { s_Steps_Flora_09_3, ARRAY_COUNT(s_Steps_Flora_09_3) };

static const NpcMoveStep s_Steps_Flora_09_4[] = {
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
static const NpcMoves s_Moves_Flora_09_4 = { s_Steps_Flora_09_4, ARRAY_COUNT(s_Steps_Flora_09_4) };

static const NpcMoveStep s_Steps_Flora_09_5[] = {
    { 1544,   296, DIR_KEEP,  0,  -1 },
    { 1496,   296, DIR_KEEP,  0,  -1 },
    { 1496,   280, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Flora_09_5 = { s_Steps_Flora_09_5, ARRAY_COUNT(s_Steps_Flora_09_5) };

static const NpcMoveStep s_Steps_Flora_09_6[] = {
    { 1496,   280, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Flora_09_6 = { s_Steps_Flora_09_6, ARRAY_COUNT(s_Steps_Flora_09_6) };

static const NpcMoveStep s_Steps_Flora_09_7[] = {
    { 1496,   280, DIR_KEEP,  0,  -1 },
    { 1496,   296, DIR_KEEP,  0,  -1 },
    { 1544,   296, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Flora_09_7 = { s_Steps_Flora_09_7, ARRAY_COUNT(s_Steps_Flora_09_7) };

static const NpcMoveStep s_Steps_Flora_09_8[] = {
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
static const NpcMoves s_Moves_Flora_09_8 = { s_Steps_Flora_09_8, ARRAY_COUNT(s_Steps_Flora_09_8) };

static const NpcMoveStep s_Steps_Flora_09_9[] = {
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
static const NpcMoves s_Moves_Flora_09_9 = { s_Steps_Flora_09_9, ARRAY_COUNT(s_Steps_Flora_09_9) };

static const NpcMoveStep s_Steps_Flora_09_10[] = {
    {  104,   160, DIR_DOWN,  0,  10 },
    {  104,   104, DIR_UP,    0,  10 },
};
static const NpcMoves s_Moves_Flora_09_10 = { s_Steps_Flora_09_10, ARRAY_COUNT(s_Steps_Flora_09_10) };

static const RouteEntry s_Route_Flora_09_Any[] = {
    {  6,  5, MAP_CARTER_TENT,     &s_Moves_Flora_09_0 },
    {  7,  0, MAP_MOUNTAIN_PATH,   &s_Moves_Flora_09_1 },
    { -1, -1, MAP_EXCAVATION_SITE, &s_Moves_Flora_09_2 },
    { 20,  0, MAP_MOUNTAIN_PATH,   &s_Moves_Flora_09_3 },
    { -1, -1, MAP_VESTA_FARM,      &s_Moves_Flora_09_4 },
    { -1, -1, MAP_VILLAGE,         &s_Moves_Flora_09_5 },
    { -1, -1, MAP_VILLAGE,         &s_Moves_Flora_09_6 },
    { 22,  0, MAP_VILLAGE,         &s_Moves_Flora_09_7 },
    { -1, -1, MAP_VESTA_FARM,      &s_Moves_Flora_09_8 },
    { -1, -1, MAP_MOUNTAIN_PATH,   &s_Moves_Flora_09_9 },
    { -1, -1, MAP_CARTER_TENT,     &s_Moves_Flora_09_10 },
};

/* ---- Routine 10: any day, rain or snow, married to Carter ---- */

static const NpcMoveStep s_Steps_Flora_10_0[] = {
    {  104,   160, DIR_DOWN,  0,  10 },
    {  104,   104, DIR_UP,    0,  10 },
};
static const NpcMoves s_Moves_Flora_10_0 = { s_Steps_Flora_10_0, ARRAY_COUNT(s_Steps_Flora_10_0) };

static const NpcMoveStep s_Steps_Flora_10_1[] = {
    {  424,   200, DIR_KEEP,  0,  -1 },
    {  424,   216, DIR_KEEP,  0,  -1 },
    {  640,   216, DIR_KEEP,  0,  -1 },
    {  640,   120, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Flora_10_1 = { s_Steps_Flora_10_1, ARRAY_COUNT(s_Steps_Flora_10_1) };

static const NpcMoveStep s_Steps_Flora_10_2[] = {
    {   64,   176, DIR_DOWN,  0,   5 },
    {   64,    96, DIR_UP,    0,   5 },
};
static const NpcMoves s_Moves_Flora_10_2 = { s_Steps_Flora_10_2, ARRAY_COUNT(s_Steps_Flora_10_2) };

static const NpcMoveStep s_Steps_Flora_10_3[] = {
    {  640,   128, DIR_KEEP,  0,  -1 },
    {  640,   216, DIR_KEEP,  0,  -1 },
    {  424,   216, DIR_KEEP,  0,  -1 },
    {  424,   200, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Flora_10_3 = { s_Steps_Flora_10_3, ARRAY_COUNT(s_Steps_Flora_10_3) };

static const NpcMoveStep s_Steps_Flora_10_4[] = {
    {  104,   160, DIR_DOWN,  0,  10 },
    {  104,   104, DIR_UP,    0,  10 },
};
static const NpcMoves s_Moves_Flora_10_4 = { s_Steps_Flora_10_4, ARRAY_COUNT(s_Steps_Flora_10_4) };

static const RouteEntry s_Route_Flora_10_Any[] = {
    {  6,  0, MAP_CARTER_TENT,     &s_Moves_Flora_10_0 },
    {  7,  5, MAP_MOUNTAIN_PATH,   &s_Moves_Flora_10_1 },
    { -1, -1, MAP_EXCAVATION_SITE, &s_Moves_Flora_10_2 },
    { 20,  0, MAP_MOUNTAIN_PATH,   &s_Moves_Flora_10_3 },
    { -1, -1, MAP_CARTER_TENT,     &s_Moves_Flora_10_4 },
};

/* ---- Routine 11: Tuesday, dry, married to Carter ---- */

static const NpcMoveStep s_Steps_Flora_11_0[] = {
    {  104,   160, DIR_DOWN,  0,  10 },
    {  104,   104, DIR_UP,    0,  10 },
};
static const NpcMoves s_Moves_Flora_11_0 = { s_Steps_Flora_11_0, ARRAY_COUNT(s_Steps_Flora_11_0) };

static const NpcMoveStep s_Steps_Flora_11_1[] = {
    {  424,   200, DIR_KEEP,  0,  -1 },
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
static const NpcMoves s_Moves_Flora_11_1 = { s_Steps_Flora_11_1, ARRAY_COUNT(s_Steps_Flora_11_1) };

static const NpcMoveStep s_Steps_Flora_11_2[] = {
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
static const NpcMoves s_Moves_Flora_11_2 = { s_Steps_Flora_11_2, ARRAY_COUNT(s_Steps_Flora_11_2) };

static const NpcMoveStep s_Steps_Flora_11_3[] = {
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
static const NpcMoves s_Moves_Flora_11_3 = { s_Steps_Flora_11_3, ARRAY_COUNT(s_Steps_Flora_11_3) };

static const NpcMoveStep s_Steps_Flora_11_4[] = {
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
    {  232,   384, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Flora_11_4 = { s_Steps_Flora_11_4, ARRAY_COUNT(s_Steps_Flora_11_4) };

static const NpcMoveStep s_Steps_Flora_11_5[] = {
    {  232,   384, DIR_LEFT,  0,   5 },
    {  264,   384, DIR_RIGHT, 0,   5 },
};
static const NpcMoves s_Moves_Flora_11_5 = { s_Steps_Flora_11_5, ARRAY_COUNT(s_Steps_Flora_11_5) };

static const NpcMoveStep s_Steps_Flora_11_6[] = {
    {  232,   384, DIR_KEEP,  0,  -1 },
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
static const NpcMoves s_Moves_Flora_11_6 = { s_Steps_Flora_11_6, ARRAY_COUNT(s_Steps_Flora_11_6) };

static const NpcMoveStep s_Steps_Flora_11_7[] = {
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
    { 1496,   296, DIR_KEEP,  0,  -1 },
    { 1496,   312, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Flora_11_7 = { s_Steps_Flora_11_7, ARRAY_COUNT(s_Steps_Flora_11_7) };

static const NpcMoveStep s_Steps_Flora_11_8[] = {
    { 1496,   312, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Flora_11_8 = { s_Steps_Flora_11_8, ARRAY_COUNT(s_Steps_Flora_11_8) };

static const NpcMoveStep s_Steps_Flora_11_9[] = {
    { 1496,   312, DIR_KEEP,  0,  -1 },
    { 1496,   296, DIR_KEEP,  0,  -1 },
    { 1544,   296, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Flora_11_9 = { s_Steps_Flora_11_9, ARRAY_COUNT(s_Steps_Flora_11_9) };

static const NpcMoveStep s_Steps_Flora_11_10[] = {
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
static const NpcMoves s_Moves_Flora_11_10 = { s_Steps_Flora_11_10, ARRAY_COUNT(s_Steps_Flora_11_10) };

static const NpcMoveStep s_Steps_Flora_11_11[] = {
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
static const NpcMoves s_Moves_Flora_11_11 = { s_Steps_Flora_11_11, ARRAY_COUNT(s_Steps_Flora_11_11) };

static const NpcMoveStep s_Steps_Flora_11_12[] = {
    {  104,   160, DIR_DOWN,  0,  10 },
    {  104,   104, DIR_UP,    0,  10 },
};
static const NpcMoves s_Moves_Flora_11_12 = { s_Steps_Flora_11_12, ARRAY_COUNT(s_Steps_Flora_11_12) };

static const RouteEntry s_Route_Flora_11_Tuesday[] = {
    {  6,  0, MAP_CARTER_TENT,   &s_Moves_Flora_11_0 },
    {  8,  0, MAP_MOUNTAIN_PATH, &s_Moves_Flora_11_1 },
    { -1, -1, MAP_VESTA_FARM,    &s_Moves_Flora_11_2 },
    { -1, -1, MAP_VILLAGE,       &s_Moves_Flora_11_3 },
    { -1, -1, MAP_FOREST,        &s_Moves_Flora_11_4 },
    { -1, -1, MAP_FOREST,        &s_Moves_Flora_11_5 },
    { 13,  0, MAP_FOREST,        &s_Moves_Flora_11_6 },
    { -1, -1, MAP_VILLAGE,       &s_Moves_Flora_11_7 },
    { -1, -1, MAP_VILLAGE,       &s_Moves_Flora_11_8 },
    { 19,  0, MAP_VILLAGE,       &s_Moves_Flora_11_9 },
    { -1, -1, MAP_VESTA_FARM,    &s_Moves_Flora_11_10 },
    { -1, -1, MAP_MOUNTAIN_PATH, &s_Moves_Flora_11_11 },
    { -1, -1, MAP_CARTER_TENT,   &s_Moves_Flora_11_12 },
};

/* ---- Routine 12: Tuesday, rain or snow, married to Carter ---- */

static const NpcMoveStep s_Steps_Flora_12_0[] = {
    {  104,   160, DIR_DOWN,  0,  10 },
    {  104,   104, DIR_UP,    0,  10 },
};
static const NpcMoves s_Moves_Flora_12_0 = { s_Steps_Flora_12_0, ARRAY_COUNT(s_Steps_Flora_12_0) };

static const NpcMoveStep s_Steps_Flora_12_1[] = {
    {  424,   200, DIR_KEEP,  0,  -1 },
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
static const NpcMoves s_Moves_Flora_12_1 = { s_Steps_Flora_12_1, ARRAY_COUNT(s_Steps_Flora_12_1) };

static const NpcMoveStep s_Steps_Flora_12_2[] = {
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
static const NpcMoves s_Moves_Flora_12_2 = { s_Steps_Flora_12_2, ARRAY_COUNT(s_Steps_Flora_12_2) };

static const NpcMoveStep s_Steps_Flora_12_3[] = {
    { 1544,   296, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1120,   280, DIR_KEEP,  0,  -1 },
    { 1120,   496, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
    { 1000,   472, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Flora_12_3 = { s_Steps_Flora_12_3, ARRAY_COUNT(s_Steps_Flora_12_3) };

static const NpcMoveStep s_Steps_Flora_12_4[] = {
    {  296,    96, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Flora_12_4 = { s_Steps_Flora_12_4, ARRAY_COUNT(s_Steps_Flora_12_4) };

static const NpcMoveStep s_Steps_Flora_12_5[] = {
    { 1000,   472, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
    { 1120,   496, DIR_KEEP,  0,  -1 },
    { 1120,   280, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1544,   296, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Flora_12_5 = { s_Steps_Flora_12_5, ARRAY_COUNT(s_Steps_Flora_12_5) };

static const NpcMoveStep s_Steps_Flora_12_6[] = {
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
static const NpcMoves s_Moves_Flora_12_6 = { s_Steps_Flora_12_6, ARRAY_COUNT(s_Steps_Flora_12_6) };

static const NpcMoveStep s_Steps_Flora_12_7[] = {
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
static const NpcMoves s_Moves_Flora_12_7 = { s_Steps_Flora_12_7, ARRAY_COUNT(s_Steps_Flora_12_7) };

static const NpcMoveStep s_Steps_Flora_12_8[] = {
    {  104,   160, DIR_DOWN,  0,  10 },
    {  104,   104, DIR_UP,    0,  10 },
};
static const NpcMoves s_Moves_Flora_12_8 = { s_Steps_Flora_12_8, ARRAY_COUNT(s_Steps_Flora_12_8) };

static const RouteEntry s_Route_Flora_12_Tuesday[] = {
    {  6,  0, MAP_CARTER_TENT,   &s_Moves_Flora_12_0 },
    {  8,  0, MAP_MOUNTAIN_PATH, &s_Moves_Flora_12_1 },
    { -1, -1, MAP_VESTA_FARM,    &s_Moves_Flora_12_2 },
    { -1, -1, MAP_VILLAGE,       &s_Moves_Flora_12_3 },
    { -1, -1, MAP_INN,           &s_Moves_Flora_12_4 },
    { 18,  0, MAP_VILLAGE,       &s_Moves_Flora_12_5 },
    { -1, -1, MAP_VESTA_FARM,    &s_Moves_Flora_12_6 },
    { -1, -1, MAP_MOUNTAIN_PATH, &s_Moves_Flora_12_7 },
    { -1, -1, MAP_CARTER_TENT,   &s_Moves_Flora_12_8 },
};

/* ---- Routine 13: festival or storm, married to Carter ---- */

static const NpcMoveStep s_Steps_Flora_13_0[] = {
    {  104,   160, DIR_DOWN,  0,  10 },
    {  104,   104, DIR_UP,    0,  10 },
};
static const NpcMoves s_Moves_Flora_13_0 = { s_Steps_Flora_13_0, ARRAY_COUNT(s_Steps_Flora_13_0) };

static const RouteEntry s_Route_Flora_13_FestivalOrStorm[] = {
    { -1, -1, MAP_CARTER_TENT, &s_Moves_Flora_13_0 },
};

extern const ScheduleVariant s_Schedule_Flora[] = {
    { s_Route_Flora_00_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_DRY, SCHED_NORMAL,            SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Flora_00_Any) },
    { s_Route_Flora_01_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_WET, SCHED_NORMAL,            SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Flora_01_Any) },
    { s_Route_Flora_02_Tuesday,         SCHED_DAY_TUESDAY,           SCHED_WEATHER_DRY, SCHED_NORMAL,            SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Flora_02_Tuesday) },
    { s_Route_Flora_03_Tuesday,         SCHED_DAY_TUESDAY,           SCHED_WEATHER_WET, SCHED_NORMAL,            SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Flora_03_Tuesday) },
    { s_Route_Flora_04_FestivalOrStorm, SCHED_DAY_FESTIVAL_OR_STORM, SCHED_WEATHER_ANY, SCHED_NORMAL,            SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Flora_04_FestivalOrStorm) },
    { s_Route_Flora_05_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_ANY, SCHED_PLAYERS_WIFE,      SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Flora_05_Any) },
    { s_Route_Flora_06_Tuesday,         SCHED_DAY_TUESDAY,           SCHED_WEATHER_ANY, SCHED_PLAYERS_WIFE,      SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Flora_06_Tuesday) },
    { s_Route_Flora_07_WifeIsIll,       SCHED_DAY_FLORA_ILL,         SCHED_WEATHER_ANY, SCHED_PLAYERS_WIFE,      SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Flora_07_WifeIsIll) },
    { s_Route_Flora_08_FestivalOrStorm, SCHED_DAY_FESTIVAL_OR_STORM, SCHED_WEATHER_ANY, SCHED_PLAYERS_WIFE,      SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Flora_08_FestivalOrStorm) },
    { s_Route_Flora_09_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_DRY, SCHED_FLORA_WITH_CARTER, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Flora_09_Any) },
    { s_Route_Flora_10_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_WET, SCHED_FLORA_WITH_CARTER, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Flora_10_Any) },
    { s_Route_Flora_11_Tuesday,         SCHED_DAY_TUESDAY,           SCHED_WEATHER_DRY, SCHED_FLORA_WITH_CARTER, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Flora_11_Tuesday) },
    { s_Route_Flora_12_Tuesday,         SCHED_DAY_TUESDAY,           SCHED_WEATHER_WET, SCHED_FLORA_WITH_CARTER, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Flora_12_Tuesday) },
    { s_Route_Flora_13_FestivalOrStorm, SCHED_DAY_FESTIVAL_OR_STORM, SCHED_WEATHER_ANY, SCHED_FLORA_WITH_CARTER, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Flora_13_FestivalOrStorm) },
    { NULL },
};
