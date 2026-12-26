/* Storage menu (StorageMenu.h). */

#include "game/StorageMenu.h"
#include "game/TextPrinter.h"

extern "C" {

void StorageMenu_LoadVram(StorageMenu *self);

void StorageMenu_DrawMain(StorageMenu *self);

void StorageMenu_DrawSub(StorageMenu *self);

extern const ArgWords s_StorageEmptyMsgArg;
extern const u8 s_StorageSlotPos[];
extern const u8 s_StorageSlotPosY[];
extern const Item s_EmptyItem;
extern char vtbl_BottomWindow[];
extern char vtbl_ConsObj[];
extern char vtbl_StateMsg[];
extern char s_EmptyString[];
extern char s_StorageRucksackPageLastSlot[];
extern const int s_StoragePageLastSlot;
extern char s_StorageRucksackPageFirstSlot[];
extern const int s_StoragePageFirstSlot;
extern const int s_StorageFirstStoragePos;
extern const int s_StorageLastStoragePos;
extern const int s_StorageFirstRucksackPos;
extern const int s_StorageLastRucksackPos;
extern const int s_StorageFirstEquipPos;
extern const int s_StorageLastEquipPos;
extern const int s_StorageMove_ToRucksackFirst;
extern const int s_StorageMove_ToRucksackLast;
extern const int s_StorageMove_FromRucksackFirst;
extern const int s_StorageMove_FromRucksackLast;
extern const int s_StorageMove_ToStorageFirst;
extern const int s_StorageMove_ToStorageLast;
extern const int s_StorageMove_FromStorageFirst;
extern const int s_StorageMove_FromStorageLast;
extern const int s_StorageMove_ToItemSlotFirst;
extern const int s_StorageMove_ToItemSlotLast;
extern const int s_StorageMove_FromItemSlotFirst;
extern const int s_StorageMove_FromItemSlotLast;
extern const int s_StorageSwapStackA_FromFirst;
extern const int s_StorageSwapStackA_FromLast;
extern const int s_StorageSwapStackA_ToFirst;
extern const int s_StorageSwapStackA_ToLast;
extern const int s_StorageSwapStackB_FromFirst;
extern const int s_StorageSwapStackB_FromLast;
extern const int s_StorageSwapStackB_ToFirst;
extern const int s_StorageSwapStackB_ToLast;
extern char s_StorageDragOnCellFirst[];
extern char s_StorageDragOnCellLast[];
extern char s_StorageDragOffCellFirst[];
extern char s_StorageDragOffCellLast[];
extern char vtbl_StorageMenu[];
extern char s_Txt_StorageMenu_DrawRucksackPage_0[];
extern const u32 g_MenuTextFirstChr;
extern char g_TextStyle[];
extern char g_StorageMenu_MoveItem_12[];
extern char g_TouchFlags[];
extern char g_KeysHeld[];
extern char g_KeysPressed[];
extern char g_TouchY[];
extern char g_KeysRepeated[];
extern char g_TouchX[];
extern char g_SubOamBuffer[];
extern u8 g_SpriteMgr[];
int StateMachine_Message(StateMachine *self, StateMsg *msg);
int StateMachine_ChangeState(StateMachine *self, int id, StateArg *arg, int arg4);
void IArrayU16_DtorBody(void *self);
void SizeBase_Dtor(void *self);
MenuState *MenuState_DtorBody(MenuState *self);
void MenuState_Update(void);
void MenuState_Draw(MenuState *self);
void MenuState_Load(MenuState *self);
void MenuState_PostVBlank(MenuState *self);
void *_ZN12UiIconSpriteD1Ev(void *self);
void StorageMenu_DropSelection(StorageMenu *self);
void StorageMenu_MoveItem(StorageMenu *self, int from, int to);
BOOL InRange_IntB(const int &v, const int &lo, const int &hi);
BOOL InRange_IntC(const int &v, const int &lo, const int &hi);
void StorageMenu_SwapItems(StorageMenu *self, int from, int to);
void SwapInt(int *a, int *b);
void StorageMenu_DrawRucksackPage(StorageMenu *self);
void StorageMenu_DrawStoragePage(StorageMenu *self);
void StorageMenu_MsgFull(StorageMenu *self, int a1);
void StorageMenu_MsgCursedItem(StorageMenu *self);
void StorageMenu_MsgNotRucksackItem(StorageMenu *self);
void StorageMenu_MsgCannotMoveThere(StorageMenu *self, BOOL post);
void StorageMenu_MsgEquippedItem(StorageMenu *self);
void StorageMenu_PutIntoRucksack(void);
void StorageMenu_StoreSelected(void);
void StorageMenu_Close(void);
BOOL StorageMenu_GetItemAt(StorageMenu *self, int pos, Item *out);
BOOL StorageMenu_SetItemAt(StorageMenu *self, int pos, const Item *in);
int StorageMenu_PosToSlot(StorageMenu *self, int slot);
void StorageMenu_SlotToPos(void);
void StorageMenu_RucksackCellAt(void);
void StorageMenu_DrawSlotFrame(StorageMenu *self, int slot);
void StorageMenu_DrawSlotCount(StorageMenu *self, int slot);
void StorageMenu_RefreshRucksackSlots(void);
void StorageMenu_RefreshStorageSlots(void);
BOOL StorageMenu_LoadIcon(StorageMenu *self, int slot);
void StorageMenu_UpdateIcon(StorageMenu *self, int slot);
void StorageMenu_SnapIcon(StorageMenu *self, int slot);
BOOL StorageMenu_Accepts(StorageMenu *self, const Item *item);
void StorageMenu_ShowRejectText(StorageMenu *self);
BOOL Item_IsKindOrNone(const Item *item, int pos);
void *_ZN18ScopedRucksackViewD1Ev(void *self);
u32 ItemView54_Find(RucksackViewObj *view, const Item *item, u32 start);
u32 ItemView162_Find(ItemViewObj *view, const Item *item, u32 start);
int BottomWindow_ShowText(void *box, const StateMsgArg *arg);
void BottomWindow_DestroyMode(void *self);
void BottomWindow_Update(void);
void BottomWindow_Draw(void *self);
void BottomWindow_LoadScreen(void *self);
void BottomWindow_ModeVfunc14(void *self);
void Oam_SetDefaultAffine(void *p);
void ScreenBuf_Load(void *buf, void (*load)(const void *, u32, u32), int offset);
BOOL Item_IsNone(const Item *item);
BOOL Item_Equals(const Item *a, const Item *b);
BOOL Item_IsCursed(const Item *item);
BOOL Item_FitsRucksack(const Item *item);
void _Z12Item_GetNamePK4ItemPc(void);
RucksackViewObj *RucksackView_Construct(RucksackViewObj *self);
BOOL Fade_IsActive(int a0);
void _ZdlPv(void *p);
void Pal_MarkObjExtDirty(BOOL mainScreen);
void Pal_ApplyObjExtBlend(BOOL mainScreen);
void SpriteMgr_Add(void *a0, int a1, int a2, UiPos *pos, int a4);
void GX_LoadBG0Scr(const void *src, u32 offset, u32 size);
void GXS_LoadBG0Scr(const void *src, u32 offset, u32 size);
void GX_LoadBG1Scr(const void *src, u32 offset, u32 size);
void GXS_LoadBG1Scr(const void *src, u32 offset, u32 size);
void GX_LoadBG1Char(const void *src, u32 offset, u32 size);
void GXS_LoadBG1Char(const void *src, u32 offset, u32 size);
void DC_FlushRange(const void *p, u32 size);
void __cxa_vec_cleanup(void *array, int count, int size, void *dtor);

/* The polymorphic member at +0x48F4 (only its destructor is called). */
class PolyMember {
public:
    virtual ~PolyMember();
};

/* Inlined destructor chain of StorageMenu (members, then the menu state base). */
static inline void StorageMenu_Destroy(StorageMenu *self) {
    self->vtable = vtbl_StorageMenu;
    ((PolyMember *)&self->storage)->~PolyMember();
    U16BUF_DESTROY(self->framesSecond);
    U16BUF_DESTROY(self->countsSecond);
    U16BUF_DESTROY(self->framesFirst);
    U16BUF_DESTROY(self->countsFirst);
    __cxa_vec_cleanup(self->icons, 0x27, 0x1C, _ZN12UiIconSpriteD1Ev);
    self->cells436C.Destroy();
    *(void **)self->msgWindow = vtbl_BottomWindow;
    BottomWindow_DestroyMode(self->msgWindow);
    IArrayU16_DtorBody(self->msgWindow + 0x18);
    SizeBase_Dtor(self->msgWindow + 0xC);
    MenuState_DtorBody(self);
}

// 0x0201c050
void ArrayU8x92_Dtor(void) {
}

// 0x0201c054
void BgTileRef02177f30_Dtor(void) {
}

// 0x0201c058
void BgTileRef02177f40_Dtor(void) {
}

// 0x0201c05c
void ItemView162_Dtor(void) {
}

// 0x0201c060
StorageMenu *StorageMenu_DeletingDtor(StorageMenu *self) {
    StorageMenu_Destroy(self);
    _ZdlPv(self);
    return self;
}

// 0x0201c168
StorageMenu *StorageMenu_Dtor(StorageMenu *self) {
    StorageMenu_Destroy(self);
    return self;
}

/* Puts the picked-up item back (message 8 with text s_EmptyString to the state machine). */
// 0x0201c268
void StorageMenu_DropSelection(StorageMenu *self) {
    if (self->selected == -1) {
        return;
    }
    StateMachine_Post(self->owner, 8, (u32)s_EmptyString, 0, 0, 0);
    ArgWords arg = s_StorageEmptyMsgArg;
    BottomWindow_ShowText(self->msgWindow, (const StateMsgArg *)&arg);
    int slot = StorageMenu_PosToSlot(self, self->selected);
    self->selected = -1;
    self->cursorTimer = 0;
    if (slot == -1) {
        return;
    }
    StorageMenu_DrawSlotFrame(self, slot);
    StorageMenu_SnapIcon(self, slot);
}

/* Item position classes (each call copies the position into its own parameter slot). */
static inline BOOL StIsEquipPos(int pos) { return InRange_IntC(pos, s_StorageFirstEquipPos, s_StorageLastEquipPos); }
static inline BOOL StIsRucksackPos(int pos) { return InRange_IntC(pos, s_StorageFirstRucksackPos, s_StorageLastRucksackPos); }
static inline BOOL StIsStoragePos(int pos) { return InRange_IntC(pos, s_StorageFirstStoragePos, s_StorageLastStoragePos); }
static inline BOOL StDiffers(const Item *a, const Item *b) { return !Item_Equals(a, b); }

/* Rucksack view on the stack (constructor / destructor out of line). */
struct RucksackView : RucksackViewObj {
    RucksackView() { RucksackView_Construct(this); }
    ~RucksackView() { _ZN18ScopedRucksackViewD1Ev(this); }
};
// 0x0201c368
void StorageMenu_MoveItem(StorageMenu *self, int from, int to) {
    if (from == -1) {
        return;
    }
    Item a = s_EmptyItem;
    StorageMenu_GetItemAt(self, from, &a);
    if (StIsEquipPos(from) && Item_IsCursed(&a)) {
        StorageMenu_MsgCursedItem(self);
        return;
    }
    if (StIsEquipPos(to) && !Item_IsKindOrNone(&a, to)) {
        StorageMenu_MsgCannotMoveThere(self, 0);
        g_StorageMenu_MoveItem_12[1] = 1;
        return;
    }
    if (from == to) {
        to = -1;
    }
    if (to == -1) {
        if (from >= 0x39) {
            ItemViewObj *st = &self->storage;
            u32 i = ItemView162_Find(st, &s_EmptyItem, 0);
            BOOL found = i < st->View162()->Size();
            if (found) {
                to = i + 0x39;
            } else {
                RucksackView view;
                u32 j = ItemView54_Find(&view, &s_EmptyItem, 0);
                BOOL found2 = j < view.View()->Size();
                if (found2) {
                    to = j + 3;
                }
            }
        } else {
            RucksackView view;
            u32 j = ItemView54_Find(&view, &s_EmptyItem, 0);
            BOOL found2 = j < view.View()->Size();
            if (found2) {
                to = j + 3;
            } else {
                ItemViewObj *st = &self->storage;
                u32 i = ItemView162_Find(st, &s_EmptyItem, 0);
                BOOL found = i < st->View162()->Size();
                if (found) {
                    to = i + 0x39;
                }
            }
        }
        if (to == -1) {
            StorageMenu_MsgFull(self, StIsStoragePos(from));
            return;
        }
    }
    if (StIsStoragePos(to) && !StorageMenu_Accepts(self, &a)) {
        StorageMenu_ShowRejectText(self);
        g_StorageMenu_MoveItem_12[2] = 1;
        return;
    }
    Item b;
    StorageMenu_GetItemAt(self, to, &b);
    if (!Item_IsNone(&b)) {
        BOOL swap = TRUE;
        BOOL ok = FALSE;
        if (InRange_IntB(StorageMenu_PosToSlot(self, to), s_StorageMove_ToRucksackFirst, s_StorageMove_ToRucksackLast)) {
            if (InRange_IntB(StorageMenu_PosToSlot(self, from), s_StorageMove_FromRucksackFirst, s_StorageMove_FromRucksackLast)) {
                ok = TRUE;
            }
        }
        if (!ok) {
            ok = FALSE;
            if (InRange_IntB(StorageMenu_PosToSlot(self, to), s_StorageMove_ToStorageFirst, s_StorageMove_ToStorageLast)) {
                if (InRange_IntB(StorageMenu_PosToSlot(self, from), s_StorageMove_FromStorageFirst, s_StorageMove_FromStorageLast)) {
                    ok = TRUE;
                }
            }
            if (!ok) {
                swap = FALSE;
            }
        }
        if (swap) {
            StorageMenu_SwapItems(self, from, to);
            return;
        }
        swap = FALSE;
        ok = FALSE;
        if (InRange_IntB(StorageMenu_PosToSlot(self, to), s_StorageMove_ToItemSlotFirst, s_StorageMove_ToItemSlotLast)) {
            if (InRange_IntB(StorageMenu_PosToSlot(self, from), s_StorageMove_FromItemSlotFirst, s_StorageMove_FromItemSlotLast)) {
                ok = TRUE;
            }
        }
        if (ok) {
            if (Item_Equals(&a, &b)) {
                swap = TRUE;
            }
        }
        if (swap) {
            StorageMenu_SwapItems(self, from, to);
            return;
        }
        StorageMenu_MsgCannotMoveThere(self, StIsStoragePos(to));
        g_StorageMenu_MoveItem_12[1] = 1;
        return;
    }
    b.id = a.id;
    b.variant = a.variant;
    a.unk3 = a.unk3 - 1;
    b.unk3 = 1;
    StorageMenu_SetItemAt(self, from, &a);
    StorageMenu_SetItemAt(self, to, &b);
    int slotA = StorageMenu_PosToSlot(self, from);
    int slotB = StorageMenu_PosToSlot(self, to);
    if (slotA != -1) {
        ItemSlotView *v = &self->slots[slotA - 3];
        v->changed = !Item_Equals(&a, &v->item);
        v->redraw = a.unk3 != v->item.unk3;
        v->item = a;
    }
    if (slotB != -1) {
        ItemSlotView *v = &self->slots[slotB - 3];
        v->changed = !Item_Equals(&b, &v->item);
        v->redraw = b.unk3 != v->item.unk3;
        v->item = b;
    }
    if (a.unk3 >= 2) {
        return;
    }
    self->cursorTimer = 8;
    if (slotA == -1) {
        return;
    }
    StorageMenu_DrawSlotFrame(self, slotA);
}

// 0x0201c964
BOOL InRange_IntB(const int &v, const int &lo, const int &hi) {
    BOOL res = FALSE;
    if (lo <= v && v <= hi) {
        res = TRUE;
    }
    return res;
}

// 0x0201c984
BOOL InRange_IntC(const int &v, const int &lo, const int &hi) {
    BOOL res = FALSE;
    if (lo <= v && v <= hi) {
        res = TRUE;
    }
    return res;
}

// 0x0201c9a4
void *RucksackView_Dtor(void *self) {
    _ZN18ScopedRucksackViewD1Ev(self);
    return self;
}

// 0x0201c9b8
int ItemView54_Size(void) {
    return 0x36;
}

// 0x0201c9c0
int ItemView162_Size(void) {
    return 0xA2;
}

// 0x0201c9c8
/* [TL] the count sum is computed twice (test and `+=`): the CSE of the test keeps the ROM's b-first load order with an `a + b` add. */
void StorageMenu_SwapItems(StorageMenu *self, int from, int to) {
    if (from != -1 && from != to) {
        if (StIsEquipPos(from) && StIsEquipPos(to)) {
            StorageMenu_MsgEquippedItem(self);
            return;
        }
        Item a = s_EmptyItem;
        Item b = s_EmptyItem;
        StorageMenu_GetItemAt(self, from, &a);
        StorageMenu_GetItemAt(self, to, &b);
        if ((StIsEquipPos(from) && Item_IsCursed(&a)) ||
            (StIsEquipPos(to) && Item_IsCursed(&b))) {
            StorageMenu_MsgCursedItem(self);
            return;
        }
        if (!Item_IsKindOrNone(&a, to) || !Item_IsKindOrNone(&b, from)) {
            StorageMenu_MsgCannotMoveThere(self, 0);
            g_StorageMenu_MoveItem_12[1] = 1;
            return;
        }
        if ((StIsRucksackPos(to) && !Item_FitsRucksack(&a)) ||
            (StIsRucksackPos(from) && !Item_FitsRucksack(&b))) {
            StorageMenu_MsgNotRucksackItem(self);
            return;
        }
        if ((StIsStoragePos(to) && !StorageMenu_Accepts(self, &a)) ||
            (StIsStoragePos(from) && !StorageMenu_Accepts(self, &b))) {
            StorageMenu_ShowRejectText(self);
            g_StorageMenu_MoveItem_12[2] = 1;
            return;
        }
        {
            BOOL bad = FALSE;
            BOOL stack = FALSE;
            BOOL ok;
            BOOL other = FALSE;
            if (a.unk3 != 0 && StDiffers(&a, &b)) {
                other = TRUE;
            }
            if (other && b.unk3 > 1) {
                stack = TRUE;
            }
            if (stack) {
                ok = FALSE;
                if (InRange_IntB(StorageMenu_PosToSlot(self, from), s_StorageSwapStackA_FromFirst, s_StorageSwapStackA_FromLast)) {
                    if (InRange_IntB(StorageMenu_PosToSlot(self, to), s_StorageSwapStackA_ToFirst, s_StorageSwapStackA_ToLast)) {
                        ok = TRUE;
                    }
                }
                if (!ok) {
                    bad = TRUE;
                }
            }
            if (bad) {
                StorageMenu_MsgCannotMoveThere(self, 0);
                g_StorageMenu_MoveItem_12[1] = 1;
                return;
            }
        }
        {
            BOOL bad = FALSE;
            BOOL stack = FALSE;
            BOOL ok;
            BOOL other = FALSE;
            if (b.unk3 != 0 && StDiffers(&a, &b)) {
                other = TRUE;
            }
            if (other && a.unk3 > 1) {
                stack = TRUE;
            }
            if (stack) {
                ok = FALSE;
                if (InRange_IntB(StorageMenu_PosToSlot(self, from), s_StorageSwapStackB_FromFirst, s_StorageSwapStackB_FromLast)) {
                    if (InRange_IntB(StorageMenu_PosToSlot(self, to), s_StorageSwapStackB_ToFirst, s_StorageSwapStackB_ToLast)) {
                        ok = TRUE;
                    }
                }
                if (!ok) {
                    bad = TRUE;
                }
            }
            if (bad) {
                StorageMenu_MsgCannotMoveThere(self, 0);
                g_StorageMenu_MoveItem_12[1] = 1;
                return;
            }
        }
        if (Item_Equals(&a, &b)) {
            if (a.unk3 + b.unk3 <= 99) {
                a.unk3 += b.unk3;
                b = s_EmptyItem;
            }
        }
        StorageMenu_SetItemAt(self, from, &b);
        StorageMenu_SetItemAt(self, to, &a);
        int slotA = StorageMenu_PosToSlot(self, from);
        int slotB = StorageMenu_PosToSlot(self, to);
        if (slotA != -1) {
            ItemSlotView *v = &self->slots[slotA - 3];
            v->changed = !Item_Equals(&b, &v->item);
            v->redraw = b.unk3 != v->item.unk3;
            v->item = b;
        }
        if (slotB != -1) {
            ItemSlotView *v = &self->slots[slotB - 3];
            v->changed = !Item_Equals(&a, &v->item);
            v->redraw = a.unk3 != v->item.unk3;
            v->item = a;
        }
    }
    StorageMenu_DropSelection(self);
}

/*
 * Draft of StorageMenu_Update [NU][UX] (adiff 6 of 785 lines, 3 instructions; block limits flat).
 * Fixed by helper UXA: the name buffer read with two spellings (SU_NAME for the Item_GetName
 * argument, SU_NAME2 = &((u8 *)self)[0xC13C] for the text; the same spelling twice is CSE'd into
 * r4), the A-button else branch reading the call argument into a volatile local before the test
 * (`int s = *(volatile int *)&self->selected;` - the test itself is CSE'd with the first one),
 * `row = cursor / 3;` before `col = cursor % 3;` (the q*3 product register), and the A-button view
 * index through `int cur = *(volatile int *)&self->cursor;` (cursor must be an older node than the
 * slots base: sim.py --move). Left: case 1 coalesces self->selected into r1 (ROM: loaded into r4,
 * -1 in r1, `mov r1, r4` before the beq); named/inline/BOOL/split-if/u32 forms unchanged.
 */
/* Typed views of the callees still declared void(void) for the asm blocks. */
}  // extern "C"
namespace suv {
extern "C" int MenuState_Update(MenuState *self, void *scene);
extern "C" void BottomWindow_Update(void *self);
extern "C" void StorageMenu_PutIntoRucksack(StorageMenu *self);
extern "C" void StorageMenu_StoreSelected(StorageMenu *self);
extern "C" void StorageMenu_Close(StorageMenu *self);
extern "C" int StorageMenu_SlotToPos(StorageMenu *self, int slot);
extern "C" int StorageMenu_RucksackCellAt(StorageMenu *self, u16 x, u16 y);
extern "C" void StorageMenu_RefreshRucksackSlots(StorageMenu *self);
extern "C" void StorageMenu_RefreshStorageSlots(StorageMenu *self);
extern "C" BOOL _Z12Item_GetNamePK4ItemPc(const Item *item, u8 *buf);
extern "C" u8 g_StorageMenu_MoveItem_12[3];
extern "C" u8 g_TouchFlags;
extern "C" u16 g_KeysHeld;
extern "C" u16 g_KeysPressed;
extern "C" u16 g_TouchY;
extern "C" u16 g_KeysRepeated;
extern "C" u16 g_TouchX;
extern "C" const int s_StorageRucksackPageLastSlot;
extern "C" const int s_StorageRucksackPageFirstSlot;
extern "C" const int s_StorageDragOnCellFirst;
extern "C" const int s_StorageDragOnCellLast;
extern "C" const int s_StorageDragOffCellFirst;
extern "C" const int s_StorageDragOffCellLast;
}

extern "C" {

/* Item name buffer of the storage menu (Array<u8, 92> at 0xC13C). */
#define SU_NAME(self) ((IArray<u8> *)((u8 *)(self) + 0xC13C))
#define SU_NAME2(self) ((IArray<u8> *)&((u8 *)(self))[0xC13C])
#define SU_FLAGS suv::g_StorageMenu_MoveItem_12

/* Message argument {text, 0} (zeroed word-wise, then the text). */
struct SuTextArg {
    u32 value;
    u32 rest;
    SuTextArg(u32 v) {
        u32 *p = (u32 *)this;
        p[0] = 0;
        value = v;
        p[1] = 0;
    }
};

static inline void SuDragIcon(StorageMenu *self, int slot) {
    IconSpriteView *icon = &self->icons[slot - 3];
    icon->pos.unkC = 0;
    icon->pos.x = suv::g_TouchX << 8;
    icon->pos.y = suv::g_TouchY << 8;
}

static inline void SuMove(StorageMenu *self, int from, int to) {
    if (from != -1 && self->cursorTimer >= 8) {
        StorageMenu_SwapItems(self, from, to);
    } else {
        StorageMenu_MoveItem(self, from, to);
    }
}

/* vfunc08: buttons, touch dragging and the D-pad cursor. */
// 0x0201cf64
int StorageMenu_Update(StorageMenu *self, void *scene) {
    int fade = Fade_IsActive(1);
    int ret = suv::MenuState_Update(self, scene);
    int busy = (fade | (ret | Fade_IsActive(0))) ? 1 : 0;
    suv::BottomWindow_Update(self->msgWindow);
    self->btn416C.VCall3();
    self->btn41B0.VCall3();
    self->btn426C.VCall3();
    self->btn42AC.VCall3();
    self->btn42EC.VCall3();
    if (busy) {
        return 1;
    }
    if (self->btn426C.touch.state == 1) {
        suv::StorageMenu_PutIntoRucksack(self);
    }
    if (self->btn42AC.touch.state == 1) {
        suv::StorageMenu_StoreSelected(self);
    }
    if (self->btn42EC.touch.state == 1) {
        suv::StorageMenu_Close(self);
    }
    int page = self->pageFirst;
    if (self->btn416C.touch.state == 2) {
        self->pageFirst = page == 0 ? self->level : page - 1;
    }
    if (self->btn41B0.touch.state == 2) {
        self->pageFirst = self->pageFirst == self->level ? 0 : self->pageFirst + 1;
    }
    if (self->pageFirst != page) {
        StorageMenu_DropSelection(self);
        suv::StorageMenu_RefreshRucksackSlots(self);
    }
    int down = self->btn41B0.touch.state & 2 ? 1 : 0;
    int up = self->btn416C.touch.state & 2 ? 1 : 0;
    int close = self->btn42EC.touch.state == 1 ? 1 : 0;
    int put = self->btn426C.touch.state == 1 ? 1 : 0;
    int take = self->btn42AC.touch.state == 1 ? 1 : 0;
    if (down | (up | (close | (put | take)))) {
        return 1;
    }
    if (suv::g_TouchFlags & 0x10) {
        switch (self->unk4160) {
        case 1:
            self->unk4160 = 2;
            break;
        case 2:
            break;
        case 3:
            self->unk4160 = 0;
        default:
            self->unk4160 = 1;
            break;
        }
    } else {
        switch (self->unk4160) {
        case 0:
            break;
        case 3:
            self->unk4160 = 0;
            break;
        default:
            self->unk4160 = 3;
            break;
        }
    }
    switch (self->unk4160) {
    case 1: {
        if (SU_FLAGS[1] || SU_FLAGS[2]) {
            StorageMenu_DropSelection(self);
            SU_FLAGS[2] = 0;
            SU_FLAGS[1] = 0;
            return 1;
        }
        int slot = suv::StorageMenu_RucksackCellAt(self, suv::g_TouchX, suv::g_TouchY);
        if (slot != -1) {
            if (self->selected == -1) {
                ItemSlotView *view = &self->slots[slot - 3];
                self->selected = suv::StorageMenu_SlotToPos(self, slot);
                self->cursorTimer = view->item.unk3 < 2 ? 8 : 0;
                StorageMenu_DrawSlotFrame(self, slot);
                if (suv::_Z12Item_GetNamePK4ItemPc(&view->item, &SU_NAME(self)->At(0))) {
                    BottomWindow_ShowText(self->msgWindow, (const StateMsgArg *)&SuTextArg((u32)&SU_NAME2(self)->At(0)));
                }
            } else {
                int pos = suv::StorageMenu_SlotToPos(self, slot);
                int s = self->selected;
                int x = (int)*(u32 *)&self->selected;
                if (s != -1 && self->cursorTimer >= 8) {
                    StorageMenu_SwapItems(self, x, pos);
                } else {
                    StorageMenu_MoveItem(self, x, pos);
                }
                SU_FLAGS[0] = 1;
            }
        } else if (self->btn426C.touch.state != 2 && self->btn42AC.touch.state != 2) {
            StorageMenu_DropSelection(self);
        }
        return 1;
    }
    case 3:
        if (SU_FLAGS[0]) {
            SU_FLAGS[0] = 0;
            return 1;
        }
        if (SU_FLAGS[1]) {
            SU_FLAGS[1] = 0;
            return 1;
        }
        if (SU_FLAGS[2]) {
            SU_FLAGS[2] = 0;
            return 1;
        }
        if (self->selected != -1) {
            int slot = StorageMenu_PosToSlot(self, *(volatile int *)&self->selected);
            if (slot != -1) {
                IconSpriteView *icon = &self->icons[slot - 3];
                int target = suv::StorageMenu_RucksackCellAt(self, icon->pos.x >> 8, icon->pos.y >> 8);
                StorageMenu_SnapIcon(self, slot);
                if (slot != target && target != -1) {
                    StorageMenu_SwapItems(self, self->selected, suv::StorageMenu_SlotToPos(self, target));
                }
            }
        }
        return 1;
    case 2: {
        if (SU_FLAGS[1] || SU_FLAGS[2]) {
            return 1;
        }
        int slot = StorageMenu_PosToSlot(self, self->selected);
        if (slot == suv::StorageMenu_RucksackCellAt(self, suv::g_TouchX, suv::g_TouchY)) {
            if (self->selected != -1) {
                if (self->cursorTimer < 8) {
                    if (++self->cursorTimer >= 8) {
                        StorageMenu_DrawSlotFrame(self, slot);
                    }
                } else if (InRange_IntB(slot, suv::s_StorageDragOnCellFirst, suv::s_StorageDragOnCellLast)) {
                    SuDragIcon(self, slot);
                }
            }
        } else if (self->selected != -1 && self->cursorTimer >= 8 &&
                   InRange_IntB(slot, suv::s_StorageDragOffCellFirst, suv::s_StorageDragOffCellLast)) {
            SuDragIcon(self, slot);
        }
        return 1;
    }
    default:
        break;
    }
    if (self->selected != -1 && self->cursorTimer >= 8) {
        int slot = StorageMenu_PosToSlot(self, *(volatile int *)&self->selected);
        if (slot != -1) {
            StorageMenu_SnapIcon(self, slot);
        }
    }
    u16 keys = suv::g_KeysPressed;
    if (keys & 1) {
        if (SU_FLAGS[1] || SU_FLAGS[2]) {
            return 1;
        }
        switch (self->cursor) {
        case 0:
            suv::StorageMenu_PutIntoRucksack(self);
            break;
        case 1:
            suv::StorageMenu_StoreSelected(self);
            break;
        case 2:
            suv::StorageMenu_Close(self);
            break;
        default: {
            int pos = suv::StorageMenu_SlotToPos(self, self->cursor);
            if (self->selected == -1) {
                int cur = *(volatile int *)&self->cursor;
                ItemSlotView *view = &self->slots[cur - 3];
                self->selected = pos;
                self->cursorTimer = view->item.unk3 < 2 ? 8 : 0;
                StorageMenu_DrawSlotFrame(self, self->cursor);
                if (suv::_Z12Item_GetNamePK4ItemPc(&view->item, &SU_NAME(self)->At(0))) {
                    BOOL second = self->cursor >= 0x18;
                    u32 text = (u32)&SU_NAME2(self)->At(0);
                    if (second) {
                        StateMachine_Post(self->owner, 8, text, 0, 0, 0);
                    } else {
                        BottomWindow_ShowText(self->msgWindow, (const StateMsgArg *)&SuTextArg(text));
                    }
                }
            } else {
                int s = *(volatile int *)&self->selected;
                if (self->selected != -1 && self->cursorTimer >= 8) {
                    StorageMenu_SwapItems(self, s, pos);
                } else {
                    StorageMenu_MoveItem(self, s, pos);
                }
            }
            break;
        }
        }
        return 1;
    }
    if (suv::g_KeysHeld & 1) {
        if (SU_FLAGS[1] || SU_FLAGS[2]) {
            return 1;
        }
        if (self->selected != -1 && self->cursorTimer < 8) {
            if (++self->cursorTimer >= 8) {
                StorageMenu_DrawSlotFrame(self, self->cursor);
            }
        }
        return 1;
    }
    if (keys & 2) {
        SU_FLAGS[1] = 0;
        SU_FLAGS[2] = 0;
        StorageMenu_DropSelection(self);
        return 1;
    }
    if (keys & 0x300) {
        if (SU_FLAGS[1]) {
            SwapInt(&self->cursor, &self->unk415C);
            SU_FLAGS[1] = 1;
        } else if (SU_FLAGS[2]) {
            SwapInt(&self->cursor, &self->unk415C);
            SU_FLAGS[2] = 1;
        } else {
            SwapInt(&self->cursor, &self->unk415C);
        }
        return 1;
    }
    BOOL second;
    u16 dir;
    int col;
    BOOL first;
    int row;
    dir = keys | suv::g_KeysRepeated;
    second = InRange_IntB(self->cursor, s_StoragePageFirstSlot, s_StoragePageLastSlot);
    first = InRange_IntB(self->cursor, suv::s_StorageRucksackPageFirstSlot, suv::s_StorageRucksackPageLastSlot);
    row = self->cursor / 3;
    col = self->cursor % 3;
    if (dir & 0x40) {
        if (col == 0) {
            col = 2;
            if (second) {
                int p = self->pageSecond;
                int n = p == 0 ? 8 : p - 1;
                self->pageSecond = n;
                if (p != n) {
                    suv::StorageMenu_RefreshStorageSlots(self);
                }
            }
            if (first) {
                int p = self->pageFirst;
                int n = p == 0 ? self->level : p - 1;
                self->pageFirst = n;
                if (p != n) {
                    suv::StorageMenu_RefreshRucksackSlots(self);
                }
            }
        } else {
            col--;
        }
    } else if (dir & 0x80) {
        if (col == 2) {
            col = 0;
            if (second) {
                int p = self->pageSecond;
                int n = p == 8 ? 0 : p + 1;
                self->pageSecond = n;
                if (p != n) {
                    suv::StorageMenu_RefreshStorageSlots(self);
                }
            }
            if (first) {
                int p = self->pageFirst;
                int n = p == self->level ? 0 : p + 1;
                self->pageFirst = n;
                if (p != n) {
                    suv::StorageMenu_RefreshRucksackSlots(self);
                }
            }
        } else {
            col++;
        }
    } else if (dir & 0x20) {
        if (row < 8) {
            row = row == 0 ? 7 : row - 1;
        } else {
            row = row == 8 ? 0xd : row - 1;
        }
    } else if (dir & 0x10) {
        if (row < 8) {
            row = row == 7 ? 0 : row + 1;
        } else {
            row = row == 0xd ? 8 : row + 1;
        }
    }
    self->cursor = col + row * 3;
    return 1;
}

// 0x0201dba8
void SwapInt(int *a, int *b) {
    int t = *a;
    *a = *b;
    *b = t;
}

static inline void DrawIcon(IconSpriteView *icon) {
    SpriteMgr_Add(g_SpriteMgr, 0, 0, &icon->pos, 1);
}

/* Draw (sub screen): buttons, cursor on the rucksack page, rucksack slots. */
// 0x0201dbbc
void StorageMenu_DrawSub(StorageMenu *self) {
    Oam_SetDefaultAffine(g_SubOamBuffer);
    self->btn416C.VCall2();
    self->btn41B0.VCall2();
    self->btn426C.VCall2();
    self->btn42AC.VCall2();
    self->btn42EC.VCall2();
    if (!InRange_IntB(self->cursor, s_StoragePageFirstSlot, s_StoragePageLastSlot)) {
        self->cursorSpr.pos.x = s_StorageSlotPos[self->cursor * 2] << 8;
        self->cursorSpr.pos.y = s_StorageSlotPosY[self->cursor * 2] << 8;
        self->cursorSpr.VCall2();
    }
    if (self->redrawFirst) {
        StorageMenu_DrawRucksackPage(self);
        self->redrawFirst = 0;
    }
    BOOL any = FALSE;
    for (int i = 3; i <= 0x17; i++) {
        StorageMenu_DrawSlotCount(self, i);
        any = (any | StorageMenu_LoadIcon(self, i)) ? TRUE : FALSE;
        DrawIcon(&self->icons[i - 3]);
    }
    if (any) {
        Pal_ApplyObjExtBlend(0);
        Pal_MarkObjExtDirty(0);
    }
}

/* Draw (main screen): cursor on the storage page, storage slots. */
// 0x0201dd54
void StorageMenu_DrawMain(StorageMenu *self) {
    MenuState_Draw(self);
    self->spr41F4.VCall2();
    self->spr4224.VCall2();
    BottomWindow_Draw(self->msgWindow);
    if (InRange_IntB(self->cursor, s_StoragePageFirstSlot, s_StoragePageLastSlot)) {
        self->cursorSpr.pos.x = s_StorageSlotPos[self->cursor * 2] << 8;
        self->cursorSpr.pos.y = s_StorageSlotPosY[self->cursor * 2] << 8;
        self->cursorSpr.VCall2();
    }
    if (self->redrawSecond) {
        StorageMenu_DrawStoragePage(self);
        self->redrawSecond = 0;
    }
    BOOL any = FALSE;
    for (int i = 0x18; i <= 0x29; i++) {
        StorageMenu_DrawSlotCount(self, i);
        any = (any | StorageMenu_LoadIcon(self, i)) ? TRUE : FALSE;
        DrawIcon(&self->icons[i - 3]);
    }
    if (any) {
        Pal_ApplyObjExtBlend(1);
        Pal_MarkObjExtDirty(1);
    }
}

/* Loads the screens and glyphs into VRAM. */
// 0x0201deb4
void StorageMenu_LoadVram(StorageMenu *self) {
    MenuState_Load(self);
    BottomWindow_LoadScreen(self->msgWindow);
    DC_FlushRange(self->glyphsSecond, 0x3000);
    u32 ofs = g_MenuTextFirstChr << 5;
    GX_LoadBG1Char(self->glyphsSecond, ofs, 0x3000);
    ScreenBuf_Load(&self->countsSecond, GX_LoadBG0Scr, 0);
    ScreenBuf_Load(&self->framesSecond, GX_LoadBG1Scr, 0);
    DC_FlushRange(self->glyphsFirst, 0x3000);
    GXS_LoadBG1Char(self->glyphsFirst, ofs, 0x3000);
    ScreenBuf_Load(&self->countsFirst, GXS_LoadBG0Scr, 0);
    ScreenBuf_Load(&self->framesFirst, GXS_LoadBG1Scr, 0);
    for (int i = 3; i <= 0x29; i++) {
        StorageMenu_UpdateIcon(self, i);
    }
}

// 0x0201dfa4
void StorageMenu_PostVBlank(StorageMenu *self) {
    MenuState_PostVBlank(self);
    BottomWindow_ModeVfunc14(self->msgWindow);
    if (Fade_IsActive(0) | Fade_IsActive(1)) {
        return;
    }
    if (!self->done) {
        return;
    }
    StateArg arg;
    arg.unk0 = 0;
    StateMachine_ChangeState(self->owner, 1, &arg, 0);
}

/* Draws the rucksack page ("%d/%d") and slots 3..23. */

// 0x0201e014
void StorageMenu_DrawRucksackPage(StorageMenu *self) {
    if (self->level != 0) {
        TextPrinter printer;
        TextPrinter_Construct(&printer, &self->framesFirst, g_MenuTextFirstChr, self->glyphsFirst, g_TextStyle);
        TextPrinter_Printf(&printer, 0x1B, 9, s_Txt_StorageMenu_DrawRucksackPage_0, self->pageFirst + 1, self->level + 1);
    }
    for (int i = 3; i <= 0x17; i++) {
        StorageMenu_DrawSlotFrame(self, i);
        StorageMenu_DrawSlotCount(self, i);
    }
}

/* Draws the storage page and slots 24..41. */

// 0x0201e0c4
void StorageMenu_DrawStoragePage(StorageMenu *self) {
    TextPrinter printer;
    TextPrinter_Construct(&printer, &self->framesSecond, g_MenuTextFirstChr, self->glyphsSecond, g_TextStyle);
    TextPrinter_Printf(&printer, 0x1B, 9, s_Txt_StorageMenu_DrawRucksackPage_0, self->pageSecond + 1, 9);
    for (int i = 0x18; i <= 0x29; i++) {
        StorageMenu_DrawSlotFrame(self, i);
        StorageMenu_DrawSlotCount(self, i);
    }
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
struct DpBytes1 { u8 b[1]; };  /* byte table outside a char-array section */
struct DpBytes83 { u8 b[83]; };  /* byte table outside a char-array section */
extern "C" {
#pragma explicit_zero_data on
/* Pixel position {x, y} of each slot (0..2 equipment, 3..23 rucksack page, 24..41 storage page), u8 pairs;
   s_StorageSlotPosY is the same table from its second byte on. */
extern const DpBytes1 s_StorageSlotPos = {{
    0x10,
}};
extern const DpBytes83 s_StorageSlotPosY = {{
    0x84, 0x10, 0x9c, 0x10, 0xb4, 0x40, 0x68, 0x40, 0x88, 0x40, 0xa8, 0x68, 0x68, 0x68, 0x88, 0x68,
    0xa8, 0x80, 0x68, 0x80, 0x88, 0x80, 0xa8, 0x98, 0x68, 0x98, 0x88, 0x98, 0xa8, 0xb0, 0x68, 0xb0,
    0x88, 0xb0, 0xa8, 0xc8, 0x68, 0xc8, 0x88, 0xc8, 0xa8, 0xe0, 0x68, 0xe0, 0x88, 0xe0, 0xa8, 0x68,
    0x68, 0x68, 0x88, 0x68, 0xa8, 0x80, 0x68, 0x80, 0x88, 0x80, 0xa8, 0x98, 0x68, 0x98, 0x88, 0x98,
    0xa8, 0xb0, 0x68, 0xb0, 0x88, 0xb0, 0xa8, 0xc8, 0x68, 0xc8, 0x88, 0xc8, 0xa8, 0xe0, 0x68, 0xe0,
    0x88, 0xe0, 0xa8,
}};
char s_Txt_StorageMenu_DrawRucksackPage_0[] = "%d/%d";
u32 g_StorageMenu_MoveItem_12[1];
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
