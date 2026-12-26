#include "game/StorageMenu.h"
#include "game/inventory.h"
#include "game/U16Buf.h"
#include "game/UiSprite.h"

/*
 * This-adjusting thunks [T3]. The functions of this file are the weak (out-of-line inline)
 * copies the link kept, and the TU that emitted them also emitted the thunks
 * 0x020207E0..0x02020820, so it emitted the two vtables - but the TU has no data of its own (its
 * vtable copies are not in the ROM: they were dead-stripped, as nothing references them; code
 * everywhere uses the copies vtbl_ArrU16Buf4 / vtbl_MenuButton in unk_0201afec's data). The shadows
 * below reproduce that: the compiler emits _ZTVN2vt12UiMenuButtonE (weak, EmitVtables) and
 * _ZTVN2vt7U16Buf4E (key function Ptr(int)) with the thunks, and the link dead-strips the
 * vtables (their names are not in symbols.txt, so not FORCE_ACTIVE). Thunk order: per class in
 * definition order, UiMenuButton (D0 thunk first) then U16Buf4 (template secondary base: D1
 * first).
 */
typedef Array<u16, 4> ArrayU16_4;
namespace vt {
/* Menu button (vtable vtbl_MenuButton / vtbl_MenuButton_Touch): a UiButtonBase with its own D1/D0. */
class UiMenuButton : public ::UiButtonBase {
public:
    inline virtual ~UiMenuButton();
};
U16BUF_SHADOW(U16Buf4, ArrayU16_4)
}  // namespace vt

/*
 * Out-of-line template instances and small virtual functions (weak in the original): the
 * Array<u8, 92> (vtable vtbl_ArrayU8_92) and Array<u16, 4> (vtable vtbl_ArrayU16x4) methods, the
 * ArrU16Buf<4> interface, destructors, the item views' add/find helpers, and the compiler's
 * this-adjusting thunks (still asm).
 */

template <int N> static inline bool IsValidIndex(ItemView<N> *view, u32 i) {
    return i < view->Size();
}

extern "C" {

extern char vtbl_ArrayU16x4[];
void _ZN2vt7U16Buf4D1Ev(void);
BOOL Item_IsNone(const Item *item);              /* empty slot */
BOOL Item_Equals(const Item *a, const Item *b);  /* same id and variant */
void _ZdlPv(void *p);

/* ArrU16Buf<4> D0 (vtable vtbl_ArrU16Buf4) */
// 0x02020200
void *_ZN2vt7U16Buf4D0Ev(void *self) {
    _ZdlPv(self);
    return self;
}

/* Array<u8, 92> D0 (vtable vtbl_ArrayU8_92) */
// 0x02020214
void *ArrayU8x92_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

/* D1 of the button class with vtables vtbl_MenuButton / vtbl_MenuButton_Touch */
// 0x02020228
void *_ZN2vt12UiMenuButtonD1Ev(void *self) {
    return self;
}

/* D0 of the button class with vtables vtbl_MenuButton / vtbl_MenuButton_Touch */
// 0x0202022c
void *_ZN2vt12UiMenuButtonD0Ev(void *self) {
    _ZdlPv(self);
    return self;
}

}  // extern "C"

// 0x02020240
template <> int Array<u8, 92>::Offset() const { return 0; }

// 0x02020248
template <> const u8 &Array<u8, 92>::At(int i) const { return m[i]; }

// 0x02020254
template <> u8 &Array<u8, 92>::At(int i) { return m[i]; }

// 0x02020260
template <> int Array<u8, 92>::Size() const { return 92; }

// 0x02020268
template <> const u8 *Array<u8, 92>::End() const { return m + 92; }

// 0x02020270
template <> u8 *Array<u8, 92>::End() { return m + 92; }

// 0x02020278
template <> const u8 *Array<u8, 92>::Begin() const { return m; }

// 0x02020280
template <> u8 *Array<u8, 92>::Begin() { return m; }

// 0x02020288
template <> int Array<u16, 4>::Offset() const { return 0; }

// 0x02020290
template <> const u16 &Array<u16, 4>::At(int i) const { return m[i]; }

// 0x0202029c
template <> int Array<u16, 4>::Size() const { return 4; }

// 0x020202a4
template <> const u16 *Array<u16, 4>::End() const { return m + 4; }

// 0x020202ac
template <> u16 *Array<u16, 4>::End() { return m + 4; }

// 0x020202b4
template <> const u16 *Array<u16, 4>::Begin() const { return m; }

// 0x020202bc
template <> u16 *Array<u16, 4>::Begin() { return m; }

extern "C" {

/* Array<u16, 4> constructor */
// 0x020202c4
void *ArrayU16x4_Construct(void *self) {
    *(void **)self = vtbl_ArrayU16x4;
    return self;
}

/* Rucksack view destructor (body) */
// 0x020202d4
void _ZN18ScopedRucksackViewD1Ev(void *view) {
}

/* TRUE if the rucksack has room for `count` of `item` (99 per slot). */
// 0x020202d8
BOOL ItemView54_HasRoom(ItemView<54> *self, const Item *item, int count) {
    for (u32 i = 0; i < self->Size(); i++) {
        Item *slot = &self->items->At(i);
        if (Item_IsNone(slot)) {
            count -= 99;
        } else if (Item_Equals(slot, item)) {
            count -= 99 - slot->unk3;
        }
        if (count <= 0) {
            return TRUE;
        }
    }
    return FALSE;
}

/* Adds up to `amount` of `item` to the rucksack (stacks of 99), returns the amount added. */
// 0x02020374
int ItemView54_Add(ItemView<54> *self, const Item *item, int amount) {
    int total = amount;
    for (u32 i = 0; i < self->Size(); i++) {
        Item *slot = &self->items->At(i);
        if (Item_Equals(slot, item)) {
            int room = 99 - slot->unk3;
            if (amount > room) {
                slot->unk3 = 99;
                amount -= room;
            } else {
                slot->unk3 += amount;
                amount = 0;
            }
        } else if (Item_IsNone(slot)) {
            int n = (amount > 99) ? 99 : amount;
            slot->id = item->id;
            slot->variant = item->variant;
            slot->unk3 = n;
            amount -= n;
        }
        if (amount == 0) {
            break;
        }
    }
    return total - amount;
}

/* Index of the first slot >= start holding `item` (Size() if none). */
// 0x02020460
u32 ItemView54_Find(ItemView<54> *self, const Item *item, u32 start) {
    if (!IsValidIndex(self, start)) {
        return start;
    }
    for (u32 i = start; i < self->Size(); i++) {
        if (Item_Equals(&self->items->At(i), item)) {
            return i;
        }
    }
    return self->Size();
}

/* ItemView54_HasRoom for the storages (ItemView<162>). */
// 0x02020504
BOOL ItemView162_HasRoom(ItemView<162> *self, const Item *item, int count) {
    for (u32 i = 0; i < self->Size(); i++) {
        Item *slot = &self->items->At(i);
        if (Item_IsNone(slot)) {
            count -= 99;
        } else if (Item_Equals(slot, item)) {
            count -= 99 - slot->unk3;
        }
        if (count <= 0) {
            return TRUE;
        }
    }
    return FALSE;
}

/* ItemView54_Add for the storages (ItemView<162>). */
// 0x020205a0
int ItemView162_Add(ItemView<162> *self, const Item *item, int amount) {
    int total = amount;
    for (u32 i = 0; i < self->Size(); i++) {
        Item *slot = &self->items->At(i);
        if (Item_Equals(slot, item)) {
            int room = 99 - slot->unk3;
            if (amount > room) {
                slot->unk3 = 99;
                amount -= room;
            } else {
                slot->unk3 += amount;
                amount = 0;
            }
        } else if (Item_IsNone(slot)) {
            int n = (amount > 99) ? 99 : amount;
            slot->id = item->id;
            slot->variant = item->variant;
            slot->unk3 = n;
            amount -= n;
        }
        if (amount == 0) {
            break;
        }
    }
    return total - amount;
}

/* ItemView54_Find for the storages (ItemView<162>). */
// 0x0202068c
u32 ItemView162_Find(ItemView<162> *self, const Item *item, u32 start) {
    if (!IsValidIndex(self, start)) {
        return start;
    }
    for (u32 i = start; i < self->Size(); i++) {
        if (Item_Equals(&self->items->At(i), item)) {
            return i;
        }
    }
    return self->Size();
}

/* ArrU16Buf<4> (vtable vtbl_ArrU16Buf4): ByteSize */
// 0x02020730
int _ZNK2vt7U16Buf48ByteSizeEv(ArrU16Buf<4> *self) {
    return self->Arr()->Size() * 2;
}

/* ArrU16Buf<4>: Data() const */
// 0x02020748
const u16 *_ZNK2vt7U16Buf44DataEv(ArrU16Buf<4> *self) {
    return &((const IArray<u16> *)self->Arr())->At(0);
}

/* ArrU16Buf<4>: Data() */
// 0x02020760
u16 *_ZN2vt7U16Buf44DataEv(ArrU16Buf<4> *self) {
    return &self->Arr()->At(0);
}

/* ArrU16Buf<4>: At(i) const */
// 0x02020778
const u16 *_ZNK2vt7U16Buf43PtrEi(ArrU16Buf<4> *self, int i) {
    return &((const IArray<u16> *)self->Arr())->At(i);
}

/* ArrU16Buf<4>: At(i) */
}  // extern "C"

/* Key function: emits the vtable and the thunks [T3]. */
// 0x0202078c
u16 *vt::U16Buf4::Ptr(int i) {
    ::ArrU16Buf<4> *self = (::ArrU16Buf<4> *)this;
    return &self->Arr()->At(i);
}

extern "C" {

/* BgTileRef D0 (vtable vtbl_BgTileRef02177f40) */
// 0x020207a0
void *BgTileRef02177f40_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

/* BgTileRef D0 (vtable vtbl_BgTileRef02177f30) */
// 0x020207b4
void *BgTileRef02177f30_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

/* Array<u16, 4> D1 (vtable vtbl_ArrayU16x4) */
// 0x020207c8
void *ArrayU16x4_Dtor(void *self) {
    return self;
}

/* Array<u16, 4> D0 */
// 0x020207cc
void *ArrayU16x4_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

/* 0x020207E0..0x02020820: the this-adjusting thunks of the shadows (compiler-generated). */

}  // extern "C"

/*
 * Never called (dead-stripped at link): makes mwcc emit the weak vtable of vt::UiMenuButton and
 * with it the button thunks (UiButtonBase has a declared constructor, so its own vtables are
 * not emitted here).
 */
static void EmitVtables(void *p) {
    new (p) vt::UiMenuButton;
}
