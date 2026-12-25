/*
 * The doors and edges of the maps (Warp_Find, Warp_Get in src/map_warp_020eacfc.cpp): where the player
 * and the villagers come out when they step on a rectangle. The code moves and copies entries at run time
 * (buildings of the farm, the house by its size).
 */

#include "game/map_id.h"
#include "game/MapWarp.h"

#define NUM_MAP_WARPS 149

struct MapWarpTable {
    u16 start[80];                  /* by MapId: byte offset of the first warp of the map */
    MapWarp warps[NUM_MAP_WARPS];
};

#define WARP(n) (sizeof(u16) * 80 + (n) * sizeof(MapWarp))

MapWarpTable s_MapWarps = {
    {
        WARP(0),    /* 0x00 MAP_VILLA_FRONT */
        WARP(3),    /* 0x01 MAP_FARM */
        WARP(16),   /* 0x02 MAP_VILLAGE */
        WARP(27),   /* 0x03 MAP_BEACH_ROAD */
        WARP(33),   /* 0x04 MAP_BEACH */
        WARP(35),   /* 0x05 MAP_BOAT_LANDING */
        WARP(37),   /* 0x06 MAP_LAKE */
        WARP(41),   /* 0x07 MAP_MOUNTAIN_PATH */
        WARP(46),   /* 0x08 MAP_VESTA_FARM */
        WARP(53),   /* 0x09 MAP_FOREST */
        WARP(56),   /* 0x0A MAP_VILLA_HALL */
        WARP(61),   /* 0x0B MAP_ROMANA_ROOM */
        WARP(62),   /* 0x0C MAP_SEBASTIAN_ROOM */
        WARP(63),   /* 0x0D MAP_VILLA_0D */
        WARP(64),   /* 0x0E MAP_VILLA_UPSTAIRS */
        WARP(66),   /* 0x0F MAP_LUMINA_ROOM */
        WARP(67),   /* 0x10 MAP_WITCH_PRINCESS_HOUSE */
        WARP(68),   /* 0x11 MAP_WALLY_HOUSE */
        WARP(70),   /* 0x12 MAP_WALLY_HOUSE_BEDROOM */
        WARP(71),   /* 0x13 MAP_GRANT_HOUSE */
        WARP(73),   /* 0x14 MAP_GRANT_HOUSE_BEDROOM */
        WARP(74),   /* 0x15 MAP_DR_HARDY_HOUSE */
        WARP(75),   /* 0x16 MAP_BLUE_BAR */
        WARP(77),   /* 0x17 MAP_GRIFFIN_ROOM */
        WARP(79),   /* 0x18 MAP_MUFFY_ROOM */
        WARP(80),   /* 0x19 MAP_INN */
        WARP(84),   /* 0x1A MAP_RUBY_ROOM */
        WARP(85),   /* 0x1B MAP_INN_KITCHEN */
        WARP(86),   /* 0x1C MAP_INN_UPSTAIRS */
        WARP(90),   /* 0x1D MAP_INN_GUEST_HALL */
        WARP(93),   /* 0x1E MAP_NAMI_ROOM */
        WARP(94),   /* 0x1F MAP_ROCK_ROOM */
        WARP(95),   /* 0x20 MAP_INN_MEN_ROOM */
        WARP(96),   /* 0x21 MAP_INN_WOMEN_ROOM */
        WARP(97),   /* 0x22 MAP_FIREWORKS_HOUSE */
        WARP(97),   /* 0x23 MAP_CODY_HOUSE */
        WARP(98),   /* 0x24 MAP_DARYL_HOUSE */
        WARP(100),  /* 0x25 MAP_DARYL_CELLAR */
        WARP(101),  /* 0x26 MAP_GUSTAFA_HOUSE */
        WARP(102),  /* 0x27 MAP_VESTA_HOUSE */
        WARP(104),  /* 0x28 MAP_CELIA_ROOM */
        WARP(105),  /* 0x29 MAP_VESTA_SHOP */
        WARP(106),  /* 0x2A MAP_GALEN_HOUSE */
        WARP(107),  /* 0x2B MAP_BARNEY_HOUSE */
        WARP(108),  /* 0x2C MAP_CARTER_TENT */
        WARP(109),  /* 0x2D MAP_SPRITE_TREE */
        WARP(111),  /* 0x2E MAP_SPRITE_CASINO */
        WARP(112),  /* 0x2F MAP_2F */
        WARP(113),  /* 0x30 MAP_HOME */
        WARP(115),  /* 0x31 MAP_HOME_BASEMENT_1 */
        WARP(117),  /* 0x32 MAP_HOME_BASEMENT_2 */
        WARP(119),  /* 0x33 MAP_HOME_BASEMENT_3 */
        WARP(120),  /* 0x34 MAP_TAKAKURA_HOUSE */
        WARP(121),  /* 0x35 MAP_MUSHROOM_HOUSE */
        WARP(122),  /* 0x36 MAP_FOOD_STORAGE */
        WARP(123),  /* 0x37 MAP_37 */
        WARP(124),  /* 0x38 MAP_COTTAGE */
        WARP(125),  /* 0x39 MAP_EXCAVATION_SITE */
        WARP(130),  /* 0x3A MAP_MINE_FLOOR_FIRST */
        WARP(131),  /* 0x3B */
        WARP(132),  /* 0x3C */
        WARP(132),  /* 0x3D */
        WARP(132),  /* 0x3E */
        WARP(132),  /* 0x3F */
        WARP(132),  /* 0x40 MAP_KEIRA_ROOM */
        WARP(133),  /* 0x41 MAP_FARM_BUILDING_FIRST */
        WARP(134),  /* 0x42 */
        WARP(135),  /* 0x43 */
        WARP(136),  /* 0x44 */
        WARP(137),  /* 0x45 */
        WARP(138),  /* 0x46 */
        WARP(139),  /* 0x47 MAP_FARM_BUILDING_LAST */
        WARP(140),  /* 0x48 */
        WARP(141),  /* 0x49 */
        WARP(142),  /* 0x4A MAP_HOME_SMALL */
        WARP(143),  /* 0x4B MAP_HOME_MIDDLE */
        WARP(144),  /* 0x4C MAP_HOME_LARGE */
        WARP(146),  /* 0x4D */
        WARP(148),  /* 0x4E */
        WARP(149),  /* 0x4F */
    },
    {
        /* rectangle (tiles)   to map, its warp, unk6, flags, x, y (pixels) */
        /* ---- MAP_VILLA_FRONT ---- */
        {  23,  77,  41,  78,  MAP_VILLAGE,               0, 85, 0,     0,  -608 },
        {  31,  22,  33,  23,  MAP_VILLA_HALL,            0,  0, 3,   256,   192 },
        {   8,  14,  10,  15,  MAP_WITCH_PRINCESS_HOUSE,  0, 10, 3,    72,   128 },
        /* ---- MAP_FARM ---- */
        {  72,  77,  82,  78,  MAP_VILLAGE,               1, 85, 0,   512,  -608 },
        {  34,  64,  36,  65,  MAP_37,                    0, 20, 3,   280,   528 },
        {  49,  64,  52,  65,  MAP_HOME,                  0, 12, 3,   404,   528 },
        {  84,  64,  86,  65,  MAP_TAKAKURA_HOUSE,        0, 18, 3,   680,   528 },
        {  14,   0,  16,   2,  MAP_MUSHROOM_HOUSE,        0, 22, 3,     0,     0 },
        {  16,   0,  18,   2,  MAP_FOOD_STORAGE,          0, 24, 3,     0,     0 },
        {   0,   0,   2,   2,  MAP_FARM_BUILDING_FIRST,   0, 26, 3,     0,     0 },
        {   2,   0,   4,   2,  0x42,                      0, 28, 3,     0,     0 },
        {   4,   0,   6,   2,  0x43,                      0, 30, 3,     0,     0 },
        {   6,   0,   8,   2,  0x44,                      0, 32, 3,     0,     0 },
        {   8,   0,  10,   2,  0x45,                      0, 34, 3,     0,     0 },
        {  10,   0,  12,   2,  0x46,                      0, 36, 3,     0,     0 },
        {  12,   0,  14,   2,  MAP_FARM_BUILDING_LAST,    0, 38, 3,     0,     0 },
        /* ---- MAP_VILLAGE ---- */
        {  23,   0,  41,   1,  MAP_VILLA_FRONT,           0, 85, 0,     0,   608 },
        { 136,   0, 146,   1,  MAP_FARM,                  0, 85, 0,  -512,   608 },
        { 180,   0, 187,   1,  MAP_FOREST,                0, 85, 0, -1280,   608 },
        { 191,  33, 192,  39,  MAP_VESTA_FARM,            0, 85, 0, -1520,     0 },
        {  76,  71,  86,  72,  MAP_BEACH_ROAD,            0, 85, 0,     0,  -560 },
        { 158,  71, 167,  72,  MAP_BEACH_ROAD,            1, 85, 0,     0,  -560 },
        {  60,  22,  62,  23,  MAP_WALLY_HOUSE,           0, 40, 3,   488,   192 },
        {  81,  22,  83,  23,  MAP_GRANT_HOUSE,           0, 42, 3,   656,   192 },
        { 103,  22, 105,  23,  MAP_DR_HARDY_HOUSE,        0, 44, 3,   832,   192 },
        {  81,  53,  83,  54,  MAP_BLUE_BAR,              0, 46, 3,   656,   440 },
        { 124,  57, 126,  58,  MAP_INN,                   0, 50, 3,  1000,   472 },
        /* ---- MAP_BEACH_ROAD ---- */
        {  76,   0,  86,   1,  MAP_VILLAGE,               4, 85, 0,     0,   560 },
        { 158,   0, 167,   1,  MAP_VILLAGE,               5, 85, 0,     0,   560 },
        { 120,  75, 140,  76,  MAP_BEACH,                 0, 85, 0,  -768,  -592 },
        {  67,  60,  69,  61,  MAP_CODY_HOUSE,            0, 64, 3,   544,   496 },
        { 106,  14, 108,  15,  MAP_DARYL_HOUSE,           0, 66, 3,   856,   128 },
        { 169,  28, 171,  29,  MAP_GUSTAFA_HOUSE,         0, 68, 3,  1360,   240 },
        /* ---- MAP_BEACH ---- */
        {  24,   0,  44,   1,  MAP_BEACH_ROAD,            2, 85, 0,   768,   592 },
        {   7,  63,   8,  68,  MAP_BOAT_LANDING,          0, 85, 1,    46,   520 },
        /* ---- MAP_BOAT_LANDING ---- */
        {   7,  32,   8,  36,  MAP_BEACH,                 1, 85, 1,    44,   272 },
        {   0,   0,   2,   1,  MAP_COTTAGE,               0, 70, 3,   168,   104 },
        /* ---- MAP_LAKE ---- */
        {   8,   0,  19,   1,  MAP_VESTA_FARM,            2, 85, 0,     0,   560 },
        { 101,   0, 115,   1,  MAP_VESTA_FARM,            3, 85, 0,     0,   560 },
        {  64,  28,  66,  29,  MAP_GALEN_HOUSE,           0, 72, 3,   520,   240 },
        { 184,  70, 186,  71,  MAP_BARNEY_HOUSE,          0, 85, 1,  1072,   376 },
        /* ---- MAP_MOUNTAIN_PATH ---- */
        {   0,  15,   1,  20,  MAP_FOREST,                1, 85, 0,   752,     0 },
        {  31,  77,  47,  78,  MAP_VESTA_FARM,            1, 85, 0,   512,  -608 },
        {  52,  23,  54,  24,  MAP_CARTER_TENT,           0, 85, 1,   424,   200 },
        {  79,  14,  81,  15,  MAP_EXCAVATION_SITE,       0, 85, 1,   640,   128 },
        {  11,  13,  13,  14,  MAP_2F,                    0, 85, 1,    96,   120 },
        /* ---- MAP_VESTA_FARM ---- */
        {   0,  33,   1,  39,  MAP_VILLAGE,               3, 85, 0,  1520,     0 },
        {  95,   0, 111,   1,  MAP_MOUNTAIN_PATH,         1, 85, 0,  -512,   608 },
        {   8,  71,  19,  72,  MAP_LAKE,                  0, 85, 0,     0,  -560 },
        { 101,  71, 115,  72,  MAP_LAKE,                  1, 85, 0,     0,  -560 },
        {  61,  25,  63,  26,  MAP_VESTA_SHOP,            0, 78, 3,   496,   216 },
        {  75,  25,  77,  26,  MAP_VESTA_HOUSE,           0, 76, 3,   608,   216 },
        { 139,  15, 144,  28,  MAP_VESTA_FARM,            6, 85, 1,   960,   392 },
        /* ---- MAP_FOREST ---- */
        {  20,  77,  27,  78,  MAP_VILLAGE,               2, 85, 0,  1280,  -608 },
        {  95,  15,  96,  20,  MAP_MOUNTAIN_PATH,         0, 85, 0,  -752,     0 },
        {  17,  44,  19,  45,  MAP_SPRITE_TREE,           0, 80, 3,   144,   368 },
        /* ---- MAP_VILLA_HALL ---- */
        {  21,  41,  25,  42,  MAP_VILLA_FRONT,           1,  1, 1,   184,   320 },
        {  21,   0,  25,   1,  MAP_VILLA_UPSTAIRS,        0, 85, 0,     0,   208 },
        {  22,  20,  24,  21,  MAP_ROMANA_ROOM,           0,  2, 3,   184,   176 },
        {  40,   7,  42,   8,  MAP_SEBASTIAN_ROOM,        0,  4, 3,   328,    72 },
        {   4,   7,   6,   8,  MAP_VILLA_0D,              0,  6, 3,    40,    72 },
        /* ---- MAP_ROMANA_ROOM ---- */
        {  14,  29,  17,  30,  MAP_VILLA_HALL,            2,  3, 1,   124,   224 },
        /* ---- MAP_SEBASTIAN_ROOM ---- */
        {  14,  23,  17,  24,  MAP_VILLA_HALL,            3,  5, 1,   124,   176 },
        /* ---- MAP_VILLA_0D ---- */
        {  14,  23,  17,  24,  MAP_VILLA_HALL,            4,  7, 1,   124,   176 },
        /* ---- MAP_VILLA_UPSTAIRS ---- */
        {  21,  27,  25,  28,  MAP_VILLA_HALL,            1, 85, 0,     0,  -208 },
        {  22,   6,  24,   7,  MAP_LUMINA_ROOM,           0,  8, 3,   184,    64 },
        /* ---- MAP_LUMINA_ROOM ---- */
        {  14,  31,  17,  32,  MAP_VILLA_UPSTAIRS,        1,  9, 1,   124,   240 },
        /* ---- MAP_WITCH_PRINCESS_HOUSE ---- */
        {  14,  27,  18,  28,  MAP_VILLA_FRONT,           2, 11, 1,   128,   208 },
        /* ---- MAP_WALLY_HOUSE ---- */
        {  14,  27,  18,  28,  MAP_VILLAGE,               6, 41, 1,   128,   208 },
        {  27,  11,  31,  12,  MAP_WALLY_HOUSE_BEDROOM,   0, 85, 0,     0,     0 },
        /* ---- MAP_WALLY_HOUSE_BEDROOM ---- */
        {  27,  12,  31,  13,  MAP_WALLY_HOUSE,           1, 85, 0,     0,     0 },
        /* ---- MAP_GRANT_HOUSE ---- */
        {  14,  27,  18,  28,  MAP_VILLAGE,               7, 43, 1,   128,   208 },
        {  27,  11,  31,  12,  MAP_GRANT_HOUSE_BEDROOM,   0, 85, 0,     0,    16 },
        /* ---- MAP_GRANT_HOUSE_BEDROOM ---- */
        {  27,  14,  31,  15,  MAP_GRANT_HOUSE,           1, 85, 0,     0,   -16 },
        /* ---- MAP_DR_HARDY_HOUSE ---- */
        {  14,  27,  18,  28,  MAP_VILLAGE,               8, 45, 1,   128,   208 },
        /* ---- MAP_BLUE_BAR ---- */
        {  14,  27,  18,  28,  MAP_VILLAGE,               9, 47, 1,   128,   208 },
        {  26,   5,  29,   6,  MAP_GRIFFIN_ROOM,          0, 48, 3,   220,    56 },
        /* ---- MAP_GRIFFIN_ROOM ---- */
        {  14,  23,  18,  24,  MAP_BLUE_BAR,              1, 49, 1,   128,   176 },
        {  14,   6,  18,   7,  MAP_MUFFY_ROOM,            0, 85, 0,     0,   144 },
        /* ---- MAP_MUFFY_ROOM ---- */
        {  14,  25,  18,  26,  MAP_GRIFFIN_ROOM,          1, 85, 0,     0,  -144 },
        /* ---- MAP_INN ---- */
        {  21,  31,  25,  32,  MAP_VILLAGE,               10, 51, 1,   184,   240 },
        {  40,  19,  44,  20,  MAP_INN_UPSTAIRS,          0, 85, 0,   -96,    16 },
        {  11,   5,  14,   6,  MAP_RUBY_ROOM,             0, 52, 3,   100,    56 },
        {  33,   5,  36,   6,  MAP_INN_KITCHEN,           0, 54, 3,   276,    56 },
        /* ---- MAP_RUBY_ROOM ---- */
        {  14,  23,  18,  24,  MAP_INN,                   2, 53, 1,   128,   176 },
        /* ---- MAP_INN_KITCHEN ---- */
        {  14,  27,  18,  28,  MAP_INN,                   3, 55, 1,   128,   208 },
        /* ---- MAP_INN_UPSTAIRS ---- */
        {  28,  22,  32,  23,  MAP_INN,                   1, 85, 0,    96,   -16 },
        {  26,   0,  30,   1,  MAP_INN_GUEST_HALL,        0, 85, 0,    96,   224 },
        {   8,  13,  11,  14,  MAP_NAMI_ROOM,             0, 56, 3,    76,   120 },
        {   8,  30,  11,  31,  MAP_ROCK_ROOM,             0, 58, 3,    76,   256 },
        /* ---- MAP_INN_GUEST_HALL ---- */
        {  38,  29,  42,  30,  MAP_INN_UPSTAIRS,          1, 85, 0,   -96,  -224 },
        {  32,  13,  35,  14,  MAP_INN_MEN_ROOM,          0, 60, 3,   268,   120 },
        {  11,  13,  14,  14,  MAP_INN_WOMEN_ROOM,        0, 62, 3,   100,   120 },
        /* ---- MAP_NAMI_ROOM ---- */
        {  14,  23,  18,  24,  MAP_INN_UPSTAIRS,          2, 57, 1,   128,   176 },
        /* ---- MAP_ROCK_ROOM ---- */
        {  14,  23,  18,  24,  MAP_INN_UPSTAIRS,          3, 59, 1,   128,   176 },
        /* ---- MAP_INN_MEN_ROOM ---- */
        {  14,  29,  18,  30,  MAP_INN_GUEST_HALL,        1, 61, 1,   128,   224 },
        /* ---- MAP_INN_WOMEN_ROOM ---- */
        {  14,  29,  18,  30,  MAP_INN_GUEST_HALL,        2, 63, 1,   128,   224 },
        /* ---- MAP_CODY_HOUSE ---- */
        {  14,  27,  18,  28,  MAP_BEACH_ROAD,            3, 65, 1,   128,   208 },
        /* ---- MAP_DARYL_HOUSE ---- */
        {  14,  27,  18,  28,  MAP_BEACH_ROAD,            4, 67, 1,   128,   208 },
        {   6,   8,  10,  12,  MAP_DARYL_CELLAR,          0, 85, 1,    64,   104 },
        /* ---- MAP_DARYL_CELLAR ---- */
        {   7,   7,  10,   8,  MAP_DARYL_HOUSE,           1, 85, 1,    68,    72 },
        /* ---- MAP_GUSTAFA_HOUSE ---- */
        {  14,  29,  18,  30,  MAP_BEACH_ROAD,            5, 69, 1,   128,   224 },
        /* ---- MAP_VESTA_HOUSE ---- */
        {  14,  27,  18,  28,  MAP_VESTA_FARM,            5, 77, 1,   128,   208 },
        {  14,  11,  18,  12,  MAP_CELIA_ROOM,            0, 85, 0,     0,    16 },
        /* ---- MAP_CELIA_ROOM ---- */
        {  14,  14,  18,  15,  MAP_VESTA_HOUSE,           1, 85, 0,     0,   -16 },
        /* ---- MAP_VESTA_SHOP ---- */
        {  14,  27,  18,  28,  MAP_VESTA_FARM,            4, 79, 1,   128,   208 },
        /* ---- MAP_GALEN_HOUSE ---- */
        {  14,  27,  18,  28,  MAP_LAKE,                  2, 73, 1,   128,   208 },
        /* ---- MAP_BARNEY_HOUSE ---- */
        {  21,  41,  25,  42,  MAP_LAKE,                  3, 85, 1,   184,   320 },
        /* ---- MAP_CARTER_TENT ---- */
        {  14,  27,  18,  28,  MAP_MOUNTAIN_PATH,         2, 85, 1,   128,   208 },
        /* ---- MAP_SPRITE_TREE ---- */
        {  21,  37,  25,  38,  MAP_FOREST,                2, 81, 1,   184,   288 },
        {  37,   5,  42,   6,  MAP_SPRITE_CASINO,         0, 85, 0,     0,   232 },
        /* ---- MAP_SPRITE_CASINO ---- */
        {  37,  35,  42,  36,  MAP_SPRITE_TREE,           1, 85, 0,     0,  -232 },
        /* ---- MAP_2F ---- */
        {  14,  35,  18,  36,  MAP_MOUNTAIN_PATH,         4, 85, 1,   128,   272 },
        /* ---- MAP_HOME ---- */
        {   0,   0,   0,   0,  MAP_FARM,                  0, 85, 1,     0,     0 },
        {   0,   0,   0,   0,  MAP_FARM,                  0, 85, 1,     0,     0 },
        /* ---- MAP_HOME_BASEMENT_1 ---- */
        {   0,   0,   0,   0,  MAP_FARM,                  0, 85, 1,     0,     0 },
        {   0,   0,   0,   0,  MAP_FARM,                  0, 85, 1,     0,     0 },
        /* ---- MAP_HOME_BASEMENT_2 ---- */
        {   0,   0,   0,   0,  MAP_FARM,                  0, 85, 1,     0,     0 },
        {   0,   0,   0,   0,  MAP_FARM,                  0, 85, 1,     0,     0 },
        /* ---- MAP_HOME_BASEMENT_3 ---- */
        {   0,   0,   0,   0,  MAP_FARM,                  0, 85, 1,     0,     0 },
        /* ---- MAP_TAKAKURA_HOUSE ---- */
        {  14,  27,  18,  28,  MAP_FARM,                  3, 19, 1,   128,   208 },
        /* ---- MAP_MUSHROOM_HOUSE ---- */
        {  14,  27,  18,  28,  MAP_FARM,                  4, 23, 1,   128,   208 },
        /* ---- MAP_FOOD_STORAGE ---- */
        {  14,  27,  18,  28,  MAP_FARM,                  5, 25, 1,   128,   208 },
        /* ---- MAP_37 ---- */
        {  14,  25,  18,  26,  MAP_FARM,                  1, 21, 1,   128,   192 },
        /* ---- MAP_COTTAGE ---- */
        {  14,  27,  18,  28,  MAP_BOAT_LANDING,          1, 71, 1,   128,   208 },
        /* ---- MAP_EXCAVATION_SITE ---- */
        {  14,  27,  18,  28,  MAP_MOUNTAIN_PATH,         3, 85, 1,   128,   208 },
        {   3,   5,   5,   6,  MAP_MINE_FLOOR_FIRST,      0, 85, 1,    32,    56 },
        {  11,   5,  13,   6,  MAP_MINE_FLOOR_FIRST,      0, 85, 1,    96,    56 },
        {  19,   5,  21,   6,  MAP_MINE_FLOOR_FIRST,      0, 85, 1,   160,    56 },
        {  27,   5,  29,   6,  MAP_MINE_FLOOR_FIRST,      0, 85, 1,   224,    56 },
        /* ---- MAP_MINE_FLOOR_FIRST ---- */
        {  14,  27,  18,  28,  MAP_EXCAVATION_SITE,       1, 85, 1,   128,   208 },
        /* ---- 0x3B ---- */
        {  14,   0,  18,   1,  MAP_KEIRA_ROOM,            0, 85, 0,     0,   208 },
        /* ---- MAP_KEIRA_ROOM ---- */
        {  14,  27,  18,  28,  0x3B,                      0, 85, 0,     0,  -208 },
        /* ---- MAP_FARM_BUILDING_FIRST ---- */
        {   0,   0,   0,   0,  MAP_FARM,                  0, 85, 1,     0,     0 },
        /* ---- 0x42 ---- */
        {   0,   0,   0,   0,  MAP_FARM,                  0, 85, 1,     0,     0 },
        /* ---- 0x43 ---- */
        {   0,   0,   0,   0,  MAP_FARM,                  0, 85, 1,     0,     0 },
        /* ---- 0x44 ---- */
        {   0,   0,   0,   0,  MAP_FARM,                  0, 85, 1,     0,     0 },
        /* ---- 0x45 ---- */
        {   0,   0,   0,   0,  MAP_FARM,                  0, 85, 1,     0,     0 },
        /* ---- 0x46 ---- */
        {   0,   0,   0,   0,  MAP_FARM,                  0, 85, 1,     0,     0 },
        /* ---- MAP_FARM_BUILDING_LAST ---- */
        {   0,   0,   0,   0,  MAP_FARM,                  0, 85, 1,     0,     0 },
        /* ---- 0x48 ---- */
        {  16,  39,  24,  40,  MAP_FARM,                  6, 27, 1,   160,   304 },
        /* ---- 0x49 ---- */
        {  13,  31,  21,  32,  MAP_FARM,                  6, 27, 1,   136,   240 },
        /* ---- MAP_HOME_SMALL ---- */
        {  14,  27,  18,  28,  MAP_FARM,                  2, 13, 1,   128,   208 },
        /* ---- MAP_HOME_MIDDLE ---- */
        {  14,  27,  18,  28,  MAP_FARM,                  2, 13, 1,   128,   208 },
        /* ---- MAP_HOME_LARGE ---- */
        {  14,  27,  18,  28,  MAP_FARM,                  2, 13, 1,   128,   208 },
        {  54,  19,  58,  20,  MAP_HOME_BASEMENT_1,       0, 85, 0,  -432,  -144 },
        /* ---- 0x4D ---- */
        {  27,   1,  31,   2,  MAP_HOME_BASEMENT_1,       0, 85, 0,  -216,   -16 },
        {  27,  23,  31,  24,  MAP_HOME_BASEMENT_1,       1, 85, 0,  -216,  -176 },
        /* ---- 0x4E ---- */
        {  27,   1,  31,   2,  MAP_HOME_BASEMENT_1,       0, 85, 0,  -216,   -16 },
    },
};
