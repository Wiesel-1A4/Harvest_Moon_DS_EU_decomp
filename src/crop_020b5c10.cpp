#include "game/map_tile.h"
#include "game/data_table.h"

extern "C" {

extern const u8 s_SoilOfFieldMap[];
extern const s8 s_SoilDays_Crops[];
extern const s8 s_SoilDays_Trees[];

/* Adjusts `value` by one step depending on table s_SoilOfFieldMap[i] and the tile's stage/size. */
// 0x020b5c10
u32 Crop_AdjustStageDays(u32 value, int i, MapTile *t) {
    int v = s_SoilOfFieldMap[i];
    int level;
    if (t->lo.type == 1) {
        v = s_SoilDays_Crops[v];
        level = t->a.stage;
        if (t->a.kind == 0x14 && level > 0) {
            level--;
        }
    } else if (t->lo.type == 2) {
        v = s_SoilDays_Trees[v];
        level = t->b.size;
    }
    if (v < -level && value > 1) {
        return value - 1;
    }
    if (v > level) {
        value++;
    }
    return value;
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
#pragma explicit_zero_data on
// MapId of the ten field maps
extern const U8Table<12> g_FieldMapIds = { {
    0x01, 0x02, 0x03, 0x06, 0x07, 0x09, 0x2F, 0x31, 0x32, 0x33, 0x00, 0x00,
} };
// soil kind of each field map (same order)
extern const U8Table<12> s_SoilOfFieldMap = { {
    0, 3, 2, 4, 1, 1, 5, 0, 0, 0, 0, 0,
} };
// by soil kind: -1 to -2 = a stage takes one day less, 1 = one day more (Crop_AdjustStageDays)
extern const S8Table<8> s_SoilDays_Crops = { {
     0, -1,  1,  1,  1, -2,  0,  0,
} };
extern const S8Table<8> s_SoilDays_Trees = { {
     0, -1,  1,  1,  1, -2,  0,  0,
} };
extern const MenuTemplates s_MenuTemplates_021543a4 = { { { 0, 3 }, { 0, 2 }, { 0, 4 } }, { { 5 }, { 4 }, { 3 }, { 6 }, { 2 } } };
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
