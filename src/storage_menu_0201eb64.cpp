/*
 * Storage menu (StorageMenu.h): item positions. A position is 0..2 for the
 * three equipment slots, 3..56 for the rucksack (54 items) and 57.. for the storage; a slot is
 * 3..5 for the equipment, 6..23 for the visible rucksack page (18 items) and 24..41 for the
 * visible storage page.
 */

#include "game/StorageMenu.h"

extern "C" {

extern const Item s_EmptyItem;
extern const int s_StorageFirstStoragePos;
extern const int s_StorageLastStoragePos;
extern const int s_StorageFirstRucksackPos;
extern const int s_StorageLastRucksackPos;
extern const int s_StorageFirstEquipPos;
extern const int s_StorageLastEquipPos;
extern const int s_StorageGetItemAt_RucksackFirst;
extern const int s_StorageGetItemAt_RucksackLast;
extern const int s_StorageGetItemAt_StorageFirst;
extern const int s_StorageGetItemAt_StorageLast;
extern const int s_StorageSetItemAt_RucksackFirst;
extern const int s_StorageSetItemAt_RucksackLast;
extern const int s_StorageSetItemAt_StorageFirst;
extern const int s_StorageSetItemAt_StorageLast;
extern const int s_StoragePosToSlot_RucksackFirst;
extern const int s_StoragePosToSlot_RucksackLast;
extern const int s_StoragePosToSlot_StorageFirst;
extern const int s_StoragePosToSlot_StorageLast;
extern const int s_StorageSlotToPos_RucksackFirst;
extern const int s_StorageSlotToPos_RucksackLast;
extern const int s_StorageSlotToPos_StorageFirst;
extern const int s_StorageSlotToPos_StorageLast;
extern char g_StorageMenu_MoveItem_12[];
void StorageMenu_DropSelection(StorageMenu *self);
BOOL InRange_IntB(const int &v, const int &lo, const int &hi);
BOOL InRange_IntC(const int &v, const int &lo, const int &hi);
void StorageMenu_MsgFull(StorageMenu *self, int a1);
void StorageMenu_MsgCursedItem(StorageMenu *self);
void StorageMenu_MsgNotRucksackItem(StorageMenu *self);
BOOL StorageMenu_GetItemAt(StorageMenu *self, int pos, Item *out);
BOOL StorageMenu_SetItemAt(StorageMenu *self, int pos, const Item *in);
void StorageMenu_RefreshRucksackSlots(StorageMenu *self);
void StorageMenu_RefreshStorageSlots(StorageMenu *self);
BOOL StorageMenu_Accepts(StorageMenu *self, const Item *item);
void StorageMenu_ShowRejectText(StorageMenu *self);
void *_ZN18ScopedRucksackViewD1Ev(void *view);
BOOL ItemView54_HasRoom(RucksackViewObj *view, const Item *item, int amount);
int ItemView54_Add(RucksackViewObj *view, const Item *item, int amount);
BOOL ItemView162_HasRoom(ItemViewObj *view, const Item *item, int amount);
int ItemView162_Add(ItemViewObj *view, const Item *item, int amount);
BOOL Item_IsCursed(const Item *item);
BOOL Item_FitsRucksack(const Item *item);
Item *Player_GetTool(void);
Item *Player_GetHeldItem(void);
Item *Player_GetAccessory(void);
BOOL Player_SetTool(const Item *item);
BOOL Player_SetHeldItem(const Item *item);
BOOL Player_SetAccessory(const Item *item);
RucksackViewObj *RucksackView_Construct(RucksackViewObj *self);
void Fade_Start(int a0, int a1, int a2);

/* Puts the picked-up item into the rucksack (one, or the whole stack when cursorTimer >= 8). */
static inline BOOL StIsEquipPos(int pos) { return InRange_IntC(pos, s_StorageFirstEquipPos, s_StorageLastEquipPos); }
static inline BOOL StIsRucksackPos(int pos) { return InRange_IntC(pos, s_StorageFirstRucksackPos, s_StorageLastRucksackPos); }
static inline BOOL StIsStoragePos(int pos) { return InRange_IntC(pos, s_StorageFirstStoragePos, s_StorageLastStoragePos); }

// 0x0201eb64
void StorageMenu_PutIntoRucksack(StorageMenu *self) {
    if (!StIsRucksackPos(self->selected)) {
        if (*(volatile int *)&self->selected != -1) {
            RucksackViewObj view;
            Item item;
            StorageMenu_GetItemAt(self, self->selected, &item);
            if (StIsEquipPos(self->selected) && Item_IsCursed(&item)) {
                StorageMenu_MsgCursedItem(self);
                return;
            }
            if (!Item_FitsRucksack(&item)) {
                StorageMenu_MsgNotRucksackItem(self);
                return;
            }
            int amount;
            if (self->selected != -1 && self->cursorTimer >= 8) {
                amount = item.unk3;
            } else {
                amount = 1;
            }
            RucksackView_Construct(&view);
            if (ItemView54_HasRoom(&view, &item, amount)) {
                ItemView54_Add(&view, &item, amount);
            const Item *p;
            Item rest;
            if (self->selected != -1 && self->cursorTimer >= 8) {
                p = &s_EmptyItem;
            } else {
                rest.id = item.id;
                rest.variant = item.variant;
                rest.unk3 = item.unk3 - 1;
                p = &rest;
            }
            StorageMenu_SetItemAt(self, self->selected, p);
            } else {
                StorageMenu_MsgFull(self, 0);
                _ZN18ScopedRucksackViewD1Ev(&view);
                return;
            }
            _ZN18ScopedRucksackViewD1Ev(&view);
        }
        StorageMenu_RefreshStorageSlots(self);
        StorageMenu_RefreshRucksackSlots(self);
    }
    StorageMenu_DropSelection(self);
}

// 0x0201ed24
void StorageMenu_StoreSelected(StorageMenu *self) {
    if (!StIsStoragePos(self->selected)) {
        if (*(volatile int *)&self->selected != -1) {
            Item item;
            ItemViewObj *st;
            StorageMenu_GetItemAt(self, self->selected, &item);
            if (StIsEquipPos(self->selected) && Item_IsCursed(&item)) {
                StorageMenu_MsgCursedItem(self);
                return;
            }
            if (!StorageMenu_Accepts(self, &item)) {
                StorageMenu_ShowRejectText(self);
                g_StorageMenu_MoveItem_12[2] = 1;
                return;
            }
            int amount;
            if (self->selected != -1 && self->cursorTimer >= 8) {
                amount = item.unk3;
            } else {
                amount = 1;
            }
            st = &self->storage;
            if (ItemView162_HasRoom(st, &item, amount)) {
                ItemView162_Add(st, &item, amount);
                const Item *p;
                Item rest;
                if (self->selected != -1 && self->cursorTimer >= 8) {
                    p = &s_EmptyItem;
                } else {
                    rest.id = item.id;
                    rest.variant = item.variant;
                    rest.unk3 = item.unk3 - 1;
                    p = &rest;
                }
                StorageMenu_SetItemAt(self, self->selected, p);
            } else {
                StorageMenu_MsgFull(self, 1);
                return;
            }
        }
        StorageMenu_RefreshStorageSlots(self);
        StorageMenu_RefreshRucksackSlots(self);
    }
    StorageMenu_DropSelection(self);
}

// 0x0201eee4
void StorageMenu_Close(StorageMenu *self) {
    self->done = 1;
    Fade_Start(6, 1, 1);
    Fade_Start(6, 1, 0);
}

/* Reads the item at position `pos`. */
// 0x0201ef14
BOOL StorageMenu_GetItemAt(StorageMenu *self, int pos, Item *out) {
    switch (pos) {
    case 0:
        *out = *Player_GetTool();
        return TRUE;
    case 1:
        *out = *Player_GetHeldItem();
        return TRUE;
    case 2:
        *out = *Player_GetAccessory();
        return TRUE;
    }
    if (InRange_IntC(pos, s_StorageGetItemAt_RucksackFirst, s_StorageGetItemAt_RucksackLast)) {
        RucksackViewObj view;
        RucksackView_Construct(&view);
        *out = view.items->At(pos - 3);
        _ZN18ScopedRucksackViewD1Ev(&view);
        return TRUE;
    }
    if (!InRange_IntC(pos, s_StorageGetItemAt_StorageFirst, s_StorageGetItemAt_StorageLast)) {
        return FALSE;
    }
    *out = self->storage.items->At(pos - 0x39);
    return TRUE;
}

// 0x0201f0c4
Item *ItemArray162_At(Array<Item, 54> *self, int i) {
    return &self->m[i];
}

// 0x0201f0d0
Item *ItemArray54_At(Array<Item, 162> *self, int i) {
    return &self->m[i];
}

/* Writes the item at position `pos`. */
// 0x0201f0dc
BOOL StorageMenu_SetItemAt(StorageMenu *self, int pos, const Item *in) {
    switch (pos) {
    case 0:
        return Player_SetTool(in);
    case 1:
        return Player_SetHeldItem(in);
    case 2:
        return Player_SetAccessory(in);
    }
    if (InRange_IntC(pos, s_StorageSetItemAt_RucksackFirst, s_StorageSetItemAt_RucksackLast)) {
        RucksackViewObj view;
        RucksackView_Construct(&view);
        view.items->At(pos - 3) = *in;
        _ZN18ScopedRucksackViewD1Ev(&view);
        return TRUE;
    }
    if (!InRange_IntC(pos, s_StorageSetItemAt_StorageFirst, s_StorageSetItemAt_StorageLast)) {
        return FALSE;
    }
    self->storage.items->At(pos - 0x39) = *in;
    return TRUE;
}

/* Slot showing position `pos`, -1 if it is not on the visible pages. */
// 0x0201f244
int StorageMenu_PosToSlot(StorageMenu *self, int pos) {
    switch (pos) {
    case 0:
        return 3;
    case 1:
        return 4;
    case 2:
        return 5;
    }
    if (InRange_IntC(pos, s_StoragePosToSlot_RucksackFirst, s_StoragePosToSlot_RucksackLast)) {
        int i = pos - 3;
        int hi = (self->pageFirst + 1) * 18;
        int lo = self->pageFirst * 18;
        if (i >= lo && i < hi) {
            return i - lo + 6;
        }
    } else if (InRange_IntC(pos, s_StoragePosToSlot_StorageFirst, s_StoragePosToSlot_StorageLast)) {
        int i = pos - 0x39;
        int hi = (self->pageSecond + 1) * 18;
        int lo = self->pageSecond * 18;
        if (i >= lo && i < hi) {
            return i - lo + 0x18;
        }
    }
    return -1;
}

/* Position shown in slot `slot`, -1 for none. */
// 0x0201f374
int StorageMenu_SlotToPos(StorageMenu *self, int slot) {
    switch (slot) {
    case 3:
        return 0;
    case 4:
        return 1;
    case 5:
        return 2;
    }
    if (InRange_IntB(slot, s_StorageSlotToPos_RucksackFirst, s_StorageSlotToPos_RucksackLast)) {
        int i = self->pageFirst * 18 + (slot - 6);
        return i + 3;
    }
    if (!InRange_IntB(slot, s_StorageSlotToPos_StorageFirst, s_StorageSlotToPos_StorageLast)) {
        return -1;
    }
    int j = self->pageSecond * 18 + (slot - 0x18);
    return j + 0x39;
}

}  // extern "C"
