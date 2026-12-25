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
extern const u32 s_RockAreas_Map6[] = {
    0x006004c0, 0x008004e0, 0x00000000, 0x00d00570, 0x00f00590, 0x00000001, 0x007004e0, 0x00900510,
    0x00000002,
};
extern const u32 s_RockAreas_Map7[] = {
    0x00900230, 0x00b00250, 0x00000003, 0x00a00250, 0x00c00270, 0x00000004, 0x00b002b0, 0x00d002d0,
    0x00000005, 0x00900290, 0x00b002c0, 0x00000006, 0x01800280, 0x01a002b0, 0x00000007, 0x01900250,
    0x01b00280, 0x00000008, 0x01b00270, 0x01d002a0, 0x00000009,
};
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
