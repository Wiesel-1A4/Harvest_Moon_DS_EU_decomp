#include "game/StorageMenu.h"

/* Local ArrU16Buf<4> (2x2 tiles), as LocalU16Buf4 in src/rucksack_02026db8.cpp. */
struct VtBase {
    void *vtable;  /* 0x0 */
    ~VtBase() {}
};
extern "C" void SizeBase_Construct(void *self, int width, int height);
extern "C" char vtbl_LocalU16Buffer[];
struct LocalSizeBase : VtBase {
    int width;     /* 0x4 */
    int height;    /* 0x8 */
    LocalSizeBase(int w, int h) { SizeBase_Construct(this, w, h); }
};
struct LocalU16Buffer : LocalSizeBase {
    LocalU16Buffer(int w, int h) : LocalSizeBase(w, h) { vtable = vtbl_LocalU16Buffer; }
};
extern "C" void ArrayU16x4_Construct(void *self);
extern "C" char vtbl_ArrU16Buf4[];
extern "C" char vtbl_ArrU16Buf4_Array[];
struct LocalU16Buf4 : LocalU16Buffer {
    u8 arr[0xC];   /* 0xC: Array<u16, 4> */
    LocalU16Buf4() : LocalU16Buffer(2, 2) {
        ArrayU16x4_Construct(arr);
        vtable = vtbl_ArrU16Buf4;
        *(void **)arr = vtbl_ArrU16Buf4_Array;
    }
    IArray<u16> *Arr() { return (IArray<u16> *)arr; }
};

extern "C" {

extern const U8Point s_StorageSlotPos[];
extern char s_StorageSlotPosY[];  /* s_StorageSlotPos[0].y */
extern char vtbl_LocalU16Buffer[];
extern const int s_StorageFrameFirstSlot;  /* 3 */
extern const int s_StorageFrameLastSlot;  /* 0x29 */
extern const int s_StorageCountFirstSlot;  /* 3 */
extern const int s_StorageCountLastSlot;  /* 0x29 */
extern char vtbl_ArrU16Buf4[];
extern char vtbl_ArrU16Buf4_Array[];
void IArrayU16_DtorBody(void *self);
void SizeBase_Dtor(void *self);
void SizeBase_Construct(void *self, int width, int height);
void ScreenBuf_Blit(void *dst, void *src, int x, int y);
BOOL InRange_IntB(const int *v, const int *min, const int *max);
void StorageMenu_GetItemAt(StorageMenu *self, int index, Item *out);
int StorageMenu_SlotToPos(StorageMenu *self, int slot);
void ArrayU16x4_Construct(void *self);
BOOL Item_Equals(const Item *a, const Item *b);

/* Draws the 2x2 frame of a slot (highlighted when the cursor is on it). */
// 0x0201f550
void StorageMenu_DrawSlotFrame(StorageMenu *self, int slot) {
    if (!InRange_IntB(&slot, &s_StorageFrameFirstSlot, &s_StorageFrameLastSlot)) {
        return;
    }
    int bank = 0;
    if (self->selected == StorageMenu_SlotToPos(self, slot)) {
        bank = self->cursorTimer >= 8 ? 2 : 1;
    } else {
        switch (slot) {
        case 3:
            bank = 3;
            break;
        case 4:
            bank = 4;
            break;
        case 5:
            bank = 5;
            break;
        }
    }
    LocalU16Buf4 frame;
    for (int i = 0; i < 4; i++) {
        int chr = i + (self->frameTiles.tile + bank * 4);
        int pal = self->frameTiles.palette;
        u16 v = (chr & 0x3FF) | ((u32)(pal << 28) >> 16);
        frame.Arr()->At(i) = v;
    }
    ScreenBuf_Blit(slot < ITEM_SLOT_SECOND ? self->framesFirst.Buf() : self->framesSecond.Buf(), &frame,
                   (s_StorageSlotPos[slot].x - 8) >> 3, (s_StorageSlotPos[slot].y - 8) >> 3);
    IArrayU16_DtorBody(frame.arr);
    SizeBase_Dtor(&frame);
}

/* ArrU16Buf<4> D1 */
// 0x0201f6e8
ArrU16Buf<4> *_ZN2vt7U16Buf4D1Ev(ArrU16Buf<4> *self) {
    IArrayU16_DtorBody(self->arr);
    SizeBase_Dtor(self);
    return self;
}

}  // extern "C"

// 0x0201f708
template <> u16 &Array<u16, 4>::At(int i) { return m[i]; }

extern "C" {

/* Draws the two count digits of a slot (blank for counts below 2). */
// 0x0201f714
void StorageMenu_DrawSlotCount(StorageMenu *self, int slot) {
    if (!InRange_IntB(&slot, &s_StorageCountFirstSlot, &s_StorageCountLastSlot)) {
        return;
    }
    ItemSlotView *view = &self->slots[slot - ITEM_SLOT_FIRST];
    if (!view->redraw) {
        return;
    }
    int count = view->item.unk3;
    int tens = count / 10;
    int x = (s_StorageSlotPos[slot].x - 8) >> 3;
    int y = (s_StorageSlotPos[slot].y + 8) >> 3;
    int ones = count % 10;
    ScreenBuf *buf = (slot < ITEM_SLOT_SECOND) ? self->countsFirst.Buf() : self->countsSecond.Buf();
    if (count > 1) {
        u16 tile;
        if (tens <= 0) {
            tile = 1;
        } else {
            tile = self->digitTiles.Entry(tens);
        }
        buf->At(x, y) = tile;
        buf->At(x + 1, y) = self->digitTiles.Entry(ones);
    } else {
        buf->At(x, y) = 1;
        buf->At(x + 1, y) = 1;
    }
    view->redraw = 0;
}

/* Refreshes the views of slots 3..0x17. */
// 0x0201f8d0
void StorageMenu_RefreshRucksackSlots(StorageMenu *self) {
    for (int slot = 3; slot <= 0x17; slot++) {
        Item item;
        StorageMenu_GetItemAt(self, StorageMenu_SlotToPos(self, slot), &item);
        ItemSlotView *view = &self->slots[slot - ITEM_SLOT_FIRST];
        view->changed = !Item_Equals(&item, &view->item);
        view->redraw = item.unk3 != view->item.unk3;
        view->item = item;
    }
    self->redrawFirst = 1;
}

/* Refreshes the views of slots 0x18..0x29. */
// 0x0201f980
void StorageMenu_RefreshStorageSlots(StorageMenu *self) {
    for (int slot = 0x18; slot <= 0x29; slot++) {
        Item item;
        StorageMenu_GetItemAt(self, StorageMenu_SlotToPos(self, slot), &item);
        ItemSlotView *view = &self->slots[slot - ITEM_SLOT_FIRST];
        view->changed = !Item_Equals(&item, &view->item);
        view->redraw = item.unk3 != view->item.unk3;
        view->item = item;
    }
    self->redrawSecond = 1;
}

}  // extern "C"
