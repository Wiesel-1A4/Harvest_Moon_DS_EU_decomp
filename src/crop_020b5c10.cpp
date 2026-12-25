#include "game/map_tile.h"

extern "C" {

extern const u8 data_02154388[];
extern const s8 data_02154394[];
extern const s8 data_0215439c[];

/* Adjusts `value` by one step depending on table data_02154388[i] and the tile's stage/size. */
// 0x020b5c10
u32 Crop_AdjustStageDays(u32 value, int i, MapTile *t) {
    int v = data_02154388[i];
    int level;
    if (t->lo.type == 1) {
        v = data_02154394[v];
        level = t->a.stage;
        if (t->a.kind == 0x14 && level > 0) {
            level--;
        }
    } else if (t->lo.type == 2) {
        v = data_0215439c[v];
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
extern const u32 g_FieldMapIds[] = {
    0x06030201, 0x312f0907, 0x00003332,
};
extern const u32 data_02154388[] = {
    0x04020300, 0x00050101, 0x00000000,
};
extern const u32 data_02154394[] = {
    0x0101ff00, 0x0000fe01,
};
extern const u32 data_0215439c[] = {
    0x0101ff00, 0x0000fe01, 0x00000000, 0x00000003, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000002, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000004, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000005,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000004,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000003,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000006,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000002,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
};
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
