/*
 * Schedule of Gustafa (ENTITY_GUSTAFA, 0x18); see include/game/human_npc.h.
 */

#include "game/human_npc.h"

/* ---- Routine 0: any day ---- */

static const NpcMoveStep s_Steps_Gustafa_00_0[] = {
    {   72,   120, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_Gustafa_00_0 = { s_Steps_Gustafa_00_0, ARRAY_COUNT(s_Steps_Gustafa_00_0) };

static const NpcMoveStep s_Steps_Gustafa_00_1[] = {
    { 1360,   240, DIR_KEEP,  0,  -1 },
    { 1360,   256, DIR_KEEP,  0,  -1 },
    { 1320,   256, DIR_KEEP,  0,  -1 },
    { 1320,   240, DIR_KEEP,  0,  -1 },
    { 1308,   240, DIR_KEEP,  0,  -1 },
    { 1308,   208, DIR_KEEP,  0,  -1 },
    { 1256,   208, DIR_KEEP,  0,  -1 },
    { 1256,   320, DIR_KEEP,  0,  -1 },
    { 1184,   320, DIR_KEEP,  0,  -1 },
    { 1184,   480, DIR_KEEP,  0,  -1 },
    {  840,   480, DIR_KEEP,  0,  -1 },
    {  840,   472, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Gustafa_00_1 = { s_Steps_Gustafa_00_1, ARRAY_COUNT(s_Steps_Gustafa_00_1) };

static const NpcMoveStep s_Steps_Gustafa_00_2[] = {
    {  840,   472, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Gustafa_00_2 = { s_Steps_Gustafa_00_2, ARRAY_COUNT(s_Steps_Gustafa_00_2) };

static const NpcMoveStep s_Steps_Gustafa_00_3[] = {
    {  840,   472, DIR_KEEP,  0,  -1 },
    {  840,   480, DIR_KEEP,  0,  -1 },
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
static const NpcMoves s_Moves_Gustafa_00_3 = { s_Steps_Gustafa_00_3, ARRAY_COUNT(s_Steps_Gustafa_00_3) };

static const NpcMoveStep s_Steps_Gustafa_00_4[] = {
    {  656,   608, DIR_KEEP,  0,  -1 },
    {  656,   440, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Gustafa_00_4 = { s_Steps_Gustafa_00_4, ARRAY_COUNT(s_Steps_Gustafa_00_4) };

static const NpcMoveStep s_Steps_Gustafa_00_5[] = {
    {   40,   128, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Gustafa_00_5 = { s_Steps_Gustafa_00_5, ARRAY_COUNT(s_Steps_Gustafa_00_5) };

static const NpcMoveStep s_Steps_Gustafa_00_6[] = {
    {  656,   440, DIR_KEEP,  0,  -1 },
    {  656,   496, DIR_KEEP,  0,  -1 },
    { 1120,   496, DIR_KEEP,  0,  -1 },
    { 1120,   280, DIR_KEEP,  0,  -1 },
    { 1296,   280, DIR_KEEP,  0,  -1 },
    { 1296,   608, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Gustafa_00_6 = { s_Steps_Gustafa_00_6, ARRAY_COUNT(s_Steps_Gustafa_00_6) };

static const NpcMoveStep s_Steps_Gustafa_00_7[] = {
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
    { 1184,   320, DIR_KEEP,  0,  -1 },
    { 1256,   320, DIR_KEEP,  0,  -1 },
    { 1256,   208, DIR_KEEP,  0,  -1 },
    { 1308,   208, DIR_KEEP,  0,  -1 },
    { 1308,   240, DIR_KEEP,  0,  -1 },
    { 1320,   240, DIR_KEEP,  0,  -1 },
    { 1320,   256, DIR_KEEP,  0,  -1 },
    { 1360,   256, DIR_KEEP,  0,  -1 },
    { 1360,   240, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Gustafa_00_7 = { s_Steps_Gustafa_00_7, ARRAY_COUNT(s_Steps_Gustafa_00_7) };

static const NpcMoveStep s_Steps_Gustafa_00_8[] = {
    {   72,   120, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_Gustafa_00_8 = { s_Steps_Gustafa_00_8, ARRAY_COUNT(s_Steps_Gustafa_00_8) };

static const RouteEntry s_Route_Gustafa_00_Any[] = {
    {  6,  0, MAP_GUSTAFA_HOUSE, &s_Moves_Gustafa_00_0 },
    {  8,  0, MAP_BEACH_ROAD,    &s_Moves_Gustafa_00_1 },
    { -1, -1, MAP_BEACH_ROAD,    &s_Moves_Gustafa_00_2 },
    { 17,  0, MAP_BEACH_ROAD,    &s_Moves_Gustafa_00_3 },
    { -1, -1, MAP_VILLAGE,       &s_Moves_Gustafa_00_4 },
    { -1, -1, MAP_BLUE_BAR,      &s_Moves_Gustafa_00_5 },
    { 22,  0, MAP_VILLAGE,       &s_Moves_Gustafa_00_6 },
    { -1, -1, MAP_BEACH_ROAD,    &s_Moves_Gustafa_00_7 },
    { -1, -1, MAP_GUSTAFA_HOUSE, &s_Moves_Gustafa_00_8 },
};

/* ---- Routine 1: Tuesday ---- */

static const NpcMoveStep s_Steps_Gustafa_01_0[] = {
    {   72,   120, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_Gustafa_01_0 = { s_Steps_Gustafa_01_0, ARRAY_COUNT(s_Steps_Gustafa_01_0) };

static const NpcMoveStep s_Steps_Gustafa_01_1[] = {
    { 1360,   240, DIR_KEEP,  0,  -1 },
    { 1360,   256, DIR_KEEP,  0,  -1 },
    { 1320,   256, DIR_KEEP,  0,  -1 },
    { 1320,   240, DIR_KEEP,  0,  -1 },
    { 1308,   240, DIR_KEEP,  0,  -1 },
    { 1308,   208, DIR_KEEP,  0,  -1 },
    { 1256,   208, DIR_KEEP,  0,  -1 },
    { 1256,   320, DIR_KEEP,  0,  -1 },
    { 1184,   320, DIR_KEEP,  0,  -1 },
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
static const NpcMoves s_Moves_Gustafa_01_1 = { s_Steps_Gustafa_01_1, ARRAY_COUNT(s_Steps_Gustafa_01_1) };

static const NpcMoveStep s_Steps_Gustafa_01_2[] = {
    { 1296,   608, DIR_KEEP,  0,  -1 },
    { 1296,   280, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1544,   296, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Gustafa_01_2 = { s_Steps_Gustafa_01_2, ARRAY_COUNT(s_Steps_Gustafa_01_2) };

static const NpcMoveStep s_Steps_Gustafa_01_3[] = {
    {  -16,   296, DIR_KEEP,  0,  -1 },
    {  112,   296, DIR_KEEP,  0,  -1 },
    {  112,   264, DIR_KEEP,  0,  -1 },
    {  608,   264, DIR_KEEP,  0,  -1 },
    {  608,   280, DIR_KEEP,  0,  -1 },
    {  728,   280, DIR_KEEP,  0,  -1 },
    {  728,   192, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Gustafa_01_3 = { s_Steps_Gustafa_01_3, ARRAY_COUNT(s_Steps_Gustafa_01_3) };

static const NpcMoveStep s_Steps_Gustafa_01_4[] = {
    {  728,   192, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Gustafa_01_4 = { s_Steps_Gustafa_01_4, ARRAY_COUNT(s_Steps_Gustafa_01_4) };

static const NpcMoveStep s_Steps_Gustafa_01_5[] = {
    {  728,   192, DIR_KEEP,  0,  -1 },
    {  728,   280, DIR_KEEP,  0,  -1 },
    {  608,   280, DIR_KEEP,  0,  -1 },
    {  608,   264, DIR_KEEP,  0,  -1 },
    {  112,   264, DIR_KEEP,  0,  -1 },
    {  112,   296, DIR_KEEP,  0,  -1 },
    {  -16,   296, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Gustafa_01_5 = { s_Steps_Gustafa_01_5, ARRAY_COUNT(s_Steps_Gustafa_01_5) };

static const NpcMoveStep s_Steps_Gustafa_01_6[] = {
    { 1544,   296, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1296,   280, DIR_KEEP,  0,  -1 },
    { 1296,   608, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Gustafa_01_6 = { s_Steps_Gustafa_01_6, ARRAY_COUNT(s_Steps_Gustafa_01_6) };

static const NpcMoveStep s_Steps_Gustafa_01_7[] = {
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
    { 1184,   320, DIR_KEEP,  0,  -1 },
    { 1256,   320, DIR_KEEP,  0,  -1 },
    { 1256,   208, DIR_KEEP,  0,  -1 },
    { 1308,   208, DIR_KEEP,  0,  -1 },
    { 1308,   240, DIR_KEEP,  0,  -1 },
    { 1320,   240, DIR_KEEP,  0,  -1 },
    { 1320,   256, DIR_KEEP,  0,  -1 },
    { 1360,   256, DIR_KEEP,  0,  -1 },
    { 1360,   240, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Gustafa_01_7 = { s_Steps_Gustafa_01_7, ARRAY_COUNT(s_Steps_Gustafa_01_7) };

static const NpcMoveStep s_Steps_Gustafa_01_8[] = {
    {   72,   120, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_Gustafa_01_8 = { s_Steps_Gustafa_01_8, ARRAY_COUNT(s_Steps_Gustafa_01_8) };

static const RouteEntry s_Route_Gustafa_01_Tuesday[] = {
    {  6,  0, MAP_GUSTAFA_HOUSE, &s_Moves_Gustafa_01_0 },
    {  8,  0, MAP_BEACH_ROAD,    &s_Moves_Gustafa_01_1 },
    { -1, -1, MAP_VILLAGE,       &s_Moves_Gustafa_01_2 },
    { -1, -1, MAP_VESTA_FARM,    &s_Moves_Gustafa_01_3 },
    { -1, -1, MAP_VESTA_FARM,    &s_Moves_Gustafa_01_4 },
    { 17,  0, MAP_VESTA_FARM,    &s_Moves_Gustafa_01_5 },
    { -1, -1, MAP_VILLAGE,       &s_Moves_Gustafa_01_6 },
    { -1, -1, MAP_BEACH_ROAD,    &s_Moves_Gustafa_01_7 },
    { -1, -1, MAP_GUSTAFA_HOUSE, &s_Moves_Gustafa_01_8 },
};

/* ---- Routine 2: festival or storm ---- */

static const NpcMoveStep s_Steps_Gustafa_02_0[] = {
    {   72,   120, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_Gustafa_02_0 = { s_Steps_Gustafa_02_0, ARRAY_COUNT(s_Steps_Gustafa_02_0) };

static const RouteEntry s_Route_Gustafa_02_FestivalOrStorm[] = {
    { -1, -1, MAP_GUSTAFA_HOUSE, &s_Moves_Gustafa_02_0 },
};

/* ---- Routine 3: any day, married to Nami ---- */

static const NpcMoveStep s_Steps_Gustafa_03_0[] = {
    {   72,   120, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_Gustafa_03_0 = { s_Steps_Gustafa_03_0, ARRAY_COUNT(s_Steps_Gustafa_03_0) };

static const NpcMoveStep s_Steps_Gustafa_03_1[] = {
    { 1360,   240, DIR_KEEP,  0,  -1 },
    { 1360,   256, DIR_KEEP,  0,  -1 },
    { 1320,   256, DIR_KEEP,  0,  -1 },
    { 1320,   240, DIR_KEEP,  0,  -1 },
    { 1308,   240, DIR_KEEP,  0,  -1 },
    { 1308,   208, DIR_KEEP,  0,  -1 },
    { 1256,   208, DIR_KEEP,  0,  -1 },
    { 1256,   320, DIR_KEEP,  0,  -1 },
    { 1184,   320, DIR_KEEP,  0,  -1 },
    { 1184,   480, DIR_KEEP,  0,  -1 },
    {  840,   480, DIR_KEEP,  0,  -1 },
    {  840,   472, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Gustafa_03_1 = { s_Steps_Gustafa_03_1, ARRAY_COUNT(s_Steps_Gustafa_03_1) };

static const NpcMoveStep s_Steps_Gustafa_03_2[] = {
    {  840,   472, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Gustafa_03_2 = { s_Steps_Gustafa_03_2, ARRAY_COUNT(s_Steps_Gustafa_03_2) };

static const NpcMoveStep s_Steps_Gustafa_03_3[] = {
    {  840,   472, DIR_KEEP,  0,  -1 },
    {  840,   480, DIR_KEEP,  0,  -1 },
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
static const NpcMoves s_Moves_Gustafa_03_3 = { s_Steps_Gustafa_03_3, ARRAY_COUNT(s_Steps_Gustafa_03_3) };

static const NpcMoveStep s_Steps_Gustafa_03_4[] = {
    {  656,   608, DIR_KEEP,  0,  -1 },
    {  656,   440, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Gustafa_03_4 = { s_Steps_Gustafa_03_4, ARRAY_COUNT(s_Steps_Gustafa_03_4) };

static const NpcMoveStep s_Steps_Gustafa_03_5[] = {
    {   40,   128, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Gustafa_03_5 = { s_Steps_Gustafa_03_5, ARRAY_COUNT(s_Steps_Gustafa_03_5) };

static const NpcMoveStep s_Steps_Gustafa_03_6[] = {
    {  656,   440, DIR_KEEP,  0,  -1 },
    {  656,   496, DIR_KEEP,  0,  -1 },
    { 1120,   496, DIR_KEEP,  0,  -1 },
    { 1120,   280, DIR_KEEP,  0,  -1 },
    { 1296,   280, DIR_KEEP,  0,  -1 },
    { 1296,   608, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Gustafa_03_6 = { s_Steps_Gustafa_03_6, ARRAY_COUNT(s_Steps_Gustafa_03_6) };

static const NpcMoveStep s_Steps_Gustafa_03_7[] = {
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
    { 1184,   320, DIR_KEEP,  0,  -1 },
    { 1256,   320, DIR_KEEP,  0,  -1 },
    { 1256,   208, DIR_KEEP,  0,  -1 },
    { 1308,   208, DIR_KEEP,  0,  -1 },
    { 1308,   240, DIR_KEEP,  0,  -1 },
    { 1320,   240, DIR_KEEP,  0,  -1 },
    { 1320,   256, DIR_KEEP,  0,  -1 },
    { 1360,   256, DIR_KEEP,  0,  -1 },
    { 1360,   240, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Gustafa_03_7 = { s_Steps_Gustafa_03_7, ARRAY_COUNT(s_Steps_Gustafa_03_7) };

static const NpcMoveStep s_Steps_Gustafa_03_8[] = {
    {   72,   120, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_Gustafa_03_8 = { s_Steps_Gustafa_03_8, ARRAY_COUNT(s_Steps_Gustafa_03_8) };

static const RouteEntry s_Route_Gustafa_03_Any[] = {
    {  6,  0, MAP_GUSTAFA_HOUSE, &s_Moves_Gustafa_03_0 },
    {  8,  0, MAP_BEACH_ROAD,    &s_Moves_Gustafa_03_1 },
    { -1, -1, MAP_BEACH_ROAD,    &s_Moves_Gustafa_03_2 },
    { 17,  0, MAP_BEACH_ROAD,    &s_Moves_Gustafa_03_3 },
    { -1, -1, MAP_VILLAGE,       &s_Moves_Gustafa_03_4 },
    { -1, -1, MAP_BLUE_BAR,      &s_Moves_Gustafa_03_5 },
    { 22,  0, MAP_VILLAGE,       &s_Moves_Gustafa_03_6 },
    { -1, -1, MAP_BEACH_ROAD,    &s_Moves_Gustafa_03_7 },
    { -1, -1, MAP_GUSTAFA_HOUSE, &s_Moves_Gustafa_03_8 },
};

/* ---- Routine 4: Tuesday, married to Nami ---- */

static const NpcMoveStep s_Steps_Gustafa_04_0[] = {
    {   72,   120, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_Gustafa_04_0 = { s_Steps_Gustafa_04_0, ARRAY_COUNT(s_Steps_Gustafa_04_0) };

static const NpcMoveStep s_Steps_Gustafa_04_1[] = {
    { 1360,   240, DIR_KEEP,  0,  -1 },
    { 1360,   256, DIR_KEEP,  0,  -1 },
    { 1320,   256, DIR_KEEP,  0,  -1 },
    { 1320,   240, DIR_KEEP,  0,  -1 },
    { 1308,   240, DIR_KEEP,  0,  -1 },
    { 1308,   208, DIR_KEEP,  0,  -1 },
    { 1256,   208, DIR_KEEP,  0,  -1 },
    { 1256,   320, DIR_KEEP,  0,  -1 },
    { 1184,   320, DIR_KEEP,  0,  -1 },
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
static const NpcMoves s_Moves_Gustafa_04_1 = { s_Steps_Gustafa_04_1, ARRAY_COUNT(s_Steps_Gustafa_04_1) };

static const NpcMoveStep s_Steps_Gustafa_04_2[] = {
    { 1296,   608, DIR_KEEP,  0,  -1 },
    { 1296,   280, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1544,   296, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Gustafa_04_2 = { s_Steps_Gustafa_04_2, ARRAY_COUNT(s_Steps_Gustafa_04_2) };

static const NpcMoveStep s_Steps_Gustafa_04_3[] = {
    {  -16,   296, DIR_KEEP,  0,  -1 },
    {  112,   296, DIR_KEEP,  0,  -1 },
    {  112,   264, DIR_KEEP,  0,  -1 },
    {  608,   264, DIR_KEEP,  0,  -1 },
    {  608,   280, DIR_KEEP,  0,  -1 },
    {  728,   280, DIR_KEEP,  0,  -1 },
    {  728,   192, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Gustafa_04_3 = { s_Steps_Gustafa_04_3, ARRAY_COUNT(s_Steps_Gustafa_04_3) };

static const NpcMoveStep s_Steps_Gustafa_04_4[] = {
    {  728,   192, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Gustafa_04_4 = { s_Steps_Gustafa_04_4, ARRAY_COUNT(s_Steps_Gustafa_04_4) };

static const NpcMoveStep s_Steps_Gustafa_04_5[] = {
    {  728,   192, DIR_KEEP,  0,  -1 },
    {  728,   280, DIR_KEEP,  0,  -1 },
    {  608,   280, DIR_KEEP,  0,  -1 },
    {  608,   264, DIR_KEEP,  0,  -1 },
    {  112,   264, DIR_KEEP,  0,  -1 },
    {  112,   296, DIR_KEEP,  0,  -1 },
    {  -16,   296, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Gustafa_04_5 = { s_Steps_Gustafa_04_5, ARRAY_COUNT(s_Steps_Gustafa_04_5) };

static const NpcMoveStep s_Steps_Gustafa_04_6[] = {
    { 1544,   296, DIR_KEEP,  0,  -1 },
    { 1400,   296, DIR_KEEP,  0,  -1 },
    { 1400,   280, DIR_KEEP,  0,  -1 },
    { 1296,   280, DIR_KEEP,  0,  -1 },
    { 1296,   608, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Gustafa_04_6 = { s_Steps_Gustafa_04_6, ARRAY_COUNT(s_Steps_Gustafa_04_6) };

static const NpcMoveStep s_Steps_Gustafa_04_7[] = {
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
    { 1184,   320, DIR_KEEP,  0,  -1 },
    { 1256,   320, DIR_KEEP,  0,  -1 },
    { 1256,   208, DIR_KEEP,  0,  -1 },
    { 1308,   208, DIR_KEEP,  0,  -1 },
    { 1308,   240, DIR_KEEP,  0,  -1 },
    { 1320,   240, DIR_KEEP,  0,  -1 },
    { 1320,   256, DIR_KEEP,  0,  -1 },
    { 1360,   256, DIR_KEEP,  0,  -1 },
    { 1360,   240, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Gustafa_04_7 = { s_Steps_Gustafa_04_7, ARRAY_COUNT(s_Steps_Gustafa_04_7) };

static const NpcMoveStep s_Steps_Gustafa_04_8[] = {
    {   72,   120, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_Gustafa_04_8 = { s_Steps_Gustafa_04_8, ARRAY_COUNT(s_Steps_Gustafa_04_8) };

static const RouteEntry s_Route_Gustafa_04_Tuesday[] = {
    {  6,  0, MAP_GUSTAFA_HOUSE, &s_Moves_Gustafa_04_0 },
    {  8,  0, MAP_BEACH_ROAD,    &s_Moves_Gustafa_04_1 },
    { -1, -1, MAP_VILLAGE,       &s_Moves_Gustafa_04_2 },
    { -1, -1, MAP_VESTA_FARM,    &s_Moves_Gustafa_04_3 },
    { -1, -1, MAP_VESTA_FARM,    &s_Moves_Gustafa_04_4 },
    { 17,  0, MAP_VESTA_FARM,    &s_Moves_Gustafa_04_5 },
    { -1, -1, MAP_VILLAGE,       &s_Moves_Gustafa_04_6 },
    { -1, -1, MAP_BEACH_ROAD,    &s_Moves_Gustafa_04_7 },
    { -1, -1, MAP_GUSTAFA_HOUSE, &s_Moves_Gustafa_04_8 },
};

/* ---- Routine 5: festival or storm, married to Nami ---- */

static const NpcMoveStep s_Steps_Gustafa_05_0[] = {
    {   72,   120, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_Gustafa_05_0 = { s_Steps_Gustafa_05_0, ARRAY_COUNT(s_Steps_Gustafa_05_0) };

static const RouteEntry s_Route_Gustafa_05_FestivalOrStorm[] = {
    { -1, -1, MAP_GUSTAFA_HOUSE, &s_Moves_Gustafa_05_0 },
};

extern const ScheduleVariant s_Schedule_Gustafa[] = {
    { s_Route_Gustafa_00_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_ANY, SCHED_NORMAL,            SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Gustafa_00_Any) },
    { s_Route_Gustafa_01_Tuesday,         SCHED_DAY_TUESDAY,           SCHED_WEATHER_ANY, SCHED_NORMAL,            SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Gustafa_01_Tuesday) },
    { s_Route_Gustafa_02_FestivalOrStorm, SCHED_DAY_FESTIVAL_OR_STORM, SCHED_WEATHER_ANY, SCHED_NORMAL,            SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Gustafa_02_FestivalOrStorm) },
    { s_Route_Gustafa_03_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_ANY, SCHED_GUSTAFA_WITH_NAMI, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Gustafa_03_Any) },
    { s_Route_Gustafa_04_Tuesday,         SCHED_DAY_TUESDAY,           SCHED_WEATHER_ANY, SCHED_GUSTAFA_WITH_NAMI, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Gustafa_04_Tuesday) },
    { s_Route_Gustafa_05_FestivalOrStorm, SCHED_DAY_FESTIVAL_OR_STORM, SCHED_WEATHER_ANY, SCHED_GUSTAFA_WITH_NAMI, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Gustafa_05_FestivalOrStorm) },
    { NULL },
};
