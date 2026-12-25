// MenuTabState methods (D2, Update, Draw, ...) and the rucksack screen (state 2).

#include "game/MenuTab.h"
#include "game/StorageMenu.h"
#include "game/inventory.h"
#include "game/GameData.h"
#include "game/TouchRect.h"
#include "game/TextPrinter.h"
#include "game/data_table.h"

/* The in-game scene (Scene 2, constructor FieldScene_Construct) passed to the states' frame functions. */
struct GameScene {
    u8 unk0[8];                 /* 0x0000 */
    u8 runner[0xC84];           /* 0x0008: ScriptRunner */
    u8 unkC8C;                  /* 0x0C8C */
};

/*
 * Page button of the rucksack screen (0x44 bytes): a UiButton (vtables vtbl_MenuButton /
 * vtbl_MenuButton_Touch) with its y position; up: _ZTV15UiTouchButtonUp+0x8 / _ZTV15UiTouchButtonUp+0x24, down: _ZTV17UiTouchButtonDown+0x8 /
 * _ZTV17UiTouchButtonDown+0x24.
 */
struct PageButton : UiButton {
    int y;  /* 0x40 */
};

/*
 * State 2: the rucksack screen (0x5F9C bytes, ctor _ZN7RkMenu2C1EP12StateMachine, vtable vtbl_RucksackMenu = {D1
 * RucksackMenu_Dtor, D0 RucksackMenu_DeletingDtor, Update RucksackMenu_Update, Draw RucksackMenu_Draw, State default,
 * RucksackMenu_Load, RucksackMenu_PostVBlank, State defaults, OnMessage RucksackMenu_OnMessage}), a MenuTabState.
 * 21 item slots: 0..2 the held tool and two equipped items (Player_GetTool / 026c / 0280),
 * 3..20 one page (18 items) of the rucksack; pages 0..level.
 */
struct RucksackMenu : MenuTabState {
    int level;                 /* 0x2584: Rucksack_GetLevel() = last page */
    int touchPhase;            /* 0x2588: 0 none, 1 pressed, 2 held, 3 released */
    int page;                  /* 0x258C */
    int selected;              /* 0x2590: slot of the picked-up item, -1 = none */
    u8 holdTimer;              /* 0x2594: 2 = dragging */
    u8 redraw;                 /* 0x2595 */
    u8 pad2596[2];
    PageButton pageUp;         /* 0x2598 */
    PageButton pageDown;       /* 0x25DC */
    BgTileRef frameTiles;      /* 0x2620: vtable vtbl_BgTileRef021799f0, tile 1, palette 1 */
    BgTileRef digitTiles;      /* 0x262C: vtable vtbl_BgTileRef021799e0, tile 0x13, palette 0 */
    IconSpriteView icons[21];     /* 0x2638 */
    ItemSlotView slots[21];    /* 0x2884 */
    u8 chars[0x3000];          /* 0x292C: BG1 character data of the screen */
    ArrU16Buf<768> bg1Screen;  /* 0x592C: BG1 screen of the item grid */
    u8 unk5F3C[0x60];          /* 0x5F3C: Array<u8, 92> (vtable vtbl_ArrayU8_92) */

    IArray<u8> *Arr5F3C() { return (IArray<u8> *)unk5F3C; }
};

#define RM_ASSERT_OFFSET(field, off) \
    typedef char __check_RucksackMenu_##field[((unsigned long)&((RucksackMenu *)0)->field == (off)) ? 1 : -1]
RM_ASSERT_OFFSET(level, 0x2584);
RM_ASSERT_OFFSET(pageUp, 0x2598);
RM_ASSERT_OFFSET(frameTiles, 0x2620);
RM_ASSERT_OFFSET(icons, 0x2638);
RM_ASSERT_OFFSET(slots, 0x2884);
RM_ASSERT_OFFSET(chars, 0x292C);
RM_ASSERT_OFFSET(bg1Screen, 0x592C);
RM_ASSERT_OFFSET(unk5F3C, 0x5F3C);
typedef char __check_RucksackMenu_size[(sizeof(RucksackMenu) == 0x5F9C) ? 1 : -1];

/* The base's BG screen buffer as an object (inline accessor). */
struct MenuScreenView {
    u8 pad[0x1DA4];
    ScreenBuf screen;  /* 0x1DA4 */
};

#define MENU_SCREEN(self) (((MenuScreenView *)(self))->screen)

#define RUCKSACK_SLOTS 21
#define RUCKSACK_PAGE 18

static inline BOOL IsTrue(BOOL x) { return x ? TRUE : FALSE; }

struct U16Point {
    u16 x;
    u16 y;
};

/* Stand-in for a local ArrU16Buf<4> (2x2 tiles): a base with an empty inline destructor keeps
   the object address in a register (see src/diary_0201072c.cpp). */
struct VtBase {
    void *vtable;  /* 0x0 */
    ~VtBase() {}
};

extern "C" void SizeBase_Construct(void *self, int width, int height);
extern "C" char vtbl_LocalU16Buffer[];

/* SizeBase + U16Buffer part (inline constructors; SizeBase_Construct = SizeBase ctor). */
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

/* Local ArrU16Buf<4> (2x2 tiles, vtables vtbl_ArrU16Buf4 / vtbl_ArrU16Buf4_Array). */
struct LocalU16Buf4 : LocalU16Buffer {
    u8 arr[0xC];   /* 0xC: Array<u16, 4> */

    LocalU16Buf4() : LocalU16Buffer(2, 2) {
        ArrayU16x4_Construct(arr);
        vtable = vtbl_ArrU16Buf4;
        *(void **)arr = vtbl_ArrU16Buf4_Array;
    }
    IArray<u16> *Arr() { return (IArray<u16> *)arr; }
};

#define REG_DB_BG1CNT (*(volatile u16 *)0x0400100A)

extern "C" char _ZTV12UiButtonBase[];
extern "C" char _ZTV11UiTouchBase[];
extern "C" char vtbl_MenuButton[];
extern "C" char vtbl_MenuButton_Touch[];
extern "C" char vtbl_HeapArrayU8[];

/*
 * Inline constructor of a PageButton member: UiButton built with UiButtonSprite_ConstructAt (id `id`, x 0xF8,
 * y `py`), touch rectangle (tx, ty, 16, 16), PageButton part (vtables vtbl_MenuButton /
 * vtbl_MenuButton_Touch, y), final vtables vt0 / vt30. _P: the last vptr store through the member pointer.
 */
#define PAGE_BUTTON_CONSTRUCT(ptr, member, id, py, tx, ty, vt0, vt30) \
    do { \
        PageButton *ptr = &(member); \
        UiButtonSprite_ConstructAt(ptr, id, 0, 0, 0xf8, py); \
        ptr->touch.vtable = (_ZTV11UiTouchBase + 0x8); \
        ptr->touch.x = tx; \
        ptr->touch.y = ty; \
        ptr->touch.w = 0x10; \
        ptr->touch.h = 0x10; \
        ptr->touch.state = 0; \
        *(void **)&(member) = (_ZTV12UiButtonBase + 0x8); \
        ptr->touch.vtable = (_ZTV12UiButtonBase + 0x24); \
        *(void **)&(member) = vtbl_MenuButton; \
        ptr->touch.vtable = vtbl_MenuButton_Touch; \
        ptr->y = py; \
        *(void **)&(member) = (vt0); \
        ptr->touch.vtable = (vt30); \
    } while (0)

#define PAGE_BUTTON_CONSTRUCT_P(ptr, member, id, py, tx, ty, vt0, vt30) \
    do { \
        PageButton *ptr = &(member); \
        UiButtonSprite_ConstructAt(ptr, id, 0, 0, 0xf8, py); \
        ptr->touch.vtable = (_ZTV11UiTouchBase + 0x8); \
        ptr->touch.x = tx; \
        ptr->touch.y = ty; \
        ptr->touch.w = 0x10; \
        ptr->touch.h = 0x10; \
        ptr->touch.state = 0; \
        *(void **)&(member) = (_ZTV12UiButtonBase + 0x8); \
        ptr->touch.vtable = (_ZTV12UiButtonBase + 0x24); \
        *(void **)&(member) = vtbl_MenuButton; \
        ptr->touch.vtable = vtbl_MenuButton_Touch; \
        ptr->y = py; \
        *(void **)ptr = (vt0); \
        ptr->touch.vtable = (vt30); \
    } while (0)

extern "C" const Item s_EmptyItem;  /* empty item */

/* Inline default constructor of the slot views (array member of RucksackMenu). */
struct SlotInit {
    Item item;
    u8 changed;
    u8 redraw;
    u8 shown;
    u8 pad7;

    SlotInit() : item(s_EmptyItem), changed(0), redraw(0), shown(0) {}
};

extern "C" void *_Znam(u32 size);
extern "C" void _ZdaPv(void *p);

/* Local HeapArray<u8> (vtable vtbl_HeapArrayU8, see StateMachine.h); Destroy() = dtor. */
struct ByteBuf : VtBase {
    int count;     /* 0x4 */
    u8 *data;      /* 0x8 */

    HeapArray<u8> *Arr() { return (HeapArray<u8> *)this; }
    ByteBuf(int n) {
        vtable = vtbl_HeapArrayU8;
        count = n;
        data = NULL;
        data = (u8 *)_Znam(n);
    }
    void Destroy() {
        vtable = vtbl_HeapArrayU8;
        if (!Arr()->Offset()) {
            _ZdaPv(data);
            count = 0;
        }
    }
};

inline void *operator new(unsigned long, ItemSlotView &p) throw() { return &p; }

/* An Item copied as two halfwords (block copy). */
struct ItemHalves {
    u16 lo;
    u16 hi;
};

struct SlotInit2 {
    ItemHalves item;
    u8 changed;
    u8 redraw;
    u8 shown;
    u8 pad7;

    void Init(const Item &i) {
        ItemHalves t = *(const ItemHalves *)&i;
        item = t;
        changed = 0;
        redraw = 0;
        shown = 0;
    }
    void Init2() {
        item = *(const ItemHalves *)&s_EmptyItem;
        changed = 0;
        redraw = 0;
        shown = 0;
    }
};

/* Slot view with an inline constructor (as constructed by the original's member array loop). */
struct SlotInit3 {
    Item item;
    u8 changed;
    u8 redraw;
    u8 shown;
    u8 pad7;

    SlotInit3() : item(s_EmptyItem), changed(0), redraw(0), shown(0) {}
};

/* Array of the 21 slot views: its inline constructor runs the element loop. */
struct SlotArray {
    SlotInit3 s[RUCKSACK_SLOTS];

    SlotArray() {}
};

/* Objects returned by FieldScene_GetPlayer(scene) and FieldScene_GetEntity(scene, 0) (player entity). */
struct FieldPlayerView {
    u8 unk0[0x645];
    u8 unk645;  /* 0x645 */
};

struct FieldEntityView {
    u8 unk0[0x3C];
    int unk3C;  /* 0x3C */
};

extern "C" {

extern GameData *g_GameData;
extern char vtbl_RucksackMenu[];        /* RucksackMenu vtable */
extern const char s_EmptyString[];  /* "" (clears the message window) */
extern char g_SpriteMgr[];
extern const u32 g_MenuTextFirstChr;           /* first BG1 character of the menu text */
extern char g_TextStyle[];        /* text style */
extern const char s_Txt_RucksackMenu_DrawPage_0[];  /* page number format */
extern volatile u8 g_TouchFlags;
extern u16 g_TouchY;           /* touch y */
extern u16 g_TouchX;           /* touch x */
extern char vtbl_HeapArrayU8[];
void IArrayU16_DtorBody(void *self);
void SizeBase_Dtor(void *self);
int MenuState_Update(MenuState *self, GameScene *scene);
void MenuState_Draw(MenuState *self);
void MenuState_Load(MenuState *self);
void MenuState_PostVBlank(MenuState *self, GameScene *scene);
int MenuState_OnMessage(MenuState *self, StateMsg *msg);
BOOL BottomWindow_GetMode(BottomWindow *window);
BOOL BottomWindow_IsTextShowing(BottomWindow *window);
void SpriteMgr_Add(void *a0, int a1, int a2, void *pos, int a4);
BOOL GameFlag_Test(int flag);
void Fade_Start(int a0, int a1, int a2);
BOOL Fade_IsActive(int a0);
BOOL ScriptRunner_IsRunning(void *runner);
void Sound_PlaySeq(int se, int a1);
void Pal_MarkObjExtDirty(int a0);
void Pal_ApplyObjExtBlend(int a0);
void _ZdlPv(void *p);
void DC_FlushRange(const void *p, u32 size);
void GXS_LoadBG1Char(const void *src, u32 offset, u32 size);
void GXS_LoadBG1Scr(const void *src, u32 offset, u32 size);
void ScreenBuf_Load(void *buf, void (*load)(const void *, u32, u32), int offset);
void ScreenBuf_Blit(void *dst, void *src, int x, int y);
void SizeBase_Construct(void *self, int width, int height);
void ArrayU16x4_Construct(void *self);
void _ZN18ScopedRucksackViewD1Ev(void *self);
Item *Player_GetTool(void);
Item *Player_GetHeldItem(void);
Item *Player_GetAccessory(void);
BOOL Player_SetTool(const Item *item);
BOOL Player_SetHeldItem(const Item *item);
BOOL Player_SetAccessory(const Item *item);
RucksackViewObj *RucksackView_Construct(RucksackViewObj *self);
BOOL Item_IsNone(const Item *item);
BOOL Item_Equals(const Item *a, const Item *b);
void ItemIcon_SetOam(int id, u16 tile, u16 palette, UiPos *pos);
void ItemIcon_Load(int id, int variant, u16 tile, u16 palette, BOOL sub);
void __cxa_vec_cleanup(void *arr, u32 n, u32 size, void (*dtor)(void));

MenuTabState *MenuTabState_DtorBody(MenuTabState *self);
int MenuTabState_Update(MenuTabState *self, GameScene *scene);
void MenuTabState_Draw(MenuTabState *self);
void MenuTabState_Load(MenuTabState *self);
void MenuTabState_PostVBlank(MenuTabState *self, GameScene *scene);
void RucksackMenu_DropSelection(RucksackMenu *self);
BOOL RucksackMenu_MoveItem(RucksackMenu *self, int from, int to);
BOOL RucksackMenu_SwapItems(RucksackMenu *self, int from, int to);
void RucksackMenu_DrawPage(RucksackMenu *self);
void RucksackMenu_RefreshSlots(RucksackMenu *self);
void RucksackMenu_DrawSlotFrame(RucksackMenu *self, int slot);
void RucksackMenu_DrawSlotCount(RucksackMenu *self, int slot);
BOOL RucksackMenu_LoadIcon(RucksackMenu *self, int slot);
void RucksackMenu_UpdateIcon(RucksackMenu *self, int slot);
void RucksackMenu_ShowFullMsg(RucksackMenu *self);
void RucksackMenu_ShowCursedMsg(RucksackMenu *self);
void RucksackMenu_ShowNoRucksackMsg(RucksackMenu *self);
void RucksackMenu_ShowCannotMoveMsg(RucksackMenu *self);
void RucksackMenu_ShowEquippedMsg(RucksackMenu *self);
BOOL RucksackMenu_GetItem(RucksackMenu *self, int index, Item *out);
BOOL RucksackMenu_SetItem(RucksackMenu *self, int index, const Item *item);
int RucksackMenu_GetSlotX(int slot);
int RucksackMenu_GetSlotY(int slot);
u16 RucksackMenu_GetIconTile(int slot, BOOL first);
u16 RucksackMenu_GetIconPalette(int slot, BOOL first);
int RucksackMenu_SlotAt(u16 x, u16 y);
int RucksackMenu_IndexToSlot(RucksackMenu *self, int index);
BOOL InRange_IntD(const int *v, const int *min, const int *max);
int RucksackMenu_SlotToIndex(RucksackMenu *self, int slot);
extern const U16Point s_RucksackMenu_SlotAt_0[];  /* slot cells (24x24) */
extern char vtbl_LocalU16Buffer[];
extern char vtbl_ArrU16Buf4[];
extern char vtbl_ArrU16Buf4_Array[];
extern char _ZTV17UiTouchButtonDown[];
extern char _ZTV17UiTouchButtonDown[];
extern char _ZTV15UiTouchButtonUp[];
extern char _ZTV15UiTouchButtonUp[];
extern char vtbl_BgTileRef021799e0[];
extern char vtbl_BgTileRef021799f0[];
extern char vtbl_ArrayU8_92[];
extern char s_RkMenu2_RkMenu2_0[];
extern char s_RucksackBg1Chars[];   /* BG1 characters of the rucksack screen */
extern char s_TabPalette2[];   /* their end = the BG palette */
extern char s_CardListCells[];   /* palette end = OBJ cells of the page buttons */
extern const u32 s_CookConfirm_Redraw_0;  /* first BG1 character of the title */
extern const char s_Txt_RkMenu2_RkMenu2_EN[];
extern const char s_Txt_RkMenu2_RkMenu2_1_EN[];
extern const char s_Txt_RkMenu2_RkMenu2_FR[];
extern const char s_Txt_RkMenu2_RkMenu2_DE[];
extern const char s_Txt_RkMenu2_RkMenu2_IT[];
extern const char s_Txt_RkMenu2_RkMenu2_ES[];
extern const char s_Txt_RkMenu2_RkMenu2_1_ES[];
extern const char s_Txt_RkMenu2_RkMenu2_2_ES[];
void __cxa_vec_ctor(void *arr, u32 n, u32 size, void *ctor, void *dtor);
void ArrayU16x768_Construct(void *self);
void ScreenBuf_CopyFrom(void *screen, const void *src);
void BgChar_LoadSolid(void (*load)(const void *, u32, u32), u32 a1, int a2, int a3);
void Pal_LoadBg(const void *src, u32 offset, u32 size, int a3);
void CellSprite_SetAnimation(UiDrawable *self, const void *cells, int a2, int a3);
struct FieldPlayerView *FieldScene_GetPlayer(GameScene *scene);
struct FieldEntityView *FieldScene_GetEntity(GameScene *scene, int which);
BOOL _Z12Item_GetNamePK4ItemPc(const Item *item, const u8 *a1);
int RucksackMenu_Update(RucksackMenu *self, GameScene *scene);
BOOL Item_IsCursed(const Item *item);
BOOL Item_FitsRucksack(const Item *item);
int Item_GetKind(const Item *item);
u32 ItemView54_Find(RucksackViewObj *view, const Item *item, u32 start);
extern const char s_Txt_RucksackMenu_ShowFullMsg_FR[];
extern const char s_Txt_RucksackMenu_ShowFullMsg_DE[];
extern const char s_Txt_RucksackMenu_ShowFullMsg_IT[];
extern const char s_Txt_RucksackMenu_ShowFullMsg_ES[];
extern const char s_Txt_RucksackMenu_ShowFullMsg_EN[];

extern char vtbl_TouchRect[];
extern char vtbl_ConsObj[];
extern char vtbl_StateMsg[];
extern char _ZTVN2vt9U16Buf768E[];
extern char _ZTVN2vt9U16Buf768E[];
extern char vtbl_MenuTabState[];
extern char s_Txt_RucksackMenu_ShowCursedMsg_FR[];
extern char s_Txt_RucksackMenu_ShowCursedMsg_DE[];
extern char s_Txt_RucksackMenu_ShowCursedMsg_IT[];
extern char s_Txt_RucksackMenu_ShowCursedMsg_ES[];
extern char s_Txt_RucksackMenu_ShowCursedMsg_EN[];
extern char s_Txt_RucksackMenu_ShowNoRucksackMsg_FR[];
extern char s_Txt_RucksackMenu_ShowNoRucksackMsg_DE[];
extern char s_Txt_RucksackMenu_ShowNoRucksackMsg_IT[];
extern char s_Txt_RucksackMenu_ShowNoRucksackMsg_ES[];
extern char s_Txt_RucksackMenu_ShowNoRucksackMsg_EN[];
extern char s_Txt_RucksackMenu_ShowCannotMoveMsg_FR[];
extern char s_Txt_RucksackMenu_ShowCannotMoveMsg_DE[];
extern char s_Txt_RucksackMenu_ShowCannotMoveMsg_IT[];
extern char s_Txt_RucksackMenu_ShowCannotMoveMsg_ES[];
extern char s_Txt_RucksackMenu_ShowCannotMoveMsg_EN[];
extern char s_Txt_RucksackMenu_ShowEquippedMsg_FR[];
extern char s_Txt_RucksackMenu_ShowEquippedMsg_DE[];
extern char s_Txt_RucksackMenu_ShowEquippedMsg_IT[];
extern char s_Txt_RucksackMenu_ShowEquippedMsg_ES[];
extern char s_Txt_RucksackMenu_ShowEquippedMsg_EN[];
void _ZN12UiIconSpriteD1Ev(void);
void _Z17Rucksack_GetLevelv(void);

/* MenuTabState D2 (base-object destructor, called by the derived states' destructors). */
// 0x02026db8
MenuTabState *MenuTabState_DtorBody(MenuTabState *self) {
    MenuTabState_Destroy(self);
    return self;
}

/* Switches to the state of a tab (once per screen). */
static inline void SelectTab(MenuTabState *self, int state) {
    if (self->nextState == self->id) {
        self->nextState = state;
        Sound_PlaySeq(0x6d, 2);
        if (self->nextState != self->id) {
            Fade_Start(6, 1, 0);
        }
    }
}

/* MenuTabState::Update: the tab buttons and the toggle button. */
// 0x02026e40
int MenuTabState_Update(MenuTabState *self, GameScene *scene) {
    int ret = Fade_IsActive(0);
    if (ret != 0) {
        return ret;
    }
    ret = Fade_IsActive(1);
    if (ret != 0) {
        return ret;
    }
    ret = MenuState_Update(self, scene);
    if (ret == 0 && !Fade_IsActive(0) && !GameFlag_Test(0x76a) && !ScriptRunner_IsRunning(scene->runner) &&
        self->tabsEnabled) {
        self->tabs[0].VCall3();
        self->tabs[1].VCall3();
        self->tabs[2].VCall3();
        self->tabs[3].VCall3();
        self->tabs[4].VCall3();
        if (self->tabs[0].touch.state == 1) {
            SelectTab(self, 1);
            return 1;
        }
        if (self->tabs[1].touch.state == 1) {
            SelectTab(self, 2);
            return 1;
        }
        if (self->tabs[2].touch.state == 1) {
            SelectTab(self, 3);
            return 1;
        }
        if (self->tabs[3].touch.state == 1) {
            SelectTab(self, 5);
            return 1;
        }
        if (self->tabs[4].touch.state == 1) {
            SelectTab(self, 0x32);
            return 1;
        }
        if (self->hasToggle) {
            self->toggle.VCall3();
            if (self->toggle.touch.state == 1) {
                g_MenuTabState_Construct_0 = g_MenuTabState_Construct_0 == 0;
                UiPos_SetShown(&self->toggleIcon.pos, g_MenuTabState_Construct_0);
                SpriteAnim_Play(self->toggle.unk14, g_MenuTabState_Construct_0 ? 2 : 1, 0);
                return 1;
            }
        }
    }
    return ret;
}

/* MenuTabState::Draw */
// 0x02027174
void MenuTabState_Draw(MenuTabState *self) {
    MenuState_Draw(self);
    if (!GameFlag_Test(0x76a)) {
        self->tabs[0].VCall2();
        self->tabs[1].VCall2();
        self->tabs[2].VCall2();
        self->tabs[3].VCall2();
        self->tabs[4].VCall2();
    }
    if (!self->hasToggle) {
        return;
    }
    self->toggle.VCall2();
    if (BottomWindow_IsTextShowing(MenuWindow(self))) {
        return;
    }
    SpriteMgr_Add(g_SpriteMgr, 0, 0, &self->toggleIcon.pos, 0);
}

// 0x0202724c
void MenuTabState_Load(MenuTabState *self) {
    MenuState_Load(self);
}

/* Changes to the state chosen with the tabs. */
// 0x02027258
void MenuTabState_PostVBlank(MenuTabState *self, GameScene *scene) {
    if (Fade_IsActive(0)) {
        return;
    }
    if (self->nextState != self->id) {
        StateArg arg;
        arg.unk0 = 0;
        StateMachine_ChangeState(self->owner, self->nextState, &arg, 0);
    } else {
        MenuState_PostVBlank(self, scene);
    }
}

}  // extern "C"

/*
 * _ZN7RkMenu2C1EP12StateMachine [UX] as a real C++ constructor (StoreMenu61 pattern of
 * src/storage_menu_0201afec.cpp): base RkBase2 (MenuTabState_Construct(self, owner, 2, 2) + vptr),
 * the init list, the members' inline constructors in member order, then the body. The ROM has no
 * placement new and no null test: the slots are a member array of an element type with an inline
 * constructor (the `do {} while (p < end)` loop). Compiles to _ZN7RkMenu2C1EP12StateMachine.
 */
namespace rkv {
extern "C" MenuTabState *MenuTabState_Construct(MenuTabState *self, StateMachine *owner, int id, int bg);
extern "C" ButtonSpriteView *UiButtonSprite_ConstructAt(ButtonSpriteView *self, int a1, int a2, int a3, int x, int y);
extern "C" IconSpriteView *UiIconSprite_Construct(IconSpriteView *self);
extern "C" void _ZN12UiIconSpriteD1Ev(void *self);
extern "C" void RucksackMenu_RefreshSlots(void *self);
extern "C" char _ZTV15UiTouchButtonUp[];
extern "C" char _ZTV17UiTouchButtonDown[];
extern "C" char _ZTVN2vt9U16Buf768E[];
}

struct RkBase2 {
    void *vtable;
    u8 rest[0x2580];

    RkBase2(StateMachine *owner) {
        rkv::MenuTabState_Construct((MenuTabState *)this, owner, 2, 2);
        vtable = vtbl_RucksackMenu;
    }
};

/* Page button: ConstructAt(id, 0, 0, 0xF8, y), touch (-8, ty, 16, 16), page vtables, y. */
#define RK_PAGE_BUTTON(NAME, ID, PY, TY, VT0, VT30, VA, VB, VC)             \
    struct NAME {                                                          \
        u8 raw[0x44];                                                      \
        NAME() {                                                           \
            UiButtonY *p = (UiButtonY *)this;                              \
            rkv::UiButtonSprite_ConstructAt(p, ID, 0, 0, 0xf8, PY);        \
            p->touch.vtable = (_ZTV11UiTouchBase + 0x8);                   \
            p->touch.x = -8;                                               \
            p->touch.y = TY;                                               \
            p->touch.w = 0x10;                                             \
            p->touch.h = 0x10;                                             \
            p->touch.state = 0;                                            \
            *(void **)VA = (_ZTV12UiButtonBase + 0x8);                     \
            p->touch.vtable = (_ZTV12UiButtonBase + 0x24);                 \
            *(void **)VB = vtbl_MenuButton;                                  \
            p->touch.vtable = vtbl_MenuButton_Touch;                               \
            p->baseY = PY;                                                 \
            *(void **)VC = (VT0);                                          \
            p->touch.vtable = (VT30);                                      \
        }                                                                  \
    };
RK_PAGE_BUTTON(RkPageUp2, 0x18, 0x50, -0x10, (rkv::_ZTV15UiTouchButtonUp + 0x8), (rkv::_ZTV15UiTouchButtonUp + 0x24), this, this, this)
RK_PAGE_BUTTON(RkPageDown2, 0x19, 0xb0, 0, (rkv::_ZTV17UiTouchButtonDown + 0x8), (rkv::_ZTV17UiTouchButtonDown + 0x24), this, this, p)

struct RkTiles2 {
    void *vtable;
    int tile;
    int palette;
    RkTiles2(void *vt, int t, int p) : vtable(vt), tile(t), palette(p) {}
};

struct RkIcons2 {
    u32 raw[21][7];
    RkIcons2() {
        __cxa_vec_ctor(raw, 21, 0x1c, (void *)rkv::UiIconSprite_Construct, (void *)rkv::_ZN12UiIconSpriteD1Ev);
    }
};

struct RkSlot2 {
    Item item;
    u8 changed;
    u8 redraw;
    u8 shown;
    u8 pad7;
    RkSlot2(Item i = s_EmptyItem) : item(i), changed(0), redraw(0), shown(0) {}
};

struct RkRawU16Buf768 {
    void *vtable;
    int width;
    int height;
    struct { void *vtable; u16 m[768]; } arr;
};

struct RkScreen2 {
    RkRawU16Buf768 buf;
    RkScreen2() {
        RkRawU16Buf768 *p_ = &buf;
        SizeBase_Construct(p_, 0x20, 0x18);
        *(void **)this = vtbl_LocalU16Buffer;
        ArrayU16x768_Construct(&p_->arr);
        *(void **)this = (rkv::_ZTVN2vt9U16Buf768E + 0x8);
        *(void **)&p_->arr = (rkv::_ZTVN2vt9U16Buf768E + 0x2c);
    }
};

struct RkNameBuf2 {
    void *vtable;
    u8 rest[0x5C];
    RkNameBuf2() : vtable(vtbl_ArrayU8_92) {}
};

class RkMenu2 : public RkBase2 {
public:
    int level;                  /* 0x2584 */
    int touchPhase;             /* 0x2588 */
    int page;                   /* 0x258C */
    int selected;               /* 0x2590 */
    u8 holdTimer;               /* 0x2594 */
    u8 redraw;                  /* 0x2595 */
    u8 pad2596[2];
    RkPageUp2 pageUp;           /* 0x2598 */
    RkPageDown2 pageDown;       /* 0x25DC */
    RkTiles2 frameTiles;        /* 0x2620 */
    RkTiles2 digitTiles;        /* 0x262C */
    RkIcons2 icons;             /* 0x2638 */
    RkSlot2 slots[21];          /* 0x2884 */
    u8 chars[0x3000];           /* 0x292C */
    RkScreen2 bg1Screen;        /* 0x592C */
    RkNameBuf2 name;            /* 0x5F3C */

    RkMenu2(StateMachine *owner);
};

#define RK2_ASSERT(field, off) \
    typedef char __check_RkMenu2_##field[((unsigned long)&((RkMenu2 *)0)->field == (off)) ? 1 : -1]
RK2_ASSERT(level, 0x2584);
RK2_ASSERT(pageUp, 0x2598);
RK2_ASSERT(icons, 0x2638);
RK2_ASSERT(slots, 0x2884);
RK2_ASSERT(bg1Screen, 0x592C);
RK2_ASSERT(name, 0x5F3C);

#define RK_RM ((RucksackMenu *)this)
#define RK_REG_DB_BG1CNT (*(vu16 *)0x0400100a)

// 0x020272c4
RkMenu2::RkMenu2(StateMachine *owner)
    : RkBase2(owner), level(Rucksack_GetLevel()), touchPhase(0), page(0), selected(-1), holdTimer(0), redraw(1),
      frameTiles(vtbl_BgTileRef021799f0, 1, 1), digitTiles(vtbl_BgTileRef021799e0, 0x13, 0) {
    RK_REG_DB_BG1CNT = (u16)((RK_REG_DB_BG1CNT & 0x43) | (2 << 2) | (2 << 8));
    RK_REG_DB_BG1CNT = (u16)((RK_REG_DB_BG1CNT & ~3) | 2);
    ScreenBuf_CopyFrom(&bg1Screen, s_RkMenu2_RkMenu2_0);
    BgChar_LoadSolid(GXS_LoadBG1Char, 0, 1, 0);
    GXS_LoadBG1Char(s_RucksackBg1Chars, 0x20, s_TabPalette2 - s_RucksackBg1Chars);
    Pal_LoadBg(s_RucksackBg1Chars + 0x300, 0x20, s_CardListCells - (s_RucksackBg1Chars + 0x300), 0);
    CellSprite_SetAnimation((UiDrawable *)&pageUp, s_TabPalette2 + 0x20, 0, 0);
    CellSprite_SetAnimation((UiDrawable *)&pageDown, s_TabPalette2 + 0x20, 1, 0);
    UiPos_SetShown(&RK_RM->pageUp.pos, level != 0 ? 1 : 0);
    UiPos_SetShown(&RK_RM->pageDown.pos, level != 0 ? 1 : 0);
    ByteBuf glyphs(0x600);
    u32 chr = s_CookConfirm_Redraw_0;
    TextPrinter printer;
    TextPrinter_Construct(&printer, &bg1Screen, chr, glyphs.data, g_TextStyle);
    if (g_GameData->language == 1) {
        TextPrinter_Printf(&printer, 5, 9, s_Txt_RkMenu2_RkMenu2_EN);
        TextPrinter_Printf(&printer, 0xc, 9, s_Txt_RkMenu2_RkMenu2_1_EN);
    } else if (g_GameData->language == 2) {
        TextPrinter_Printf(&printer, 5, 9, s_Txt_RkMenu2_RkMenu2_EN);
        TextPrinter_Printf(&printer, 0xc, 9, s_Txt_RkMenu2_RkMenu2_FR);
    } else if (g_GameData->language == 3) {
        TextPrinter_Printf(&printer, 5, 9, s_Txt_RkMenu2_RkMenu2_DE);
        TextPrinter_Printf(&printer, 0xc, 9, s_Txt_RkMenu2_RkMenu2_1_EN);
    } else if (g_GameData->language == 4) {
        TextPrinter_Printf(&printer, 5, 9, s_Txt_RkMenu2_RkMenu2_EN);
        TextPrinter_Printf(&printer, 0xc, 9, s_Txt_RkMenu2_RkMenu2_IT);
    } else if (g_GameData->language == 5) {
        TextPrinter_Printf(&printer, 5, 9, s_Txt_RkMenu2_RkMenu2_EN);
        TextPrinter_Printf(&printer, 0xc, 9, s_Txt_RkMenu2_RkMenu2_ES);
    } else {
        TextPrinter_Printf(&printer, 5, 9, s_Txt_RkMenu2_RkMenu2_1_ES);
        TextPrinter_Printf(&printer, 0xc, 9, s_Txt_RkMenu2_RkMenu2_2_ES);
    }
    u32 size = glyphs.Arr()->Size();
    DC_FlushRange(&glyphs.Arr()->At(0), size);
    size = glyphs.Arr()->Size();
    GXS_LoadBG1Char(&glyphs.Arr()->At(0), chr << 5, size);
    glyphs.Destroy();
    rkv::RucksackMenu_RefreshSlots(this);
    for (int i = 0; i < 21; i++) {
        slots[i].changed = slots[i].redraw = 1;
    }
    StateMachine_Post(RK_RM->owner, 8, (u32)s_EmptyString, 0, 0, 0);
    Fade_Start(1, 1, 0);
}

extern "C" {

/* D1 of the BgTileRef with vtable vtbl_BgTileRef021799e0 (empty). */
// 0x02027928
void *BgTileRef021799e0_Dtor(void *self) {
    return self;
}

/* D1 of the BgTileRef with vtable vtbl_BgTileRef021799f0 (empty). */
// 0x0202792c
void *BgTileRef021799f0_Dtor(void *self) {
    return self;
}

/* Inline destructor body of RucksackMenu. */
static inline void RucksackMenu_Destroy(RucksackMenu *self) {
    IArrayU16_DtorBody(self->bg1Screen.arr);
    SizeBase_Dtor(self->bg1Screen.base);
    __cxa_vec_cleanup(self->icons, RUCKSACK_SLOTS, sizeof(IconSpriteView), _ZN12UiIconSpriteD1Ev);
    MenuTabState_DtorBody(self);
}

/* RucksackMenu D1 */
// 0x02027930
RucksackMenu *RucksackMenu_Dtor(RucksackMenu *self) {
    RucksackMenu_Destroy(self);
    return self;
}

/* RucksackMenu D0 */
// 0x0202797c
RucksackMenu *RucksackMenu_DeletingDtor(RucksackMenu *self) {
    RucksackMenu_Destroy(self);
    _ZdlPv(self);
    return self;
}

/* Puts the picked-up item back (drops the selection). */
// 0x020279d0
void RucksackMenu_DropSelection(RucksackMenu *self) {
    if (self->selected == -1) {
        return;
    }
    int slot = RucksackMenu_IndexToSlot(self, self->selected);
    self->selected = -1;
    self->holdTimer = 0;
    if (slot == -1) {
        return;
    }
    StateMachine_Post(self->owner, 8, (u32)s_EmptyString, 0, 0, 0);
    RucksackMenu_DrawSlotFrame(self, slot);
    IconSpriteView *icon = &self->icons[slot];
    icon->pos.unkC = 1;
    icon->pos.x = (RucksackMenu_GetSlotX(slot) + 8) << 8;
    icon->pos.y = (RucksackMenu_GetSlotY(slot) + 8) << 8;
}

/* Refreshes the view of slot `slot` (if on the current page) after storing `item`. */
static inline void SetSlotView(RucksackMenu *self, int slot, Item &item) {
    self->slots[slot].changed = !Item_Equals(&item, &self->slots[slot].item);
    self->slots[slot].redraw = item.unk3 != self->slots[slot].item.unk3;
    self->slots[slot].item = item;
}

/* Item kind (Item_GetKind) taken by the equipment slots 0..2. */
static inline int SlotKind(int slot) {
    int kind;
    if (slot == 0) {
        kind = 0;
    } else if (slot == 1) {
        kind = 1;
    } else if (slot == 2) {
        kind = 2;
    } else {
        kind = -1;
    }
    return kind;
}

static inline BOOL IndexValid(RucksackViewObj *view, u32 i) {
    return i < view->View()->Size();
}

/*
 * Moves one item from index `from` to index `to` (-1: the first free rucksack slot). The
 * equipment slots 0..2 only take matching items; returns FALSE (with a message) if not possible.
 */
// 0x02027ad8
BOOL RucksackMenu_MoveItem(RucksackMenu *self, int from, int to) {
    Item src = s_EmptyItem;
    Item dst = s_EmptyItem;
    RucksackMenu_GetItem(self, from, &src);
    RucksackMenu_GetItem(self, to, &dst);
    if (!Item_IsNone(&dst)) {
        RucksackMenu_ShowCannotMoveMsg(self);
        return FALSE;
    }
    if ((u32)from <= 2) {
        if (Item_IsCursed(&src)) {
            RucksackMenu_ShowCursedMsg(self);
            return FALSE;
        }
        if (!Item_FitsRucksack(&src)) {
            RucksackMenu_ShowNoRucksackMsg(self);
            return FALSE;
        }
        if ((u32)to <= 2) {
            RucksackMenu_ShowEquippedMsg(self);
            return FALSE;
        }
    } else if ((u32)to <= 2) {
        if (Item_GetKind(&src) != SlotKind(to)) {
            return FALSE;
        }
    }
    if (to == -1) {
        RucksackViewObj view;
        RucksackView_Construct(&view);
        u32 free = ItemView54_Find(&view, &s_EmptyItem, 0);
        if (!IndexValid(&view, free)) {
            RucksackMenu_ShowFullMsg(self);
            _ZN18ScopedRucksackViewD1Ev(&view);
            return FALSE;
        }
        to = free + 3;
        _ZN18ScopedRucksackViewD1Ev(&view);
    }
    if (!Item_IsNone(&src)) {
        dst.id = src.id;
        dst.variant = src.variant;
        src.unk3 = src.unk3 - 1;
        dst.unk3 = 1;
    }
    RucksackViewObj view;
    RucksackView_Construct(&view);
    RucksackMenu_SetItem(self, from, &src);
    RucksackMenu_SetItem(self, to, &dst);
    int a = RucksackMenu_IndexToSlot(self, from);
    int b = RucksackMenu_IndexToSlot(self, to);
    if (a != -1) {
        SetSlotView(self, a, src);
    }
    if (b != -1) {
        SetSlotView(self, b, dst);
    }
    _ZN18ScopedRucksackViewD1Ev(&view);
    return TRUE;
}

/* Puts the stack `dst` onto `src` (at most 99, the rest stays in `dst`). */
static inline void MergeStacks(Item &src, Item &dst) {
    u32 sum = src.unk3 + dst.unk3;
    if (sum > 99) {
        dst.unk3 = sum - 99;
        src.unk3 = 99;
    } else {
        src.unk3 = sum;
        dst = s_EmptyItem;
    }
}

/*
 * Exchanges the items at the indices `from` and `to` (merging equal stacks, see above); the
 * equipment slots 0..2 only take matching items. Returns FALSE (with a message) if not possible.
 */
// 0x02027df4
BOOL RucksackMenu_SwapItems(RucksackMenu *self, int from, int to) {
    Item src = s_EmptyItem;
    Item dst = s_EmptyItem;
    RucksackMenu_GetItem(self, from, &src);
    RucksackMenu_GetItem(self, to, &dst);
    if (((u32)from <= 2 && Item_IsCursed(&src)) || ((u32)to <= 2 && Item_IsCursed(&dst))) {
        RucksackMenu_ShowCursedMsg(self);
        return FALSE;
    }
    if ((u32)from <= 2 && (u32)to <= 2) {
        RucksackMenu_ShowEquippedMsg(self);
        return FALSE;
    }
    if (!Item_FitsRucksack(&src) || !Item_FitsRucksack(&dst)) {
        RucksackMenu_ShowNoRucksackMsg(self);
        return FALSE;
    }
    if ((!Item_IsNone(&src) && (u32)to <= 2 && Item_GetKind(&src) != SlotKind(to)) ||
        (!Item_IsNone(&dst) && (u32)from <= 2 && Item_GetKind(&dst) != SlotKind(from))) {
        return FALSE;
    }
    if (Item_Equals(&dst, &src)) {
        MergeStacks(src, dst);
    }
    if (dst.id == src.id && dst.id == 0xf) {
        MergeStacks(src, dst);
        if (dst.variant > src.variant) {
            src.variant = dst.variant;
        } else {
            dst.variant = src.variant;
        }
    }
    RucksackMenu_SetItem(self, from, &dst);
    RucksackMenu_SetItem(self, to, &src);
    int a = RucksackMenu_IndexToSlot(self, from);
    int b = RucksackMenu_IndexToSlot(self, to);
    if (a != -1) {
        SetSlotView(self, a, dst);
    }
    if (b != -1) {
        SetSlotView(self, b, src);
    }
    return TRUE;
}

/* Snaps the icon of a slot back to the slot position. */
static inline void ResetIcon(RucksackMenu *self, int slot) {
    IconSpriteView *icon = &self->icons[slot];
    icon->pos.unkC = 1;
    icon->pos.x = (RucksackMenu_GetSlotX(slot) + 8) << 8;
    icon->pos.y = (RucksackMenu_GetSlotY(slot) + 8) << 8;
}

/* Moves the icon of a slot to the touch position (dragging). */
static inline void DragIcon(RucksackMenu *self, int slot) {
    IconSpriteView *icon = &self->icons[slot];
    icon->pos.unkC = 0;
    icon->pos.x = g_TouchX << 8;
    icon->pos.y = g_TouchY << 8;
}

/* RucksackMenu::Update: page buttons, picking up / dropping / dragging items. */
// 0x0202818c
int RucksackMenu_Update(RucksackMenu *self, GameScene *scene) {
    if (scene->unkC8C == 1) {
        return 0;
    }
    int handled = MenuTabState_Update(self, scene);
    handled = (handled | Fade_IsActive(0)) ? 1 : 0;
    self->pageUp.VCall3();
    self->pageDown.VCall3();
    if (FieldScene_GetPlayer(scene)->unk645 == 4 || FieldScene_GetPlayer(scene)->unk645 == 6 ||
        FieldScene_GetPlayer(scene)->unk645 == 5 || FieldScene_GetPlayer(scene)->unk645 == 7 ||
        FieldScene_GetEntity(scene, 0)->unk3C == 0x43 || FieldScene_GetEntity(scene, 0)->unk3C == 0x20 ||
        FieldScene_GetEntity(scene, 0)->unk3C == 0x1d || FieldScene_GetEntity(scene, 0)->unk3C == 0x2b ||
        FieldScene_GetPlayer(scene)->unk645 == 8) {
        return handled;
    }
    if (!handled) {
        int page = self->page;
        if (self->pageUp.touch.state == 2) {
            self->page = page <= 0 ? self->level : page - 1;
        }
        if (self->pageDown.touch.state == 2) {
            self->page = self->page >= self->level ? 0 : self->page + 1;
        }
        if (self->page != page) {
            RucksackMenu_RefreshSlots(self);
            self->redraw = 1;
            self->touchPhase = 3;
        }
        int up = self->pageUp.touch.state & 2 ? 1 : 0;
        int down = self->pageDown.touch.state & 2 ? 1 : 0;
        handled = (up | down) ? 1 : 0;
    }
    if (!handled) {
        if (g_TouchFlags & 0x10) {
            switch (self->touchPhase) {
            case 1:
                self->touchPhase = 2;
                break;
            case 2:
                break;
            case 3:
                self->touchPhase = 0;
            default:
                self->touchPhase = 1;
                break;
            }
        } else {
            switch (self->touchPhase) {
            case 0:
                break;
            case 3:
                self->touchPhase = 0;
                break;
            default:
                self->touchPhase = 3;
                break;
            }
        }
        if (self->touchPhase == 1) {
            int slot = RucksackMenu_SlotAt(g_TouchX, g_TouchY);
            if (slot != -1) {
                if (self->selected != -1) {
                    int index = RucksackMenu_SlotToIndex(self, slot);
                    if (self->selected == index) {
                        if (self->holdTimer < 2) {
                            handled = RucksackMenu_MoveItem(self, self->selected, -1);
                            RucksackMenu_DropSelection(self);
                        } else {
                            RucksackMenu_DropSelection(self);
                        }
                    } else if (self->holdTimer >= 2) {
                        handled = RucksackMenu_SwapItems(self, self->selected, RucksackMenu_SlotToIndex(self, slot));
                        RucksackMenu_DropSelection(self);
                    } else {
                        handled = RucksackMenu_MoveItem(self, self->selected, RucksackMenu_SlotToIndex(self, slot));
                        RucksackMenu_DropSelection(self);
                    }
                } else {
                    ItemSlotView *view = &self->slots[slot];
                    self->selected = RucksackMenu_SlotToIndex(self, slot);
                    self->holdTimer = view->item.unk3 > 1 ? 0 : 2;
                    RucksackMenu_DrawSlotFrame(self, slot);
                    if (!g_MenuTabState_Construct_0 && _Z12Item_GetNamePK4ItemPc(&view->item, &self->Arr5F3C()->At(0))) {
                        StateMachine_Post(self->owner, 8, (u32)&self->Arr5F3C()->At(0), 0, 0, 0);
                    }
                }
            } else {
                RucksackMenu_DropSelection(self);
            }
        } else if (self->touchPhase == 3) {
            if (self->selected != -1) {
                int slot = RucksackMenu_IndexToSlot(self, self->selected);
                if (slot != -1) {
                    IconSpriteView *icon = &self->icons[slot];
                    int target = RucksackMenu_SlotAt(icon->pos.x >> 8, icon->pos.y >> 8);
                    icon->pos.unkC = 1;
                    icon->pos.x = (RucksackMenu_GetSlotX(slot) + 8) << 8;
                    icon->pos.y = (RucksackMenu_GetSlotY(slot) + 8) << 8;
                    if (slot != target && target != -1) {
                        handled = RucksackMenu_SwapItems(self, self->selected, RucksackMenu_SlotToIndex(self, target));
                        RucksackMenu_DropSelection(self);
                    }
                }
            }
        } else if (self->touchPhase == 2) {
            if (self->selected != -1) {
                int slot = RucksackMenu_IndexToSlot(self, self->selected);
                int target = RucksackMenu_SlotAt(g_TouchX, g_TouchY);
                if (slot == target) {
                    if (self->holdTimer < 2) {
                        /* (the original reloads the counter here) */
                        if ((self->holdTimer = *(volatile u8 *)&self->holdTimer + 1) >= 2) {
                            RucksackMenu_DrawSlotFrame(self, target);
                        }
                    } else {
                        DragIcon(self, slot);
                    }
                    handled = 1;
                } else if (self->holdTimer >= 2) {
                    DragIcon(self, slot);
                    handled = 1;
                } else {
                    RucksackMenu_DropSelection(self);
                }
            }
        }
    } else if (self->holdTimer >= 2) {
        int slot = RucksackMenu_IndexToSlot(self, self->selected);
        if (slot != -1) {
            ResetIcon(self, slot);
        }
    }
    return handled;
}

/* RucksackMenu::Draw */
// 0x02028854
void RucksackMenu_Draw(RucksackMenu *self) {
    MenuTabState_Draw(self);
    self->pageUp.VCall2();
    self->pageDown.VCall2();
    if (!IsTrue(BottomWindow_GetMode(MenuWindow(self)))) {
        StateMachine_Post(self->owner, 8, (u32)s_EmptyString, 0, 0, 0);
    }
    if (self->redraw) {
        RucksackMenu_DrawPage(self);
        self->redraw = 0;
    }
    BOOL loaded = FALSE;
    for (int i = 0; i < RUCKSACK_SLOTS; i++) {
        RucksackMenu_DrawSlotCount(self, i);
        loaded = (loaded | RucksackMenu_LoadIcon(self, i)) ? TRUE : FALSE;
        IconSpriteView *icon = &self->icons[i];
        SpriteMgr_Add(g_SpriteMgr, 0, 0, &icon->pos, 1);
    }
    if (loaded) {
        Pal_ApplyObjExtBlend(0);
        Pal_MarkObjExtDirty(0);
    }
}

/* MenuTabState hook: flushes the item grid (BG1 characters and screen) and the icons. */
// 0x020289c0
void RucksackMenu_Load(RucksackMenu *self) {
    MenuTabState_Load(self);
    DC_FlushRange(self->chars, 0x3000);
    GXS_LoadBG1Char(self->chars, g_MenuTextFirstChr << 5, 0x3000);
    ScreenBuf_Load(&self->bg1Screen, GXS_LoadBG1Scr, 0);
    for (int i = 0; i < RUCKSACK_SLOTS; i++) {
        RucksackMenu_UpdateIcon(self, i);
    }
}

// 0x02028a34
void RucksackMenu_PostVBlank(RucksackMenu *self, GameScene *scene) {
    MenuTabState_PostVBlank(self, scene);
}

/* Redraws the page number ("page/pages") and every slot frame and count. */
// 0x02028a40
void RucksackMenu_DrawPage(RucksackMenu *self) {
    if (self->level != 0) {
        TextPrinter printer;
        TextPrinter_Construct(&printer, &self->bg1Screen, g_MenuTextFirstChr, self->chars, g_TextStyle);
        TextPrinter_Printf(&printer, 0x1b, 9, s_Txt_RucksackMenu_DrawPage_0, self->page + 1, self->level + 1);
    }
    for (int i = 0; i < RUCKSACK_SLOTS; i++) {
        RucksackMenu_DrawSlotFrame(self, i);
        RucksackMenu_DrawSlotCount(self, i);
    }
}

/* Refreshes the slot views from the equipped items and the current rucksack page. */
// 0x02028aec
void RucksackMenu_RefreshSlots(RucksackMenu *self) {
    for (int i = 0; i < RUCKSACK_SLOTS; i++) {
        Item item;
        RucksackMenu_GetItem(self, RucksackMenu_SlotToIndex(self, i), &item);
        self->slots[i].changed = !Item_Equals(&item, &self->slots[i].item);
        self->slots[i].redraw = item.unk3 != self->slots[i].item.unk3;
        self->slots[i].item = item;
    }
}

// 0x02028bb0
void RucksackMenu_DrawSlotFrame(RucksackMenu *self, int slot) {
    if (slot == -1) {
        return;
    }
    int bank = 0;
    if (slot == RucksackMenu_IndexToSlot(self, self->selected)) {
        bank = self->holdTimer >= 2 ? 2 : 1;
    } else {
        switch (slot) {
        case 0:
            bank = 3;
            break;
        case 1:
            bank = 4;
            break;
        case 2:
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
    int y = RucksackMenu_GetSlotY(slot);
    ScreenBuf_Blit(&self->bg1Screen, &frame, RucksackMenu_GetSlotX(slot) >> 3, y >> 3);
    IArrayU16_DtorBody(frame.arr);
    SizeBase_Dtor(&frame);
}

// 0x02028d04
void RucksackMenu_DrawSlotCount(RucksackMenu *self, int slot) {
    ItemSlotView *view = &self->slots[slot];
    if (!view->redraw) {
        return;
    }
    int count = view->item.unk3;
    int x = RucksackMenu_GetSlotX(slot) >> 3;
    int ones;
    int y = (RucksackMenu_GetSlotY(slot) + 0x10) >> 3;
    int tens = count / 10;
    ones = count % 10;
    if (count > 1) {
        u16 tile;
        if (tens <= 0) {
            tile = 1;
        } else {
            tile = self->digitTiles.Entry(tens);
        }
        ((ScreenBuf *)&self->screen)->At(x + y * self->screen.width) = tile;
        ((ScreenBuf *)&self->screen)->At(x + 1 + y * self->screen.width) = self->digitTiles.Entry(ones);
    } else {
        ((ScreenBuf *)&self->screen)->At(x + y * self->screen.width) = 1;
        ((ScreenBuf *)&self->screen)->At(x + 1 + y * self->screen.width) = 1;
    }
    view->redraw = 0;
}

/* Draws the item icon of a slot into its OBJ tile/palette bank. */
// 0x02028e80
BOOL RucksackMenu_LoadIcon(RucksackMenu *self, int slot) {
    ItemSlotView *view = &self->slots[slot];
    if (view->changed && !Item_IsNone(&view->item)) {
        u16 tile = RucksackMenu_GetIconTile(slot, !view->shown);
        u16 palette = RucksackMenu_GetIconPalette(slot, !view->shown);
        ItemIcon_Load(view->item.id, view->item.variant, tile, palette, 0);
        return TRUE;
    }
    return FALSE;
}

/* Updates the icon sprite of a slot after RucksackMenu_LoadIcon (hidden when the slot is empty). */
// 0x02028f1c
void RucksackMenu_UpdateIcon(RucksackMenu *self, int slot) {
    ItemSlotView *view = &self->slots[slot];
    if (!view->changed) {
        return;
    }
    IconSpriteView *icon = &self->icons[slot];
    if (Item_IsNone(&view->item)) {
        UiPos_SetVisible(&icon->pos, 0);
    } else {
        u16 tile = RucksackMenu_GetIconTile(slot, !view->shown);
        u16 palette = RucksackMenu_GetIconPalette(slot, !view->shown);
        ItemIcon_SetOam(view->item.id, tile, palette, &icon->pos);
        icon->pos.x = (RucksackMenu_GetSlotX(slot) + 8) << 8;
        icon->pos.y = (RucksackMenu_GetSlotY(slot) + 8) << 8;
        icon->pos.unkC = 1;
        UiPos_SetVisible(&icon->pos, 1);
        view->shown = !view->shown;
    }
    view->changed = 0;
}

// 0x0202900c
void RucksackMenu_ShowFullMsg(RucksackMenu *self) {
    if (g_GameData->language == 2) {
        StateMachine_PostText(self->owner, s_Txt_RucksackMenu_ShowFullMsg_FR, 0, 0, 0);
    } else if (g_GameData->language == 3) {
        StateMachine_PostText(self->owner, s_Txt_RucksackMenu_ShowFullMsg_DE, 0, 0, 0);
    } else if (g_GameData->language == 4) {
        StateMachine_PostText(self->owner, s_Txt_RucksackMenu_ShowFullMsg_IT, 0, 0, 0);
    } else if (g_GameData->language == 5) {
        StateMachine_PostText(self->owner, s_Txt_RucksackMenu_ShowFullMsg_ES, 0, 0, 0);
    } else if (g_GameData->language == 1) {
        StateMachine_PostText(self->owner, s_Txt_RucksackMenu_ShowFullMsg_EN, 0, 0, 0);
    }
}

// 0x0202924c
void RucksackMenu_ShowCursedMsg(RucksackMenu *self) {
    if (g_GameData->language == 2) {
        StateMachine_PostText(self->owner, s_Txt_RucksackMenu_ShowCursedMsg_FR, 0, 0, 0);
    } else if (g_GameData->language == 3) {
        StateMachine_PostText(self->owner, s_Txt_RucksackMenu_ShowCursedMsg_DE, 0, 0, 0);
    } else if (g_GameData->language == 4) {
        StateMachine_PostText(self->owner, s_Txt_RucksackMenu_ShowCursedMsg_IT, 0, 0, 0);
    } else if (g_GameData->language == 5) {
        StateMachine_PostText(self->owner, s_Txt_RucksackMenu_ShowCursedMsg_ES, 0, 0, 0);
    } else if (g_GameData->language == 1) {
        StateMachine_PostText(self->owner, s_Txt_RucksackMenu_ShowCursedMsg_EN, 0, 0, 0);
    }
}

// 0x0202948c
void RucksackMenu_ShowNoRucksackMsg(RucksackMenu *self) {
    if (g_GameData->language == 2) {
        StateMachine_PostText(self->owner, s_Txt_RucksackMenu_ShowNoRucksackMsg_FR, 0, 0, 0);
    } else if (g_GameData->language == 3) {
        StateMachine_PostText(self->owner, s_Txt_RucksackMenu_ShowNoRucksackMsg_DE, 0, 0, 0);
    } else if (g_GameData->language == 4) {
        StateMachine_PostText(self->owner, s_Txt_RucksackMenu_ShowNoRucksackMsg_IT, 0, 0, 0);
    } else if (g_GameData->language == 5) {
        StateMachine_PostText(self->owner, s_Txt_RucksackMenu_ShowNoRucksackMsg_ES, 0, 0, 0);
    } else if (g_GameData->language == 1) {
        StateMachine_PostText(self->owner, s_Txt_RucksackMenu_ShowNoRucksackMsg_EN, 0, 0, 0);
    }
}

// 0x020296cc
void RucksackMenu_ShowCannotMoveMsg(RucksackMenu *self) {
    if (g_GameData->language == 2) {
        StateMachine_PostText(self->owner, s_Txt_RucksackMenu_ShowCannotMoveMsg_FR, 0, 0, 0);
    } else if (g_GameData->language == 3) {
        StateMachine_PostText(self->owner, s_Txt_RucksackMenu_ShowCannotMoveMsg_DE, 0, 0, 0);
    } else if (g_GameData->language == 4) {
        StateMachine_PostText(self->owner, s_Txt_RucksackMenu_ShowCannotMoveMsg_IT, 0, 0, 0);
    } else if (g_GameData->language == 5) {
        StateMachine_PostText(self->owner, s_Txt_RucksackMenu_ShowCannotMoveMsg_ES, 0, 0, 0);
    } else if (g_GameData->language == 1) {
        StateMachine_PostText(self->owner, s_Txt_RucksackMenu_ShowCannotMoveMsg_EN, 0, 0, 0);
    }
}

// 0x0202990c
void RucksackMenu_ShowEquippedMsg(RucksackMenu *self) {
    if (g_GameData->language == 2) {
        StateMachine_PostText(self->owner, s_Txt_RucksackMenu_ShowEquippedMsg_FR, 0, 0, 0);
    } else if (g_GameData->language == 3) {
        StateMachine_PostText(self->owner, s_Txt_RucksackMenu_ShowEquippedMsg_DE, 0, 0, 0);
    } else if (g_GameData->language == 4) {
        StateMachine_PostText(self->owner, s_Txt_RucksackMenu_ShowEquippedMsg_IT, 0, 0, 0);
    } else if (g_GameData->language == 5) {
        StateMachine_PostText(self->owner, s_Txt_RucksackMenu_ShowEquippedMsg_ES, 0, 0, 0);
    } else if (g_GameData->language == 1) {
        StateMachine_PostText(self->owner, s_Txt_RucksackMenu_ShowEquippedMsg_EN, 0, 0, 0);
    }
}

/* Item at `index` (0..2: equipped tool / items, 3..: rucksack slot index - 3). */
// 0x02029b4c
BOOL RucksackMenu_GetItem(RucksackMenu *self, int index, Item *out) {
    switch (index) {
    case 0:
        *out = *Player_GetTool();
        return TRUE;
    case 1:
        *out = *Player_GetHeldItem();
        return TRUE;
    case 2:
        *out = *Player_GetAccessory();
        return TRUE;
    default: {
        RucksackViewObj view;
        RucksackView_Construct(&view);
        *out = view.items->At(index - 3);
        _ZN18ScopedRucksackViewD1Ev(&view);
        return TRUE;
    }
    case -1:
        return FALSE;
    }
}

/* Stores the item at `index` (see RucksackMenu_GetItem). */
// 0x02029c48
BOOL RucksackMenu_SetItem(RucksackMenu *self, int index, const Item *item) {
    switch (index) {
    case 0:
        return Player_SetTool(item);
    case 1:
        return Player_SetHeldItem(item);
    case 2:
        return Player_SetAccessory(item);
    default: {
        RucksackViewObj view;
        RucksackView_Construct(&view);
        view.items->At(index - 3) = *item;
        _ZN18ScopedRucksackViewD1Ev(&view);
        return TRUE;
    }
    case -1:
        return FALSE;
    }
}

/* x of a slot in pixels. */
// 0x02029cfc
int RucksackMenu_GetSlotX(int slot) {
    if (slot < 3) {
        return 0x38;
    }
    return (slot - 3) / 3 * 0x18 + 0x60;
}

/* y of a slot in pixels. */
// 0x02029d2c
int RucksackMenu_GetSlotY(int slot) {
    return slot % 3 * 0x20 + 0x60;
}

/* OBJ tile of the icon of a slot (two banks). */
// 0x02029d54
u16 RucksackMenu_GetIconTile(int slot, BOOL first) {
    return slot * 2 + 0x1B + (first ? 0 : 0x2A);
}

/* OBJ palette of the icon of a slot (two banks). */
// 0x02029d78
u16 RucksackMenu_GetIconPalette(int slot, BOOL first) {
    return slot + (first ? 0 : 0x15);
}

/* Slot under the touch position (x, y), -1 if none (24x24 cells at s_RucksackMenu_SlotAt_0). */
// 0x02029d94
int RucksackMenu_SlotAt(u16 x, u16 y) {
    for (u32 i = 0; i < RUCKSACK_SLOTS; i++) {
        if (TouchRect(s_RucksackMenu_SlotAt_0[i].x, s_RucksackMenu_SlotAt_0[i].y, 0x18, 0x18).Contains(x, y)) {
            return i;
        }
    }
    return -1;
}

/* OnMessage: 0xB = items changed. */
// 0x02029e78
int RucksackMenu_OnMessage(RucksackMenu *self, StateMsg *msg) {
    if (msg->type == 0xb) {
        RucksackMenu_DropSelection(self);
        RucksackMenu_RefreshSlots(self);
        self->redraw = 1;
        return 0;
    }
    return MenuState_OnMessage(self, msg);
}

/* Slot on the current page of item index `index`, -1 if it is on another page. */
// 0x02029eb4
int RucksackMenu_IndexToSlot(RucksackMenu *self, int index) {
    if (index < 3) {
        return index;
    }
    int i;
    int lo;
    int hi;
    hi = (self->page + 1) * RUCKSACK_PAGE - 1;
    lo = self->page * RUCKSACK_PAGE;
    i = index - 3;
    if (!InRange_IntD(&i, &lo, &hi)) {
        return -1;
    }
    return index - self->page * RUCKSACK_PAGE;
}

/* min <= v <= max */
// 0x02029f40
BOOL InRange_IntD(const int *v, const int *min, const int *max) {
    return *min <= *v && *v <= *max;
}

/* Item index of a slot of the current page. */
// 0x02029f60
int RucksackMenu_SlotToIndex(RucksackMenu *self, int slot) {
    if (slot >= 3) {
        slot = self->page * RUCKSACK_PAGE + slot;
    }
    return slot;
}

/* D0 of the BgTileRef with vtable vtbl_BgTileRef021799f0. */
// 0x02029f80
void *BgTileRef021799f0_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

/* D0 of the BgTileRef with vtable vtbl_BgTileRef021799e0. */
// 0x02029f94
void *BgTileRef021799e0_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void TouchRect_Dtor(void);
void TouchRect_DeletingDtor(void);
void _ZN2vt7U16Buf4D1Ev(void);
void _ZN2vt7U16Buf4D0Ev(void);
void _ZN2vt7U16Buf43PtrEi(void);
void _ZNK2vt7U16Buf43PtrEi(void);
void _ZN2vt7U16Buf44DataEv(void);
void _ZNK2vt7U16Buf44DataEv(void);
void _ZNK2vt7U16Buf48ByteSizeEv(void);
void _ZThn12_N2vt7U16Buf4D1Ev(void);
void _ZThn12_N2vt7U16Buf4D0Ev(void);
void _ZN5ArrayItLi4EE5BeginEv(void);
void _ZNK5ArrayItLi4EE5BeginEv(void);
void _ZN5ArrayItLi4EE3EndEv(void);
void _ZNK5ArrayItLi4EE3EndEv(void);
void _ZNK5ArrayItLi4EE4SizeEv(void);
void _ZN5ArrayItLi4EE2AtEi(void);
void _ZNK5ArrayItLi4EE2AtEi(void);
void _ZNK5ArrayItLi4EE6OffsetEv(void);
void RucksackMenu_Dtor(void);
void RucksackMenu_DeletingDtor(void);
void RucksackMenu_Update(void);
void RucksackMenu_Draw(void);
void State_DefaultDrawMain(void);
void RucksackMenu_Load(void);
void RucksackMenu_PostVBlank(void);
void State_DefaultOnNewDay(void);
void State_DefaultVfunc20(void);
void State_DefaultVfunc24(void);
void RucksackMenu_OnMessage(void);
void ArrayU8x92_Dtor(void);
void ArrayU8x92_DeletingDtor(void);
void _ZN5ArrayIhLi92EE5BeginEv(void);
void _ZNK5ArrayIhLi92EE5BeginEv(void);
void _ZN5ArrayIhLi92EE3EndEv(void);
void _ZNK5ArrayIhLi92EE3EndEv(void);
void _ZNK5ArrayIhLi92EE4SizeEv(void);
void _ZN5ArrayIhLi92EE2AtEi(void);
void _ZNK5ArrayIhLi92EE2AtEi(void);
void _ZNK5ArrayIhLi92EE6OffsetEv(void);
void BgTileRef021799e0_Dtor(void);
void BgTileRef021799e0_DeletingDtor(void);
void BgTileRef021799f0_Dtor(void);
void BgTileRef021799f0_DeletingDtor(void);
void StateMsg_Dtor(void);
void StateMsg_DeletingDtor(void);
void _ZN2vt9U16Buf768D1Ev(void);
void _ZN2vt9U16Buf768D0Ev(void);
void _ZN2vt9U16Buf7683PtrEi(void);
void _ZNK2vt9U16Buf7683PtrEi(void);
void _ZN2vt9U16Buf7684DataEv(void);
void _ZNK2vt9U16Buf7684DataEv(void);
void _ZNK2vt9U16Buf7688ByteSizeEv(void);
void _ZThn12_N2vt9U16Buf768D1Ev(void);
void _ZThn12_N2vt9U16Buf768D0Ev(void);
void _ZN5ArrayItLi768EE5BeginEv(void);
void _ZNK5ArrayItLi768EE5BeginEv(void);
void _ZN5ArrayItLi768EE3EndEv(void);
void _ZNK5ArrayItLi768EE3EndEv(void);
void _ZNK5ArrayItLi768EE4SizeEv(void);
void _ZN5ArrayItLi768EE2AtEi(void);
void _ZNK5ArrayItLi768EE2AtEi(void);
void _ZNK5ArrayItLi768EE6OffsetEv(void);
void _ZN2vt12UiMenuButtonD1Ev(void);
void _ZN2vt12UiMenuButtonD0Ev(void);
void _ZN12UiButtonBase4DrawEv(void);
void _ZN12UiButtonBase6UpdateEv(void);
void _ZN12UiButtonBase7VFunc10Ev(void);
void _ZThn48_N2vt12UiMenuButtonD1Ev(void);
void _ZThn48_N2vt12UiMenuButtonD0Ev(void);
void _ZN12UiButtonBaseD1Ev(void);
void _ZN12UiButtonBaseD0Ev(void);
void _ZThn48_N12UiButtonBaseD1Ev(void);
void _ZThn48_N12UiButtonBaseD0Ev(void);
void _ZN11UiTouchBaseD1Ev(void);
void _ZN11UiTouchBaseD0Ev(void);
void ScreenBuf_Dtor(void);
void ScreenBuf_DeletingDtor(void);
void HeapArrayU8_Dtor(void);
void HeapArrayU8_DeletingDtor(void);
void HeapArrayU8_Begin(void);
void HeapArrayU8_BeginConst(void);
void HeapArrayU8_End(void);
void HeapArrayU8_EndConst(void);
void HeapArrayU8_Size(void);
void HeapArrayU8_At(void);
void HeapArrayU8_AtConst(void);
void HeapArrayU8_Offset(void);
void Vt02174868_Dtor(void);
void Vt02174868_DeletingDtor(void);
void BufRectSrc_Dtor(void);
void BufRectSrc_DeletingDtor(void);
void BufRect_Index(void);
void BufRectDst_Dtor(void);
void BufRectDst_DeletingDtor(void);
void ArrayU16x4_Dtor(void);
void ArrayU16x4_DeletingDtor(void);
void ArrayU16x768_Dtor(void);
void ArrayU16x768_DeletingDtor(void);
void Vt02174c8c_Dtor(void);
void Vt02174c8c_DeletingDtor(void);
void SizeBase_VDtor(void);
void SizeBase_DeletingDtor(void);
void RectObj_Dtor(void);
void RectObj_DeletingDtor(void);
void BufRect_Dtor(void);
void BufRect_DeletingDtor(void);
#pragma explicit_zero_data on
extern const U16Point s_RucksackMenu_SlotAt_0[] = {
    {  52,  92 },
    {  52, 124 },
    {  52, 156 },
    {  92,  92 },
    {  92, 124 },
    {  92, 156 },
    { 116,  92 },
    { 116, 124 },
    { 116, 156 },
    { 140,  92 },
    { 140, 124 },
    { 140, 156 },
    { 164,  92 },
    { 164, 124 },
    { 164, 156 },
    { 188,  92 },
    { 188, 124 },
    { 188, 156 },
    { 212,  92 },
    { 212, 124 },
    { 212, 156 },
    {  32,  24 },
    {  24,  24 },
    {  92,  92 },
    {  52,  16 },
    {   8,  16 },
    {  16,  96 },
    {  96,  56 },
    {   4,   4 },
};
extern const U8Table<4> s_RkMenu2_RkMenu2_0 = { {
    0, 0, 0, 0,
} };
extern const MenuTemplates s_MenuTemplates_02149f9c = { { { 0, 3 }, { 0, 2 }, { 0, 4 } }, { { 4 }, { 6 }, { 5 }, { 3 }, { 2 } } };
void *data_021798f8[] = {
    (void *)0xffff0000, (void *)0x2, (void *)0x14,
    (void *)0x3, NULL, (void *)0x4,
    NULL, NULL, (void *)TouchRect_Dtor,
    (void *)TouchRect_DeletingDtor, NULL, NULL,
    (void *)_ZN2vt7U16Buf4D1Ev, (void *)_ZN2vt7U16Buf4D0Ev, (void *)_ZN2vt7U16Buf43PtrEi,
    (void *)_ZNK2vt7U16Buf43PtrEi, (void *)_ZN2vt7U16Buf44DataEv, (void *)_ZNK2vt7U16Buf44DataEv,
    (void *)_ZNK2vt7U16Buf48ByteSizeEv, NULL, NULL,
    (void *)_ZThn12_N2vt7U16Buf4D1Ev, (void *)_ZThn12_N2vt7U16Buf4D0Ev, (void *)_ZN5ArrayItLi4EE5BeginEv,
    (void *)_ZNK5ArrayItLi4EE5BeginEv, (void *)_ZN5ArrayItLi4EE3EndEv, (void *)_ZNK5ArrayItLi4EE3EndEv,
    (void *)_ZNK5ArrayItLi4EE4SizeEv, (void *)_ZN5ArrayItLi4EE2AtEi, (void *)_ZNK5ArrayItLi4EE2AtEi,
    (void *)_ZNK5ArrayItLi4EE6OffsetEv, NULL, NULL,
};
void *vtbl_RucksackMenu[] = {
    (void *)RucksackMenu_Dtor, (void *)RucksackMenu_DeletingDtor, (void *)RucksackMenu_Update,
    (void *)RucksackMenu_Draw, (void *)State_DefaultDrawMain, (void *)RucksackMenu_Load,
    (void *)RucksackMenu_PostVBlank, (void *)State_DefaultOnNewDay, (void *)State_DefaultVfunc20,
    (void *)State_DefaultVfunc24, (void *)RucksackMenu_OnMessage, NULL,
    NULL, (void *)ArrayU8x92_Dtor, (void *)ArrayU8x92_DeletingDtor,
    (void *)_ZN5ArrayIhLi92EE5BeginEv, (void *)_ZNK5ArrayIhLi92EE5BeginEv, (void *)_ZN5ArrayIhLi92EE3EndEv,
    (void *)_ZNK5ArrayIhLi92EE3EndEv, (void *)_ZNK5ArrayIhLi92EE4SizeEv, (void *)_ZN5ArrayIhLi92EE2AtEi,
    (void *)_ZNK5ArrayIhLi92EE2AtEi, (void *)_ZNK5ArrayIhLi92EE6OffsetEv, NULL,
    NULL,
};
void *vtbl_BgTileRef021799e0[] = {
    (void *)BgTileRef021799e0_Dtor, (void *)BgTileRef021799e0_DeletingDtor, NULL,
    NULL,
};
void *vtbl_BgTileRef021799f0[] = {
    (void *)BgTileRef021799f0_Dtor, (void *)BgTileRef021799f0_DeletingDtor, NULL,
    NULL, (void *)StateMsg_Dtor, (void *)StateMsg_DeletingDtor,
    NULL, NULL, (void *)_ZN2vt9U16Buf768D1Ev,
    (void *)_ZN2vt9U16Buf768D0Ev, (void *)_ZN2vt9U16Buf7683PtrEi, (void *)_ZNK2vt9U16Buf7683PtrEi,
    (void *)_ZN2vt9U16Buf7684DataEv, (void *)_ZNK2vt9U16Buf7684DataEv, (void *)_ZNK2vt9U16Buf7688ByteSizeEv,
    NULL, NULL, (void *)_ZThn12_N2vt9U16Buf768D1Ev,
    (void *)_ZThn12_N2vt9U16Buf768D0Ev, (void *)_ZN5ArrayItLi768EE5BeginEv, (void *)_ZNK5ArrayItLi768EE5BeginEv,
    (void *)_ZN5ArrayItLi768EE3EndEv, (void *)_ZNK5ArrayItLi768EE3EndEv, (void *)_ZNK5ArrayItLi768EE4SizeEv,
    (void *)_ZN5ArrayItLi768EE2AtEi, (void *)_ZNK5ArrayItLi768EE2AtEi, (void *)_ZNK5ArrayItLi768EE6OffsetEv,
    NULL, NULL, (void *)_ZN2vt12UiMenuButtonD1Ev,
    (void *)_ZN2vt12UiMenuButtonD0Ev, (void *)_ZN12UiButtonBase4DrawEv, (void *)_ZN12UiButtonBase6UpdateEv,
    (void *)_ZN12UiButtonBase7VFunc10Ev, NULL, NULL,
    (void *)_ZThn48_N2vt12UiMenuButtonD1Ev, (void *)_ZThn48_N2vt12UiMenuButtonD0Ev, NULL,
    NULL, (void *)_ZN12UiButtonBaseD1Ev, (void *)_ZN12UiButtonBaseD0Ev,
    (void *)_ZN12UiButtonBase4DrawEv, (void *)_ZN12UiButtonBase6UpdateEv, (void *)_ZN12UiButtonBase7VFunc10Ev,
    NULL, NULL, (void *)_ZThn48_N12UiButtonBaseD1Ev,
    (void *)_ZThn48_N12UiButtonBaseD0Ev, NULL, NULL,
    (void *)_ZN11UiTouchBaseD1Ev, (void *)_ZN11UiTouchBaseD0Ev, NULL,
    NULL, (void *)ScreenBuf_Dtor, (void *)ScreenBuf_DeletingDtor,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, (void *)HeapArrayU8_Dtor, (void *)HeapArrayU8_DeletingDtor,
    (void *)HeapArrayU8_Begin, (void *)HeapArrayU8_BeginConst, (void *)HeapArrayU8_End,
    (void *)HeapArrayU8_EndConst, (void *)HeapArrayU8_Size, (void *)HeapArrayU8_At,
    (void *)HeapArrayU8_AtConst, (void *)HeapArrayU8_Offset, NULL,
    NULL, (void *)Vt02174868_Dtor, (void *)Vt02174868_DeletingDtor,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL, (void *)BufRectSrc_Dtor,
    (void *)BufRectSrc_DeletingDtor, (void *)BufRect_Index, NULL,
    NULL, (void *)BufRectDst_Dtor, (void *)BufRectDst_DeletingDtor,
    (void *)BufRect_Index, NULL, NULL,
    (void *)ArrayU16x4_Dtor, (void *)ArrayU16x4_DeletingDtor, (void *)_ZN5ArrayItLi4EE5BeginEv,
    (void *)_ZNK5ArrayItLi4EE5BeginEv, (void *)_ZN5ArrayItLi4EE3EndEv, (void *)_ZNK5ArrayItLi4EE3EndEv,
    (void *)_ZNK5ArrayItLi4EE4SizeEv, (void *)_ZN5ArrayItLi4EE2AtEi, (void *)_ZNK5ArrayItLi4EE2AtEi,
    (void *)_ZNK5ArrayItLi4EE6OffsetEv, NULL, NULL,
    (void *)ArrayU16x768_Dtor, (void *)ArrayU16x768_DeletingDtor, (void *)_ZN5ArrayItLi768EE5BeginEv,
    (void *)_ZNK5ArrayItLi768EE5BeginEv, (void *)_ZN5ArrayItLi768EE3EndEv, (void *)_ZNK5ArrayItLi768EE3EndEv,
    (void *)_ZNK5ArrayItLi768EE4SizeEv, (void *)_ZN5ArrayItLi768EE2AtEi, (void *)_ZNK5ArrayItLi768EE2AtEi,
    (void *)_ZNK5ArrayItLi768EE6OffsetEv, NULL, NULL,
    (void *)Vt02174c8c_Dtor, (void *)Vt02174c8c_DeletingDtor, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    (void *)SizeBase_VDtor, (void *)SizeBase_DeletingDtor, NULL,
    NULL, NULL, NULL,
    (void *)RectObj_Dtor, (void *)RectObj_DeletingDtor, (void *)0x1,
    NULL, NULL, NULL,
    NULL, (void *)BufRect_Dtor, (void *)BufRect_DeletingDtor,
    (void *)BufRect_Index,
};
char s_Txt_RkMenu2_RkMenu2_EN[] = "  EQ";
char s_Txt_RkMenu2_RkMenu2_1_EN[] = "Rucksack";
char s_Txt_RkMenu2_RkMenu2_FR[] = "Sac \xbc dos";
char s_Txt_RkMenu2_RkMenu2_DE[] = "  AR";
char s_Txt_RkMenu2_RkMenu2_IT[] = "Zaino";
char s_Txt_RkMenu2_RkMenu2_ES[] = "Mochila";
char s_Txt_RkMenu2_RkMenu2_1_ES[] = "\x91\x95\x94\xf5";
char s_Txt_RkMenu2_RkMenu2_2_ES[] = "\x83\x8a\x83\x85\x83" "b\x83N";
char s_Txt_RucksackMenu_DrawPage_0[] = "%d/%d";
char s_Txt_RucksackMenu_ShowFullMsg_FR[] = "Ton sac \xbc dos est plein.";
char s_Txt_RucksackMenu_ShowFullMsg_DE[] = "Dein Rucksack ist voll!";
char s_Txt_RucksackMenu_ShowFullMsg_IT[] = "Lo zaino \xc1 pieno.";
char s_Txt_RucksackMenu_ShowFullMsg_ES[] = "Tu mochila est\xbd llena.";
char s_Txt_RucksackMenu_ShowFullMsg_EN[] = "Your rucksack is full.";
char s_Txt_RucksackMenu_ShowCursedMsg_FR[] = "Les objets damn\xc2s ne peuvent\n\xc3tre d\xc2plac\xc2s.";
char s_Txt_RucksackMenu_ShowCursedMsg_DE[] = "Verfluchte Objekte k\xccnnen\nnicht verschoben werden!";
char s_Txt_RucksackMenu_ShowCursedMsg_IT[] = "Gli oggetti maledetti non\npossono essere spostati.";
char s_Txt_RucksackMenu_ShowCursedMsg_ES[] = "Los art\xc5" "culos malditos no se\npueden mover.";
char s_Txt_RucksackMenu_ShowCursedMsg_EN[] = "Cursed items cannot be\nmoved.";
char s_Txt_RucksackMenu_ShowNoRucksackMsg_FR[] = "Ce n'est pas un objet\npour sac \xbc dos.";
char s_Txt_RucksackMenu_ShowNoRucksackMsg_DE[] = "Dies ist kein Rucksack-Objekt!";
char s_Txt_RucksackMenu_ShowNoRucksackMsg_IT[] = "Non \xc1 un oggetto dello zaino.";
char s_Txt_RucksackMenu_ShowNoRucksackMsg_ES[] = "No es un art\xc5" "culo\npara mochila.";
char s_Txt_RucksackMenu_ShowNoRucksackMsg_EN[] = "It's not a rucksack item.";
char s_Txt_RucksackMenu_ShowCannotMoveMsg_FR[] = "Impossible \xbc d\xc2placer ici.";
char s_Txt_RucksackMenu_ShowCannotMoveMsg_DE[] = "Es kann dort nicht platziert\nwerden!";
char s_Txt_RucksackMenu_ShowCannotMoveMsg_IT[] = "Non puoi spostarlo l\xc4.";
char s_Txt_RucksackMenu_ShowCannotMoveMsg_ES[] = "No se puede mover all\xc5.";
char s_Txt_RucksackMenu_ShowCannotMoveMsg_EN[] = "It cannot be moved there.";
char s_Txt_RucksackMenu_ShowEquippedMsg_FR[] = "Les objets \xc2quip\xc2s ne peuvent\n\xc3tre \xc2" "chang\xc2s.";
char s_Txt_RucksackMenu_ShowEquippedMsg_DE[] = "Ausger\xd0stete Objekte sind\nnicht tauschbar!";
char s_Txt_RucksackMenu_ShowEquippedMsg_IT[] = "Gli oggetti caricati non\npossono essere scambiati.";
char s_Txt_RucksackMenu_ShowEquippedMsg_ES[] = "Los art\xc5" "culos equipados no se\npueden intercambiar.";
char s_Txt_RucksackMenu_ShowEquippedMsg_EN[] = "Equipped items cannot be\nexchanged.";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
