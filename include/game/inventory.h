#ifndef GAME_INVENTORY_H
#define GAME_INVENTORY_H

#include "types.h"
#include "game/Containers.h"

/*
 * Item container views (0x020B8C90..0x020BA4B8, 0x020BBA34): small polymorphic objects that
 * wrap one of GameData's ItemArrays (rucksack, storage0..3, ...), usually built on the stack.
 * vtable layout {0, 0, D1, D0, Size}; known vtables:
 *   s_ItemView54_Construct_0  ItemView<54>  (ctor ItemView54_Construct): {ItemView54_Dtor, ItemView54_DeletingDtor, Size 0x0201c9b8 = 54}
 *   s_ItemView162_Construct_0  ItemView<162> (ctor ItemView162_Construct): {ItemView162_Dtor, ItemView162_DeletingDtor, Size 0x0201c9c0 = 162}
 *   s_RucksackView_Construct_0  rucksack view : ItemView<54> (ctor RucksackView_Construct, +8 = &GameData::unk108),
 *                  {RucksackView_Dtor, RucksackView_DeletingDtor, Size RucksackView_Size = 18/36/54 by rucksack level}
 *   s_FridgeView_Construct_0 / 340 / 32c / 318  storage0..3 views : ItemView<162> (ctors FridgeView_Construct /
 *                  d68 / d98 / dcc; D0 FridgeView_DeletingDtor / 2a0 / 28c / 278)
 * Stack objects are destroyed with _ZN18ScopedRucksackViewD1Ev (rucksack) / _ZN17ScopedStorageViewD1Ev (storages).
 * The vtables still live in the original data, so the classes here only declare their virtual
 * functions (no key function is defined in C++) and objects are built by calling the original
 * constructors explicitly on plain structs (ItemViewObj / RucksackViewObj).
 */
template <int N> class ItemView {
public:
    virtual ~ItemView();
    virtual u32 Size();          /* slot 2 (0x08): number of usable slots (N for the base) */

    IArray<Item> *items;         /* 0x4 */

    /* TRUE if the slots hold at least `count` of `item` (same id and variant, Item::unk3 = amount). */
    BOOL HasItems(const Item &item, int count);
    /* Takes up to `count` of `item` out of the slots, returns the number taken. */
    int RemoveItems(const Item &item, int count);
};

/* Storage for a view built by one of the constructors above (8 bytes). */
struct ItemViewObj {
    void *vtable;                /* 0x0 */
    IArray<Item> *items;         /* 0x4 */

    ItemView<162> *View162() { return (ItemView<162> *)this; }
};

/* Rucksack view (12 bytes): built with RucksackView_Construct(&view), destroyed with _ZN18ScopedRucksackViewD1Ev(&view). */
struct RucksackViewObj {
    void *vtable;                /* 0x0: s_RucksackView_Construct_0 */
    IArray<Item> *items;         /* 0x4: &GameData::rucksack */
    u8 *unk8;                    /* 0x8: &GameData::unk108 */

    ItemView<54> *View() { return (ItemView<54> *)this; }
};

/*
 * Stack views destroyed by the compiler at the end of their scope: the empty out-of-line
 * destructors are the ROM's 0x020202D4 (rucksack) / 0x02046EF0 (storages), which other code calls
 * explicitly by these names. Implicit destructor calls schedule the code around them differently
 * from explicit calls (0x020A30A0, idioms/scheduling.md [CD]).
 */
struct ScopedRucksackView : RucksackViewObj {
    ~ScopedRucksackView();
};
struct ScopedStorageView : ItemViewObj {
    ~ScopedStorageView();
};

#endif
