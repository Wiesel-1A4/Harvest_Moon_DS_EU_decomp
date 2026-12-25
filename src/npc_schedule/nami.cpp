/*
 * Schedule of Nami (ENTITY_NAMI, 0x04); see include/game/human_npc.h.
 */

#include "game/human_npc.h"

/* ---- Routine 0: any day, dry ---- */

static const NpcMoveStep s_Steps_Nami_00_0[] = {
    {  160,   104, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Nami_00_0 = { s_Steps_Nami_00_0, ARRAY_COUNT(s_Steps_Nami_00_0) };

static const NpcMoveStep s_Steps_Nami_00_1[] = {
    {   56,    64, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Nami_00_1 = { s_Steps_Nami_00_1, ARRAY_COUNT(s_Steps_Nami_00_1) };

static const NpcMoveStep s_Steps_Nami_00_2[] = {
    { 1000,   472, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
    {  656,   496, DIR_KEEP,  0,  -1 },
    {  656,   608, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Nami_00_2 = { s_Steps_Nami_00_2, ARRAY_COUNT(s_Steps_Nami_00_2) };

static const NpcMoveStep s_Steps_Nami_00_3[] = {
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
static const NpcMoves s_Moves_Nami_00_3 = { s_Steps_Nami_00_3, ARRAY_COUNT(s_Steps_Nami_00_3) };

static const NpcMoveStep s_Steps_Nami_00_4[] = {
    {  256,     0, DIR_KEEP,  0,  -1 },
    {  256,   456, DIR_KEEP,  0,  -1 },
    {  192,   456, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Nami_00_4 = { s_Steps_Nami_00_4, ARRAY_COUNT(s_Steps_Nami_00_4) };

static const NpcMoveStep s_Steps_Nami_00_5[] = {
    {  192,   456, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Nami_00_5 = { s_Steps_Nami_00_5, ARRAY_COUNT(s_Steps_Nami_00_5) };

static const NpcMoveStep s_Steps_Nami_00_6[] = {
    {  192,   456, DIR_KEEP,  0,  -1 },
    {  256,   456, DIR_KEEP,  0,  -1 },
    {  256,     0, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Nami_00_6 = { s_Steps_Nami_00_6, ARRAY_COUNT(s_Steps_Nami_00_6) };

static const NpcMoveStep s_Steps_Nami_00_7[] = {
    { 1040,   648, DIR_KEEP,  0,  -1 },
    { 1040,   480, DIR_KEEP,  0,  -1 },
    {  776,   480, DIR_KEEP,  0,  -1 },
    {  776,   384, DIR_KEEP,  0,  -1 },
    {  796,   384, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Nami_00_7 = { s_Steps_Nami_00_7, ARRAY_COUNT(s_Steps_Nami_00_7) };

static const NpcMoveStep s_Steps_Nami_00_8[] = {
    {  796,   384, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_Nami_00_8 = { s_Steps_Nami_00_8, ARRAY_COUNT(s_Steps_Nami_00_8) };

static const NpcMoveStep s_Steps_Nami_00_9[] = {
    {  796,   384, DIR_KEEP,  0,  -1 },
    {  776,   384, DIR_KEEP,  0,  -1 },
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
static const NpcMoves s_Moves_Nami_00_9 = { s_Steps_Nami_00_9, ARRAY_COUNT(s_Steps_Nami_00_9) };

static const NpcMoveStep s_Steps_Nami_00_10[] = {
    {  656,   608, DIR_KEEP,  0,  -1 },
    {  656,   496, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
    { 1000,   472, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Nami_00_10 = { s_Steps_Nami_00_10, ARRAY_COUNT(s_Steps_Nami_00_10) };

static const NpcMoveStep s_Steps_Nami_00_11[] = {
    {  152,    88, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Nami_00_11 = { s_Steps_Nami_00_11, ARRAY_COUNT(s_Steps_Nami_00_11) };

static const NpcMoveStep s_Steps_Nami_00_12[] = {
    {  160,   104, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Nami_00_12 = { s_Steps_Nami_00_12, ARRAY_COUNT(s_Steps_Nami_00_12) };

static const RouteEntry s_Route_Nami_00_Any[] = {
    {  6,  0, MAP_NAMI_ROOM,   &s_Moves_Nami_00_0 },
    {  8,  0, MAP_INN,         &s_Moves_Nami_00_1 },
    { 10,  5, MAP_VILLAGE,     &s_Moves_Nami_00_2 },
    { -1, -1, MAP_BEACH_ROAD,  &s_Moves_Nami_00_3 },
    { -1, -1, MAP_BEACH,       &s_Moves_Nami_00_4 },
    { -1, -1, MAP_BEACH,       &s_Moves_Nami_00_5 },
    { 15,  0, MAP_BEACH,       &s_Moves_Nami_00_6 },
    { -1, -1, MAP_BEACH_ROAD,  &s_Moves_Nami_00_7 },
    { -1, -1, MAP_BEACH_ROAD,  &s_Moves_Nami_00_8 },
    { 19,  0, MAP_BEACH_ROAD,  &s_Moves_Nami_00_9 },
    { -1, -1, MAP_VILLAGE,     &s_Moves_Nami_00_10 },
    { -1, -1, MAP_INN_KITCHEN, &s_Moves_Nami_00_11 },
    { 22, 30, MAP_NAMI_ROOM,   &s_Moves_Nami_00_12 },
};

/* ---- Routine 1: any day, rain or snow ---- */

static const NpcMoveStep s_Steps_Nami_01_0[] = {
    {  160,   104, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Nami_01_0 = { s_Steps_Nami_01_0, ARRAY_COUNT(s_Steps_Nami_01_0) };

static const NpcMoveStep s_Steps_Nami_01_1[] = {
    {   56,    64, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Nami_01_1 = { s_Steps_Nami_01_1, ARRAY_COUNT(s_Steps_Nami_01_1) };

static const NpcMoveStep s_Steps_Nami_01_2[] = {
    {  152,    88, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Nami_01_2 = { s_Steps_Nami_01_2, ARRAY_COUNT(s_Steps_Nami_01_2) };

static const NpcMoveStep s_Steps_Nami_01_3[] = {
    {  160,   104, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Nami_01_3 = { s_Steps_Nami_01_3, ARRAY_COUNT(s_Steps_Nami_01_3) };

static const RouteEntry s_Route_Nami_01_Any[] = {
    {  6,  0, MAP_NAMI_ROOM,   &s_Moves_Nami_01_0 },
    {  8,  0, MAP_INN,         &s_Moves_Nami_01_1 },
    { 18,  0, MAP_INN_KITCHEN, &s_Moves_Nami_01_2 },
    { 22, 30, MAP_NAMI_ROOM,   &s_Moves_Nami_01_3 },
};

/* ---- Routine 2: Thursday ---- */

static const NpcMoveStep s_Steps_Nami_02_0[] = {
    {  160,   104, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Nami_02_0 = { s_Steps_Nami_02_0, ARRAY_COUNT(s_Steps_Nami_02_0) };

static const NpcMoveStep s_Steps_Nami_02_1[] = {
    {   56,    64, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Nami_02_1 = { s_Steps_Nami_02_1, ARRAY_COUNT(s_Steps_Nami_02_1) };

static const NpcMoveStep s_Steps_Nami_02_2[] = {
    { 1000,   472, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
    {  656,   496, DIR_KEEP,  0,  -1 },
    {  656,   440, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Nami_02_2 = { s_Steps_Nami_02_2, ARRAY_COUNT(s_Steps_Nami_02_2) };

static const NpcMoveStep s_Steps_Nami_02_3[] = {
    {  144,   128, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Nami_02_3 = { s_Steps_Nami_02_3, ARRAY_COUNT(s_Steps_Nami_02_3) };

static const NpcMoveStep s_Steps_Nami_02_4[] = {
    {  656,   440, DIR_KEEP,  0,  -1 },
    {  656,   496, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
    { 1000,   472, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Nami_02_4 = { s_Steps_Nami_02_4, ARRAY_COUNT(s_Steps_Nami_02_4) };

static const NpcMoveStep s_Steps_Nami_02_5[] = {
    {  160,   104, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Nami_02_5 = { s_Steps_Nami_02_5, ARRAY_COUNT(s_Steps_Nami_02_5) };

static const RouteEntry s_Route_Nami_02_Thursday[] = {
    {  6,  0, MAP_NAMI_ROOM, &s_Moves_Nami_02_0 },
    {  8,  0, MAP_INN,       &s_Moves_Nami_02_1 },
    { 18,  0, MAP_VILLAGE,   &s_Moves_Nami_02_2 },
    { -1, -1, MAP_BLUE_BAR,  &s_Moves_Nami_02_3 },
    { 23,  0, MAP_VILLAGE,   &s_Moves_Nami_02_4 },
    { -1, -1, MAP_NAMI_ROOM, &s_Moves_Nami_02_5 },
};

/* ---- Routine 3: festival or storm ---- */

static const NpcMoveStep s_Steps_Nami_03_0[] = {
    {  160,   104, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Nami_03_0 = { s_Steps_Nami_03_0, ARRAY_COUNT(s_Steps_Nami_03_0) };

static const RouteEntry s_Route_Nami_03_FestivalOrStorm[] = {
    {  6,  0, MAP_NAMI_ROOM, &s_Moves_Nami_03_0 },
};

/* ---- Routine 4: any day, the player's wife ---- */

static const NpcMoveStep s_Steps_Nami_04_0[] = {
    {  192,   112, DIR_DOWN,  0,   5 },
    {  248,   112, DIR_DOWN,  0,   5 },
};
static const NpcMoves s_Moves_Nami_04_0 = { s_Steps_Nami_04_0, ARRAY_COUNT(s_Steps_Nami_04_0) };

static const NpcMoveStep s_Steps_Nami_04_1[] = {
    {  288,    80, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Nami_04_1 = { s_Steps_Nami_04_1, ARRAY_COUNT(s_Steps_Nami_04_1) };

static const NpcMoveStep s_Steps_Nami_04_2[] = {
    {  192,   112, DIR_DOWN,  0,   5 },
    {  248,   112, DIR_DOWN,  0,   5 },
};
static const NpcMoves s_Moves_Nami_04_2 = { s_Steps_Nami_04_2, ARRAY_COUNT(s_Steps_Nami_04_2) };

static const NpcMoveStep s_Steps_Nami_04_3[] = {
    {   44,    72, DIR_DOWN,  3,  -1 },
};
static const NpcMoves s_Moves_Nami_04_3 = { s_Steps_Nami_04_3, ARRAY_COUNT(s_Steps_Nami_04_3) };

static const RouteEntry s_Route_Nami_04_Any[] = {
    {  6,  0, MAP_HOME, &s_Moves_Nami_04_0 },
    { 12,  0, MAP_HOME, &s_Moves_Nami_04_1 },
    { 19,  0, MAP_HOME, &s_Moves_Nami_04_2 },
    { 22,  0, MAP_HOME, &s_Moves_Nami_04_3 },
};

/* ---- Routine 5: Thursday, the player's wife ---- */

static const NpcMoveStep s_Steps_Nami_05_0[] = {
    {  192,   112, DIR_DOWN,  0,   5 },
    {  248,   112, DIR_DOWN,  0,   5 },
};
static const NpcMoves s_Moves_Nami_05_0 = { s_Steps_Nami_05_0, ARRAY_COUNT(s_Steps_Nami_05_0) };

static const NpcMoveStep s_Steps_Nami_05_1[] = {
    {  404,   528, DIR_KEEP,  0,  -1 },
    {  404,   552, DIR_KEEP,  0,  -1 },
    {  616,   552, DIR_KEEP,  0,  -1 },
    {  616,   656, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Nami_05_1 = { s_Steps_Nami_05_1, ARRAY_COUNT(s_Steps_Nami_05_1) };

static const NpcMoveStep s_Steps_Nami_05_2[] = {
    { 1128,     0, DIR_KEEP,  0,  -1 },
    { 1128,   280, DIR_KEEP,  0,  -1 },
    { 1120,   280, DIR_KEEP,  0,  -1 },
    { 1120,   496, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
    { 1000,   472, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Nami_05_2 = { s_Steps_Nami_05_2, ARRAY_COUNT(s_Steps_Nami_05_2) };

static const NpcMoveStep s_Steps_Nami_05_3[] = {
    {   56,    64, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Nami_05_3 = { s_Steps_Nami_05_3, ARRAY_COUNT(s_Steps_Nami_05_3) };

static const NpcMoveStep s_Steps_Nami_05_4[] = {
    { 1000,   472, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
    {  656,   496, DIR_KEEP,  0,  -1 },
    {  656,   440, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Nami_05_4 = { s_Steps_Nami_05_4, ARRAY_COUNT(s_Steps_Nami_05_4) };

static const NpcMoveStep s_Steps_Nami_05_5[] = {
    {  144,   128, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Nami_05_5 = { s_Steps_Nami_05_5, ARRAY_COUNT(s_Steps_Nami_05_5) };

static const NpcMoveStep s_Steps_Nami_05_6[] = {
    {  656,   440, DIR_KEEP,  0,  -1 },
    {  656,   496, DIR_KEEP,  0,  -1 },
    { 1120,   496, DIR_KEEP,  0,  -1 },
    { 1120,   280, DIR_KEEP,  0,  -1 },
    { 1128,   280, DIR_KEEP,  0,  -1 },
    { 1128,     0, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Nami_05_6 = { s_Steps_Nami_05_6, ARRAY_COUNT(s_Steps_Nami_05_6) };

static const NpcMoveStep s_Steps_Nami_05_7[] = {
    {  616,   656, DIR_KEEP,  0,  -1 },
    {  616,   552, DIR_KEEP,  0,  -1 },
    {  404,   552, DIR_KEEP,  0,  -1 },
    {  404,   528, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Nami_05_7 = { s_Steps_Nami_05_7, ARRAY_COUNT(s_Steps_Nami_05_7) };

static const NpcMoveStep s_Steps_Nami_05_8[] = {
    {  192,   112, DIR_DOWN,  0,   5 },
    {  248,   112, DIR_DOWN,  0,   5 },
};
static const NpcMoves s_Moves_Nami_05_8 = { s_Steps_Nami_05_8, ARRAY_COUNT(s_Steps_Nami_05_8) };

static const NpcMoveStep s_Steps_Nami_05_9[] = {
    {   44,    72, DIR_DOWN,  3,  -1 },
};
static const NpcMoves s_Moves_Nami_05_9 = { s_Steps_Nami_05_9, ARRAY_COUNT(s_Steps_Nami_05_9) };

static const RouteEntry s_Route_Nami_05_Thursday[] = {
    {  6,  0, MAP_HOME,     &s_Moves_Nami_05_0 },
    {  8,  0, MAP_FARM,     &s_Moves_Nami_05_1 },
    { -1, -1, MAP_VILLAGE,  &s_Moves_Nami_05_2 },
    { -1, -1, MAP_INN,      &s_Moves_Nami_05_3 },
    { 17,  0, MAP_VILLAGE,  &s_Moves_Nami_05_4 },
    { -1, -1, MAP_BLUE_BAR, &s_Moves_Nami_05_5 },
    { 19,  0, MAP_VILLAGE,  &s_Moves_Nami_05_6 },
    { -1, -1, MAP_FARM,     &s_Moves_Nami_05_7 },
    { -1, -1, MAP_HOME,     &s_Moves_Nami_05_8 },
    { 23,  0, MAP_HOME,     &s_Moves_Nami_05_9 },
};

/* ---- Routine 6: ill in bed, the player's wife ---- */

static const NpcMoveStep s_Steps_Nami_06_0[] = {
    {   44,    72, DIR_DOWN,  3,  -1 },
};
static const NpcMoves s_Moves_Nami_06_0 = { s_Steps_Nami_06_0, ARRAY_COUNT(s_Steps_Nami_06_0) };

static const RouteEntry s_Route_Nami_06_WifeIsIll[] = {
    {  6,  0, MAP_HOME, &s_Moves_Nami_06_0 },
};

/* ---- Routine 7: festival or storm, the player's wife ---- */

static const NpcMoveStep s_Steps_Nami_07_0[] = {
    {  192,   112, DIR_DOWN,  0,   5 },
    {  248,   112, DIR_DOWN,  0,   5 },
};
static const NpcMoves s_Moves_Nami_07_0 = { s_Steps_Nami_07_0, ARRAY_COUNT(s_Steps_Nami_07_0) };

static const NpcMoveStep s_Steps_Nami_07_1[] = {
    {  288,    80, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Nami_07_1 = { s_Steps_Nami_07_1, ARRAY_COUNT(s_Steps_Nami_07_1) };

static const NpcMoveStep s_Steps_Nami_07_2[] = {
    {  192,   112, DIR_DOWN,  0,   5 },
    {  248,   112, DIR_DOWN,  0,   5 },
};
static const NpcMoves s_Moves_Nami_07_2 = { s_Steps_Nami_07_2, ARRAY_COUNT(s_Steps_Nami_07_2) };

static const NpcMoveStep s_Steps_Nami_07_3[] = {
    {   44,    72, DIR_DOWN,  3,  -1 },
};
static const NpcMoves s_Moves_Nami_07_3 = { s_Steps_Nami_07_3, ARRAY_COUNT(s_Steps_Nami_07_3) };

static const RouteEntry s_Route_Nami_07_FestivalOrStorm[] = {
    {  6,  0, MAP_HOME, &s_Moves_Nami_07_0 },
    { 12,  0, MAP_HOME, &s_Moves_Nami_07_1 },
    { 19,  0, MAP_HOME, &s_Moves_Nami_07_2 },
    { 22,  0, MAP_HOME, &s_Moves_Nami_07_3 },
};

/* ---- Routine 8: any day, married to Gustafa ---- */

static const NpcMoveStep s_Steps_Nami_08_0[] = {
    {  144,    88, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Nami_08_0 = { s_Steps_Nami_08_0, ARRAY_COUNT(s_Steps_Nami_08_0) };

static const NpcMoveStep s_Steps_Nami_08_1[] = {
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
    { 1040,   480, DIR_KEEP,  0,  -1 },
    { 1040,   648, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Nami_08_1 = { s_Steps_Nami_08_1, ARRAY_COUNT(s_Steps_Nami_08_1) };

static const NpcMoveStep s_Steps_Nami_08_2[] = {
    {  256,     0, DIR_KEEP,  0,  -1 },
    {  256,   456, DIR_KEEP,  0,  -1 },
    {  192,   456, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Nami_08_2 = { s_Steps_Nami_08_2, ARRAY_COUNT(s_Steps_Nami_08_2) };

static const NpcMoveStep s_Steps_Nami_08_3[] = {
    {  192,   456, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Nami_08_3 = { s_Steps_Nami_08_3, ARRAY_COUNT(s_Steps_Nami_08_3) };

static const NpcMoveStep s_Steps_Nami_08_4[] = {
    {  192,   456, DIR_KEEP,  0,  -1 },
    {  256,   456, DIR_KEEP,  0,  -1 },
    {  256,     0, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Nami_08_4 = { s_Steps_Nami_08_4, ARRAY_COUNT(s_Steps_Nami_08_4) };

static const NpcMoveStep s_Steps_Nami_08_5[] = {
    { 1040,   648, DIR_KEEP,  0,  -1 },
    { 1040,   480, DIR_KEEP,  0,  -1 },
    {  776,   480, DIR_KEEP,  0,  -1 },
    {  776,   384, DIR_KEEP,  0,  -1 },
    {  796,   384, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Nami_08_5 = { s_Steps_Nami_08_5, ARRAY_COUNT(s_Steps_Nami_08_5) };

static const NpcMoveStep s_Steps_Nami_08_6[] = {
    {  796,   384, DIR_RIGHT, 0,  -1 },
};
static const NpcMoves s_Moves_Nami_08_6 = { s_Steps_Nami_08_6, ARRAY_COUNT(s_Steps_Nami_08_6) };

static const NpcMoveStep s_Steps_Nami_08_7[] = {
    {  796,   384, DIR_KEEP,  0,  -1 },
    {  776,   384, DIR_KEEP,  0,  -1 },
    {  776,   480, DIR_KEEP,  0,  -1 },
    { 1184,   480, DIR_KEEP,  0,  -1 },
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
static const NpcMoves s_Moves_Nami_08_7 = { s_Steps_Nami_08_7, ARRAY_COUNT(s_Steps_Nami_08_7) };

static const NpcMoveStep s_Steps_Nami_08_8[] = {
    {  144,    88, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Nami_08_8 = { s_Steps_Nami_08_8, ARRAY_COUNT(s_Steps_Nami_08_8) };

static const RouteEntry s_Route_Nami_08_Any[] = {
    {  6,  0, MAP_GUSTAFA_HOUSE, &s_Moves_Nami_08_0 },
    {  8,  5, MAP_BEACH_ROAD,    &s_Moves_Nami_08_1 },
    { -1, -1, MAP_BEACH,         &s_Moves_Nami_08_2 },
    { -1, -1, MAP_BEACH,         &s_Moves_Nami_08_3 },
    { 14, 30, MAP_BEACH,         &s_Moves_Nami_08_4 },
    { -1, -1, MAP_BEACH_ROAD,    &s_Moves_Nami_08_5 },
    { -1, -1, MAP_BEACH_ROAD,    &s_Moves_Nami_08_6 },
    { 19,  0, MAP_BEACH_ROAD,    &s_Moves_Nami_08_7 },
    { -1, -1, MAP_GUSTAFA_HOUSE, &s_Moves_Nami_08_8 },
};

/* ---- Routine 9: Thursday, married to Gustafa ---- */

static const NpcMoveStep s_Steps_Nami_09_0[] = {
    {  144,    88, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Nami_09_0 = { s_Steps_Nami_09_0, ARRAY_COUNT(s_Steps_Nami_09_0) };

static const NpcMoveStep s_Steps_Nami_09_1[] = {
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
static const NpcMoves s_Moves_Nami_09_1 = { s_Steps_Nami_09_1, ARRAY_COUNT(s_Steps_Nami_09_1) };

static const NpcMoveStep s_Steps_Nami_09_2[] = {
    { 1296,   608, DIR_KEEP,  0,  -1 },
    { 1296,   280, DIR_KEEP,  0,  -1 },
    { 1120,   280, DIR_KEEP,  0,  -1 },
    { 1120,   496, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
    { 1000,   472, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Nami_09_2 = { s_Steps_Nami_09_2, ARRAY_COUNT(s_Steps_Nami_09_2) };

static const NpcMoveStep s_Steps_Nami_09_3[] = {
    {   56,    64, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Nami_09_3 = { s_Steps_Nami_09_3, ARRAY_COUNT(s_Steps_Nami_09_3) };

static const NpcMoveStep s_Steps_Nami_09_4[] = {
    { 1000,   472, DIR_KEEP,  0,  -1 },
    { 1000,   496, DIR_KEEP,  0,  -1 },
    {  656,   496, DIR_KEEP,  0,  -1 },
    {  656,   440, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Nami_09_4 = { s_Steps_Nami_09_4, ARRAY_COUNT(s_Steps_Nami_09_4) };

static const NpcMoveStep s_Steps_Nami_09_5[] = {
    {  144,   128, DIR_UP,    0,  -1 },
};
static const NpcMoves s_Moves_Nami_09_5 = { s_Steps_Nami_09_5, ARRAY_COUNT(s_Steps_Nami_09_5) };

static const NpcMoveStep s_Steps_Nami_09_6[] = {
    {  656,   440, DIR_KEEP,  0,  -1 },
    {  656,   496, DIR_KEEP,  0,  -1 },
    { 1120,   496, DIR_KEEP,  0,  -1 },
    { 1120,   280, DIR_KEEP,  0,  -1 },
    { 1296,   280, DIR_KEEP,  0,  -1 },
    { 1296,   608, DIR_KEEP,  0,  -1 },
};
static const NpcMoves s_Moves_Nami_09_6 = { s_Steps_Nami_09_6, ARRAY_COUNT(s_Steps_Nami_09_6) };

static const NpcMoveStep s_Steps_Nami_09_7[] = {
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
static const NpcMoves s_Moves_Nami_09_7 = { s_Steps_Nami_09_7, ARRAY_COUNT(s_Steps_Nami_09_7) };

static const NpcMoveStep s_Steps_Nami_09_8[] = {
    {  144,    88, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Nami_09_8 = { s_Steps_Nami_09_8, ARRAY_COUNT(s_Steps_Nami_09_8) };

static const RouteEntry s_Route_Nami_09_Thursday[] = {
    {  6,  0, MAP_GUSTAFA_HOUSE, &s_Moves_Nami_09_0 },
    {  8,  5, MAP_BEACH_ROAD,    &s_Moves_Nami_09_1 },
    { -1, -1, MAP_VILLAGE,       &s_Moves_Nami_09_2 },
    { -1, -1, MAP_INN,           &s_Moves_Nami_09_3 },
    { 17,  0, MAP_VILLAGE,       &s_Moves_Nami_09_4 },
    { -1, -1, MAP_BLUE_BAR,      &s_Moves_Nami_09_5 },
    { 21, 30, MAP_VILLAGE,       &s_Moves_Nami_09_6 },
    { -1, -1, MAP_BEACH_ROAD,    &s_Moves_Nami_09_7 },
    { -1, -1, MAP_GUSTAFA_HOUSE, &s_Moves_Nami_09_8 },
};

/* ---- Routine 10: festival or storm, married to Gustafa ---- */

static const NpcMoveStep s_Steps_Nami_10_0[] = {
    {  144,    88, DIR_DOWN,  0,  -1 },
};
static const NpcMoves s_Moves_Nami_10_0 = { s_Steps_Nami_10_0, ARRAY_COUNT(s_Steps_Nami_10_0) };

static const RouteEntry s_Route_Nami_10_FestivalOrStorm[] = {
    { -1, -1, MAP_GUSTAFA_HOUSE, &s_Moves_Nami_10_0 },
};

extern const ScheduleVariant s_Schedule_Nami[] = {
    { s_Route_Nami_00_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_DRY, SCHED_NORMAL,            SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Nami_00_Any) },
    { s_Route_Nami_01_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_WET, SCHED_NORMAL,            SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Nami_01_Any) },
    { s_Route_Nami_02_Thursday,        SCHED_DAY_THURSDAY,          SCHED_WEATHER_ANY, SCHED_NORMAL,            SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Nami_02_Thursday) },
    { s_Route_Nami_03_FestivalOrStorm, SCHED_DAY_FESTIVAL_OR_STORM, SCHED_WEATHER_ANY, SCHED_NORMAL,            SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Nami_03_FestivalOrStorm) },
    { s_Route_Nami_04_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_ANY, SCHED_PLAYERS_WIFE,      SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Nami_04_Any) },
    { s_Route_Nami_05_Thursday,        SCHED_DAY_THURSDAY,          SCHED_WEATHER_ANY, SCHED_PLAYERS_WIFE,      SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Nami_05_Thursday) },
    { s_Route_Nami_06_WifeIsIll,       SCHED_DAY_NAMI_ILL,          SCHED_WEATHER_ANY, SCHED_PLAYERS_WIFE,      SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Nami_06_WifeIsIll) },
    { s_Route_Nami_07_FestivalOrStorm, SCHED_DAY_FESTIVAL_OR_STORM, SCHED_WEATHER_ANY, SCHED_PLAYERS_WIFE,      SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Nami_07_FestivalOrStorm) },
    { s_Route_Nami_08_Any,             SCHED_DAY_ANY,               SCHED_WEATHER_ANY, SCHED_NAMI_WITH_GUSTAFA, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Nami_08_Any) },
    { s_Route_Nami_09_Thursday,        SCHED_DAY_THURSDAY,          SCHED_WEATHER_ANY, SCHED_NAMI_WITH_GUSTAFA, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Nami_09_Thursday) },
    { s_Route_Nami_10_FestivalOrStorm, SCHED_DAY_FESTIVAL_OR_STORM, SCHED_WEATHER_ANY, SCHED_NAMI_WITH_GUSTAFA, SCHED_FLAG_ANY, ARRAY_COUNT(s_Route_Nami_10_FestivalOrStorm) },
    { NULL },
};
