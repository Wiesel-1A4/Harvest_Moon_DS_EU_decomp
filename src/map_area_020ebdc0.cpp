#include "game/MapArea.h"

/*
 * Area lookup for the maps 6 and 7: returns the id of the first area that contains (x, y)
 * (24.8 against the tables' pixel coordinates), -1 if none.
 */

extern "C" {

extern const MapArea s_RockAreas_Map6[];
extern const MapArea s_RockAreas_Map7[];

// 0x020ebdc0
s8 MapArea_GetIdMap67(int map, int x, int y) {
    u8 i;
    u8 count;
    const MapArea *areas;

    if (map == 6) {
        areas = s_RockAreas_Map6;
        count = 3;
    } else if (map == 7) {
        areas = s_RockAreas_Map7;
        count = 7;
    }
    for (i = 0; i < count; i++) {
        const MapArea *a = &areas[i];
        if (x >= a->x0 << 8 && x <= a->x1 << 8 && y >= a->y0 << 8 && y <= a->y1 << 8) {
            return a->id;
        }
    }
    return -1;
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
#pragma explicit_zero_data on
// x0, y0, x1, y1 in pixels, then the area id (MAP_LAKE and MAP_MOUNTAIN_PATH)
extern const MapArea s_RockAreas_Map6[] = {
    { 1216,  96, 1248, 128, 0 },
    { 1392, 208, 1424, 240, 1 },
    { 1248, 112, 1296, 144, 2 },
};
extern const MapArea s_RockAreas_Map7[] = {
    { 560, 144, 592, 176, 3 },
    { 592, 160, 624, 192, 4 },
    { 688, 176, 720, 208, 5 },
    { 656, 144, 704, 176, 6 },
    { 640, 384, 688, 416, 7 },
    { 592, 400, 640, 432, 8 },
    { 624, 432, 672, 464, 9 },
};
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
