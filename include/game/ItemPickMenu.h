#ifndef GAME_ITEMPICKMENU_H
#define GAME_ITEMPICKMENU_H

#include "types.h"
#include "game/StorageMenu.h"

/*
 * Item picking screen of state 0x7B (ctor _ZN14ItemPickScreenC1EP12StateMachine, vtable D1 IngredientMenu_Dtor / D0
 * IngredientMenu_DeletingDtor, Update IngredientMenu_Update, Draw IngredientMenu_Draw, load IngredientMenu_Load, IngredientMenu_PostVBlank) and the base of state
 * 0x7C (ctor _ZN14ItemPickScreenC2EP12StateMachinei (an identical copy of the 0x7B constructor: id 0x7B, mode 1), then RecipeIngredientMenu_Construct; D2 IngredientMenu_DtorBody): a single-grid version of
 * the storage menu (game/StorageMenu.h) over the menu state base (MenuState, screen 2).
 * 21 slots: 0..2 Player_GetTool / Player_GetHeldItem / Player_GetAccessory, 3..20 one page of the rucksack
 * or of the refrigerator
 * (IngredientMenu_SlotToPos maps slot -> position, IngredientMenu_GetItemAt reads the item at a position).
 * Only the fields used by the decompiled functions are named.
 */
struct IngredientMenu : MenuState {
    int unk23B4;                /* 0x23B4 */
    int capacity;                /* 0x23B8: Rucksack_GetLevel() + 9 */
    int page;                   /* 0x23BC: rucksack page */
    u8 redraw;                  /* 0x23C0: page changed (IngredientMenu_RefreshPage) */
    u8 pad23C1[3];
    UiButtonY btn23C4;          /* 0x23C4 */
    UiButtonY btn2408;          /* 0x2408 */
    BgTileRef frameTiles;       /* 0x244C: tile 1, palette 1 */
    BgTileRef digitTiles;       /* 0x2458: tile 0x13, palette 0 */
    IconSpriteView icons[0x15];    /* 0x2464: item icon sprites (D1 _ZN12UiIconSpriteD1Ev) */
    ItemSlotView slots[0x15];   /* 0x26B0 */
    u8 glyphs[0x3000];          /* 0x2758: BG1 characters of the page text */
    ArrU16Buf<768> counts;      /* 0x5758: BG1 screen (count digits) */
    u8 unk5D68[0x60];           /* 0x5D68 */
    s8 marked[0xDC];            /* 0x5DC8: per position (IngredientMenu_GetItemAt): picked */
    ConsObj cells5EA4;      /* 0x5EA4 */
    UiButton btn5EB0;           /* 0x5EB0 */
    UiButton btn5EF0;           /* 0x5EF0 */
    int nextState;              /* 0x5F30: own id until a button changes it */
};

/*
 * Item list buffer (g_CookSession; the items follow at g_Cooking_SetIngredientList_0): the different items
 * picked on the item screens (IngredientMenu_StorePicked -> Cooking_SetIngredientList, read back by Cooking_GetIngredientList).
 */
struct CookSession {
    u8 unk0;     /* 0x0: cleared by the state 0x7C constructor */
    u8 pad1[3];
    int count;   /* 0x4 */
};

#define ITEMPICK_ASSERT_OFFSET(field, off) \
    typedef char __check_ItemPickMenu_##field[((unsigned long)&((IngredientMenu *)0)->field == (off)) ? 1 : -1]
ITEMPICK_ASSERT_OFFSET(redraw, 0x23C0);
ITEMPICK_ASSERT_OFFSET(btn2408, 0x2408);
ITEMPICK_ASSERT_OFFSET(icons, 0x2464);
ITEMPICK_ASSERT_OFFSET(slots, 0x26B0);
ITEMPICK_ASSERT_OFFSET(counts, 0x5758);
ITEMPICK_ASSERT_OFFSET(marked, 0x5DC8);
ITEMPICK_ASSERT_OFFSET(cells5EA4, 0x5EA4);
ITEMPICK_ASSERT_OFFSET(nextState, 0x5F30);

#endif
