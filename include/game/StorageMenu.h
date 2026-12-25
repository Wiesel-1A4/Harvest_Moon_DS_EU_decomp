#ifndef GAME_STORAGEMENU_H
#define GAME_STORAGEMENU_H

#include "types.h"
#include "game/Containers.h"
#include "game/UiScreen.h"
#include "game/MenuState.h"
#include "game/inventory.h"

/* Interface of the u16 buffers: ScreenBuf (game/U16Buf.h). */
typedef ScreenBuf U16Buffer;  // deprecated alias, see game/U16Buf.h

/*
 * Byte-layout view of U16Buf<N> (game/U16Buf.h): the same object, but byte-aligned and with the
 * parts as byte arrays. Kept for the code written against it: local objects with an odd N
 * (U16Buf<N> is 4-aligned and then 2 bytes larger, e.g. the marks of src/wholemap_0202bb00.cpp)
 * and constructors / destructors that address the parts through these arrays. Array<u16, 4>: vtables vtbl_ArrU16Buf4 / vtbl_ArrU16Buf4_Array (D1 _ZN2vt7U16Buf4D1Ev,
 * D0 _ZN2vt7U16Buf4D0Ev); Array<u16, 768>: 32x24 BG screen.
 */
template <int N> struct ArrU16Buf {
    u8 base[0xC];      /* 0x0: ScreenBuf part */
    u8 arr[4 + 2 * N]; /* 0xC: Array<u16, N> */

    ScreenBuf *Buf() { return (ScreenBuf *)base; }
    IArray<u16> *Arr() { return (IArray<u16> *)arr; }
};

/*
 * First BG tile and palette of a set of tiles (12 bytes; vtables vtbl_BgTileRef02177f40 / vtbl_BgTileRef02177f30
 * with only a destructor).
 */
struct BgTileRef {
    void *vtable;  /* 0x0 */
    int tile;      /* 0x4 */
    int palette;   /* 0x8 */

    /* BG screen entry of tile `i` of the set. */
    u16 Entry(int i) { return ((tile + i) & 0x3FF) | (u16)(palette * 0x1000); }
};

/* Copy of the item shown in one slot of the item screen (8 bytes). */
struct ItemSlotView {
    Item item;    /* 0x0 */
    u8 changed;   /* 0x4: item (id/variant) changed since the last refresh */
    u8 redraw;    /* 0x5: count changed: redraw the count digits */
    u8 shown;     /* 0x6: toggles between the two OBJ tile/palette banks of the icon */
    u8 pad7;
};

/* Slot position {x, y} in pixels (s_StorageSlotPos, 0x2A entries). */
struct U8Point {
    u8 x;
    u8 y;
};

#define ITEM_SLOT_FIRST 3      /* slots 3..0x17: rucksack grid (7x3) */
#define ITEM_SLOT_SECOND 0x18  /* slots 0x18..0x29: storage grid (6x3) */
#define ITEM_SLOT_END 0x2A

/*
 * Storage menu: moving items between the rucksack (slots 3..0x17) and a storage (slots
 * 0x18..0x29). States 0x61 tool box, 0x62 shelf, 0x63 refrigerator, 0x64 beauty box (see the
 * "It's not a tool box item." messages, StorageMenu_ShowRejectText, and the per-state item checks of
 * StorageMenu_Accepts). Constructor _ZN11StoreMenu61C1EP12StateMachinei over the menu state base (MenuState.h, screen 2;
 * stores Rucksack_GetLevel() at +0x414C), vtable vtbl_StorageMenu = {D1 StorageMenu_Dtor, D0
 * StorageMenu_DeletingDtor, ..., draw StorageMenu_DrawSub / StorageMenu_DrawMain, load StorageMenu_LoadVram, update
 * StorageMenu_PostVBlank, ...}; slot positions s_StorageSlotPos ({u8 x, u8 y} per slot), rucksack hit cells
 * s_StorageMenu_RucksackCellAt_0. Item positions (StorageMenu_GetItemAt / StorageMenu_SetItemAt): 0..2 the three equipment slots,
 * 3..56 the rucksack, 57.. the storage; StorageMenu_PosToSlot / StorageMenu_SlotToPos map positions to the visible
 * slots (3..5 equipment, 6..23 rucksack page, 24..41 storage page, 18 items per page).
 * Only the fields used by the decompiled functions are named.
 */
struct StorageMenu : MenuState {
    u8 msgWindow[0x1D98];       /* 0x23B4: message window object (BottomWindow.h, ctor BottomWindow_Construct);
                                   BottomWindow_ShowText(msgWindow, &arg) shows the text arg.value */
    int level;                  /* 0x414C: Rucksack_GetLevel() */
    int pageSecond;             /* 0x4150: storage page */
    int pageFirst;              /* 0x4154: rucksack page */
    int cursor;                 /* 0x4158: slot under the cursor */
    int unk415C;                /* 0x415C */
    int unk4160;                /* 0x4160 */
    int selected;               /* 0x4164: position of the picked-up item (StorageMenu_SlotToPos), -1 = none */
    u8 cursorTimer;             /* 0x4168: cursor animation (< 8: frame 1, else 2) */
    u8 redrawSecond;            /* 0x4169: set by StorageMenu_RefreshStorageSlots */
    u8 redrawFirst;             /* 0x416A: set by StorageMenu_RefreshRucksackSlots */
    u8 done;                    /* 0x416B: return to state 1 */
    UiButtonY btn416C;          /* 0x416C */
    UiButtonY btn41B0;          /* 0x41B0 */
    ButtonSpriteView spr41F4;        /* 0x41F4 */
    ButtonSpriteView spr4224;        /* 0x4224 */
    BgTileRef frameTiles;       /* 0x4254: 2x2 slot frames (vtable vtbl_BgTileRef02177f40; tile 1, palette 1) */
    BgTileRef digitTiles;       /* 0x4260: digits 0..9 (vtable vtbl_BgTileRef02177f30; tile 0x13, palette 0) */
    UiButton btn426C;           /* 0x426C */
    UiButton btn42AC;           /* 0x42AC */
    UiButton btn42EC;           /* 0x42EC */
    ButtonSpriteView cursorSpr;      /* 0x432C */
    u8 unk435C[0x10];           /* 0x435C */
    ConsObj cells436C;      /* 0x436C */
    IconSpriteView icons[ITEM_SLOT_END - ITEM_SLOT_FIRST];  /* 0x4378: item icon sprites of slots 3..0x29 (D1 _ZN12UiIconSpriteD1Ev) */
    ItemSlotView slots[ITEM_SLOT_END - ITEM_SLOT_FIRST];  /* 0x47BC: slots 3..0x29 */
    ItemViewObj storage;        /* 0x48F4: view of the storage (ItemView<162>), destroyed through its vtable */
    u8 glyphsFirst[0x3000];     /* 0x48FC: glyphs of the rucksack page text */
    u8 glyphsSecond[0x3000];    /* 0x78FC: glyphs of the storage page text */
    ArrU16Buf<768> countsFirst;  /* 0xA8FC: count digits, first grid */
    ArrU16Buf<768> framesFirst;  /* 0xAF0C: slot frames, first grid */
    ArrU16Buf<768> countsSecond; /* 0xB51C */
    ArrU16Buf<768> framesSecond; /* 0xBB2C */
};

/* A message argument block (StateMsgArg) copied word-wise from a constant. */
struct ArgWords {
    u32 w0;
    u32 w1;
};

#define STORAGEMENU_ASSERT_OFFSET(field, off) \
    typedef char __check_StorageMenu_##field[((unsigned long)&((StorageMenu *)0)->field == (off)) ? 1 : -1]
STORAGEMENU_ASSERT_OFFSET(msgWindow, 0x23B4);
STORAGEMENU_ASSERT_OFFSET(level, 0x414C);
STORAGEMENU_ASSERT_OFFSET(done, 0x416B);
STORAGEMENU_ASSERT_OFFSET(btn426C, 0x426C);
STORAGEMENU_ASSERT_OFFSET(cursorSpr, 0x432C);
STORAGEMENU_ASSERT_OFFSET(storage, 0x48F4);
STORAGEMENU_ASSERT_OFFSET(glyphsFirst, 0x48FC);
STORAGEMENU_ASSERT_OFFSET(selected, 0x4164);
STORAGEMENU_ASSERT_OFFSET(icons, 0x4378);
STORAGEMENU_ASSERT_OFFSET(frameTiles, 0x4254);
STORAGEMENU_ASSERT_OFFSET(digitTiles, 0x4260);
STORAGEMENU_ASSERT_OFFSET(slots, 0x47BC);
STORAGEMENU_ASSERT_OFFSET(countsFirst, 0xA8FC);
STORAGEMENU_ASSERT_OFFSET(framesFirst, 0xAF0C);
STORAGEMENU_ASSERT_OFFSET(countsSecond, 0xB51C);
STORAGEMENU_ASSERT_OFFSET(framesSecond, 0xBB2C);

#endif
