/*
 * The parts of the field maps where crops, trees and litter can be (Field_* in src/field_020b0514.cpp,
 * Drop_ScatterObjects in src/dropdata_020b53ac.cpp), by the index of the map in g_FieldMapIds.
 */

#include "game/map_id.h"
#include "game/map_tile.h"

#define NUM_FIELD_RECTS 40

struct FieldRectTable {
    u16 start[12];                  /* byte offset of the first rectangle of the map; [10] is the end */
    MapRect rects[NUM_FIELD_RECTS];
};

#define RECT(n) (sizeof(u16) * 12 + (n) * sizeof(MapRect))

FieldRectTable g_FieldRectOffsets = {
    {
        RECT(0),   /* MAP_FARM */
        RECT(7),   /* MAP_VILLAGE */
        RECT(15),  /* MAP_BEACH_ROAD */
        RECT(20),  /* MAP_LAKE */
        RECT(24),  /* MAP_MOUNTAIN_PATH */
        RECT(33),  /* MAP_FOREST */
        RECT(36),  /* MAP_2F */
        RECT(37),  /* MAP_HOME_BASEMENT_1 */
        RECT(38),  /* MAP_HOME_BASEMENT_2 */
        RECT(39),  /* MAP_HOME_BASEMENT_3 */
        RECT(40),  /* end */
        0,
    },
    {
        /* x0, y0, x1, y1 in 16-pixel tiles, end not included */
        /* ---- MAP_FARM ---- */
        {   4,   5,  10,  36 },
        {  10,   5,  15,  31 },
        {  15,   5,  22,  28 },
        {  22,   5,  35,  17 },
        {  22,  17,  35,  27 },
        {  35,   5,  40,  30 },
        {  40,   5,  44,  28 },
        /* ---- MAP_VILLAGE ---- */
        {   7,  16,  13,  20 },
        {   7,  20,  15,  24 },
        {   7,  28,  15,  31 },
        {  10,  24,  28,  28 },
        {  15,  21,  28,  24 },
        {  71,  22,  75,  31 },
        {  75,   8,  84,  14 },
        {  85,  25,  92,  31 },
        /* ---- MAP_BEACH_ROAD ---- */
        {   4,  15,  10,  33 },
        {  10,  24,  25,  33 },
        {  40,   7,  46,  23 },
        {  59,  16,  72,  23 },
        {  67,   2,  74,   8 },
        /* ---- MAP_LAKE ---- */
        {  16,   3,  23,  20 },
        {  23,   3,  48,   9 },
        {  42,   9,  48,  34 },
        {  16,  26,  42,  34 },
        /* ---- MAP_MOUNTAIN_PATH ---- */
        {  28,  14,  37,  23 },
        {  37,  14,  45,  23 },
        {  28,  23,  36,  29 },
        {  28,  29,  39,  32 },
        {  18,  13,  22,  25 },
        {  15,  17,  18,  28 },
        {   4,  19,  15,  25 },
        {   4,  25,  15,  30 },
        {   4,  30,  15,  35 },
        /* ---- MAP_FOREST ---- */
        {  21,   7,  31,  15 },
        {  31,   7,  35,  20 },
        {  35,   9,  42,  20 },
        /* ---- MAP_2F ---- */
        {   2,   4,  14,  13 },
        /* ---- MAP_HOME_BASEMENT_1 ---- */
        {   2,   4,  12,  11 },
        /* ---- MAP_HOME_BASEMENT_2 ---- */
        {   2,   4,  12,  11 },
        /* ---- MAP_HOME_BASEMENT_3 ---- */
        {   2,   4,  12,  11 },
    },
};
