#include "game/inventory.h"

/*
 * Item helpers of the script natives (_ZN12ScriptRunner10CallNativeEi): remove every stack of an item, find an item,
 * empty a slot - for the rucksack and the four storages.
 */

template <int N> static inline bool IsValidIndex(ItemView<N> *view, u32 i) {
    return i < view->Size();
}

extern "C" {

extern const Item s_EmptyItem;  /* empty item */
void _ZN18ScopedRucksackViewD1Ev(void *view);   /* rucksack view destructor */
u32 ItemView54_Find(RucksackViewObj *view, const Item *item, u32 start);
u32 ItemView162_Find(ItemViewObj *view, const Item *item, u32 start);
void _ZN17ScopedStorageViewD1Ev(void *view);   /* storage view destructor */
RucksackViewObj *RucksackView_Construct(RucksackViewObj *self);
ItemViewObj *FridgeView_Construct(ItemViewObj *self);
ItemViewObj *ToolBoxView_Construct(ItemViewObj *self);
ItemViewObj *ShelfView_Construct(ItemViewObj *self);
ItemViewObj *BeautyBoxView_Construct(ItemViewObj *self);

// 0x0212b488
void Rucksack_RemoveAll(const Item *item) {
    RucksackViewObj view;
    RucksackView_Construct(&view);
    u32 i = ItemView54_Find(&view, item, 0);
    while (IsValidIndex(view.View(), i)) {
        view.items->At(i) = s_EmptyItem;
        i = ItemView54_Find(&view, item, 0);
    }
    _ZN18ScopedRucksackViewD1Ev(&view);
}

// 0x0212b55c
void Fridge_RemoveAll(const Item *item) {
    ItemViewObj view;
    FridgeView_Construct(&view);
    u32 i = ItemView162_Find(&view, item, 0);
    while (IsValidIndex(view.View162(), i)) {
        view.items->At(i) = s_EmptyItem;
        i = ItemView162_Find(&view, item, 0);
    }
    _ZN17ScopedStorageViewD1Ev(&view);
}

// 0x0212b630
void ToolBox_RemoveAll(const Item *item) {
    ItemViewObj view;
    ToolBoxView_Construct(&view);
    u32 i = ItemView162_Find(&view, item, 0);
    while (IsValidIndex(view.View162(), i)) {
        view.items->At(i) = s_EmptyItem;
        i = ItemView162_Find(&view, item, 0);
    }
    _ZN17ScopedStorageViewD1Ev(&view);
}

// 0x0212b704
void Shelf_RemoveAll(const Item *item) {
    ItemViewObj view;
    ShelfView_Construct(&view);
    u32 i = ItemView162_Find(&view, item, 0);
    while (IsValidIndex(view.View162(), i)) {
        view.items->At(i) = s_EmptyItem;
        i = ItemView162_Find(&view, item, 0);
    }
    _ZN17ScopedStorageViewD1Ev(&view);
}

// 0x0212b7d8
void BeautyBox_RemoveAll(const Item *item) {
    ItemViewObj view;
    BeautyBoxView_Construct(&view);
    u32 i = ItemView162_Find(&view, item, 0);
    while (IsValidIndex(view.View162(), i)) {
        view.items->At(i) = s_EmptyItem;
        i = ItemView162_Find(&view, item, 0);
    }
    _ZN17ScopedStorageViewD1Ev(&view);
}

// 0x0212b8ac
int Rucksack_FindItem(const Item *item) {
    RucksackViewObj view;
    RucksackView_Construct(&view);
    u32 i = ItemView54_Find(&view, item, 0);
    if (!IsValidIndex(view.View(), i)) {
        i = -1;
    }
    _ZN18ScopedRucksackViewD1Ev(&view);
    return i;
}

// 0x0212b90c
int ToolBox_FindItem(const Item *item) {
    ItemViewObj view;
    ToolBoxView_Construct(&view);
    u32 i = ItemView162_Find(&view, item, 0);
    if (!IsValidIndex(view.View162(), i)) {
        i = -1;
    }
    _ZN17ScopedStorageViewD1Ev(&view);
    return i;
}

// 0x0212b96c
int Fridge_FindItem(const Item *item) {
    ItemViewObj view;
    FridgeView_Construct(&view);
    u32 i = ItemView162_Find(&view, item, 0);
    if (!IsValidIndex(view.View162(), i)) {
        i = -1;
    }
    _ZN17ScopedStorageViewD1Ev(&view);
    return i;
}

// 0x0212b9cc
int Shelf_FindItem(const Item *item) {
    ItemViewObj view;
    ShelfView_Construct(&view);
    u32 i = ItemView162_Find(&view, item, 0);
    if (!IsValidIndex(view.View162(), i)) {
        i = -1;
    }
    _ZN17ScopedStorageViewD1Ev(&view);
    return i;
}

// 0x0212ba2c
int BeautyBox_FindItem(const Item *item) {
    ItemViewObj view;
    BeautyBoxView_Construct(&view);
    u32 i = ItemView162_Find(&view, item, 0);
    if (!IsValidIndex(view.View162(), i)) {
        i = -1;
    }
    _ZN17ScopedStorageViewD1Ev(&view);
    return i;
}

// 0x0212ba8c
void Rucksack_ClearSlot(int index) {
    if (index < 0) {
        return;
    }
    RucksackViewObj view;
    RucksackView_Construct(&view);
    if (IsValidIndex(view.View(), index)) {
        view.items->At(index) = s_EmptyItem;
    }
    _ZN18ScopedRucksackViewD1Ev(&view);
}

// 0x0212bb10
void ToolBox_ClearSlot(int index) {
    if (index < 0) {
        return;
    }
    ItemViewObj view;
    ToolBoxView_Construct(&view);
    if (IsValidIndex(view.View162(), index)) {
        view.items->At(index) = s_EmptyItem;
    }
    _ZN17ScopedStorageViewD1Ev(&view);
}

// 0x0212bb94
void Fridge_ClearSlot(int index) {
    if (index < 0) {
        return;
    }
    ItemViewObj view;
    FridgeView_Construct(&view);
    if (IsValidIndex(view.View162(), index)) {
        view.items->At(index) = s_EmptyItem;
    }
    _ZN17ScopedStorageViewD1Ev(&view);
}

// 0x0212bc18
void Shelf_ClearSlot(int index) {
    if (index < 0) {
        return;
    }
    ItemViewObj view;
    ShelfView_Construct(&view);
    if (IsValidIndex(view.View162(), index)) {
        view.items->At(index) = s_EmptyItem;
    }
    _ZN17ScopedStorageViewD1Ev(&view);
}

// 0x0212bc9c
void BeautyBox_ClearSlot(int index) {
    if (index < 0) {
        return;
    }
    ItemViewObj view;
    BeautyBoxView_Construct(&view);
    if (IsValidIndex(view.View162(), index)) {
        view.items->At(index) = s_EmptyItem;
    }
    _ZN17ScopedStorageViewD1Ev(&view);
}

}  // extern "C"
