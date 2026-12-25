#ifndef GAME_MAPWARP_H
#define GAME_MAPWARP_H

#include "types.h"

/*
 * Warp table data_0219d740 (src/map_warp_020eacfc.cpp): u16 byte offsets per map (0x48 maps + end),
 * followed by the 12-byte warp records of every map. A warp is a trigger rectangle in 8x8 tiles;
 * Warp_Find(map, x, y, &index) finds the warp under a position (fx 8.8 pixels),
 * Warp_GetArrivalPos computes the arrival position on the destination map.
 */
struct MapWarp {
    u8 x0;       /* 0x0: trigger rectangle [x0, x1) x [y0, y1), 8x8 tiles */
    u8 y0;       /* 0x1 */
    u8 x1;       /* 0x2 */
    u8 y1;       /* 0x3 */
    u8 map;      /* 0x4: destination map */
    u8 index;    /* 0x5: destination warp index */
    u8 unk6;     /* 0x6: farm-building maps 0x41..0x47: (map - 0x41) * 2 + 0x1b */
    u8 flags;    /* 0x7: bit 0: arrival at (x, y) of the destination, else offset by (x, y)
                    of this warp; bit 1: arrival 8 pixels lower */
    s16 x;       /* 0x8: pixels */
    s16 y;       /* 0xA */
};

typedef char __check_MapWarp_size[(sizeof(MapWarp) == 0xC) ? 1 : -1];
typedef char __check_MapWarp_x[((unsigned long)&((MapWarp *)0)->x == 0x8) ? 1 : -1];

#endif
