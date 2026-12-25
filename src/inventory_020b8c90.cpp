#include "game/GameData.h"
#include "game/inventory.h"

/* Inventory: rucksack/storage views, adding and removing items, equipment slots. */

extern "C" {

extern const Item s_EmptyItem;  /* empty item */
extern const Item s_SetSlot1Full_0;
extern char s_BeautyBoxView_Construct_0[];
extern char s_ShelfView_Construct_0[];
extern char s_ToolBoxView_Construct_0[];
extern char s_FridgeView_Construct_0[];
extern char s_RucksackView_Construct_0[];
extern GameData *g_GameData;
void _ZN18ScopedRucksackViewD1Ev(void *view);   /* rucksack view destructor */
BOOL ItemView54_HasRoom(RucksackViewObj *view, const Item *item, int count);
int ItemView54_Add(RucksackViewObj *view, const Item *item, int amount);  /* add, returns amount added */
u32 ItemView54_Find(RucksackViewObj *view, const Item *item, u32 start);  /* index of item from start */
int ItemView162_Add(ItemViewObj *view, const Item *item, int amount);     /* add, returns amount added */
u32 ItemView162_Find(ItemViewObj *view, const Item *item, u32 start);
void _ZN17ScopedStorageViewD1Ev(void *view);   /* storage view destructor */
bool Building_GetOwnedBit(int index);
int Building_GetStock(int x);
void Building_AddStock(int x, s16 n);
void Building_SubStock(int x, s16 n);
BOOL Item_IsNone(const Item *item);                     /* empty */
BOOL Item_Equals(const Item *a, const Item *b);         /* same id and variant */
int Item_GetKind(const Item *item);
BOOL Item_IsCursed(const Item *item);
BOOL Item_FitsRucksack(const Item *item);
BOOL Item_FitsFridge(const Item *item);
BOOL Item_FitsToolBox(const Item *item);
BOOL Item_FitsShelf(const Item *item);
BOOL Item_FitsBeautyBox(const Item *item);
int Item_GetStorageKind(const Item *item);
int Item_GetKindById(int id);
Item *Player_GetTool(void);
Item *Player_GetHeldItem(void);
Item *Player_GetAccessory(void);
BOOL Player_SetTool(const Item *item);
BOOL Player_SetHeldItem(const Item *item);
BOOL Player_SetAccessory(const Item *item);
void ItemView54_Construct(ItemViewObj *self, IArray<Item> *items);
void ItemView162_Construct(ItemViewObj *self, IArray<Item> *items);
int _Z17Rucksack_GetLevelv(void);

RucksackViewObj *RucksackView_Construct(RucksackViewObj *self);
Item *ItemView54_End(ItemView<54> *self);
ItemViewObj *FridgeView_Construct(ItemViewObj *self);
ItemViewObj *ToolBoxView_Construct(ItemViewObj *self);
ItemViewObj *ShelfView_Construct(ItemViewObj *self);
ItemViewObj *BeautyBoxView_Construct(ItemViewObj *self);
u32 Inventory_FindKindSlot(RucksackViewObj *view, int kind, int *pos);
void Item_Swap(Item *a, Item *b);
int Rucksack_CountItem(const Item *item, RucksackViewObj *view);
int Storage_CountItem(const Item *item, ItemViewObj *view);
int CounterItem_GetIndex(int x);
Item CounterItem_GetItem(int x);
int CounterItem_GetBuilding(int x);
int CounterItem_Add(int x, int amount);
int Inventory_AddToRucksack(const Item *item, int amount);
int Rucksack_AddItems(const Item *item, int amount);
int Fridge_AddItems(const Item *item, int amount);
int ToolBox_AddItems(const Item *item, int amount);
int Shelf_AddItems(const Item *item, int amount);
int BeautyBox_AddItems(const Item *item, int amount);
int Player_AddToToolSlot(const Item *item, int amount);
int Player_AddToHeldSlot(const Item *item, int amount);
int Player_AddToAccessorySlot(const Item *item, int amount);
void _ZN8ItemViewILi54EE11RemoveItemsERK4Itemi(void);
void _ZN8ItemViewILi162EE11RemoveItemsERK4Itemi(void);

}  // extern "C"

static inline Item MakeItem(const Item &src, int n) {
    Item add;
    add.id = src.id;
    add.variant = src.variant;
    add.unk3 = n;
    Item &r = add;
    return r;
}

/* Equipment slot 1 = {src.id, src.variant, 99} (the constant half from the .rodata template). */
static inline void SetSlot1Full(const Item &src) {
    Item t;
    ((u16 *)&t)[1] = ((const u16 *)&s_SetSlot1Full_0)[3];
    t.id = src.id;
    t.variant = src.variant;
    Player_SetHeldItem(&t);
}

static inline void SetSlot1(const Item &src, int n) {
    Item t;
    t.id = src.id;
    t.variant = src.variant;
    t.unk3 = n;
    Player_SetHeldItem(&t);
}

static inline void AddAmount(Item *item, int n) {
    item->unk3 += n;
}

template <int N> static inline bool IsValidIndex(ItemView<N> *view, u32 i) {
    return i < view->Size();
}

/* Whether `q` points into the usable slots of the view. */
static inline bool IsValidPos(RucksackViewObj *view, Item *q) {
    return (u32)(q - view->items->Begin()) < view->View()->Size();
}

/* Predicate: the item is of kind `kind` (Item_GetKind). */
struct KindEq {
    int kind;
    KindEq(int k) : kind(k) {}
    bool operator()(const Item &item) const { return kind == Item_GetKind(&item); }
};

/* std::find_if. */
template <class P> static inline Item *FindIf(Item *first, Item *last, const P &pred) {
    while (first != last && !pred(*first)) {
        ++first;
    }
    return first;
}

extern "C" {

// 0x020b8c90
RucksackViewObj *RucksackView_Construct(RucksackViewObj *self) {
    ItemView54_Construct((ItemViewObj *)self, &g_GameData->rucksack);
    self->vtable = s_RucksackView_Construct_0;
    self->unk8 = g_GameData->unk108;
    return self;
}

// 0x020b8cd0
u32 RucksackView_Size(RucksackViewObj *self) {  // rucksack view: Size()
    switch (_Z17Rucksack_GetLevelv()) {
    case 0:
        return 0x12;
    case 1:
        return 0x24;
    }
    return 0x36;
}

// 0x020b8d04
Item *ItemView54_End(ItemView<54> *self) {  // End()
    Item *begin = self->items->Begin();
    return begin + self->Size();
}

// 0x020b8d38
ItemViewObj *FridgeView_Construct(ItemViewObj *self) {  // storage0 view constructor
    ItemView162_Construct(self, &g_GameData->storage0);
    self->vtable = s_FridgeView_Construct_0;
    return self;
}

// 0x020b8d68
ItemViewObj *ToolBoxView_Construct(ItemViewObj *self) {  // storage1 view constructor
    ItemView162_Construct(self, &g_GameData->storage1);
    self->vtable = s_ToolBoxView_Construct_0;
    return self;
}

// 0x020b8d98
ItemViewObj *ShelfView_Construct(ItemViewObj *self) {  // storage2 view constructor
    ItemView162_Construct(self, &g_GameData->storage2);
    self->vtable = s_ShelfView_Construct_0;
    return self;
}

// 0x020b8dcc
ItemViewObj *BeautyBoxView_Construct(ItemViewObj *self) {  // storage3 view constructor
    ItemView162_Construct(self, &g_GameData->storage3);
    self->vtable = s_BeautyBoxView_Construct_0;
    return self;
}

// 0x020b8dfc
u32 Inventory_FindKindSlot(RucksackViewObj *view, int kind, int *pos) {
    int n;
    int count;
    Item *p = view->items->Begin();
    count = 0;
    for (;; p++) {
        int k = Item_GetKindById(p->id);
        if (k != kind) {
            continue;
        }
        Item *q = FindIf(p, ItemView54_End(view->View()), KindEq(kind));
        if (!IsValidPos(view, q)) {
            break;
        }
        count++;
    }
    if (count != 0) {
        if (*pos < 0) {
            *pos += count;
        } else if ((u32)*pos >= (u32)count) {
            if ((*pos -= count) < 0) {
                *pos = 1;
            }
        }
    } else {
        *pos = 0;
    }
    p = view->items->Begin();
    n = 0;
    if (*pos != 0) {
        for (;; p++) {
            int k = Item_GetKindById(p->id);
            if (k != kind) {
                continue;
            }
            Item *q = FindIf(p, ItemView54_End(view->View()), KindEq(kind));
            u32 i = q - view->items->Begin();
            if (!IsValidIndex(view->View(), i)) {
                break;
            }
            if (n == *pos) {
                return i;
            }
            n++;
        }
    }
    return FindIf(p, ItemView54_End(view->View()), KindEq(kind)) - view->items->Begin();
}


// 0x020b90b4
BOOL Inventory_SwapEquipSlot(int slot, int idx) {  // swap equipment slot `slot` with rucksack slot `idx`
    BOOL added;
    BOOL moved;
    u32 i;
    RucksackViewObj rv;
    RucksackView_Construct(&rv);
    i = Inventory_FindKindSlot(&rv, slot, (int *)idx);
    Item item = s_EmptyItem;
    added = FALSE;
    moved = FALSE;
    Item cur = slot != 2 ? (slot != 1 ? *Player_GetTool() : *Player_GetHeldItem()) : *Player_GetAccessory();
    if (Item_FitsRucksack(&cur) && !Item_IsCursed(&cur)) {
        if (IsValidIndex(rv.View(), i)) {
            Item_Swap(&item, &rv.items->At(i));
            moved = TRUE;
        }
        if (!Item_IsNone(&cur)) {
            int n = cur.unk3;
            if (ItemView54_HasRoom(&rv, &cur, n)) {
                ItemView54_Add(&rv, &cur, n);
                added = TRUE;
            }
        }
        if (moved | added) {
            switch (slot) {
            case 1:
                Player_SetHeldItem(&item);
                break;
            case 2:
                Player_SetAccessory(&item);
                break;
            default:
                Player_SetTool(&item);
                break;
            }
        }
    }
    _ZN18ScopedRucksackViewD1Ev(&rv);
    return added | moved ? TRUE : FALSE;
}

// 0x020b927c
void Item_Swap(Item *a, Item *b) {  // swap
    Item tmp = *a;
    *a = *b;
    *b = tmp;
}

// 0x020b92c4
int Inventory_CountItem(const Item *item) {  // amount of `item` owned (equipment, rucksack, storages, counters)
    int n = 0;
    RucksackViewObj rv;
    Item a = *Player_GetTool();
    Item b = *Player_GetHeldItem();
    Item c = *Player_GetAccessory();
    ItemViewObj s0;
    ItemViewObj s1;
    ItemViewObj s2;
    ItemViewObj s3;
    if (Item_Equals(item, &a)) {
        n += a.unk3;
    }
    if (Item_Equals(item, &b)) {
        n += b.unk3;
    }
    if (Item_Equals(item, &c)) {
        n += c.unk3;
    }
    RucksackView_Construct(&rv);
    FridgeView_Construct(&s0);
    ToolBoxView_Construct(&s1);
    ShelfView_Construct(&s2);
    BeautyBoxView_Construct(&s3);
    n += Rucksack_CountItem(item, &rv);
    n += Storage_CountItem(item, &s0);
    n += Storage_CountItem(item, &s1);
    n += Storage_CountItem(item, &s2);
    n += Storage_CountItem(item, &s3);
    switch (item->id) {
    case 0x18d:
        n += Building_GetStock(0);
        break;
    case 0x18e:
        n += Building_GetStock(1);
        break;
    case 0x18f:
        n += Building_GetStock(2);
        break;
    case 0xf:
        n += Building_GetStock(3);
        break;
    }
    _ZN17ScopedStorageViewD1Ev(&s3);
    _ZN17ScopedStorageViewD1Ev(&s2);
    _ZN17ScopedStorageViewD1Ev(&s1);
    _ZN17ScopedStorageViewD1Ev(&s0);
    _ZN18ScopedRucksackViewD1Ev(&rv);
    return n;
}

// 0x020b948c
int Rucksack_CountItem(const Item *item, RucksackViewObj *view) {  // amount of `item` in the rucksack
    u32 i = 0;
    int sum = 0;
    for (;;) {
        i = ItemView54_Find(view, item, i);
        if (!IsValidIndex(view->View(), i)) {
            break;
        }
        sum += view->items->At(i).unk3;
        i++;
    }
    return sum;
}

// 0x020b950c
int Storage_CountItem(const Item *item, ItemViewObj *view) {  // amount of `item` in a storage
    u32 i = 0;
    int sum = 0;
    for (;;) {
        i = ItemView162_Find(view, item, i);
        if (!IsValidIndex(view->View162(), i)) {
            break;
        }
        sum += view->items->At(i).unk3;
        i++;
    }
    return sum;
}

// 0x020b958c
int CounterItem_GetIndex(int x) {
    switch (x) {
    case 1:
        return 0;
    case 2:
        return 1;
    case 3:
        return 2;
    }
    return 3;
}

// 0x020b95c8
Item CounterItem_GetItem(int x) {
    Item item = s_SetSlot1Full_0;
    s16 id;
    if (x == 1) {
        id = 0x18D;
    } else if (x == 2) {
        id = 0x18E;
    } else if (x == 3) {
        id = 0x18F;
    } else {
        id = 0xF;
    }
    item.id = id;
    return item;
}

// 0x020b9634
int CounterItem_GetBuilding(int x) {
    switch (x) {
    case 0:
        return 4;
    case 1:
        return 5;
    case 2:
        return 6;
    case 4:
        return 2;
    case 5:
    case 6:
    case 7:
        return 0xF;
    }
    return 3;
}

// 0x020b9690
int CounterItem_Add(int x, int amount) {
    if (g_GameData->unk61EC[CounterItem_GetBuilding(x) - 3].flag) {
        int n = Building_GetStock(x);
        if (amount < 0) {
            if (n + amount < 0) {
                Building_SubStock(x, n);
                amount += n;
            } else {
                Building_SubStock(x, amount);
                amount = 0;
            }
        } else if (n + amount > 999) {
            s16 add = 999 - n;
            Building_AddStock(x, add);
            amount -= add;
        } else {
            Building_AddStock(x, amount);
            amount = 0;
        }
    }
    return amount;
}

// 0x020b9760
int Inventory_AddToRucksack(const Item *item, int amount) {
    return Rucksack_AddItems(item, amount);
}

// 0x020b976c
int Rucksack_AddItems(const Item *item, int amount) {  // add (or remove, amount < 0) to the rucksack
    RucksackViewObj view;
    RucksackView_Construct(&view);
    if (amount < 0) {
        amount += view.View()->RemoveItems(*item, -amount);
    } else {
        amount -= ItemView54_Add(&view, item, amount);
    }
    _ZN18ScopedRucksackViewD1Ev(&view);
    return amount;
}

// 0x020b97c4
int Inventory_AddCounterItem(int x, int amount) {  // add (or remove) `amount` of the counter item `x` (fodder etc.)
    int rest = CounterItem_Add(CounterItem_GetIndex(x), amount);
    if (rest == 0) {
        goto end;
    }
    Item item = CounterItem_GetItem(x);
    if (rest == 0) {
        goto end;
    }
    if (Building_GetOwnedBit(8) && Item_FitsFridge(&item)) {
        rest = Fridge_AddItems(&item, rest);
    }
    if (rest == 0) {
        goto end;
    }
    if (Building_GetOwnedBit(0) && Item_FitsToolBox(&item)) {
        rest = ToolBox_AddItems(&item, rest);
    }
    if (rest == 0) {
        goto end;
    }
    if (Building_GetOwnedBit(7) && Item_FitsShelf(&item)) {
        rest = Shelf_AddItems(&item, rest);
    }
    if (rest == 0) {
        goto end;
    }
    if (Building_GetOwnedBit(1) && Item_FitsBeautyBox(&item)) {
        rest = BeautyBox_AddItems(&item, rest);
    }
    if (rest == 0) {
        goto end;
    }
    if (Item_FitsRucksack(&item)) {
        rest = Inventory_AddToRucksack(&item, rest);
    }
    if (rest == 0) {
        goto end;
    }
    Item slot = *Player_GetHeldItem();
    if (rest < 0) {
        if (Item_Equals(&slot, &item)) {
            int sum = rest + slot.unk3;
            if (sum > 0) {
                slot.unk3 = *(volatile s8 *)&slot.unk3 + rest;
                rest = 0;
                Player_SetHeldItem(&slot);
            } else {
                rest = sum;
                Player_SetHeldItem(&s_EmptyItem);
            }
        }
    } else if (Item_IsNone(&slot)) {
        Item t = MakeItem(item, rest > 99 ? 99 : rest);
        Player_SetHeldItem(&t);
        rest = rest > 99 ? rest - 99 : 0;
    } else if (Item_Equals(&slot, &item)) {
        if (rest + slot.unk3 > 99) {
            SetSlot1Full(item);
            rest -= 99 - slot.unk3;
        } else {
            SetSlot1(item, rest);
            rest = 0;
        }
    }
end:
    return amount - rest;
}

// 0x020b9a68
int Fridge_AddItems(const Item *item, int amount) {  // add (or remove, amount < 0) to a storage
    ItemViewObj view;
    FridgeView_Construct(&view);
    if (amount < 0) {
        amount += view.View162()->RemoveItems(*item, -amount);
    } else {
        amount -= ItemView162_Add(&view, item, amount);
    }
    _ZN17ScopedStorageViewD1Ev(&view);
    return amount;
}

// 0x020b9ac0
int ToolBox_AddItems(const Item *item, int amount) {  // add (or remove, amount < 0) to a storage
    ItemViewObj view;
    ToolBoxView_Construct(&view);
    if (amount < 0) {
        amount += view.View162()->RemoveItems(*item, -amount);
    } else {
        amount -= ItemView162_Add(&view, item, amount);
    }
    _ZN17ScopedStorageViewD1Ev(&view);
    return amount;
}

// 0x020b9b18
int Shelf_AddItems(const Item *item, int amount) {  // add (or remove, amount < 0) to a storage
    ItemViewObj view;
    ShelfView_Construct(&view);
    if (amount < 0) {
        amount += view.View162()->RemoveItems(*item, -amount);
    } else {
        amount -= ItemView162_Add(&view, item, amount);
    }
    _ZN17ScopedStorageViewD1Ev(&view);
    return amount;
}

// 0x020b9b70
int BeautyBox_AddItems(const Item *item, int amount) {  // add (or remove, amount < 0) to a storage
    ItemViewObj view;
    BeautyBoxView_Construct(&view);
    if (amount < 0) {
        amount += view.View162()->RemoveItems(*item, -amount);
    } else {
        amount -= ItemView162_Add(&view, item, amount);
    }
    _ZN17ScopedStorageViewD1Ev(&view);
    return amount;
}

// 0x020b9bc8
int Inventory_AddItem(const Item *item, int amount) {  // add (or remove) `amount` of `item`: equipment, rucksack, then storage
    int rest = amount;
    switch (Item_GetKind(item)) {
    case 0:
        rest -= Player_AddToToolSlot(item, amount);
        break;
    case 1:
        rest -= Player_AddToHeldSlot(item, amount);
        break;
    case 2:
        rest -= Player_AddToAccessorySlot(item, amount);
        break;
    }
    if (rest != 0) {
        rest = Inventory_AddToRucksack(item, rest);
    }
    if (rest == 0) {
        goto end;
    }
    switch (Item_GetStorageKind(item)) {
    case 0:
        if (Building_GetOwnedBit(8)) {
            rest = Fridge_AddItems(item, rest);
        }
        break;
    case 1:
        if (Building_GetOwnedBit(0)) {
            rest = ToolBox_AddItems(item, rest);
        }
        break;
    case 2:
        if (Building_GetOwnedBit(7)) {
            rest = Shelf_AddItems(item, rest);
        }
        break;
    case 3:
        if (Building_GetOwnedBit(1)) {
            rest = BeautyBox_AddItems(item, rest);
        }
        break;
    case 4:
        rest = CounterItem_Add(0, rest);
        if (rest != 0 && Building_GetOwnedBit(7)) {
            rest = Shelf_AddItems(item, rest);
        }
        break;
    case 5:
        rest = CounterItem_Add(1, rest);
        if (rest != 0 && Building_GetOwnedBit(7)) {
            rest = Shelf_AddItems(item, rest);
        }
        break;
    case 6:
        rest = CounterItem_Add(2, rest);
        if (rest != 0 && Building_GetOwnedBit(7)) {
            rest = Shelf_AddItems(item, rest);
        }
        break;
    case 7:
        rest = CounterItem_Add(3, rest);
        if (rest != 0 && Building_GetOwnedBit(7)) {
            rest = Shelf_AddItems(item, rest);
        }
        break;
    case 8:
        rest = CounterItem_Add(4, rest);
        if (rest != 0 && Building_GetOwnedBit(7)) {
            rest = Shelf_AddItems(item, rest);
        }
        break;
    case 9:
        rest = CounterItem_Add(5, rest);
        if (rest != 0 && Building_GetOwnedBit(8)) {
            rest = Fridge_AddItems(item, rest);
        }
        break;
    case 10:
        rest = CounterItem_Add(6, rest);
        if (rest != 0 && Building_GetOwnedBit(8)) {
            rest = Fridge_AddItems(item, rest);
        }
        break;
    case 11:
        rest = CounterItem_Add(7, rest);
        if (rest != 0 && Building_GetOwnedBit(8)) {
            rest = Fridge_AddItems(item, rest);
        }
        break;
    }
end:
    return amount - rest;
}

// 0x020b9ee8
int Player_AddToToolSlot(const Item *item, int amount) {
    int rest = amount;
    Item slot = *Player_GetTool();
    if (amount < 0) {
        if (Item_Equals(&slot, item)) {
            rest = amount + slot.unk3;
            if (rest > 0) {
                rest = 0;
                slot.unk3 = *(volatile s8 *)&slot.unk3 + amount;
            } else {
                slot = s_EmptyItem;
            }
            Player_SetTool(&slot);
        }
    } else if (Item_IsNone(&slot)) {
        Item add;
        add.id = item->id;
        add.variant = item->variant;
        add.unk3 = amount > 99 ? 99 : amount;
        slot = add;
        rest = amount > 99 ? amount - 99 : 0;
        Player_SetTool(&slot);
    } else if (Item_Equals(&slot, item)) {
        int count = slot.unk3;
        if (amount + count > 99) {
            slot.unk3 = 99;
            rest = 99 - count;
        } else {
            rest = 0;
            slot.unk3 = *(volatile s8 *)&slot.unk3 + amount;
        }
        Player_SetTool(&slot);
    }
    return amount - rest;
}

// 0x020ba018
int Player_AddToHeldSlot(const Item *item, int amount) {
    int rest = amount;
    Item slot = *Player_GetHeldItem();
    if (amount < 0) {
        if (Item_Equals(&slot, item)) {
            rest = amount + slot.unk3;
            if (rest > 0) {
                rest = 0;
                slot.unk3 = *(volatile s8 *)&slot.unk3 + amount;
            } else {
                slot = s_EmptyItem;
            }
            Player_SetHeldItem(&slot);
        }
    } else if (Item_IsNone(&slot)) {
        Item add;
        add.id = item->id;
        add.variant = item->variant;
        add.unk3 = amount > 99 ? 99 : amount;
        slot = add;
        rest = amount > 99 ? amount - 99 : 0;
        Player_SetHeldItem(&slot);
    } else if (Item_Equals(&slot, item)) {
        int count = slot.unk3;
        if (amount + count > 99) {
            slot.unk3 = 99;
            rest = 99 - count;
        } else {
            rest = 0;
            slot.unk3 = *(volatile s8 *)&slot.unk3 + amount;
        }
        Player_SetHeldItem(&slot);
    }
    return amount - rest;
}

// 0x020ba148
int Player_AddToAccessorySlot(const Item *item, int amount) {
    int rest = amount;
    Item slot = *Player_GetAccessory();
    if (amount < 0) {
        if (Item_Equals(&slot, item)) {
            rest = amount + slot.unk3;
            if (rest > 0) {
                rest = 0;
                slot.unk3 = *(volatile s8 *)&slot.unk3 + amount;
            } else {
                slot = s_EmptyItem;
            }
            Player_SetAccessory(&slot);
        }
    } else if (Item_IsNone(&slot)) {
        Item add;
        add.id = item->id;
        add.variant = item->variant;
        add.unk3 = amount > 99 ? 99 : amount;
        slot = add;
        rest = amount > 99 ? amount - 99 : 0;
        Player_SetAccessory(&slot);
    } else if (Item_Equals(&slot, item)) {
        int count = slot.unk3;
        if (amount + count > 99) {
            slot.unk3 = 99;
            rest = 99 - count;
        } else {
            rest = 0;
            slot.unk3 = *(volatile s8 *)&slot.unk3 + amount;
        }
        Player_SetAccessory(&slot);
    }
    return amount - rest;
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
#pragma explicit_zero_data on
extern const Item s_SetSlot1Full_0[] = {
    { 0, 0,  1 },
    { 0, 0, 99 },
};
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
