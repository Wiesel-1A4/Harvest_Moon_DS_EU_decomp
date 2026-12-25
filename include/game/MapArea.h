#ifndef GAME_MAPAREA_H
#define GAME_MAPAREA_H

#include "types.h"

/*
 * Rectangular area of a map (12 bytes) in the per-map area tables (s_MapAreas_DarylsCellar ..
 * s_MapAreas_HomeLarge, src/map_area_020eb1c4.cpp; maps 6/7: src/map_area_020ebdc0.cpp). Corners in
 * pixels, compared with 24.8 positions; tables end with id -1 (s_MapAreas_MushroomHouse: -2).
 */
struct MapArea {
    u16 x0;     /* 0x0 */
    u16 y0;     /* 0x2 */
    u16 x1;     /* 0x4 */
    u16 y1;     /* 0x6 */
    union {
        int id;     /* 0x8 */
        u32 uid;    /* 0x8: unsigned view (MapArea_GetId range test) */
    };
};

typedef char __check_MapArea_size[(sizeof(MapArea) == 0xC) ? 1 : -1];

#endif
