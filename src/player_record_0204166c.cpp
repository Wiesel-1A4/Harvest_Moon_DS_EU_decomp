#include "game/RecordPage.h"
#include "game/data_table.h"

/* {key, value} pair of the lookup table s_ToolExpIndex (8 entries). */
struct ToolExpPair {
    int key;    /* 0x0 */
    int value;  /* 0x4 */
};

extern "C" {

extern const ToolExpPair s_ToolExpIndex[];
BOOL Inventory_CountItem(const Item *item);

/* s_ToolExpIndex lookup: the value for `key`, 3 if it is not in the table. */
// 0x0204166c
int PlayerRecordMenu_GetToolExpIndex(PlayerRecordMenu *self, int key) {
    for (u32 i = 0; i < 8; i++) {
        if (key == s_ToolExpIndex[i].key) {
            return s_ToolExpIndex[i].value;
        }
    }
    return 3;
}

/* TRUE if item `id` is held in any of its 100 variants (Inventory_CountItem). */
// 0x020416a4
BOOL Inventory_HasItemAnyVariant(u16 id) {
    Item item;
    item.id = id;
    for (int variant = 0; variant < 100; variant++) {
        item.variant = variant;
        if (Inventory_CountItem(&item)) {
            return TRUE;
        }
    }
    return FALSE;
}

// 0x020416e0
PlayerRecordMenu *PlayerRecordMenu_Dtor(PlayerRecordMenu *self) {
    ListMenuBase_DtorBody(self);
    return self;
}

// 0x020416f4
PlayerRecordMenu *PlayerRecordMenu_DeletingDtor(PlayerRecordMenu *self) {
    ListMenuBase_DtorBody(self);
    _ZdlPv(self);
    return self;
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
#pragma explicit_zero_data on
/* {key, value} pairs; see PlayerRecordMenu_GetToolExpIndex. */
/* {key, value} pairs; see PlayerRecordMenu_GetToolExpIndex. */
extern const ToolExpPair s_ToolExpIndex[] = {
    { 3, 3 },
    { 4, 4 },
    { 0, 0 },
    { 2, 2 },
    { 5, 5 },
    { 1, 1 },
    { 7, 7 },
    { 6, 6 },
};
extern const MenuTemplates s_MenuTemplates_0214c0e0 = { { { 0, 4 }, { 0, 3 }, { 0, 2 } }, { { 4 }, { 3 }, { 2 }, { 6 }, { 5 } } };
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
