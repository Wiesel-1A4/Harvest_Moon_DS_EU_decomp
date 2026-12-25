/*
 * Schedule of Lumina (ENTITY_LUMINA, 0x07); see include/game/human_npc.h.
 */

#include "game/human_npc.h"

/* ---- Routine 0: any day, dry ---- */

static const NpcMoveStep s_Steps_Lumina_00_0[] = {
    {  176,   128, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_00_0 = { s_Steps_Lumina_00_0, ARRAY_COUNT(s_Steps_Lumina_00_0) };

static const NpcMoveStep s_Steps_Lumina_00_1[] = {
    {  256,   192, DIR_KEEP,  0,  -1 },
    {  256,   208, DIR_KEEP,  0,  -1 },
    {  300,   208, DIR_KEEP,  0,  -1 },
    {  300,   304, DIR_KEEP,  0,  -1 },
    {  256,   304, DIR_KEEP,  0,  -1 },
    {  256,   656, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_00_1 = { s_Steps_Lumina_00_1, ARRAY_COUNT(s_Steps_Lumina_00_1) };

static const NpcMoveStep s_Steps_Lumina_00_2[] = {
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
static const NpcMoves s_Moves_Lumina_00_2 = { s_Steps_Lumina_00_2, ARRAY_COUNT(s_Steps_Lumina_00_2) };

static const NpcMoveStep s_Steps_Lumina_00_3[] = {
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
    {  192,   192, DIR_KEEP,  0,  -1 },
    {  192,   184, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_00_3 = { s_Steps_Lumina_00_3, ARRAY_COUNT(s_Steps_Lumina_00_3) };

static const NpcMoveStep s_Steps_Lumina_00_4[] = {
    {  192,   184, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Lumina_00_4 = { s_Steps_Lumina_00_4, ARRAY_COUNT(s_Steps_Lumina_00_4) };

static const NpcMoveStep s_Steps_Lumina_00_5[] = {
    {  192,   184, DIR_KEEP,  0,  -1 },
    {  192,   192, DIR_KEEP,  0,  -1 },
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
static const NpcMoves s_Moves_Lumina_00_5 = { s_Steps_Lumina_00_5, ARRAY_COUNT(s_Steps_Lumina_00_5) };

static const NpcMoveStep s_Steps_Lumina_00_6[] = {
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
    {  488,   256, DIR_KEEP,  0,  -1 },
    {  256,   256, DIR_KEEP,  0,  -1 },
    {  256,     0, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_00_6 = { s_Steps_Lumina_00_6, ARRAY_COUNT(s_Steps_Lumina_00_6) };

static const NpcMoveStep s_Steps_Lumina_00_7[] = {
    {  256,   656, DIR_KEEP,  0,  -1 },
    {  256,   304, DIR_KEEP,  0,  -1 },
    {  300,   304, DIR_KEEP,  0,  -1 },
    {  300,   208, DIR_KEEP,  0,  -1 },
    {  256,   208, DIR_KEEP,  0,  -1 },
    {  256,   192, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_00_7 = { s_Steps_Lumina_00_7, ARRAY_COUNT(s_Steps_Lumina_00_7) };

static const NpcMoveStep s_Steps_Lumina_00_8[] = {
    {  324,   232, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_00_8 = { s_Steps_Lumina_00_8, ARRAY_COUNT(s_Steps_Lumina_00_8) };

static const NpcMoveStep s_Steps_Lumina_00_9[] = {
    {  176,   128, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_00_9 = { s_Steps_Lumina_00_9, ARRAY_COUNT(s_Steps_Lumina_00_9) };

static const RouteEntry s_Route_Lumina_00_Any[] = {
    {  6,  0, MAP_LUMINA_ROOM, &s_Moves_Lumina_00_0 },
    {  8,  0, MAP_VILLA_FRONT, &s_Moves_Lumina_00_1 },
    { -1, -1, MAP_VILLAGE,     &s_Moves_Lumina_00_2 },
    { -1, -1, MAP_FOREST,      &s_Moves_Lumina_00_3 },
    { -1, -1, MAP_FOREST,      &s_Moves_Lumina_00_4 },
    { 13,  0, MAP_FOREST,      &s_Moves_Lumina_00_5 },
    { -1, -1, MAP_VILLAGE,     &s_Moves_Lumina_00_6 },
    { -1, -1, MAP_VILLA_FRONT, &s_Moves_Lumina_00_7 },
    { -1, -1, MAP_VILLA_HALL,  &s_Moves_Lumina_00_8 },
    { 20, 30, MAP_LUMINA_ROOM, &s_Moves_Lumina_00_9 },
};

/* ---- Routine 1: any day, rain or snow ---- */

static const NpcMoveStep s_Steps_Lumina_01_0[] = {
    {  176,   128, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_01_0 = { s_Steps_Lumina_01_0, ARRAY_COUNT(s_Steps_Lumina_01_0) };

static const NpcMoveStep s_Steps_Lumina_01_1[] = {
    {  256,   192, DIR_KEEP,  0,  -1 },
    {  256,   208, DIR_KEEP,  0,  -1 },
    {  300,   208, DIR_KEEP,  0,  -1 },
    {  300,   304, DIR_KEEP,  0,  -1 },
    {  256,   304, DIR_KEEP,  0,  -1 },
    {  256,   656, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_01_1 = { s_Steps_Lumina_01_1, ARRAY_COUNT(s_Steps_Lumina_01_1) };

static const NpcMoveStep s_Steps_Lumina_01_2[] = {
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
    { 1000,   496, DIR_KEEP,  0,  -1 },
    { 1000,   472, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_01_2 = { s_Steps_Lumina_01_2, ARRAY_COUNT(s_Steps_Lumina_01_2) };

static const NpcMoveStep s_Steps_Lumina_01_3[] = {
    {  248,   112, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_01_3 = { s_Steps_Lumina_01_3, ARRAY_COUNT(s_Steps_Lumina_01_3) };

static const NpcMoveStep s_Steps_Lumina_01_4[] = {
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
static const NpcMoves s_Moves_Lumina_01_4 = { s_Steps_Lumina_01_4, ARRAY_COUNT(s_Steps_Lumina_01_4) };

static const NpcMoveStep s_Steps_Lumina_01_5[] = {
    {  256,   656, DIR_KEEP,  0,  -1 },
    {  256,   304, DIR_KEEP,  0,  -1 },
    {  300,   304, DIR_KEEP,  0,  -1 },
    {  300,   208, DIR_KEEP,  0,  -1 },
    {  256,   208, DIR_KEEP,  0,  -1 },
    {  256,   192, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_01_5 = { s_Steps_Lumina_01_5, ARRAY_COUNT(s_Steps_Lumina_01_5) };

static const NpcMoveStep s_Steps_Lumina_01_6[] = {
    {  324,   232, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_01_6 = { s_Steps_Lumina_01_6, ARRAY_COUNT(s_Steps_Lumina_01_6) };

static const NpcMoveStep s_Steps_Lumina_01_7[] = {
    {  176,   128, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_01_7 = { s_Steps_Lumina_01_7, ARRAY_COUNT(s_Steps_Lumina_01_7) };

static const RouteEntry s_Route_Lumina_01_Any[] = {
    {  6,  0, MAP_LUMINA_ROOM, &s_Moves_Lumina_01_0 },
    {  8,  0, MAP_VILLA_FRONT, &s_Moves_Lumina_01_1 },
    { -1, -1, MAP_VILLAGE,     &s_Moves_Lumina_01_2 },
    { -1, -1, MAP_INN,         &s_Moves_Lumina_01_3 },
    { 13,  0, MAP_VILLAGE,     &s_Moves_Lumina_01_4 },
    { -1, -1, MAP_VILLA_FRONT, &s_Moves_Lumina_01_5 },
    { -1, -1, MAP_VILLA_HALL,  &s_Moves_Lumina_01_6 },
    { 20, 30, MAP_LUMINA_ROOM, &s_Moves_Lumina_01_7 },
};

/* ---- Routine 2: Saturday, dry ---- */

static const NpcMoveStep s_Steps_Lumina_02_0[] = {
    {  176,   128, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_02_0 = { s_Steps_Lumina_02_0, ARRAY_COUNT(s_Steps_Lumina_02_0) };

static const NpcMoveStep s_Steps_Lumina_02_1[] = {
    {  256,   192, DIR_KEEP,  0,  -1 },
    {  256,   208, DIR_KEEP,  0,  -1 },
    {  300,   208, DIR_KEEP,  0,  -1 },
    {  300,   304, DIR_KEEP,  0,  -1 },
    {  256,   304, DIR_KEEP,  0,  -1 },
    {  256,   656, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_02_1 = { s_Steps_Lumina_02_1, ARRAY_COUNT(s_Steps_Lumina_02_1) };

static const NpcMoveStep s_Steps_Lumina_02_2[] = {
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
static const NpcMoves s_Moves_Lumina_02_2 = { s_Steps_Lumina_02_2, ARRAY_COUNT(s_Steps_Lumina_02_2) };

static const NpcMoveStep s_Steps_Lumina_02_3[] = {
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
static const NpcMoves s_Moves_Lumina_02_3 = { s_Steps_Lumina_02_3, ARRAY_COUNT(s_Steps_Lumina_02_3) };

static const NpcMoveStep s_Steps_Lumina_02_4[] = {
    {  256,     0, DIR_KEEP,  0,  -1 },
    {  256,   456, DIR_KEEP,  0,  -1 },
    {  288,   456, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_02_4 = { s_Steps_Lumina_02_4, ARRAY_COUNT(s_Steps_Lumina_02_4) };

static const NpcMoveStep s_Steps_Lumina_02_5[] = {
    {  288,   456, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_02_5 = { s_Steps_Lumina_02_5, ARRAY_COUNT(s_Steps_Lumina_02_5) };

static const NpcMoveStep s_Steps_Lumina_02_6[] = {
    {  288,   456, DIR_KEEP,  0,  -1 },
    {  256,   456, DIR_KEEP,  0,  -1 },
    {  256,     0, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_02_6 = { s_Steps_Lumina_02_6, ARRAY_COUNT(s_Steps_Lumina_02_6) };

static const NpcMoveStep s_Steps_Lumina_02_7[] = {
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
static const NpcMoves s_Moves_Lumina_02_7 = { s_Steps_Lumina_02_7, ARRAY_COUNT(s_Steps_Lumina_02_7) };

static const NpcMoveStep s_Steps_Lumina_02_8[] = {
    {  656,   608, DIR_KEEP,  0,  -1 },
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
static const NpcMoves s_Moves_Lumina_02_8 = { s_Steps_Lumina_02_8, ARRAY_COUNT(s_Steps_Lumina_02_8) };

static const NpcMoveStep s_Steps_Lumina_02_9[] = {
    {  256,   656, DIR_KEEP,  0,  -1 },
    {  256,   304, DIR_KEEP,  0,  -1 },
    {  300,   304, DIR_KEEP,  0,  -1 },
    {  300,   208, DIR_KEEP,  0,  -1 },
    {  256,   208, DIR_KEEP,  0,  -1 },
    {  256,   192, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_02_9 = { s_Steps_Lumina_02_9, ARRAY_COUNT(s_Steps_Lumina_02_9) };

static const NpcMoveStep s_Steps_Lumina_02_10[] = {
    {  324,   232, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_02_10 = { s_Steps_Lumina_02_10, ARRAY_COUNT(s_Steps_Lumina_02_10) };

static const NpcMoveStep s_Steps_Lumina_02_11[] = {
    {  176,   128, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_02_11 = { s_Steps_Lumina_02_11, ARRAY_COUNT(s_Steps_Lumina_02_11) };

static const RouteEntry s_Route_Lumina_02_Saturday[] = {
    {  6,  0, MAP_LUMINA_ROOM, &s_Moves_Lumina_02_0 },
    {  8,  0, MAP_VILLA_FRONT, &s_Moves_Lumina_02_1 },
    { -1, -1, MAP_VILLAGE,     &s_Moves_Lumina_02_2 },
    { -1, -1, MAP_BEACH_ROAD,  &s_Moves_Lumina_02_3 },
    { -1, -1, MAP_BEACH,       &s_Moves_Lumina_02_4 },
    { -1, -1, MAP_BEACH,       &s_Moves_Lumina_02_5 },
    { 13,  0, MAP_BEACH,       &s_Moves_Lumina_02_6 },
    { -1, -1, MAP_BEACH_ROAD,  &s_Moves_Lumina_02_7 },
    { -1, -1, MAP_VILLAGE,     &s_Moves_Lumina_02_8 },
    { -1, -1, MAP_VILLA_FRONT, &s_Moves_Lumina_02_9 },
    { -1, -1, MAP_VILLA_HALL,  &s_Moves_Lumina_02_10 },
    { 20, 30, MAP_LUMINA_ROOM, &s_Moves_Lumina_02_11 },
};

/* ---- Routine 3: Saturday, rain or snow ---- */

static const NpcMoveStep s_Steps_Lumina_03_0[] = {
    {  176,   128, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_03_0 = { s_Steps_Lumina_03_0, ARRAY_COUNT(s_Steps_Lumina_03_0) };

static const NpcMoveStep s_Steps_Lumina_03_1[] = {
    {  256,   192, DIR_KEEP,  0,  -1 },
    {  256,   208, DIR_KEEP,  0,  -1 },
    {  300,   208, DIR_KEEP,  0,  -1 },
    {  300,   304, DIR_KEEP,  0,  -1 },
    {  256,   304, DIR_KEEP,  0,  -1 },
    {  256,   656, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_03_1 = { s_Steps_Lumina_03_1, ARRAY_COUNT(s_Steps_Lumina_03_1) };

static const NpcMoveStep s_Steps_Lumina_03_2[] = {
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
    { 1000,   496, DIR_KEEP,  0,  -1 },
    { 1000,   472, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_03_2 = { s_Steps_Lumina_03_2, ARRAY_COUNT(s_Steps_Lumina_03_2) };

static const NpcMoveStep s_Steps_Lumina_03_3[] = {
    {  248,   112, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_03_3 = { s_Steps_Lumina_03_3, ARRAY_COUNT(s_Steps_Lumina_03_3) };

static const NpcMoveStep s_Steps_Lumina_03_4[] = {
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
static const NpcMoves s_Moves_Lumina_03_4 = { s_Steps_Lumina_03_4, ARRAY_COUNT(s_Steps_Lumina_03_4) };

static const NpcMoveStep s_Steps_Lumina_03_5[] = {
    {  256,   656, DIR_KEEP,  0,  -1 },
    {  256,   304, DIR_KEEP,  0,  -1 },
    {  300,   304, DIR_KEEP,  0,  -1 },
    {  300,   208, DIR_KEEP,  0,  -1 },
    {  256,   208, DIR_KEEP,  0,  -1 },
    {  256,   192, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_03_5 = { s_Steps_Lumina_03_5, ARRAY_COUNT(s_Steps_Lumina_03_5) };

static const NpcMoveStep s_Steps_Lumina_03_6[] = {
    {  324,   232, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_03_6 = { s_Steps_Lumina_03_6, ARRAY_COUNT(s_Steps_Lumina_03_6) };

static const NpcMoveStep s_Steps_Lumina_03_7[] = {
    {  176,   128, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_03_7 = { s_Steps_Lumina_03_7, ARRAY_COUNT(s_Steps_Lumina_03_7) };

static const RouteEntry s_Route_Lumina_03_Saturday[] = {
    {  6,  0, MAP_LUMINA_ROOM, &s_Moves_Lumina_03_0 },
    {  8,  0, MAP_VILLA_FRONT, &s_Moves_Lumina_03_1 },
    { -1, -1, MAP_VILLAGE,     &s_Moves_Lumina_03_2 },
    { -1, -1, MAP_INN,         &s_Moves_Lumina_03_3 },
    { 13,  0, MAP_VILLAGE,     &s_Moves_Lumina_03_4 },
    { -1, -1, MAP_VILLA_FRONT, &s_Moves_Lumina_03_5 },
    { -1, -1, MAP_VILLA_HALL,  &s_Moves_Lumina_03_6 },
    { 20, 30, MAP_LUMINA_ROOM, &s_Moves_Lumina_03_7 },
};

/* ---- Routine 4: Monday, while the guests from Mineral Town are here ---- */

static const NpcMoveStep s_Steps_Lumina_04_0[] = {
    {  176,   128, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_04_0 = { s_Steps_Lumina_04_0, ARRAY_COUNT(s_Steps_Lumina_04_0) };

static const NpcMoveStep s_Steps_Lumina_04_1[] = {
    {  324,   232, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_04_1 = { s_Steps_Lumina_04_1, ARRAY_COUNT(s_Steps_Lumina_04_1) };

static const NpcMoveStep s_Steps_Lumina_04_2[] = {
    {  176,   128, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_04_2 = { s_Steps_Lumina_04_2, ARRAY_COUNT(s_Steps_Lumina_04_2) };

static const RouteEntry s_Route_Lumina_04_Monday[] = {
    {  6,  0, MAP_LUMINA_ROOM, &s_Moves_Lumina_04_0 },
    { 11,  0, MAP_VILLA_HALL,  &s_Moves_Lumina_04_1 },
    { 18,  0, MAP_LUMINA_ROOM, &s_Moves_Lumina_04_2 },
};

/* ---- Routine 5: festival or storm ---- */

static const NpcMoveStep s_Steps_Lumina_05_0[] = {
    {  176,   128, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_05_0 = { s_Steps_Lumina_05_0, ARRAY_COUNT(s_Steps_Lumina_05_0) };

static const RouteEntry s_Route_Lumina_05_FestivalOrStorm[] = {
    {  6,  0, MAP_LUMINA_ROOM, &s_Moves_Lumina_05_0 },
};

/* ---- Routine 6: any day, the player's wife ---- */

static const NpcMoveStep s_Steps_Lumina_06_0[] = {
    {  192,   112, DIR_DOWN,  0,   5 },
    {  248,   112, DIR_DOWN,  0,   5 },
};
static const NpcMoves s_Moves_Lumina_06_0 = { s_Steps_Lumina_06_0, ARRAY_COUNT(s_Steps_Lumina_06_0) };

static const NpcMoveStep s_Steps_Lumina_06_1[] = {
    {  288,    80, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Lumina_06_1 = { s_Steps_Lumina_06_1, ARRAY_COUNT(s_Steps_Lumina_06_1) };

static const NpcMoveStep s_Steps_Lumina_06_2[] = {
    {  192,   112, DIR_DOWN,  0,   5 },
    {  248,   112, DIR_DOWN,  0,   5 },
};
static const NpcMoves s_Moves_Lumina_06_2 = { s_Steps_Lumina_06_2, ARRAY_COUNT(s_Steps_Lumina_06_2) };

static const NpcMoveStep s_Steps_Lumina_06_3[] = {
    {   44,    72, DIR_DOWN,  3,  -1 },
};
static const NpcMoves s_Moves_Lumina_06_3 = { s_Steps_Lumina_06_3, ARRAY_COUNT(s_Steps_Lumina_06_3) };

static const RouteEntry s_Route_Lumina_06_Any[] = {
    {  6,  0, MAP_HOME, &s_Moves_Lumina_06_0 },
    { 12,  0, MAP_HOME, &s_Moves_Lumina_06_1 },
    { 19,  0, MAP_HOME, &s_Moves_Lumina_06_2 },
    { 22,  0, MAP_HOME, &s_Moves_Lumina_06_3 },
};

/* ---- Routine 7: Saturday, the player's wife ---- */

static const NpcMoveStep s_Steps_Lumina_07_0[] = {
    {  192,   112, DIR_DOWN,  0,   5 },
    {  248,   112, DIR_DOWN,  0,   5 },
};
static const NpcMoves s_Moves_Lumina_07_0 = { s_Steps_Lumina_07_0, ARRAY_COUNT(s_Steps_Lumina_07_0) };

static const NpcMoveStep s_Steps_Lumina_07_1[] = {
    {  404,   528, DIR_KEEP,  0,  -1 },
    {  404,   552, DIR_KEEP,  0,  -1 },
    {  616,   552, DIR_KEEP,  0,  -1 },
    {  616,   656, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_07_1 = { s_Steps_Lumina_07_1, ARRAY_COUNT(s_Steps_Lumina_07_1) };

static const NpcMoveStep s_Steps_Lumina_07_2[] = {
    { 1128,     0, DIR_KEEP,  0,  -1 },
    { 1128,   280, DIR_KEEP,  0,  -1 },
    {  904,   280, DIR_KEEP,  0,  -1 },
    {  904,   264, DIR_KEEP,  0,  -1 },
    {  720,   264, DIR_KEEP,  0,  -1 },
    {  720,   288, DIR_KEEP,  0,  -1 },
    {  488,   288, DIR_KEEP,  0,  -1 },
    {  488,   256, DIR_KEEP,  0,  -1 },
    {  256,   256, DIR_KEEP,  0,  -1 },
    {  256,     0, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_07_2 = { s_Steps_Lumina_07_2, ARRAY_COUNT(s_Steps_Lumina_07_2) };

static const NpcMoveStep s_Steps_Lumina_07_3[] = {
    {  256,   656, DIR_KEEP,  0,  -1 },
    {  256,   304, DIR_KEEP,  0,  -1 },
    {  300,   304, DIR_KEEP,  0,  -1 },
    {  300,   208, DIR_KEEP,  0,  -1 },
    {  256,   208, DIR_KEEP,  0,  -1 },
    {  256,   192, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_07_3 = { s_Steps_Lumina_07_3, ARRAY_COUNT(s_Steps_Lumina_07_3) };

static const NpcMoveStep s_Steps_Lumina_07_4[] = {
    {  324,   232, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_07_4 = { s_Steps_Lumina_07_4, ARRAY_COUNT(s_Steps_Lumina_07_4) };

static const NpcMoveStep s_Steps_Lumina_07_5[] = {
    {  256,   192, DIR_KEEP,  0,  -1 },
    {  256,   208, DIR_KEEP,  0,  -1 },
    {  300,   208, DIR_KEEP,  0,  -1 },
    {  300,   304, DIR_KEEP,  0,  -1 },
    {  256,   304, DIR_KEEP,  0,  -1 },
    {  256,   656, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_07_5 = { s_Steps_Lumina_07_5, ARRAY_COUNT(s_Steps_Lumina_07_5) };

static const NpcMoveStep s_Steps_Lumina_07_6[] = {
    {  256,     0, DIR_KEEP,  0,  -1 },
    {  256,   256, DIR_KEEP,  0,  -1 },
    {  488,   256, DIR_KEEP,  0,  -1 },
    {  488,   288, DIR_KEEP,  0,  -1 },
    {  720,   288, DIR_KEEP,  0,  -1 },
    {  720,   264, DIR_KEEP,  0,  -1 },
    {  904,   264, DIR_KEEP,  0,  -1 },
    {  904,   280, DIR_KEEP,  0,  -1 },
    { 1128,   280, DIR_KEEP,  0,  -1 },
    { 1128,     0, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_07_6 = { s_Steps_Lumina_07_6, ARRAY_COUNT(s_Steps_Lumina_07_6) };

static const NpcMoveStep s_Steps_Lumina_07_7[] = {
    {  616,   656, DIR_KEEP,  0,  -1 },
    {  616,   552, DIR_KEEP,  0,  -1 },
    {  404,   552, DIR_KEEP,  0,  -1 },
    {  404,   528, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_07_7 = { s_Steps_Lumina_07_7, ARRAY_COUNT(s_Steps_Lumina_07_7) };

static const NpcMoveStep s_Steps_Lumina_07_8[] = {
    {  288,    80, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Lumina_07_8 = { s_Steps_Lumina_07_8, ARRAY_COUNT(s_Steps_Lumina_07_8) };

static const NpcMoveStep s_Steps_Lumina_07_9[] = {
    {   44,    72, DIR_DOWN,  3,  -1 },
};
static const NpcMoves s_Moves_Lumina_07_9 = { s_Steps_Lumina_07_9, ARRAY_COUNT(s_Steps_Lumina_07_9) };

static const RouteEntry s_Route_Lumina_07_Saturday[] = {
    {  6,  0, MAP_HOME,        &s_Moves_Lumina_07_0 },
    { 10,  0, MAP_FARM,        &s_Moves_Lumina_07_1 },
    { -1, -1, MAP_VILLAGE,     &s_Moves_Lumina_07_2 },
    { -1, -1, MAP_VILLA_FRONT, &s_Moves_Lumina_07_3 },
    { -1, -1, MAP_VILLA_HALL,  &s_Moves_Lumina_07_4 },
    { 18,  0, MAP_VILLA_FRONT, &s_Moves_Lumina_07_5 },
    { -1, -1, MAP_VILLAGE,     &s_Moves_Lumina_07_6 },
    { -1, -1, MAP_FARM,        &s_Moves_Lumina_07_7 },
    { -1, -1, MAP_HOME,        &s_Moves_Lumina_07_8 },
    { 22,  0, MAP_HOME,        &s_Moves_Lumina_07_9 },
};

/* ---- Routine 8: ill in bed, the player's wife ---- */

static const NpcMoveStep s_Steps_Lumina_08_0[] = {
    {   44,    72, DIR_DOWN,  3,  -1 },
};
static const NpcMoves s_Moves_Lumina_08_0 = { s_Steps_Lumina_08_0, ARRAY_COUNT(s_Steps_Lumina_08_0) };

static const RouteEntry s_Route_Lumina_08_WifeIsIll[] = {
    {  6,  0, MAP_HOME, &s_Moves_Lumina_08_0 },
};

/* ---- Routine 9: Monday, the player's wife, while the guests from Mineral Town are here ---- */

static const NpcMoveStep s_Steps_Lumina_09_0[] = {
    {  192,   112, DIR_DOWN,  0,   5 },
    {  248,   112, DIR_DOWN,  0,   5 },
};
static const NpcMoves s_Moves_Lumina_09_0 = { s_Steps_Lumina_09_0, ARRAY_COUNT(s_Steps_Lumina_09_0) };

static const NpcMoveStep s_Steps_Lumina_09_1[] = {
    {  404,   528, DIR_KEEP,  0,  -1 },
    {  404,   552, DIR_KEEP,  0,  -1 },
    {  616,   552, DIR_KEEP,  0,  -1 },
    {  616,   656, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_09_1 = { s_Steps_Lumina_09_1, ARRAY_COUNT(s_Steps_Lumina_09_1) };

static const NpcMoveStep s_Steps_Lumina_09_2[] = {
    { 1128,     0, DIR_KEEP,  0,  -1 },
    { 1128,   280, DIR_KEEP,  0,  -1 },
    { 1120,   280, DIR_KEEP,  0,  -1 },
    { 1120,   496, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
    { 1000,   472, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_09_2 = { s_Steps_Lumina_09_2, ARRAY_COUNT(s_Steps_Lumina_09_2) };

static const NpcMoveStep s_Steps_Lumina_09_3[] = {
    {  248,   112, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_09_3 = { s_Steps_Lumina_09_3, ARRAY_COUNT(s_Steps_Lumina_09_3) };

static const NpcMoveStep s_Steps_Lumina_09_4[] = {
    { 1000,   472, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
    { 1120,   496, DIR_KEEP,  0,  -1 },
    { 1120,   280, DIR_KEEP,  0,  -1 },
    { 1128,   280, DIR_KEEP,  0,  -1 },
    { 1128,     0, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_09_4 = { s_Steps_Lumina_09_4, ARRAY_COUNT(s_Steps_Lumina_09_4) };

static const NpcMoveStep s_Steps_Lumina_09_5[] = {
    {  616,   656, DIR_KEEP,  0,  -1 },
    {  616,   552, DIR_KEEP,  0,  -1 },
    {  404,   552, DIR_KEEP,  0,  -1 },
    {  404,   528, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_09_5 = { s_Steps_Lumina_09_5, ARRAY_COUNT(s_Steps_Lumina_09_5) };

static const NpcMoveStep s_Steps_Lumina_09_6[] = {
    {  288,    80, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Lumina_09_6 = { s_Steps_Lumina_09_6, ARRAY_COUNT(s_Steps_Lumina_09_6) };

static const NpcMoveStep s_Steps_Lumina_09_7[] = {
    {   44,    72, DIR_DOWN,  3,  -1 },
};
static const NpcMoves s_Moves_Lumina_09_7 = { s_Steps_Lumina_09_7, ARRAY_COUNT(s_Steps_Lumina_09_7) };

static const RouteEntry s_Route_Lumina_09_Monday[] = {
    {  6,  0, MAP_HOME,    &s_Moves_Lumina_09_0 },
    { 11,  0, MAP_FARM,    &s_Moves_Lumina_09_1 },
    { -1, -1, MAP_VILLAGE, &s_Moves_Lumina_09_2 },
    { -1, -1, MAP_INN,     &s_Moves_Lumina_09_3 },
    { 18,  0, MAP_VILLAGE, &s_Moves_Lumina_09_4 },
    { -1, -1, MAP_FARM,    &s_Moves_Lumina_09_5 },
    { -1, -1, MAP_HOME,    &s_Moves_Lumina_09_6 },
    { 22,  0, MAP_HOME,    &s_Moves_Lumina_09_7 },
};

/* ---- Routine 10: festival or storm, the player's wife ---- */

static const NpcMoveStep s_Steps_Lumina_10_0[] = {
    {  192,   112, DIR_DOWN,  0,   5 },
    {  248,   112, DIR_DOWN,  0,   5 },
};
static const NpcMoves s_Moves_Lumina_10_0 = { s_Steps_Lumina_10_0, ARRAY_COUNT(s_Steps_Lumina_10_0) };

static const NpcMoveStep s_Steps_Lumina_10_1[] = {
    {  288,    80, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Lumina_10_1 = { s_Steps_Lumina_10_1, ARRAY_COUNT(s_Steps_Lumina_10_1) };

static const NpcMoveStep s_Steps_Lumina_10_2[] = {
    {  192,   112, DIR_DOWN,  0,   5 },
    {  248,   112, DIR_DOWN,  0,   5 },
};
static const NpcMoves s_Moves_Lumina_10_2 = { s_Steps_Lumina_10_2, ARRAY_COUNT(s_Steps_Lumina_10_2) };

static const NpcMoveStep s_Steps_Lumina_10_3[] = {
    {   44,    72, DIR_DOWN,  3,  -1 },
};
static const NpcMoves s_Moves_Lumina_10_3 = { s_Steps_Lumina_10_3, ARRAY_COUNT(s_Steps_Lumina_10_3) };

static const RouteEntry s_Route_Lumina_10_FestivalOrStorm[] = {
    {  6,  0, MAP_HOME, &s_Moves_Lumina_10_0 },
    { 12,  0, MAP_HOME, &s_Moves_Lumina_10_1 },
    { 19,  0, MAP_HOME, &s_Moves_Lumina_10_2 },
    { 22,  0, MAP_HOME, &s_Moves_Lumina_10_3 },
};

/* ---- Routine 11: any day, dry, married to Rock ---- */

static const NpcMoveStep s_Steps_Lumina_11_0[] = {
    {  176,   128, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_11_0 = { s_Steps_Lumina_11_0, ARRAY_COUNT(s_Steps_Lumina_11_0) };

static const NpcMoveStep s_Steps_Lumina_11_1[] = {
    {  256,   192, DIR_KEEP,  0,  -1 },
    {  256,   208, DIR_KEEP,  0,  -1 },
    {  300,   208, DIR_KEEP,  0,  -1 },
    {  300,   304, DIR_KEEP,  0,  -1 },
    {  256,   304, DIR_KEEP,  0,  -1 },
    {  256,   656, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_11_1 = { s_Steps_Lumina_11_1, ARRAY_COUNT(s_Steps_Lumina_11_1) };

static const NpcMoveStep s_Steps_Lumina_11_2[] = {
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
static const NpcMoves s_Moves_Lumina_11_2 = { s_Steps_Lumina_11_2, ARRAY_COUNT(s_Steps_Lumina_11_2) };

static const NpcMoveStep s_Steps_Lumina_11_3[] = {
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
    {  192,   192, DIR_KEEP,  0,  -1 },
    {  192,   184, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_11_3 = { s_Steps_Lumina_11_3, ARRAY_COUNT(s_Steps_Lumina_11_3) };

static const NpcMoveStep s_Steps_Lumina_11_4[] = {
    {  192,   184, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Lumina_11_4 = { s_Steps_Lumina_11_4, ARRAY_COUNT(s_Steps_Lumina_11_4) };

static const NpcMoveStep s_Steps_Lumina_11_5[] = {
    {  192,   184, DIR_KEEP,  0,  -1 },
    {  192,   192, DIR_KEEP,  0,  -1 },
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
static const NpcMoves s_Moves_Lumina_11_5 = { s_Steps_Lumina_11_5, ARRAY_COUNT(s_Steps_Lumina_11_5) };

static const NpcMoveStep s_Steps_Lumina_11_6[] = {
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
    {  488,   256, DIR_KEEP,  0,  -1 },
    {  256,   256, DIR_KEEP,  0,  -1 },
    {  256,     0, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_11_6 = { s_Steps_Lumina_11_6, ARRAY_COUNT(s_Steps_Lumina_11_6) };

static const NpcMoveStep s_Steps_Lumina_11_7[] = {
    {  256,   656, DIR_KEEP,  0,  -1 },
    {  256,   304, DIR_KEEP,  0,  -1 },
    {  300,   304, DIR_KEEP,  0,  -1 },
    {  300,   208, DIR_KEEP,  0,  -1 },
    {  256,   208, DIR_KEEP,  0,  -1 },
    {  256,   192, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_11_7 = { s_Steps_Lumina_11_7, ARRAY_COUNT(s_Steps_Lumina_11_7) };

static const NpcMoveStep s_Steps_Lumina_11_8[] = {
    {  324,   232, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_11_8 = { s_Steps_Lumina_11_8, ARRAY_COUNT(s_Steps_Lumina_11_8) };

static const NpcMoveStep s_Steps_Lumina_11_9[] = {
    {  176,   128, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_11_9 = { s_Steps_Lumina_11_9, ARRAY_COUNT(s_Steps_Lumina_11_9) };

static const RouteEntry s_Route_Lumina_11_Any[] = {
    {  6,  0, MAP_LUMINA_ROOM, &s_Moves_Lumina_11_0 },
    {  8,  0, MAP_VILLA_FRONT, &s_Moves_Lumina_11_1 },
    { -1, -1, MAP_VILLAGE,     &s_Moves_Lumina_11_2 },
    { -1, -1, MAP_FOREST,      &s_Moves_Lumina_11_3 },
    { -1, -1, MAP_FOREST,      &s_Moves_Lumina_11_4 },
    { 13,  0, MAP_FOREST,      &s_Moves_Lumina_11_5 },
    { -1, -1, MAP_VILLAGE,     &s_Moves_Lumina_11_6 },
    { -1, -1, MAP_VILLA_FRONT, &s_Moves_Lumina_11_7 },
    { -1, -1, MAP_VILLA_HALL,  &s_Moves_Lumina_11_8 },
    { 20, 30, MAP_LUMINA_ROOM, &s_Moves_Lumina_11_9 },
};

/* ---- Routine 12: any day, rain or snow, married to Rock ---- */

static const NpcMoveStep s_Steps_Lumina_12_0[] = {
    {  176,   128, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_12_0 = { s_Steps_Lumina_12_0, ARRAY_COUNT(s_Steps_Lumina_12_0) };

static const NpcMoveStep s_Steps_Lumina_12_1[] = {
    {  256,   192, DIR_KEEP,  0,  -1 },
    {  256,   208, DIR_KEEP,  0,  -1 },
    {  300,   208, DIR_KEEP,  0,  -1 },
    {  300,   304, DIR_KEEP,  0,  -1 },
    {  256,   304, DIR_KEEP,  0,  -1 },
    {  256,   656, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_12_1 = { s_Steps_Lumina_12_1, ARRAY_COUNT(s_Steps_Lumina_12_1) };

static const NpcMoveStep s_Steps_Lumina_12_2[] = {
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
    { 1000,   496, DIR_KEEP,  0,  -1 },
    { 1000,   472, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_12_2 = { s_Steps_Lumina_12_2, ARRAY_COUNT(s_Steps_Lumina_12_2) };

static const NpcMoveStep s_Steps_Lumina_12_3[] = {
    {  248,   112, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_12_3 = { s_Steps_Lumina_12_3, ARRAY_COUNT(s_Steps_Lumina_12_3) };

static const NpcMoveStep s_Steps_Lumina_12_4[] = {
    {  256,   192, DIR_KEEP,  0,  -1 },
    {  256,   208, DIR_KEEP,  0,  -1 },
    {  300,   208, DIR_KEEP,  0,  -1 },
    {  300,   304, DIR_KEEP,  0,  -1 },
    {  256,   304, DIR_KEEP,  0,  -1 },
    {  256,   656, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_12_4 = { s_Steps_Lumina_12_4, ARRAY_COUNT(s_Steps_Lumina_12_4) };

static const NpcMoveStep s_Steps_Lumina_12_5[] = {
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
static const NpcMoves s_Moves_Lumina_12_5 = { s_Steps_Lumina_12_5, ARRAY_COUNT(s_Steps_Lumina_12_5) };

static const NpcMoveStep s_Steps_Lumina_12_6[] = {
    {  256,   656, DIR_KEEP,  0,  -1 },
    {  256,   304, DIR_KEEP,  0,  -1 },
    {  300,   304, DIR_KEEP,  0,  -1 },
    {  300,   208, DIR_KEEP,  0,  -1 },
    {  256,   208, DIR_KEEP,  0,  -1 },
    {  256,   192, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_12_6 = { s_Steps_Lumina_12_6, ARRAY_COUNT(s_Steps_Lumina_12_6) };

static const NpcMoveStep s_Steps_Lumina_12_7[] = {
    {  324,   232, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_12_7 = { s_Steps_Lumina_12_7, ARRAY_COUNT(s_Steps_Lumina_12_7) };

static const NpcMoveStep s_Steps_Lumina_12_8[] = {
    {  176,   128, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_12_8 = { s_Steps_Lumina_12_8, ARRAY_COUNT(s_Steps_Lumina_12_8) };

static const RouteEntry s_Route_Lumina_12_Any[] = {
    {  6,  0, MAP_LUMINA_ROOM, &s_Moves_Lumina_12_0 },
    {  8,  0, MAP_VILLA_FRONT, &s_Moves_Lumina_12_1 },
    { -1, -1, MAP_VILLAGE,     &s_Moves_Lumina_12_2 },
    { -1, -1, MAP_INN,         &s_Moves_Lumina_12_3 },
    { 13,  0, MAP_VILLA_FRONT, &s_Moves_Lumina_12_4 },
    { -1, -1, MAP_VILLAGE,     &s_Moves_Lumina_12_5 },
    { -1, -1, MAP_VILLA_FRONT, &s_Moves_Lumina_12_6 },
    { -1, -1, MAP_VILLA_HALL,  &s_Moves_Lumina_12_7 },
    { 20, 30, MAP_LUMINA_ROOM, &s_Moves_Lumina_12_8 },
};

/* ---- Routine 13: Saturday, dry, married to Rock ---- */

static const NpcMoveStep s_Steps_Lumina_13_0[] = {
    {  176,   128, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_13_0 = { s_Steps_Lumina_13_0, ARRAY_COUNT(s_Steps_Lumina_13_0) };

static const NpcMoveStep s_Steps_Lumina_13_1[] = {
    {  256,   192, DIR_KEEP,  0,  -1 },
    {  256,   208, DIR_KEEP,  0,  -1 },
    {  300,   208, DIR_KEEP,  0,  -1 },
    {  300,   304, DIR_KEEP,  0,  -1 },
    {  256,   304, DIR_KEEP,  0,  -1 },
    {  256,   656, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_13_1 = { s_Steps_Lumina_13_1, ARRAY_COUNT(s_Steps_Lumina_13_1) };

static const NpcMoveStep s_Steps_Lumina_13_2[] = {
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
static const NpcMoves s_Moves_Lumina_13_2 = { s_Steps_Lumina_13_2, ARRAY_COUNT(s_Steps_Lumina_13_2) };

static const NpcMoveStep s_Steps_Lumina_13_3[] = {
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
static const NpcMoves s_Moves_Lumina_13_3 = { s_Steps_Lumina_13_3, ARRAY_COUNT(s_Steps_Lumina_13_3) };

static const NpcMoveStep s_Steps_Lumina_13_4[] = {
    {  256,     0, DIR_KEEP,  0,  -1 },
    {  256,   456, DIR_KEEP,  0,  -1 },
    {  288,   456, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_13_4 = { s_Steps_Lumina_13_4, ARRAY_COUNT(s_Steps_Lumina_13_4) };

static const NpcMoveStep s_Steps_Lumina_13_5[] = {
    {  288,   456, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_13_5 = { s_Steps_Lumina_13_5, ARRAY_COUNT(s_Steps_Lumina_13_5) };

static const NpcMoveStep s_Steps_Lumina_13_6[] = {
    {  288,   456, DIR_KEEP,  0,  -1 },
    {  256,   456, DIR_KEEP,  0,  -1 },
    {  256,     0, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_13_6 = { s_Steps_Lumina_13_6, ARRAY_COUNT(s_Steps_Lumina_13_6) };

static const NpcMoveStep s_Steps_Lumina_13_7[] = {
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
static const NpcMoves s_Moves_Lumina_13_7 = { s_Steps_Lumina_13_7, ARRAY_COUNT(s_Steps_Lumina_13_7) };

static const NpcMoveStep s_Steps_Lumina_13_8[] = {
    {  656,   608, DIR_KEEP,  0,  -1 },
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
static const NpcMoves s_Moves_Lumina_13_8 = { s_Steps_Lumina_13_8, ARRAY_COUNT(s_Steps_Lumina_13_8) };

static const NpcMoveStep s_Steps_Lumina_13_9[] = {
    {  256,   656, DIR_KEEP,  0,  -1 },
    {  256,   304, DIR_KEEP,  0,  -1 },
    {  300,   304, DIR_KEEP,  0,  -1 },
    {  300,   208, DIR_KEEP,  0,  -1 },
    {  256,   208, DIR_KEEP,  0,  -1 },
    {  256,   192, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_13_9 = { s_Steps_Lumina_13_9, ARRAY_COUNT(s_Steps_Lumina_13_9) };

static const NpcMoveStep s_Steps_Lumina_13_10[] = {
    {  324,   232, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_13_10 = { s_Steps_Lumina_13_10, ARRAY_COUNT(s_Steps_Lumina_13_10) };

static const NpcMoveStep s_Steps_Lumina_13_11[] = {
    {  176,   128, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_13_11 = { s_Steps_Lumina_13_11, ARRAY_COUNT(s_Steps_Lumina_13_11) };

static const RouteEntry s_Route_Lumina_13_Saturday[] = {
    {  6,  0, MAP_LUMINA_ROOM, &s_Moves_Lumina_13_0 },
    {  8,  0, MAP_VILLA_FRONT, &s_Moves_Lumina_13_1 },
    { -1, -1, MAP_VILLAGE,     &s_Moves_Lumina_13_2 },
    { -1, -1, MAP_BEACH_ROAD,  &s_Moves_Lumina_13_3 },
    { -1, -1, MAP_BEACH,       &s_Moves_Lumina_13_4 },
    { -1, -1, MAP_BEACH,       &s_Moves_Lumina_13_5 },
    { 13,  0, MAP_BEACH,       &s_Moves_Lumina_13_6 },
    { -1, -1, MAP_BEACH_ROAD,  &s_Moves_Lumina_13_7 },
    { -1, -1, MAP_VILLAGE,     &s_Moves_Lumina_13_8 },
    { -1, -1, MAP_VILLA_FRONT, &s_Moves_Lumina_13_9 },
    { -1, -1, MAP_VILLA_HALL,  &s_Moves_Lumina_13_10 },
    { 20, 30, MAP_LUMINA_ROOM, &s_Moves_Lumina_13_11 },
};

/* ---- Routine 14: Saturday, rain or snow, married to Rock ---- */

static const NpcMoveStep s_Steps_Lumina_14_0[] = {
    {  176,   128, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_14_0 = { s_Steps_Lumina_14_0, ARRAY_COUNT(s_Steps_Lumina_14_0) };

static const NpcMoveStep s_Steps_Lumina_14_1[] = {
    {  256,   192, DIR_KEEP,  0,  -1 },
    {  256,   208, DIR_KEEP,  0,  -1 },
    {  300,   208, DIR_KEEP,  0,  -1 },
    {  300,   304, DIR_KEEP,  0,  -1 },
    {  256,   304, DIR_KEEP,  0,  -1 },
    {  256,   656, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_14_1 = { s_Steps_Lumina_14_1, ARRAY_COUNT(s_Steps_Lumina_14_1) };

static const NpcMoveStep s_Steps_Lumina_14_2[] = {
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
    { 1000,   496, DIR_KEEP,  0,  -1 },
    { 1000,   472, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_14_2 = { s_Steps_Lumina_14_2, ARRAY_COUNT(s_Steps_Lumina_14_2) };

static const NpcMoveStep s_Steps_Lumina_14_3[] = {
    {  248,   112, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_14_3 = { s_Steps_Lumina_14_3, ARRAY_COUNT(s_Steps_Lumina_14_3) };

static const NpcMoveStep s_Steps_Lumina_14_4[] = {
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
static const NpcMoves s_Moves_Lumina_14_4 = { s_Steps_Lumina_14_4, ARRAY_COUNT(s_Steps_Lumina_14_4) };

static const NpcMoveStep s_Steps_Lumina_14_5[] = {
    {  256,   656, DIR_KEEP,  0,  -1 },
    {  256,   304, DIR_KEEP,  0,  -1 },
    {  300,   304, DIR_KEEP,  0,  -1 },
    {  300,   208, DIR_KEEP,  0,  -1 },
    {  256,   208, DIR_KEEP,  0,  -1 },
    {  256,   192, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_14_5 = { s_Steps_Lumina_14_5, ARRAY_COUNT(s_Steps_Lumina_14_5) };

static const NpcMoveStep s_Steps_Lumina_14_6[] = {
    {  324,   232, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_14_6 = { s_Steps_Lumina_14_6, ARRAY_COUNT(s_Steps_Lumina_14_6) };

static const NpcMoveStep s_Steps_Lumina_14_7[] = {
    {  176,   128, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_14_7 = { s_Steps_Lumina_14_7, ARRAY_COUNT(s_Steps_Lumina_14_7) };

static const RouteEntry s_Route_Lumina_14_Saturday[] = {
    {  6,  0, MAP_LUMINA_ROOM, &s_Moves_Lumina_14_0 },
    {  8,  0, MAP_VILLA_FRONT, &s_Moves_Lumina_14_1 },
    { -1, -1, MAP_VILLAGE,     &s_Moves_Lumina_14_2 },
    { -1, -1, MAP_INN,         &s_Moves_Lumina_14_3 },
    { 13,  0, MAP_VILLAGE,     &s_Moves_Lumina_14_4 },
    { -1, -1, MAP_VILLA_FRONT, &s_Moves_Lumina_14_5 },
    { -1, -1, MAP_VILLA_HALL,  &s_Moves_Lumina_14_6 },
    { 20, 30, MAP_LUMINA_ROOM, &s_Moves_Lumina_14_7 },
};

/* ---- Routine 15: Monday, married to Rock, while the guests from Mineral Town are here ---- */

static const NpcMoveStep s_Steps_Lumina_15_0[] = {
    {  176,   128, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_15_0 = { s_Steps_Lumina_15_0, ARRAY_COUNT(s_Steps_Lumina_15_0) };

static const NpcMoveStep s_Steps_Lumina_15_1[] = {
    {  324,   232, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_15_1 = { s_Steps_Lumina_15_1, ARRAY_COUNT(s_Steps_Lumina_15_1) };

static const NpcMoveStep s_Steps_Lumina_15_2[] = {
    {  176,   128, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_15_2 = { s_Steps_Lumina_15_2, ARRAY_COUNT(s_Steps_Lumina_15_2) };

static const RouteEntry s_Route_Lumina_15_Monday[] = {
    {  6,  0, MAP_LUMINA_ROOM, &s_Moves_Lumina_15_0 },
    { 11,  0, MAP_VILLA_HALL,  &s_Moves_Lumina_15_1 },
    { 18,  0, MAP_LUMINA_ROOM, &s_Moves_Lumina_15_2 },
};

/* ---- Routine 16: festival or storm, married to Rock ---- */

static const NpcMoveStep s_Steps_Lumina_16_0[] = {
    {  176,   128, DIR_LEFT,  0,  -1 },
};
static const NpcMoves s_Moves_Lumina_16_0 = { s_Steps_Lumina_16_0, ARRAY_COUNT(s_Steps_Lumina_16_0) };

static const RouteEntry s_Route_Lumina_16_FestivalOrStorm[] = {
    {  6,  0, MAP_LUMINA_ROOM, &s_Moves_Lumina_16_0 },
};

extern const ScheduleVariant s_Schedule_Lumina[] = {
    { s_Route_Lumina_00_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_DRY, SCHED_NORMAL,           SCHED_FLAG_ANY,          ARRAY_COUNT(s_Route_Lumina_00_Any) },
    { s_Route_Lumina_01_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_WET, SCHED_NORMAL,           SCHED_FLAG_ANY,          ARRAY_COUNT(s_Route_Lumina_01_Any) },
    { s_Route_Lumina_02_Saturday,        SCHED_DAY_SATURDAY,          SCHED_WEATHER_DRY, SCHED_NORMAL,           SCHED_FLAG_ANY,          ARRAY_COUNT(s_Route_Lumina_02_Saturday) },
    { s_Route_Lumina_03_Saturday,        SCHED_DAY_SATURDAY,          SCHED_WEATHER_WET, SCHED_NORMAL,           SCHED_FLAG_ANY,          ARRAY_COUNT(s_Route_Lumina_03_Saturday) },
    { s_Route_Lumina_04_Monday,          SCHED_DAY_MONDAY,            SCHED_WEATHER_ANY, SCHED_NORMAL,           SCHED_FLAG_MINERAL_TOWN, ARRAY_COUNT(s_Route_Lumina_04_Monday) },
    { s_Route_Lumina_05_FestivalOrStorm, SCHED_DAY_FESTIVAL_OR_STORM, SCHED_WEATHER_ANY, SCHED_NORMAL,           SCHED_FLAG_ANY,          ARRAY_COUNT(s_Route_Lumina_05_FestivalOrStorm) },
    { s_Route_Lumina_06_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_ANY, SCHED_PLAYERS_WIFE,     SCHED_FLAG_ANY,          ARRAY_COUNT(s_Route_Lumina_06_Any) },
    { s_Route_Lumina_07_Saturday,        SCHED_DAY_SATURDAY,          SCHED_WEATHER_ANY, SCHED_PLAYERS_WIFE,     SCHED_FLAG_ANY,          ARRAY_COUNT(s_Route_Lumina_07_Saturday) },
    { s_Route_Lumina_08_WifeIsIll,       SCHED_DAY_LUMINA_ILL,        SCHED_WEATHER_ANY, SCHED_PLAYERS_WIFE,     SCHED_FLAG_ANY,          ARRAY_COUNT(s_Route_Lumina_08_WifeIsIll) },
    { s_Route_Lumina_09_Monday,          SCHED_DAY_MONDAY,            SCHED_WEATHER_ANY, SCHED_PLAYERS_WIFE,     SCHED_FLAG_MINERAL_TOWN, ARRAY_COUNT(s_Route_Lumina_09_Monday) },
    { s_Route_Lumina_10_FestivalOrStorm, SCHED_DAY_FESTIVAL_OR_STORM, SCHED_WEATHER_ANY, SCHED_PLAYERS_WIFE,     SCHED_FLAG_ANY,          ARRAY_COUNT(s_Route_Lumina_10_FestivalOrStorm) },
    { s_Route_Lumina_11_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_DRY, SCHED_LUMINA_WITH_ROCK, SCHED_FLAG_ANY,          ARRAY_COUNT(s_Route_Lumina_11_Any) },
    { s_Route_Lumina_12_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_WET, SCHED_LUMINA_WITH_ROCK, SCHED_FLAG_ANY,          ARRAY_COUNT(s_Route_Lumina_12_Any) },
    { s_Route_Lumina_13_Saturday,        SCHED_DAY_SATURDAY,          SCHED_WEATHER_DRY, SCHED_LUMINA_WITH_ROCK, SCHED_FLAG_ANY,          ARRAY_COUNT(s_Route_Lumina_13_Saturday) },
    { s_Route_Lumina_14_Saturday,        SCHED_DAY_SATURDAY,          SCHED_WEATHER_WET, SCHED_LUMINA_WITH_ROCK, SCHED_FLAG_ANY,          ARRAY_COUNT(s_Route_Lumina_14_Saturday) },
    { s_Route_Lumina_15_Monday,          SCHED_DAY_MONDAY,            SCHED_WEATHER_ANY, SCHED_LUMINA_WITH_ROCK, SCHED_FLAG_MINERAL_TOWN, ARRAY_COUNT(s_Route_Lumina_15_Monday) },
    { s_Route_Lumina_16_FestivalOrStorm, SCHED_DAY_FESTIVAL_OR_STORM, SCHED_WEATHER_ANY, SCHED_LUMINA_WITH_ROCK, SCHED_FLAG_ANY,          ARRAY_COUNT(s_Route_Lumina_16_FestivalOrStorm) },
    { NULL },
};
