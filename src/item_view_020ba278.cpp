#include "game/inventory.h"

/*
 * Item views (see game/inventory.h): deleting destructors of the storage/rucksack views,
 * the ItemView<54>/<162> constructors, destructors and RemoveItems.
 */

/*
 * Unreferenced .data words at the start of the TU, {(int)0xFFFF0000, 0}: const-ref
 * temporaries of an unused static function (code dropped by mwcc, globals_data.md [DP]).
 */
static void TuRef(const int &v);
static void Unused() {
    TuRef((int)0xFFFF0000);
    TuRef(0);
}

extern "C" {

extern const Item s_EmptyItem;  /* empty item */
extern void *s_ItemView162_Construct_0[];  /* defined at the end of the file */      /* ItemView<162> vtable */
extern void *s_ItemView54_Construct_0[];  /* defined at the end of the file */      /* ItemView<54> vtable */
BOOL Item_Equals(const Item *a, const Item *b);  /* same id and variant */
void _ZdlPv(void *p);

// 0x020ba278
void *BeautyBoxView_DeletingDtor(void *self) {  // storage3 view: deleting destructor
    _ZdlPv(self);
    return self;
}

// 0x020ba28c
void *ShelfView_DeletingDtor(void *self) {  // storage2 view: deleting destructor
    _ZdlPv(self);
    return self;
}

// 0x020ba2a0
void *ToolBoxView_DeletingDtor(void *self) {  // storage1 view: deleting destructor
    _ZdlPv(self);
    return self;
}

// 0x020ba2b4
void *FridgeView_DeletingDtor(void *self) {  // storage0 view: deleting destructor
    _ZdlPv(self);
    return self;
}

// 0x020ba2c8
void *RucksackView_DeletingDtor(void *self) {  // rucksack view: deleting destructor
    _ZdlPv(self);
    return self;
}

}  // extern "C"

// 0x020ba2dc
template <> int ItemView<54>::RemoveItems(const Item &item, int count) {
    int total = count;
    for (u32 i = 0; i < Size(); i++) {
        Item *slot = &items->At(i);
        if (Item_Equals(slot, &item)) {
            if (slot->unk3 > count) {
                slot->unk3 -= count;
                count = 0;
            } else {
                int n = slot->unk3;
                *slot = s_EmptyItem;
                count -= n;
            }
        }
        if (count == 0) {
            break;
        }
    }
    return total - count;
}

extern "C" {

// 0x020ba3a0
void ItemView54_Construct(ItemViewObj *self, IArray<Item> *items) {  // ItemView<54>::ItemView
    self->vtable = s_ItemView54_Construct_0;
    self->items = items;
}

}  // extern "C"

// 0x020ba3b4
template <> int ItemView<162>::RemoveItems(const Item &item, int count) {
    int total = count;
    for (u32 i = 0; i < Size(); i++) {
        Item *slot = &items->At(i);
        if (Item_Equals(slot, &item)) {
            if (slot->unk3 > count) {
                slot->unk3 -= count;
                count = 0;
            } else {
                int n = slot->unk3;
                *slot = s_EmptyItem;
                count -= n;
            }
        }
        if (count == 0) {
            break;
        }
    }
    return total - count;
}

extern "C" {

// 0x020ba478
void ItemView162_Construct(ItemViewObj *self, IArray<Item> *items) {  // ItemView<162>::ItemView
    self->vtable = s_ItemView162_Construct_0;
    self->items = items;
}

// 0x020ba48c
void ItemView54_Dtor(void *self) {  // ItemView<54>: destructor
}

// 0x020ba490
void *ItemView54_DeletingDtor(void *self) {  // ItemView<54>: deleting destructor
    _ZdlPv(self);
    return self;
}

// 0x020ba4a4
void *ItemView162_DeletingDtor(void *self) {  // ItemView<162>: deleting destructor
    _ZdlPv(self);
    return self;
}

}  // extern "C"

/* Vtables of the TU ({0, 0} header, then the slots), written out. */
namespace vtfn {
extern "C" void BeautyBoxView_Dtor(void);
extern "C" void BeautyBoxView_DeletingDtor(void);
extern "C" void ItemView162_Size(void);
extern "C" void ShelfView_Dtor(void);
extern "C" void ShelfView_DeletingDtor(void);
extern "C" void ToolBoxView_Dtor(void);
extern "C" void ToolBoxView_DeletingDtor(void);
extern "C" void FridgeView_Dtor(void);
extern "C" void FridgeView_DeletingDtor(void);
extern "C" void RucksackView_Dtor(void);
extern "C" void RucksackView_DeletingDtor(void);
extern "C" void RucksackView_Size(void);
extern "C" void ItemView162_Dtor(void);
extern "C" void ItemView162_DeletingDtor(void);
extern "C" void ItemView54_Dtor(void);
extern "C" void ItemView54_DeletingDtor(void);
extern "C" void ItemView54_Size(void);
}
#pragma explicit_zero_data on
static void *s_unk0218a310[] = {NULL, NULL};  /* vtable header */
#pragma explicit_zero_data reset
extern "C" void *s_BeautyBoxView_Construct_0[] = {
    (void *)vtfn::BeautyBoxView_Dtor, (void *)vtfn::BeautyBoxView_DeletingDtor, (void *)vtfn::ItemView162_Size,
};
#pragma explicit_zero_data on
static void *s_unk0218a324[] = {NULL, NULL};  /* vtable header */
#pragma explicit_zero_data reset
extern "C" void *s_ShelfView_Construct_0[] = {
    (void *)vtfn::ShelfView_Dtor, (void *)vtfn::ShelfView_DeletingDtor, (void *)vtfn::ItemView162_Size,
};
#pragma explicit_zero_data on
static void *s_unk0218a338[] = {NULL, NULL};  /* vtable header */
#pragma explicit_zero_data reset
extern "C" void *s_ToolBoxView_Construct_0[] = {
    (void *)vtfn::ToolBoxView_Dtor, (void *)vtfn::ToolBoxView_DeletingDtor, (void *)vtfn::ItemView162_Size,
};
#pragma explicit_zero_data on
static void *s_unk0218a34c[] = {NULL, NULL};  /* vtable header */
#pragma explicit_zero_data reset
extern "C" void *s_FridgeView_Construct_0[] = {
    (void *)vtfn::FridgeView_Dtor, (void *)vtfn::FridgeView_DeletingDtor, (void *)vtfn::ItemView162_Size,
};
#pragma explicit_zero_data on
static void *s_unk0218a360[] = {NULL, NULL};  /* vtable header */
#pragma explicit_zero_data reset
extern "C" void *s_RucksackView_Construct_0[] = {
    (void *)vtfn::RucksackView_Dtor, (void *)vtfn::RucksackView_DeletingDtor, (void *)vtfn::RucksackView_Size,
};
#pragma explicit_zero_data on
static void *s_unk0218a374[] = {NULL, NULL};  /* vtable header */
#pragma explicit_zero_data reset
extern "C" void *s_ItemView162_Construct_0[] = {
    (void *)vtfn::ItemView162_Dtor, (void *)vtfn::ItemView162_DeletingDtor, (void *)vtfn::ItemView162_Size,
};
#pragma explicit_zero_data on
static void *s_unk0218a388[] = {NULL, NULL};  /* vtable header */
#pragma explicit_zero_data reset
extern "C" void *s_ItemView54_Construct_0[] = {
    (void *)vtfn::ItemView54_Dtor, (void *)vtfn::ItemView54_DeletingDtor, (void *)vtfn::ItemView54_Size,
};
