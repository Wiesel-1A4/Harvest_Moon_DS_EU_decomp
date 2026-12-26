/*
 * State 0x60: selling items from the rucksack, over the talk window (TalkScreenState, screen 2):
 * the item grid of the rucksack screen (src/rucksack_02026db8.cpp: 21 slots, 0..2 the held tool
 * and two equipped items, 3..20 one page of 18 rucksack items), three mode buttons (0: quantity
 * dialog + script 0x3A0, 1: one item, script 0x39C, 2: the whole stack, script 0x39D; script
 * 0x39E for items that cannot be sold), a text window, a message window and price tables
 * (0x0214F368..). The item is removed once the money changed (Update). Constructor
 * _ZN10SellMenu60C1EP12StateMachine(self, owner), vtable vtbl_SellMenu =
 * {D1 SellMenu_Dtor, D0 SellMenu_DeletingDtor, Update SellMenu_Update, Draw SellMenu_Draw, SellMenu_DrawMain,
 * SellMenu_LoadVram (VRAM load), SellMenu_Leave, State defaults, OnMessage TalkState_OnMessage}.
 */

#include "game/TalkScreenState.h"
#include "game/BottomWindow.h"
#include "game/StorageMenu.h"
#include "game/inventory.h"
#include "game/GameData.h"
#include "game/TouchRect.h"
#include "game/item.h"
#include "game/TalkArg.h"
#include "game/data_table.h"

struct State0206fc2c : TalkScreenState {
    BottomWindow window;        /* 0x2510: message window */
    int level;                 /* 0x42A8: Rucksack_GetLevel() = last page */
    int page;                  /* 0x42AC */
    int selected;              /* 0x42B0: slot of the picked-up item, -1 = none */
    u8 holdTimer;              /* 0x42B4 */
    u8 redraw;                 /* 0x42B5 */
    u8 pad42B6[2];
    UiButtonY pageUp;          /* 0x42B8 */
    UiButtonY pageDown;        /* 0x42FC */
    BgTileRef frameTiles;      /* 0x4340: vtable vtbl_BgTileRef0218689c, tile 1, palette 1 */
    BgTileRef digitTiles;      /* 0x434C: vtable vtbl_BgTileRef0218688c, tile 0x13, palette 0 */
    IconSpriteView icons[21];     /* 0x4358 */
    ItemSlotView slots[21];    /* 0x45A4 */
    u8 chars[0x3000];          /* 0x464C: BG1 character data of the item grid */
    ArrU16Buf<768> bg1Screen;  /* 0x764C */
    u8 unk7C5C[0x60];          /* 0x7C5C: Array<u8, 92> (vtable vtbl_ArrayU8_92) */
    ConsObj res7CBC;       /* 0x7CBC */
    UiButton button7CC8;       /* 0x7CC8 */
    u8 done;                   /* 0x7D08: leave to state 0x48 */
    u8 dialog;                 /* 0x7D09: quantity dialog open (SellMenu_OpenQuantityDialog) */
    u8 mode;                   /* 0x7D0A: selected mode button 0..2 */
    u8 pad7D0B;
    s16 count;                 /* 0x7D0C: quantity in the dialog */
    u16 pending;               /* 0x7D0E: a sale script is running */
    s16 pendingCount;          /* 0x7D10: items taken from pendingSlot once paid, -1 = all */
    u16 pad7D12;
    int pendingSlot;           /* 0x7D14 */
    int moneyBefore;           /* 0x7D18: GetMoney() when the script was started */
    TextWindow textWindow;     /* 0x7D1C */
    TextRenderer renderer;     /* 0x82F4 */
    ConsObj res8324;       /* 0x8324 */
    UiButton buttons[5];       /* 0x8330 */
    UiButton button8470;       /* 0x8470 */
    UiButton button84B0;       /* 0x84B0 */
    UiButton cursor;           /* 0x84F0: drawn at (cursorX, cursorY) * 8 */
    u8 cursorX;                /* 0x8530 */
    u8 cursorY;                /* 0x8531 */
    u8 unk8532;                /* 0x8532 */
    s8 col;                    /* 0x8533: D-pad cursor column: -1 = the menu buttons, 0..6 the slot columns */
    s8 row;                    /* 0x8534: D-pad cursor row */

    IArray<u8> *Arr7C5C() { return (IArray<u8> *)unk7C5C; }
};

#define S_ASSERT_OFFSET(field, off) \
    typedef char __check_State0206fc2c_##field[((unsigned long)&((State0206fc2c *)0)->field == (off)) ? 1 : -1]
S_ASSERT_OFFSET(window, 0x2510);
S_ASSERT_OFFSET(level, 0x42A8);
S_ASSERT_OFFSET(pageUp, 0x42B8);
S_ASSERT_OFFSET(frameTiles, 0x4340);
S_ASSERT_OFFSET(icons, 0x4358);
S_ASSERT_OFFSET(slots, 0x45A4);
S_ASSERT_OFFSET(chars, 0x464C);
S_ASSERT_OFFSET(bg1Screen, 0x764C);
S_ASSERT_OFFSET(res7CBC, 0x7CBC);
S_ASSERT_OFFSET(done, 0x7D08);
S_ASSERT_OFFSET(textWindow, 0x7D1C);
S_ASSERT_OFFSET(renderer, 0x82F4);
S_ASSERT_OFFSET(buttons, 0x8330);
S_ASSERT_OFFSET(cursor, 0x84F0);
S_ASSERT_OFFSET(cursorX, 0x8530);

#define NUM_SLOTS 21
#define PAGE_SLOTS 18

/* The in-game scene passed to the states' frame functions (GameScene in src/rucksack_02026db8.cpp). */
struct GameScene0206 {
    u8 unk0[8];         /* 0x0000 */
    u8 runner[0xC84];   /* 0x0008: ScriptRunner */
    u8 unkC8C;          /* 0x0C8C */
};

u32 GetMoney();

/* TalkScreenState's BG0 screen through the u16 buffer interface. */
struct TalkScreenView {
    u8 pad[0x1F00];
    ScreenBuf screen;  /* 0x1F00 */
};

#define TALK_SCREEN(self) (((TalkScreenView *)(self))->screen)

/* Slot cell position {x, y} in pixels (s_SellMenuSlotPos). */
struct SlotCell {
    u16 x;
    u16 y;
};

extern "C" {

extern const SlotCell s_SellMenuSlotPos[];
extern const u32 s_SellPrice_Item12F[];
extern const u32 s_SellPrice_Item129[];
extern const u32 s_SellPrice_Item130[];
extern const u32 s_SellPrice_Item131[];
extern const u32 s_SellPrice_Item132[];
extern const u32 s_SellPrice_Item133[];
extern const u32 s_SellPrice_Item134[];
extern const u32 s_SellPrice_Item135[];
extern const u32 s_SellPrice_Item136[];
extern const u32 s_SellPrice_Item137[];
extern const u32 s_SellPrice_Item138[];
extern char s_SellMenu60_SellMenu60_0[];
extern const Item s_EmptyItem;
extern char vtbl_HeapArrayU8[];
extern char vtbl_TouchRect[];
extern char vtbl_BottomWindow[];
extern char vtbl_ConsObj[];
extern char _ZTV12UiButtonBase[];
extern char _ZTV12UiButtonBase[];
extern char _ZTV11UiTouchBase[];
extern char _ZTVN2vt9U16Buf768E[];
extern char _ZTVN2vt9U16Buf768E[];
extern char vtbl_LocalU16Buffer[];
extern char _ZTV17UiTouchButtonDown[];
extern char _ZTV17UiTouchButtonDown[];
extern char _ZTV15UiTouchButtonUp[];
extern char _ZTV15UiTouchButtonUp[];
extern char _ZTV13UiTouchButton[];
extern char _ZTV13UiTouchButton[];
extern char vtbl_ArrU16Buf4[];
extern char vtbl_ArrU16Buf4_Array[];
extern char vtbl_ArrayU8_92[];
extern char vtbl_MenuButton[];
extern char vtbl_MenuButton_Touch[];
extern const u32 g_MenuTextFirstChr;
extern char s_CookConfirm_Redraw_0[];
extern const u32 g_VramFreeOffset;
extern char g_TextStyle[];
extern char s_SellEquipLabels[];
extern char s_SellRucksackLabels[];
extern const char *s_SellQuantityQuestion[];
extern const char *s_SellQuantityButtons[];
extern char vtbl_SellMenu[];
extern char vtbl_BgTileRef0218688c[];
extern char vtbl_BgTileRef0218689c[];
extern const char s_Txt_SellMenu60_SellMenu60_0[];
extern const char s_Fmt_SellMenu_Update_0[];
extern const char s_Txt_SellMenu_DrawPage_0[];
extern char s_TalkCells[];
extern char s_TextBoxScreen[];
extern char s_WindowMode1Cells[];
extern char s_RucksackBg1Chars[];
extern char s_TabPalette2[];
extern char s_CardListCells[];
extern GameData *g_GameData;
extern volatile u8 g_TouchFlags;
extern u16 g_KeysPressed;
extern u16 g_TouchY;
extern u16 g_KeysRepeated;
extern u16 g_TouchX;
extern char g_SpriteMgr[];
void ScreenBuf_CopyFrom(void);
void SizeBase_Construct(void *self, int width, int height);
void ArrayU16x768_Construct(void);
void HeapArrayU16_Dtor2(void *self);
void ScreenBuf_Blit(void *dst, void *src, int x, int y);
void TalkScreenSub_Construct(void);
void *TalkScreenSub_DtorBody(void *self);
int TalkScreenSub_Update(void *self, GameScene0206 *scene);
void TalkScreenSub_Draw(void *self);
void TalkScreenSub_DrawMain(void *self, int arg);
void TalkScreenSub_VBlank(void *self);
void TalkScreenSub_PostVBlank(void *self, int arg);
void UiButtonSprite_ConstructAt(void);
void CellSprite_SetAnimation(void);
void _ZN12UiIconSpriteD1Ev(void);
void ArrayU16x4_Construct(void *self);
void _ZN18ScopedRucksackViewD1Ev(void *view);
void BottomWindow_Construct(void);
BOOL BottomWindow_ShowText(BottomWindow *self, const StateMsgArg &text);
BOOL BottomWindow_Update(BottomWindow *self);
void BottomWindow_Draw(BottomWindow *self);
void BottomWindow_LoadScreen(BottomWindow *self);
void BottomWindow_ModeVfunc14(BottomWindow *self);
void BgChar_LoadSolid(void);
void TextRenderer_Construct(void);
void TextRenderer_SetArea0Chr(void);
void TextRenderer_UseArea0(void);
void TextRenderer_PrintAt(TextRenderer *self, u16 chr, void *win, int x, int y, const char *text, ...);
void ScreenBuf_Load(void *buf, void (*load)(const void *, u32, u32), int offset);
void TextWindow_Construct(void);
void SellMenu_DropSelection(State0206fc2c *self);
void SellMenu_DrawPage(State0206fc2c *self);
void SellMenu_RefreshSlots(State0206fc2c *self);
void SellMenu_DrawSlotFrame(State0206fc2c *self, int slot);
void SellMenu_DrawSlotCount(State0206fc2c *self, int slot);
BOOL SellMenu_LoadIcon(State0206fc2c *self, int slot);
void SellMenu_UpdateIcon(State0206fc2c *self, int slot);
BOOL SellMenu_GetItem(State0206fc2c *self, int slot, Item *out);
BOOL SellMenu_SetItem(State0206fc2c *self, int slot, const Item *item);
int SellMenu_SlotToIndex(State0206fc2c *self, int slot);
int SellMenu_GetSlotX(int slot);
int SellMenu_GetSlotY(int slot);
u16 SellMenu_GetIconTile(int slot, BOOL first);
u16 SellMenu_GetIconPalette(int slot, BOOL first);
int SellMenu_SlotAt(u16 x, u16 y);
BOOL SellMenu_HandleKeys(State0206fc2c *self, GameScene0206 *scene, u32 keys);
void SellMenu_OpenQuantityDialog(State0206fc2c *self, GameScene0206 *scene);
void SellMenu_SellOne(State0206fc2c *self, GameScene0206 *scene, int arg);
void SellMenu_SellStack(State0206fc2c *self, GameScene0206 *scene, int arg);
void SellMenu_Close(State0206fc2c *self, GameScene0206 *scene);
u32 SellMenu_PriceOf12F(State0206fc2c *self, int i);
u32 SellMenu_PriceOf129(State0206fc2c *self, int i);
u32 SellMenu_PriceOf130(State0206fc2c *self, int i);
u32 SellMenu_PriceOf131(State0206fc2c *self, int i);
u32 SellMenu_PriceOf132(State0206fc2c *self, int i);
u32 SellMenu_PriceOf133(State0206fc2c *self, int i);
u32 SellMenu_PriceOf134(State0206fc2c *self, int i);
u32 SellMenu_PriceOf135(State0206fc2c *self, int i);
u32 SellMenu_PriceOf136(State0206fc2c *self, int i);
u32 SellMenu_PriceOf137(State0206fc2c *self, int i);
u32 SellMenu_PriceOf138(State0206fc2c *self, int i);
BOOL Item_IsNone(const Item *item);
BOOL Item_Equals(const Item *a, const Item *b);
BOOL Item_IsCursed(const Item *item);
BOOL _Z12Item_GetNamePK4ItemPc(const Item *item, const u8 *a1);
void _Z17Item_GetSellPricei(void);
void _Z8GetMoneyv(void);
Item *Player_GetTool(void);
Item *Player_GetHeldItem(void);
Item *Player_GetAccessory(void);
BOOL Player_SetTool(const Item *item);
BOOL Player_SetHeldItem(const Item *item);
BOOL Player_SetAccessory(const Item *item);
RucksackViewObj *RucksackView_Construct(RucksackViewObj *self);
void _Z17Rucksack_GetLevelv(void);
void Fade_Start(int a0, int a1, int a2);
void _Znam(void);
void Pal_LoadBg(void);
void Pal_MarkObjExtDirty(int a0);
void Pal_ApplyObjExtBlend(int a0);
u32 Rand_Range(u32 min, u32 max);
void SpriteMgr_Add(void *a0, int a1, int a2, void *pos, int a4);
void ItemIcon_SetOam(int id, u16 tile, u16 palette, UiPos *pos);
void ItemIcon_Load(int id, int variant, u16 tile, u16 palette, BOOL sub);
void ScriptMgr_RunScript(void *runner, int index, int a0, int a1, int a2, int a3, int a4, int a5, int a6);
BOOL ScriptRunner_IsRunning(void *runner);
void GXS_LoadBG1Scr(const void *src, u32 offset, u32 size);
void GXS_LoadBG1Char(const void *src, u32 offset, u32 size);
void DC_FlushRange(const void *p, u32 size);
void MIi_CpuCopyFast(void);
void __cxa_vec_ctor(void);
void __cxa_vec_cleanup(void *arr, u32 n, u32 size, void (*dtor)(void));

/* Inline destructor body (members in reverse order, then TalkScreenState's body TalkScreenSub_DtorBody). */
static inline void State0206fc2c_Destroy(State0206fc2c *self) {
    self->res8324.Destroy();
    HeapArrayU8_Destroy(&self->renderer.buf);
    HeapArrayU16_Dtor2(&self->textWindow.frame.arr);
    SizeBase_Dtor(&self->textWindow.frame);
    HeapArrayU16_Dtor2(&self->textWindow.screen.arr);
    SizeBase_Dtor(&self->textWindow.screen);
    self->res7CBC.Destroy();
    IArrayU16_DtorBody(self->bg1Screen.arr);
    SizeBase_Dtor(self->bg1Screen.base);
    __cxa_vec_cleanup(self->icons, NUM_SLOTS, sizeof(IconSpriteView), _ZN12UiIconSpriteD1Ev);
    self->window.vtable = vtbl_BottomWindow;
    BottomWindow_DestroyMode(&self->window);
    IArrayU16_DtorBody(self->window.screenArr);
    SizeBase_Dtor(self->window.screen);
    TalkScreenSub_DtorBody(self);
}

/* Value of the item in a slot: a random amount between 1.1 and 1.65 times its price (fixed for
   the items 0x1F / 0x20). */
static inline u32 ItemValue(State0206fc2c *self, ItemSlotView *view) {
    u32 price = 0;
    u32 value = 0;
    switch (view->item.id) {
    case 0x129:
        price = SellMenu_PriceOf129(self, view->item.variant);
        break;
    case 0x12f:
        price = SellMenu_PriceOf12F(self, view->item.variant);
        break;
    case 0x130:
        price = SellMenu_PriceOf130(self, view->item.variant);
        break;
    case 0x131:
        price = SellMenu_PriceOf131(self, view->item.variant);
        break;
    case 0x132:
        price = SellMenu_PriceOf132(self, view->item.variant);
        break;
    case 0x133:
        price = SellMenu_PriceOf133(self, view->item.variant);
        break;
    case 0x134:
        price = SellMenu_PriceOf134(self, view->item.variant);
        break;
    case 0x135:
        price = SellMenu_PriceOf135(self, view->item.variant);
        break;
    case 0x136:
        price = SellMenu_PriceOf136(self, view->item.variant);
        break;
    case 0x137:
        price = SellMenu_PriceOf137(self, view->item.variant);
        break;
    case 0x138:
        price = SellMenu_PriceOf138(self, view->item.variant);
        break;
    case 0x1f:
        value = 10000;
        break;
    case 0x20:
        value = 1000000;
        break;
    default:
        if (view->item.id >= 0x166 && view->item.id <= 0x178) {
            price = Item_GetSellPrice(view->item.id) * (view->item.variant + 1);
        } else {
            int n = view->item.variant + 1;
            price = n * n * Item_GetSellPrice(view->item.id);
        }
        break;
    }
    if (view->item.id != 0x1f && view->item.id != 0x20) {
        u32 high = price + price / 2;
        value = Rand_Range(price + price / 10, high + high / 10);
    }
    return value;
}

/*
 * _ZN10SellMenu60C1EP12StateMachine (now _ZN10SellMenu60C1EP12StateMachine) as a real C++ constructor (ShopState45
 * pattern, src/shop_02073e80.cpp); history of the draft (rounds 15-21, idioms [NU] [VX] [KX] [LX] [MX]):
 * old notes of the [NU] draft (adiff 30 of 787 lines, 790 instructions: ~10 real differences)
 * as a real C++ constructor (ShopState45 pattern, src/shop_02073e80.cpp): base SellBase60 (talk
 * screen 0x60 + vptr), then the members' inline constructors in member order with the
 * level/page/selected/holdTimer/redraw init list between the window and the page buttons, then the
 * body. Compiles to _ZN10SellMenu60C1EP12StateMachine (rename _ZN10SellMenu60C1EP12StateMachine when it matches;
 * the caller in src/state_machine_02001fe4.cpp declares it as void(void *, StateMachine *)).
 * Left: (1) SellScreen60 holds a real U16Buf<768>, so mwcc also runs the inline Array<u16, 768>
 * default constructor (an extra `ldr; str [r5, #0xc]` of _ZTV5ArrayItLi768EE+8 and a .data vtable);
 * with a raw-byte member instead (no extra store) the draft gets worse (adiff 85-93, 782 instructions:
 * the renderer/res8324 base addresses self+0x82F4 / self+0x8324 get CSE'd into r6/r5 across calls,
 * which the ROM recomputes) and no class-pointer-result view of the member constructor calls (26
 * knobs, greedy + pairs + sets of 3-6) restores it; an out-of-line Array<u16, 768> constructor call
 * (tested [NU]) gives the ROM's call shape but the same 99-line CSE failure: the inline Array
 * vptr store only helps by moving the 100-pcode splits (B7 then starts at ScreenBuf_CopyFrom as in
 * the ROM); no code-neutral equivalent found. (2) pageUp vptr-load order, (3) the zero register of
 * button8370's touch init (ROM r0), (4) the ByteBuf ctor store order (ROM stores data = NULL first and
 * the _Znam result through r5 = &glyphs) and the TextPrinter_Construct argument order.
 */
}  // extern "C"

/*
 * _ZN10SellMenu60C1EP12StateMachine as a real C++ constructor: the members' inline constructors run in member
 * order (between them the level/page/selected init list), then the body.
 */
namespace s60t { extern "C" void TalkScreenSub_Construct(void *self, StateMachine *owner, int id, TalkArg *arg, int screen); }
namespace s60 {
extern "C" TalkScreenState *TalkScreenSub_Construct(TalkScreenState *self, StateMachine *owner, int id, TalkArg *arg, int screen);
extern "C" void BottomWindow_Construct(void *self);
extern "C" ButtonSpriteView *UiButtonSprite_ConstructAt(ButtonSpriteView *self, int a1, int a2, int a3, int x, int y);
extern "C" void *__cxa_vec_ctor(void *array, u32 count, u32 size, void *ctor, void *dtor);
extern "C" void ArrayU16x768_Construct(void *self);
extern "C" void TextWindow_Construct(void *self, int main);
extern "C" void TextRenderer_Construct(void *self, int main);
extern "C" void TextRenderer_SetArea0Chr(TextRenderer *self, u16 chr);
extern "C" void TextRenderer_UseArea0(TextRenderer *self);
extern "C" void ScreenBuf_CopyFrom(void *self, const void *src);
extern "C" void BgChar_LoadSolid(void (*load)(const void *, u32, u32), int a1, int a2, int a3);
extern "C" void Pal_LoadBg(const void *src, int a1, int size, int a3);
extern "C" void CellSprite_SetAnimation(void *self, void *cells, int a2, int a3);
extern "C" void MIi_CpuCopyFast(const void *src, void *dst, u32 size);
extern "C" void *_Znam(u32 size);
extern "C" void _ZdaPv(void *p);
extern "C" IconSpriteView *UiIconSprite_Construct(IconSpriteView *self);
extern "C" void _ZN12UiIconSpriteD1Ev(void *self);
extern "C" const u32 s_CookConfirm_Redraw_0;
extern "C" char g_TextStyle[];
extern "C" const char *const s_SellEquipLabels[];
extern "C" const char *const s_SellRucksackLabels[];
/* const: the outgoing stack-argument store of TextPrinter_Construct must not depend on the chr load
   (a writable global load orders every later outgoing-argument store behind it, scheduling.md [MX]) */
}

struct TalkArg60 : TalkArg {
    TalkArg60() {
        unk0 = 1;
        sub = TalkArgSub(0x1a, -1, 0x1a, -1, 0, 0, 0x22);
    }
};

struct SellBase60 {
    void *vtable;
    u8 rest[0x250C];

    SellBase60(StateMachine *owner, const TalkArg &arg) {
        s60t::TalkScreenSub_Construct((TalkScreenState *)this, owner, 0x60, (TalkArg *)&arg, 2);
        vtable = vtbl_SellMenu;
    }
};

struct SellWindow60 {
    u8 raw[0x1D98];
    SellWindow60() { s60::BottomWindow_Construct(this); }
};

namespace s60v { extern "C" void UiButtonSprite_ConstructAt(void *self, int a1, int a2, int a3, int x, int y); }
/* Page button: UiButtonSprite_ConstructAt(id, 0xF8, y), touch (-8, ty, 16, 16), PageButton vtables, y. */
#define S60_PAGE_BUTTON(NAME, ID, PY, TY, VT0, VT30, VA, VB, CA)              \
    struct NAME {                                                          \
        u8 raw[0x44];                                                      \
        NAME() {                                                           \
            UiButtonY *p = (UiButtonY *)this;                              \
            CA(p, ID, 0, 0, 0xf8, PY);                                     \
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
            *(void **)VB = (VT0);                                          \
            p->touch.vtable = (VT30);                                      \
        }                                                                  \
    };
S60_PAGE_BUTTON(SellPageUp60, 0x18, 0x50, -0x10, (_ZTV15UiTouchButtonUp + 0x8), (_ZTV15UiTouchButtonUp + 0x24), this, p, s60v::UiButtonSprite_ConstructAt)
S60_PAGE_BUTTON(SellPageDown60, 0x19, 0xb0, 0, (_ZTV17UiTouchButtonDown + 0x8), (_ZTV17UiTouchButtonDown + 0x24), this, this, s60::UiButtonSprite_ConstructAt)

struct SellTiles60 {
    void *vtable;
    int tile;
    int palette;
    SellTiles60(void *vt, int t, int p) : vtable(vt), tile(t), palette(p) {}
};

struct SellIcons60 {
    u32 raw[21][7];
    SellIcons60() {
        s60::__cxa_vec_ctor(raw, 21, 0x1c, (void *)s60::UiIconSprite_Construct, (void *)s60::_ZN12UiIconSpriteD1Ev);
    }
};

struct SellSlot60 {
    Item item;
    u8 changed;
    u8 redraw;
    u8 shown;
    u8 pad7;
    SellSlot60(Item i = s_EmptyItem) : item(i), changed(0), redraw(0), shown(0) {}
};

struct SellRawU16Buf768 {
    void *vtable;
    int width;
    int height;
    struct { void *vtable; u16 m[768]; } arr;
};
struct SellScreen60 {
    SellRawU16Buf768 buf;
    SellScreen60() {
        SellRawU16Buf768 *p_ = &buf;
        SizeBase_Construct(p_, 0x20, 0x18);
        *(void **)this = vtbl_LocalU16Buffer;
        s60::ArrayU16x768_Construct(&p_->arr);
        *(void **)this = (_ZTVN2vt9U16Buf768E + 0x8);
        *(void **)&p_->arr = (_ZTVN2vt9U16Buf768E + 0x2c);
    }
};

/* [KX] Array<u8, 92> name buffer as a real polymorphic member (shadow; vtable _ZTVN2vt10ArrayU8x92E = vtbl_ArrayU8_92 - 8,
   needs that symbol at 0x02177EF8): the compiler's own vptr store selects the member address before the vtable
   literal; the virtual destructor (and the raw screen buffer below) keep the self+0x82F4 / 0x8324 adds uncombined. */
namespace vt {
class IArrayU8b {
public:
    virtual ~IArrayU8b();
};
class ArrayU8x92 : public IArrayU8b {
public:
    virtual ~ArrayU8x92();
    u8 m[92];
};
}  // namespace vt
typedef vt::ArrayU8x92 SellNameBuf60;

struct SellCells60 {
    ConsObj obj;
    SellCells60() { ConsObj_Construct(&obj); }
};

#define S60_BUTTON(NAME, V)                                                 \
    struct NAME {                                                          \
        u8 raw[0x40];                                                      \
        NAME() {                                                           \
            UiButton *p = (UiButton *)this;                                \
            PRE;                                                           \
            UiButtonSprite_Construct(p);                                   \
            TV = (_ZTV11UiTouchBase + 0x8);                                \
            p->touch.x = 0;                                                \
            p->touch.y = 0;                                                \
            p->touch.w = 0;                                                \
            p->touch.h = 0;                                                \
            p->touch.state = 0;                                            \
            *(void **)V = (_ZTV12UiButtonBase + 0x8);                      \
            TV2 =           (_ZTV12UiButtonBase + 0x24);                 \
            *(void **)V = (_ZTV13UiTouchButton + 0x8);                     \
            TV2 =           (_ZTV13UiTouchButton + 0x24);                \
        }                                                                  \
    };
#define PRE (void)0
#define TV p->touch.vtable
#define TV2 p->touch.vtable
S60_BUTTON(SellButton60, this)
#undef PRE
#undef TV
#undef TV2
/* [LX] button8370: the ROM's 100-pcode split ([SH2]) falls right after this button's touch vptr store
   (`ldr r0, =vt; str r0, [r5, #0x30]; mov r0, #0`). The touch vptr through a pointer local is +1 pcode, one
   dead double before the ctor call +4 ([GY]): the split moves 2 statements up, no code change.
   (Equivalent: plain TV + 3 dead floats; 1 float / doubles after the call: 19-26 lines.) */
#define PRE { double d0 = 0.0; }
#define TV void **tv_ = (void **)&p->touch.vtable; *tv_
#define TV2 *tv_
S60_BUTTON(SellButton60P, p)
#undef PRE
#undef TV
#undef TV2

struct SellTextWindow60 {
    u8 raw[0x5D8];
    SellTextWindow60() { s60::TextWindow_Construct(this, 0); }
};

struct SellText60 {
    u8 raw[0x30];
    SellText60() { s60::TextRenderer_Construct(this, 0); }
};

/* Base-part button (UiButtonBase vtables only): ConstructAt(id, x, y), touch (tx, ty, w, h). */
#define S60_BASE_BUTTON(NAME, ID, PX, PY, TX, TY, TW, TH, V)                \
    struct NAME {                                                          \
        u8 raw[0x40];                                                      \
        NAME() {                                                           \
            UiButton *p = (UiButton *)this;                                \
            s60::UiButtonSprite_ConstructAt(p, ID, 0, 0, PX, PY);          \
            p->touch.vtable = (_ZTV11UiTouchBase + 0x8);                   \
            p->touch.x = TX;                                               \
            p->touch.y = TY;                                               \
            p->touch.w = TW;                                               \
            p->touch.h = TH;                                               \
            p->touch.state = 0;                                            \
            *(void **)V = (_ZTV12UiButtonBase + 0x8);                      \
            p->touch.vtable = (_ZTV12UiButtonBase + 0x24);                 \
        }                                                                  \
    };
S60_BASE_BUTTON(SellCountUp60, 0x18, 0x90, 0x18, -8, -0x10, 0x10, 0x10, p)
S60_BASE_BUTTON(SellCountDown60, 0x18, 0x90, 0x2a, -8, 0, 0x10, 0x10, this)
S60_BASE_BUTTON(SellCursor60, 0, 0, 0, -0x10, -4, 0x10, 0x10, this)

/* Local HeapArray<u8> (vtable vtbl_HeapArrayU8); Destroy() = dtor. */
struct SellVtBase60 {
    void *vtable;
    ~SellVtBase60() {}
};

struct SellByteBuf60 : SellVtBase60 {
    int count;
    u8 *data;

    HeapArray<u8> *Arr() { return (HeapArray<u8> *)this; }
    SellByteBuf60(int n) {
        vtable = vtbl_HeapArrayU8;
        data = NULL;
        vtable = vtbl_HeapArrayU8;
        count = n;
        data = (u8 *)s60::_Znam(n);
    }
    void Destroy() {
        vtable = vtbl_HeapArrayU8;
        if (!Arr()->Offset()) {
            s60::_ZdaPv(data);
            count = 0;
        }
    }
};

class SellMenu60 : public SellBase60 {
public:
    SellWindow60 window;        /* 0x2510 */
    int level;                  /* 0x42A8 */
    int page;                   /* 0x42AC */
    int selected;               /* 0x42B0 */
    u8 holdTimer;               /* 0x42B4 */
    u8 redraw;                  /* 0x42B5 */
    u8 pad42B6[2];
    SellPageUp60 pageUp;        /* 0x42B8 */
    SellPageDown60 pageDown;    /* 0x42FC */
    SellTiles60 frameTiles;     /* 0x4340 */
    SellTiles60 digitTiles;     /* 0x434C */
    SellIcons60 icons;          /* 0x4358 */
    SellSlot60 slots[21];       /* 0x45A4 */
    u8 chars[0x3000];           /* 0x464C */
    SellScreen60 bg1Screen;     /* 0x764C */
    SellNameBuf60 unk7C5C;      /* 0x7C5C */
    SellCells60 res7CBC;        /* 0x7CBC */
    SellButton60 button7CC8;    /* 0x7CC8 */
    u8 done;                    /* 0x7D08 */
    u8 dialog;                  /* 0x7D09 */
    u8 mode;                    /* 0x7D0A */
    u8 pad7D0B;
    s16 count;                  /* 0x7D0C */
    u16 pending;                /* 0x7D0E */
    s16 pendingCount;           /* 0x7D10 */
    u16 pad7D12;
    int pendingSlot;            /* 0x7D14 */
    int moneyBefore;            /* 0x7D18 */
    SellTextWindow60 textWindow; /* 0x7D1C */
    SellText60 renderer;        /* 0x82F4 */
    SellCells60 res8324;        /* 0x8324 */
    SellButton60 button8330;    /* 0x8330 */
    SellButton60P button8370;   /* 0x8370 */
    SellButton60 button83B0;    /* 0x83B0 */
    SellButton60 button83F0;    /* 0x83F0 */
    SellButton60 button8430;    /* 0x8430 */
    SellCountUp60 button8470;   /* 0x8470 */
    SellCountDown60 button84B0; /* 0x84B0 */
    SellCursor60 cursor;        /* 0x84F0 */
    u8 cursorX;                 /* 0x8530 */
    u8 cursorY;                 /* 0x8531 */
    u8 unk8532;                 /* 0x8532 */
    s8 col;                     /* 0x8533 */
    s8 row;                     /* 0x8534 */

    SellMenu60(StateMachine *owner);
};

#define S60_ASSERT(field, off) \
    typedef char __check_SellMenu60_##field[((unsigned long)&((SellMenu60 *)0)->field == (off)) ? 1 : -1]
S60_ASSERT(window, 0x2510);
S60_ASSERT(pageUp, 0x42B8);
S60_ASSERT(slots, 0x45A4);
S60_ASSERT(bg1Screen, 0x764C);
S60_ASSERT(textWindow, 0x7D1C);
S60_ASSERT(button8330, 0x8330);
S60_ASSERT(cursor, 0x84F0);
S60_ASSERT(row, 0x8534);

#define S60 ((State0206fc2c *)this)
#define S60_CELLS (s_TabPalette2 + 0x20)
#define S60_REG_DB_BG1CNT (*(vu16 *)0x0400100a)

// 0x0206fc2c
SellMenu60::SellMenu60(StateMachine *owner)
    : SellBase60(owner, TalkArg60()), level(Rucksack_GetLevel()), page(0), selected(-1), holdTimer(0), redraw(1),
      frameTiles(vtbl_BgTileRef0218689c, 1, 1), digitTiles(vtbl_BgTileRef0218688c, 0x13, 0) {
    S60_REG_DB_BG1CNT = (u16)((S60_REG_DB_BG1CNT & 0x43) | (2 << 2) | (2 << 8));
    S60_REG_DB_BG1CNT = (u16)((S60_REG_DB_BG1CNT & ~3) | 2);
    s60::TextRenderer_SetArea0Chr(&S60->renderer, (g_VramFreeOffset >> 5) + 0x30);
    s60::TextRenderer_UseArea0(&S60->renderer);
    s60::ScreenBuf_CopyFrom(&bg1Screen, s_SellMenu60_SellMenu60_0);
    s60::BgChar_LoadSolid(GXS_LoadBG1Char, 0, 1, 0);
    GXS_LoadBG1Char(s_RucksackBg1Chars, 0x20, (s_CardListCells - 0x20) - s_RucksackBg1Chars);
    s60::Pal_LoadBg(s_TabPalette2, 0x20, s_CardListCells - s_TabPalette2, 0);
    s60::CellSprite_SetAnimation(&pageUp, S60_CELLS, 0, 0);
    s60::CellSprite_SetAnimation(&pageDown, S60_CELLS, 1, 0);
    if (level >= 1) {
        UiPos_SetShown(&S60->pageUp.pos, 1);
        UiPos_SetShown(&S60->pageDown.pos, 1);
    } else {
        UiPos_SetShown(&S60->pageUp.pos, 0);
        UiPos_SetShown(&S60->pageDown.pos, 0);
    }
    s60::CellSprite_SetAnimation(&button8470, S60_CELLS, 0, 0);
    s60::CellSprite_SetAnimation(&button84B0, S60_CELLS, 1, 0);
    UiPos_SetShown(&S60->button8470.pos, 0);
    UiPos_SetShown(&S60->button84B0.pos, 0);
    SellByteBuf60 glyphs((g_GameData->language != 0 ? 2 : 1) * 0x300);
    u32 chr = s60::s_CookConfirm_Redraw_0;
    TextPrinter printer;
    TextPrinter_Construct(&printer, &bg1Screen, chr, glyphs.data, s60::g_TextStyle);
    TextPrinter_Printf(&printer, 5, 9, s60::s_SellEquipLabels[g_GameData->language - 1]);
    TextPrinter_Printf(&printer, 0xc, 9, s60::s_SellRucksackLabels[g_GameData->language - 1]);
    u32 size = glyphs.Arr()->Size();
    DC_FlushRange(&glyphs.Arr()->At(0), size);
    size = glyphs.Arr()->Size();
    GXS_LoadBG1Char(&glyphs.Arr()->At(0), chr << 5, size);
    SellMenu_RefreshSlots(S60);
    for (int i = 0; i < 21; i++) {
        slots[i].changed = slots[i].redraw = 1;
    }
    {
        StateMsgArg arg;
        arg.value = (u32)s_Txt_SellMenu60_SellMenu60_0;
        arg.b4 = 0;
        arg.b5 = 0;
        arg.b6 = 0;
        arg.b7 = 0;
        BottomWindow_ShowText(&S60->window, arg);
    }
    s60::MIi_CpuCopyFast(s_TextBoxScreen, &S60->screen.Arr()->At(0), s_WindowMode1Cells - s_TextBoxScreen);
    u16 y = 0x6c;
    ConsObj_Load(&S60->res8324, 0x14, 1, 1, 0);
    CellSprite_LoadCells(&S60->buttons[0], &S60->res8324, 4);
    S60->buttons[0].pos.x = 0x1000;
    S60->buttons[0].pos.y = y << 8;
    S60->buttons[0].touch.x = -0x10;
    S60->buttons[0].touch.y = -0xc;
    S60->buttons[0].touch.w = 0x20;
    S60->buttons[0].touch.h = 0x18;
    y += 0x18;
    CellSprite_LoadCells(&S60->buttons[1], &S60->res8324, 1);
    S60->buttons[1].pos.x = 0x1000;
    S60->buttons[1].pos.y = y << 8;
    S60->buttons[1].touch.x = -0x10;
    S60->buttons[1].touch.y = -0xc;
    S60->buttons[1].touch.w = 0x20;
    S60->buttons[1].touch.h = 0x18;
    y += 0x18;
    CellSprite_LoadCells(&S60->buttons[2], &S60->res8324, 2);
    S60->buttons[2].pos.x = 0x1000;
    S60->buttons[2].pos.y = y << 8;
    S60->buttons[2].touch.x = -0x10;
    S60->buttons[2].touch.y = -0xc;
    S60->buttons[2].touch.w = 0x20;
    S60->buttons[2].touch.h = 0x18;
    y += 0x18;
    CellSprite_LoadCells(&S60->buttons[3], &S60->res8324, 3);
    S60->buttons[3].pos.x = 0x1000;
    S60->buttons[3].pos.y = y << 8;
    S60->buttons[3].touch.x = -0x10;
    S60->buttons[3].touch.y = -0xc;
    S60->buttons[3].touch.w = 0x20;
    S60->buttons[3].touch.h = 0x18;
    CellSprite_LoadCells(&S60->buttons[4], &S60->res8324, 4);
    S60->buttons[4].pos.x = 0x1000;
    S60->buttons[4].pos.y = 0x5c00;
    S60->buttons[4].touch.x = -0x10;
    S60->buttons[4].touch.y = -0xc;
    S60->buttons[4].touch.w = 0x20;
    S60->buttons[4].touch.h = 0x18;
    s60::CellSprite_SetAnimation(&cursor, s_TalkCells, 0, 0);
    done = 0;
    dialog = 0;
    mode = 0;
    count = 0;
    pending = 0;
    pendingCount = 0;
    pendingSlot = 0;
    moneyBefore = 0;
    cursorX = 2;
    cursorY = 0xd;
    col = 0;
    row = 0;
    Fade_Start(1, 1, 0);
    glyphs.Destroy();
}

extern "C" {


/* D1 of the BgTileRef with vtable vtbl_BgTileRef0218688c (digit tiles; empty). */
// 0x02070878
void *BgTileRef0218688c_Dtor(void *self) {
    return self;
}

/* D1 of the BgTileRef with vtable vtbl_BgTileRef0218689c (frame tiles; empty). */
// 0x0207087c
void *BgTileRef0218689c_Dtor(void *self) {
    return self;
}

/* D1 */
// 0x02070880
State0206fc2c *SellMenu_Dtor(State0206fc2c *self) {
    State0206fc2c_Destroy(self);
    return self;
}

/* D0 */
// 0x020709a8
State0206fc2c *SellMenu_DeletingDtor(State0206fc2c *self) {
    State0206fc2c_Destroy(self);
    _ZdlPv(self);
    return self;
}

/* Puts the picked-up item back (drops the selection). */
// 0x02070ad8
void SellMenu_DropSelection(State0206fc2c *self) {
    int slot = self->selected;
    if (slot == -1) {
        return;
    }
    self->selected = -1;
    self->holdTimer = 0;
    SellMenu_DrawSlotFrame(self, slot);
    IconSpriteView *icon = &self->icons[slot];
    icon->pos.unkC = 1;
    icon->pos.x = (SellMenu_GetSlotX(slot) + 8) << 8;
    icon->pos.y = (SellMenu_GetSlotY(slot) + 8) << 8;
}

/* Update */
// 0x02070b4c
int SellMenu_Update(State0206fc2c *self, GameScene0206 *scene) {
    ItemSlotView *view;
    BOOL ok;
    u32 chr;
    int keys;
    if (TalkScreenSub_Update(self, scene)) {
        return 1;
    }
    if (Fade_IsActive(0)) {
        return 0;
    }
    if (ScriptRunner_IsRunning(scene->runner)) {
        return 0;
    }
    if (self->pending) {
        if (self->moneyBefore != GetMoney() || GetMoney() == 1000000000) {
            Item item;
            SellMenu_GetItem(self, self->pendingSlot, &item);
            if (self->pendingCount == -1) {
                item = s_EmptyItem;
            } else {
                item.unk3 -= self->pendingCount;
                if (item.unk3 == 0) {
                    item = s_EmptyItem;
                }
            }
            SellMenu_SetItem(self, self->pendingSlot, &item);
        }
        self->pending = 0;
        SellMenu_RefreshSlots(self);
        self->redraw = 1;
    }
    BottomWindow_Update(&self->window);
    self->pageUp.VCall3();
    self->pageDown.VCall3();
    keys = g_KeysPressed | g_KeysRepeated;
    if (self->dialog == 1) {
        view = &self->slots[self->selected];
        ok = FALSE;
        BOOL cancel = FALSE;
        self->button8470.VCall3();
        self->button84B0.VCall3();
        self->buttons[2].VCall3();
        self->buttons[3].VCall3();
        chr = g_VramFreeOffset >> 5;
        TextRenderer_PrintAt(&self->renderer, chr + 0x30, &TALK_SCREEN(self), 1, 1,
                      s_SellQuantityQuestion[g_GameData->language * 2 - 2]);
        TextRenderer_PrintAt(&self->renderer, chr + 0x4e, &TALK_SCREEN(self), 1, 3,
                      s_SellQuantityQuestion[g_GameData->language * 2 - 1]);
        TextRenderer_PrintAt(&self->renderer, chr + 0x6e, &TALK_SCREEN(self), 0x10, 3, s_Fmt_SellMenu_Update_0, self->count);
        TextRenderer_PrintAt(&self->renderer, chr + 0x74, &TALK_SCREEN(self), 0x16, 3,
                      s_SellQuantityButtons[g_GameData->language * 2 - 2]);
        TextRenderer_PrintAt(&self->renderer, chr + 0x86, &TALK_SCREEN(self), 0x16, 5,
                      s_SellQuantityButtons[g_GameData->language * 2 - 1]);
        if ((keys & 0x40) || (self->button8470.touch.state & 2)) {
            self->count++;
            if (view->item.unk3 < self->count) {
                self->count = view->item.unk3;
            }
            return 0;
        }
        if ((keys & 0x80) || (self->button84B0.touch.state & 2)) {
            self->count--;
            if (self->count < 1) {
                self->count = 1;
            }
            return 0;
        }
        if (g_TouchFlags & 8) {
            u16 x = g_TouchX;
            if (x >= 0xc0 && x < 0xe0 && g_TouchY >= 0x18 && g_TouchY < 0x28) {
                ok = TRUE;
            } else if (x >= 0xc0 && x < 0xe0 && g_TouchY >= 0x28 && g_TouchY < 0x38) {
                cancel = TRUE;
            }
        }
        if ((keys & 1) || ok) {
            u32 value = ItemValue(self, view);
            int total = self->count * value;
            self->pending = 1;
            self->pendingCount = self->count;
            self->pendingSlot = self->selected;
            self->moneyBefore = GetMoney();
            ScriptMgr_RunScript(scene->runner, 0x3a0, total, self->count, 0, 0, 0, 0, 0);
            self->dialog = 0;
        }
        if ((keys & 2) || cancel) {
            self->dialog = 0;
        }
        if (self->dialog == 0) {
            SellMenu_DropSelection(self);
            SellMenu_RefreshSlots(self);
            self->redraw = 1;
            UiPos_SetShown(&self->button8470.pos, 0);
            UiPos_SetShown(&self->button84B0.pos, 0);
            StateMsgArg arg;
            arg.value = (u32)s_Txt_SellMenu60_SellMenu60_0;
            arg.b4 = 0;
            arg.b5 = 0;
            arg.b6 = 0;
            arg.b7 = 0;
            BottomWindow_ShowText(&self->window, arg);
        }
        return 0;
    }
    int handled = SellMenu_HandleKeys(self, scene, keys);
    if (!handled) {
        int page = self->page;
        if (self->pageUp.touch.state == 2) {
            self->page = page <= 0 ? self->level : page - 1;
        }
        if (self->pageDown.touch.state == 2) {
            self->page = self->page >= self->level ? 0 : self->page + 1;
        }
        if (self->page != page) {
            SellMenu_DropSelection(self);
            SellMenu_RefreshSlots(self);
            self->redraw = 1;
        }
        int up = self->pageUp.touch.state & 2 ? 1 : 0;
        int down = self->pageDown.touch.state & 2 ? 1 : 0;
        handled = (up | down) ? 1 : 0;
    }
    if (!handled) {
    if ((g_TouchFlags & 8) && g_TouchX >= 0x30 && g_TouchX <= 0xf0 && g_TouchY >= 0x40 &&
        g_TouchY <= 0xb8) {
        int slot = SellMenu_SlotAt(g_TouchX, g_TouchY);
        if (slot != -1) {
            ItemSlotView *view = &self->slots[slot];
            SellMenu_DropSelection(self);
            self->selected = slot;
            self->holdTimer = 2;
            SellMenu_DrawSlotFrame(self, slot);
            if (_Z12Item_GetNamePK4ItemPc(&view->item, &self->Arr7C5C()->At(0))) {
                StateMsgArg arg;
                arg.value = (u32)&self->Arr7C5C()->At(0);
                arg.b4 = 0;
                arg.b5 = 0;
                arg.b6 = 0;
                arg.b7 = 0;
                BottomWindow_ShowText(&self->window, arg);
            }
            u32 value = ItemValue(self, view);
            switch (self->mode) {
            case 0:
                SellMenu_OpenQuantityDialog(self, scene);
                break;
            case 1:
                SellMenu_SellOne(self, scene, value);
                break;
            case 2:
                SellMenu_SellStack(self, scene, view->item.unk3 * value);
                break;
            }
        } else {
            SellMenu_DropSelection(self);
        }
    }
    self->buttons[0].VCall3();
    self->buttons[1].VCall3();
    self->buttons[2].VCall3();
    self->buttons[3].VCall3();
    if (self->buttons[0].touch.state == 1) {
        self->mode = 0;
        CellSprite_LoadCells(&self->buttons[0], &self->res8324, 4);
        CellSprite_LoadCells(&self->buttons[1], &self->res8324, 1);
        CellSprite_LoadCells(&self->buttons[2], &self->res8324, 2);
    }
    if (self->buttons[1].touch.state == 1) {
        self->mode = 1;
        CellSprite_LoadCells(&self->buttons[0], &self->res8324, 0);
        CellSprite_LoadCells(&self->buttons[1], &self->res8324, 5);
        CellSprite_LoadCells(&self->buttons[2], &self->res8324, 2);
    }
    if (self->buttons[2].touch.state == 1) {
        self->mode = 2;
        CellSprite_LoadCells(&self->buttons[0], &self->res8324, 0);
        CellSprite_LoadCells(&self->buttons[1], &self->res8324, 1);
        CellSprite_LoadCells(&self->buttons[2], &self->res8324, 6);
    }
    if (self->buttons[3].touch.state == 1) {
        SellMenu_Close(self, scene);
        return 1;
    }
    }
    return handled;
}

// 0x02071840
void SellMenu_DrawMain(State0206fc2c *self, int arg) {
    TalkScreenSub_DrawMain(self, arg);
}

/* Draw */
// 0x0207184c
void SellMenu_Draw(State0206fc2c *self) {
    TalkScreenSub_Draw(self);
    BottomWindow_Draw(&self->window);
    self->pageUp.VCall2();
    self->pageDown.VCall2();
    self->button8470.VCall2();
    self->button84B0.VCall2();
    self->cursor.pos.x = self->cursorX << 11;
    self->cursor.pos.y = self->cursorY << 11;
    self->cursor.VCall2();
    if (self->redraw) {
        SellMenu_DrawPage(self);
        self->redraw = 0;
    }
    BOOL loaded = FALSE;
    for (int i = 0; i < NUM_SLOTS; i++) {
        SellMenu_DrawSlotCount(self, i);
        loaded = (loaded | SellMenu_LoadIcon(self, i)) ? TRUE : FALSE;
        IconSpriteView *icon = &self->icons[i];
        SpriteMgr_Add(g_SpriteMgr, 0, 0, &icon->pos, 1);
    }
    if (loaded) {
        Pal_ApplyObjExtBlend(0);
        Pal_MarkObjExtDirty(0);
    }
    self->buttons[0].VCall2();
    self->buttons[1].VCall2();
    self->buttons[2].VCall2();
    self->buttons[3].VCall2();
}

/* VRAM load: the base, the message window, the item grid (BG1 characters and screen), the icons. */
// 0x020719e4
void SellMenu_LoadVram(State0206fc2c *self) {
    TalkScreenSub_VBlank(self);
    BottomWindow_LoadScreen(&self->window);
    DC_FlushRange(self->chars, 0x3000);
    GXS_LoadBG1Char(self->chars, g_MenuTextFirstChr << 5, 0x3000);
    ScreenBuf_Load(&self->bg1Screen, GXS_LoadBG1Scr, 0);
    for (int i = 0; i < NUM_SLOTS; i++) {
        SellMenu_UpdateIcon(self, i);
    }
}

/* Leaves to state 0x48 once `done` is set. */
// 0x02071a64
void SellMenu_Leave(State0206fc2c *self, int arg) {
    if (Fade_IsActive(0)) {
        return;
    }
    if (self->done) {
        StateArg sarg;
        sarg.unk0 = 0;
        StateMachine_ChangeState(self->owner, 0x48, &sarg, 0);
        return;
    }
    TalkScreenSub_PostVBlank(self, arg);
    BottomWindow_ModeVfunc14(&self->window);
}

/* Redraws the page number ("page/pages") and every slot frame and count. */
// 0x02071ad8
void SellMenu_DrawPage(State0206fc2c *self) {
    if (self->level != 0) {
        TextPrinter printer;
        TextPrinter_Construct(&printer, &self->bg1Screen, g_MenuTextFirstChr, self->chars, g_TextStyle);
        TextPrinter_Printf(&printer, 0x1b, 9, s_Txt_SellMenu_DrawPage_0, self->page + 1, self->level + 1);
    }
    for (int i = 0; i < NUM_SLOTS; i++) {
        SellMenu_DrawSlotFrame(self, i);
        SellMenu_DrawSlotCount(self, i);
    }
}

/* Refreshes the slot views from the equipped items and the current rucksack page. */
// 0x02071b84
void SellMenu_RefreshSlots(State0206fc2c *self) {
    for (int i = 0; i < NUM_SLOTS; i++) {
        Item item;
        SellMenu_GetItem(self, i, &item);
        self->slots[i].changed = !Item_Equals(&item, &self->slots[i].item);
        self->slots[i].redraw = item.unk3 != self->slots[i].item.unk3;
        self->slots[i].item = item;
    }
}

}  // extern "C"

/* Local ArrU16Buf<4> (2x2 tiles, vtables vtbl_ArrU16Buf4 / vtbl_ArrU16Buf4_Array), as LocalU16Buf4 in
   src/rucksack_02026db8.cpp. */
struct SellVtBase {
    void *vtable;
    ~SellVtBase() {}
};
struct SellSizeBase : SellVtBase {
    int width;
    int height;
    SellSizeBase(int w, int h) { SizeBase_Construct(this, w, h); }
};
struct SellU16Buffer : SellSizeBase {
    SellU16Buffer(int w, int h) : SellSizeBase(w, h) { vtable = vtbl_LocalU16Buffer; }
};
struct SellU16Buf4 : SellU16Buffer {
    u8 arr[0xC];
    SellU16Buf4() : SellU16Buffer(2, 2) {
        ArrayU16x4_Construct(arr);
        vtable = vtbl_ArrU16Buf4;
        *(void **)arr = vtbl_ArrU16Buf4_Array;
    }
    IArray<u16> *Arr() { return (IArray<u16> *)arr; }
};

extern "C" {
/* Draws the 2x2 frame of a slot (highlighted while the item is picked up). */
// 0x02071c3c
void SellMenu_DrawSlotFrame(State0206fc2c *self, int slot) {
    if (slot == -1) {
        return;
    }
    int i;
    int bank = 0;
    if (slot == self->selected) {
        if (self->holdTimer >= 2) {
            bank = 2;
        } else {
            bank = 1;
        }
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
    SellU16Buf4 frame;
    for (i = 0; i < 4; i++) {
        int chr = i + (self->frameTiles.tile + bank * 4);
        int pal = self->frameTiles.palette;
        u16 v = (chr & 0x3FF) | ((u32)(pal << 28) >> 16);
        frame.Arr()->At(i) = v;
    }
    int y = SellMenu_GetSlotY(slot);
    ScreenBuf_Blit(&self->bg1Screen, &frame, SellMenu_GetSlotX(slot) >> 3, y >> 3);
    IArrayU16_DtorBody(frame.arr);
    SizeBase_Dtor(&frame);
}

/* Draws the two count digits of a slot (blank for counts below 2). */
// 0x02071d88
void SellMenu_DrawSlotCount(State0206fc2c *self, int slot) {
    ItemSlotView *view = &self->slots[slot];
    if (!view->redraw) {
        return;
    }
    int count = view->item.unk3;
    int x = SellMenu_GetSlotX(slot) >> 3;
    int ones;
    int y = (SellMenu_GetSlotY(slot) + 0x10) >> 3;
    int tens = count / 10;
    ones = count % 10;
    if (count > 1) {
        u16 tile;
        if (tens <= 0) {
            tile = 1;
        } else {
            tile = self->digitTiles.Entry(tens);
        }
        TALK_SCREEN(self).At(x, y) = tile;
        TALK_SCREEN(self).At(x + 1, y) = self->digitTiles.Entry(ones);
    } else {
        TALK_SCREEN(self).At(x, y) = 1;
        TALK_SCREEN(self).At(x + 1, y) = 1;
    }
    view->redraw = 0;
}

/* Draws the item icon of a slot into its OBJ tile/palette bank. */
// 0x02071ef4
BOOL SellMenu_LoadIcon(State0206fc2c *self, int slot) {
    ItemSlotView *view = &self->slots[slot];
    if (view->changed && !Item_IsNone(&view->item)) {
        u16 tile = SellMenu_GetIconTile(slot, !view->shown);
        u16 palette = SellMenu_GetIconPalette(slot, !view->shown);
        ItemIcon_Load(view->item.id, view->item.variant, tile, palette, 0);
        return TRUE;
    }
    return FALSE;
}

/* Updates the icon sprite of a slot after SellMenu_LoadIcon (hidden when the slot is empty). */
// 0x02071f90
void SellMenu_UpdateIcon(State0206fc2c *self, int slot) {
    ItemSlotView *view = &self->slots[slot];
    if (!view->changed) {
        return;
    }
    IconSpriteView *icon = &self->icons[slot];
    if (Item_IsNone(&view->item)) {
        UiPos_SetVisible(&icon->pos, 0);
    } else {
        u16 tile = SellMenu_GetIconTile(slot, !view->shown);
        u16 palette = SellMenu_GetIconPalette(slot, !view->shown);
        ItemIcon_SetOam(view->item.id, tile, palette, &icon->pos);
        icon->pos.x = (SellMenu_GetSlotX(slot) + 8) << 8;
        icon->pos.y = (SellMenu_GetSlotY(slot) + 8) << 8;
        icon->pos.unkC = 1;
        UiPos_SetVisible(&icon->pos, 1);
        view->shown = !view->shown;
    }
    view->changed = 0;
}

/* Item of a slot (0..2: equipped tool / items, 3..: the current rucksack page). */
// 0x02072080
BOOL SellMenu_GetItem(State0206fc2c *self, int slot, Item *out) {
    switch (slot) {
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
    if (slot == -1) {
        return FALSE;
    }
    RucksackViewObj view;
    RucksackView_Construct(&view);
    *out = view.items->At(SellMenu_SlotToIndex(self, slot));
    _ZN18ScopedRucksackViewD1Ev(&view);
    return TRUE;
}

/* Stores the item of a slot (see SellMenu_GetItem). */
// 0x0207218c
BOOL SellMenu_SetItem(State0206fc2c *self, int slot, const Item *item) {
    switch (slot) {
    case 0:
        return Player_SetTool(item);
    case 1:
        return Player_SetHeldItem(item);
    case 2:
        return Player_SetAccessory(item);
    }
    if (slot == -1) {
        return FALSE;
    }
    RucksackViewObj view;
    RucksackView_Construct(&view);
    view.items->At(SellMenu_SlotToIndex(self, slot)) = *item;
    _ZN18ScopedRucksackViewD1Ev(&view);
    return TRUE;
}

/* Rucksack index of a page slot (slot >= 3). */
// 0x02072250
int SellMenu_SlotToIndex(State0206fc2c *self, int slot) {
    return self->page * PAGE_SLOTS + (slot - 3);
}

/* x of a slot in pixels. */
// 0x02072268
int SellMenu_GetSlotX(int slot) {
    if (slot < 3) {
        return 0x38;
    }
    return (slot - 3) / 3 * 0x18 + 0x60;
}

/* y of a slot in pixels. */
// 0x02072298
int SellMenu_GetSlotY(int slot) {
    return slot % 3 * 0x20 + 0x60;
}

/* OBJ tile of the icon of a slot (two banks). */
// 0x020722c0
u16 SellMenu_GetIconTile(int slot, BOOL first) {
    return slot * 2 + 0x1B + (first ? 0 : 0x2A);
}

/* OBJ palette of the icon of a slot (two banks). */
// 0x020722e4
u16 SellMenu_GetIconPalette(int slot, BOOL first) {
    return slot + (first ? 0 : 0x15);
}

/* Slot under the touch position (x, y), -1 if none (24x24 cells at s_SellMenuSlotPos). */
// 0x02072300
int SellMenu_SlotAt(u16 x, u16 y) {
    for (u32 i = 0; i < NUM_SLOTS; i++) {
        if (TouchRect(s_SellMenuSlotPos[i].x, s_SellMenuSlotPos[i].y, 0x18, 0x18).Contains(x, y)) {
            return i;
        }
    }
    return -1;
}

/* D-pad / A button handling of the cursor (returns TRUE if a key was used). */
// 0x020723e4
BOOL SellMenu_HandleKeys(State0206fc2c *self, GameScene0206 *scene, u32 keys) {
    BOOL handled = FALSE;
    if (keys & 0x40) {
        self->row--;
        if (self->col == -1) {
            if (self->row < 0) {
                self->row = 3;
            }
        } else {
            if (self->row < 0) {
                self->row = 2;
            }
        }
        handled = TRUE;
    } else if (keys & 0x80) {
        self->row++;
        if (self->col == -1) {
            if (self->row == 4) {
                self->row = 0;
            }
        } else {
            if (self->row == 3) {
                self->row = 0;
            }
        }
        handled = TRUE;
    } else if (keys & 0x20) {
        handled = TRUE;
        if (self->row == 3) {
            self->row = 2;
        }
        self->col--;
        if (self->col < -1) {
            self->col = 6;
        }
    } else if (keys & 0x10) {
        handled = TRUE;
        if (self->row == 3) {
            self->row = 2;
        }
        self->col++;
        if (self->col == 7) {
            self->col = -1;
        }
    }
    int slot = SellMenu_SlotAt(self->cursorX * 8 + 4, self->cursorY * 8);
    if (keys & 2) {
        handled = TRUE;
    }
    if (keys & 1) {
        if (self->col == -1) {
            switch (self->row) {
            case 0:
                self->mode = 0;
                CellSprite_LoadCells(&self->buttons[0], &self->res8324, 4);
                CellSprite_LoadCells(&self->buttons[1], &self->res8324, 1);
                CellSprite_LoadCells(&self->buttons[2], &self->res8324, 2);
                break;
            case 1:
                self->mode = 1;
                CellSprite_LoadCells(&self->buttons[0], &self->res8324, 0);
                CellSprite_LoadCells(&self->buttons[1], &self->res8324, 5);
                CellSprite_LoadCells(&self->buttons[2], &self->res8324, 2);
                break;
            case 2:
                self->mode = 2;
                CellSprite_LoadCells(&self->buttons[0], &self->res8324, 0);
                CellSprite_LoadCells(&self->buttons[1], &self->res8324, 1);
                CellSprite_LoadCells(&self->buttons[2], &self->res8324, 6);
                break;
            case 3:
                SellMenu_Close(self, scene);
                break;
            }
        } else if (slot != -1) {
            ItemSlotView *view = &self->slots[slot];
            SellMenu_DropSelection(self);
            self->selected = slot;
            self->holdTimer = 2;
            SellMenu_DrawSlotFrame(self, slot);
            if (_Z12Item_GetNamePK4ItemPc(&view->item, &self->Arr7C5C()->At(0))) {
                StateMsgArg arg;
                arg.value = (u32)&self->Arr7C5C()->At(0);
                arg.b4 = 0;
                arg.b5 = 0;
                arg.b6 = 0;
                arg.b7 = 0;
                BottomWindow_ShowText(&self->window, arg);
            }
            u32 price = 0;
            u32 value = 0;
            switch (view->item.id) {
            case 0x129:
                price = SellMenu_PriceOf129(self, view->item.variant);
                break;
            case 0x12f:
                price = SellMenu_PriceOf12F(self, view->item.variant);
                break;
            case 0x130:
                price = SellMenu_PriceOf130(self, view->item.variant);
                break;
            case 0x131:
                price = SellMenu_PriceOf131(self, view->item.variant);
                break;
            case 0x132:
                price = SellMenu_PriceOf132(self, view->item.variant);
                break;
            case 0x133:
                price = SellMenu_PriceOf133(self, view->item.variant);
                break;
            case 0x134:
                price = SellMenu_PriceOf134(self, view->item.variant);
                break;
            case 0x135:
                price = SellMenu_PriceOf135(self, view->item.variant);
                break;
            case 0x136:
                price = SellMenu_PriceOf136(self, view->item.variant);
                break;
            case 0x137:
                price = SellMenu_PriceOf137(self, view->item.variant);
                break;
            case 0x138:
                price = SellMenu_PriceOf138(self, view->item.variant);
                break;
            case 0x1f:
                value = 10000;
                break;
            case 0x20:
                value = 1000000;
                break;
            default:
                if (view->item.id >= 0x166 && view->item.id <= 0x178) {
                    price = Item_GetSellPrice(view->item.id) * (view->item.variant + 1);
                } else {
                    int n = view->item.variant + 1;
                    price = n * n * Item_GetSellPrice(view->item.id);
                }
                break;
            }
            if (view->item.id != 0x1f && view->item.id != 0x20) {
                u32 high = price + price / 2;
                value = Rand_Range(price + price / 10, high + high / 10);
            }
            switch (self->mode) {
            case 0:
                SellMenu_OpenQuantityDialog(self, scene);
                break;
            case 1:
                SellMenu_SellOne(self, scene, value);
                break;
            case 2:
                SellMenu_SellStack(self, scene, view->item.unk3 * value);
                break;
            }
        }
        handled = TRUE;
    }
    if (self->col == -1) {
        self->cursorX = 2;
        self->cursorY = self->row * 3 + 0xd;
    } else if (self->col == 0) {
        self->cursorX = 8;
        self->cursorY = self->row * 4 + 0xd;
    } else {
        self->cursorX = self->col * 3 + 10;
        self->cursorY = self->row * 4 + 0xd;
    }
    return handled;
}

// 0x02072a00
void SellMenu_OpenQuantityDialog(State0206fc2c *self, GameScene0206 *scene) {
    if (self->selected == -1) {
        return;
    }
    Item *item = &self->slots[self->selected].item;
    if (item->unk3 <= 1) {
        return;
    }
    if (Item_IsCursed(item)) {
        ScriptMgr_RunScript(scene->runner, 0x39e, 0, 0, 0, 0, 0, 0, 0);
        return;
    }
    StateMsgArg arg;
    arg.value = (u32)s_Txt_SellMenu60_SellMenu60_0;
    arg.b4 = 0;
    arg.b5 = 0;
    arg.b6 = 1;
    arg.b7 = 0;
    BottomWindow_ShowText(&self->window, arg);
    UiPos_SetShown(&self->button8470.pos, 1);
    UiPos_SetShown(&self->button84B0.pos, 1);
    self->dialog = 1;
    self->count = 1;
}

// 0x02072af4
void SellMenu_SellOne(State0206fc2c *self, GameScene0206 *scene, int arg) {
    if (self->selected == -1) {
        return;
    }
    Item *item = &self->slots[self->selected].item;
    if (item->unk3 <= 0) {
        return;
    }
    if (Item_IsCursed(item)) {
        ScriptMgr_RunScript(scene->runner, 0x39e, 0, 0, 0, 0, 0, 0, 0);
        return;
    }
    self->pending = 1;
    self->pendingCount = 1;
    self->pendingSlot = self->selected;
    self->moneyBefore = GetMoney();
    ScriptMgr_RunScript(scene->runner, 0x39c, arg, 0, 0, 0, 0, 0, 0);
}

// 0x02072bd8
void SellMenu_SellStack(State0206fc2c *self, GameScene0206 *scene, int arg) {
    if (self->selected == -1) {
        return;
    }
    Item *item = &self->slots[self->selected].item;
    if (Item_IsCursed(item)) {
        ScriptMgr_RunScript(scene->runner, 0x39e, 0, 0, 0, 0, 0, 0, 0);
        return;
    }
    self->pending = 1;
    self->pendingCount = -1;
    self->pendingSlot = self->selected;
    self->moneyBefore = GetMoney();
    ScriptMgr_RunScript(scene->runner, 0x39d, arg, item->id, item->unk3, 0, 0, 0, 0);
}

// 0x02072cc0
void SellMenu_Close(State0206fc2c *self, GameScene0206 *scene) {
    self->done = 1;
    Fade_Start(6, 1, 1);
    Fade_Start(6, 1, 0);
}

// 0x02072cf0
u32 SellMenu_PriceOf12F(State0206fc2c *self, int i) {
    return s_SellPrice_Item12F[i];
}

// 0x02072d00
u32 SellMenu_PriceOf129(State0206fc2c *self, int i) {
    return s_SellPrice_Item129[i];
}

// 0x02072d10
u32 SellMenu_PriceOf130(State0206fc2c *self, int i) {
    return s_SellPrice_Item130[i];
}

// 0x02072d20
u32 SellMenu_PriceOf131(State0206fc2c *self, int i) {
    return s_SellPrice_Item131[i];
}

// 0x02072d30
u32 SellMenu_PriceOf132(State0206fc2c *self, int i) {
    return s_SellPrice_Item132[i];
}

// 0x02072d40
u32 SellMenu_PriceOf133(State0206fc2c *self, int i) {
    return s_SellPrice_Item133[i];
}

// 0x02072d50
u32 SellMenu_PriceOf134(State0206fc2c *self, int i) {
    return s_SellPrice_Item134[i];
}

// 0x02072d60
u32 SellMenu_PriceOf135(State0206fc2c *self, int i) {
    return s_SellPrice_Item135[i];
}

// 0x02072d70
u32 SellMenu_PriceOf136(State0206fc2c *self, int i) {
    return s_SellPrice_Item136[i];
}

// 0x02072d80
u32 SellMenu_PriceOf137(State0206fc2c *self, int i) {
    return s_SellPrice_Item137[i];
}

// 0x02072d90
u32 SellMenu_PriceOf138(State0206fc2c *self, int i) {
    return s_SellPrice_Item138[i];
}

/* D0 of the BgTileRef with vtable vtbl_BgTileRef0218689c. */
// 0x02072da0
void *BgTileRef0218689c_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

/* D0 of the BgTileRef with vtable vtbl_BgTileRef0218688c. */
// 0x02072db4
void *BgTileRef0218688c_DeletingDtor(void *self) {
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
void SellMenu_Dtor(void);
void SellMenu_DeletingDtor(void);
void SellMenu_Update(void);
void SellMenu_Draw(void);
void SellMenu_DrawMain(void);
void SellMenu_LoadVram(void);
void SellMenu_Leave(void);
void State_DefaultOnNewDay(void);
void State_DefaultVfunc20(void);
void State_DefaultVfunc24(void);
void TalkState_OnMessage(void);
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
void BgTileRef0218688c_Dtor(void);
void BgTileRef0218688c_DeletingDtor(void);
void BgTileRef0218689c_Dtor(void);
void BgTileRef0218689c_DeletingDtor(void);
void BottomWindow_Dtor(void);
void BottomWindow_DeletingDtor(void);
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
void ConsObj_Dtor(void);
void ConsObj_DeletingDtor(void);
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
void HeapArrayU16_Dtor(void);
void HeapArrayU16_DeletingDtor(void);
void _ZN9HeapArrayItE5BeginEv(void);
void _ZNK9HeapArrayItE5BeginEv(void);
void _ZN9HeapArrayItE3EndEv(void);
void _ZNK9HeapArrayItE3EndEv(void);
void _ZNK9HeapArrayItE4SizeEv(void);
void _ZN9HeapArrayItE2AtEi(void);
void _ZNK9HeapArrayItE2AtEi(void);
void _ZNK9HeapArrayItE6OffsetEv(void);
void Vt02174c8c_Dtor(void);
void Vt02174c8c_DeletingDtor(void);
void SizeBase_VDtor(void);
void SizeBase_DeletingDtor(void);
void RectObj_Dtor(void);
void RectObj_DeletingDtor(void);
void BufRect_Dtor(void);
void BufRect_DeletingDtor(void);
extern char s_Txt_SellMenu60_SellMenu60_1_DE[];
extern char s_Txt_SellMenu60_SellMenu60_1_EN[];
extern char s_Txt_SellMenu60_SellMenu60_2_IT[];
extern char s_Txt_SellMenu60_SellMenu60_2_ES[];
extern char s_Txt_SellMenu60_SellMenu60_2_EN[];
extern char s_Txt_SellMenu60_SellMenu60_2_FR[];
extern char s_Txt_SellMenu_Update_0_0[];
extern char s_Txt_SellMenu_Update_0_1[];
extern char s_Txt_SellMenu_Update_0_2[];
extern char s_Txt_SellMenu_Update_0_3[];
extern char s_Txt_SellMenu_Update_0_4[];
extern char s_Txt_SellMenu_Update_0_5[];
extern char s_Txt_SellMenu_Update_0_6[];
extern char s_Txt_SellMenu_Update_0_7[];
extern char s_Txt_SellMenu_Update_0_8[];
extern char s_Txt_SellMenu_Update_0_9[];
extern char s_Txt_SellMenu_Update_1_0[];
extern char s_Txt_SellMenu_Update_1_1[];
extern char s_Txt_SellMenu_Update_1_2[];
extern char s_Txt_SellMenu_Update_1_3[];
extern char s_Txt_SellMenu_Update_1_4[];
extern char s_Txt_SellMenu_Update_1_5[];
extern char s_Txt_SellMenu_Update_1_6[];
extern char s_Txt_SellMenu_Update_1_7[];
extern char s_Txt_SellMenu_Update_1_8[];
extern char s_Txt_SellMenu_Update_1_9[];
#pragma explicit_zero_data on
/* Top-left corner in pixels of each of the 21 rucksack cells. */
extern const SlotCell s_SellMenuSlotPos[] = {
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
};
/* Sell price in G of an item by its level (Item::variant); one table per item id with several levels. */
extern const u32 s_SellPrice_Item12F[] = {
        0,   500,  1000,  1500,  2500,  5000, 25000, 25000,
};
extern const u32 s_SellPrice_Item129[] = {
         0, 150000,
};
extern const u32 s_SellPrice_Item130[] = {
         0, 200000, 350000, 600000,
};
extern const u32 s_SellPrice_Item131[] = {
         0, 250000, 450000, 700000,
};
extern const u32 s_SellPrice_Item132[] = {
         0, 150000,
};
extern const u32 s_SellPrice_Item133[] = {
         0, 150000, 250000, 400000,
};
extern const u32 s_SellPrice_Item134[] = {
         0,  25000,  50000, 150000,
};
extern const u32 s_SellPrice_Item135[] = {
         0,  25000,  50000, 150000,
};
extern const u32 s_SellPrice_Item136[] = {
         0, 150000,
};
extern const u32 s_SellPrice_Item137[] = {
         0, 100000, 250000, 400000,
};
extern const u32 s_SellPrice_Item138[] = {
         0, 100000, 250000, 400000,
};
/* Eight {x, y} pairs with no symbol of their own in the code. */
extern const SlotCell data_0214f410[] = {
    { 32, 24 },
    { 24, 24 },
    { 92, 92 },
    { 52, 16 },
    {  8, 16 },
    { 16, 96 },
    { 96, 56 },
    {  4,  4 },
};
extern const U8Table<4> s_SellMenu60_SellMenu60_0 = { {
    0, 0, 0, 0,
} };
u32 data_0218672c[] = {
    0xffff0000, 0x00000002, 0x00000000, 0x00000003, 0x00000004, 0x00000014,
};
/* Equipment abbreviation and "Rucksack" by language (GameData::language - 1). */
const char *s_SellEquipLabels[] = {
    s_Txt_SellMenu60_SellMenu60_1_EN, s_Txt_SellMenu60_SellMenu60_1_EN,
    s_Txt_SellMenu60_SellMenu60_1_DE, s_Txt_SellMenu60_SellMenu60_1_EN,
    s_Txt_SellMenu60_SellMenu60_1_EN,
};
const char *s_SellRucksackLabels[] = {
    s_Txt_SellMenu60_SellMenu60_2_EN, s_Txt_SellMenu60_SellMenu60_2_FR,
    s_Txt_SellMenu60_SellMenu60_2_EN, s_Txt_SellMenu60_SellMenu60_2_IT,
    s_Txt_SellMenu60_SellMenu60_2_ES,
};
/* Two lines per language (index language * 2 - 2 and - 1); the buttons below likewise. */
const char *s_SellQuantityQuestion[] = {
    s_Txt_SellMenu_Update_0_0, s_Txt_SellMenu_Update_0_1, s_Txt_SellMenu_Update_0_2,
    s_Txt_SellMenu_Update_0_3, s_Txt_SellMenu_Update_0_4, s_Txt_SellMenu_Update_0_5,
    s_Txt_SellMenu_Update_0_6, s_Txt_SellMenu_Update_0_7, s_Txt_SellMenu_Update_0_8,
    s_Txt_SellMenu_Update_0_9,
};
const char *s_SellQuantityButtons[] = {
                   s_Txt_SellMenu_Update_1_0,                s_Txt_SellMenu_Update_1_1,
                   s_Txt_SellMenu_Update_1_2,                s_Txt_SellMenu_Update_1_3,
                   s_Txt_SellMenu_Update_1_4,                s_Txt_SellMenu_Update_1_5,
                   s_Txt_SellMenu_Update_1_6,                s_Txt_SellMenu_Update_1_7,
                   s_Txt_SellMenu_Update_1_8,                s_Txt_SellMenu_Update_1_9,
                                        NULL,                                     NULL,
                (const char *)TouchRect_Dtor,     (const char *)TouchRect_DeletingDtor,
                                        NULL,                                     NULL,
            (const char *)_ZN2vt7U16Buf4D1Ev,         (const char *)_ZN2vt7U16Buf4D0Ev,
          (const char *)_ZN2vt7U16Buf43PtrEi,      (const char *)_ZNK2vt7U16Buf43PtrEi,
         (const char *)_ZN2vt7U16Buf44DataEv,     (const char *)_ZNK2vt7U16Buf44DataEv,
    (const char *)_ZNK2vt7U16Buf48ByteSizeEv,                                     NULL,
                                        NULL,   (const char *)_ZThn12_N2vt7U16Buf4D1Ev,
      (const char *)_ZThn12_N2vt7U16Buf4D0Ev,   (const char *)_ZN5ArrayItLi4EE5BeginEv,
     (const char *)_ZNK5ArrayItLi4EE5BeginEv,     (const char *)_ZN5ArrayItLi4EE3EndEv,
       (const char *)_ZNK5ArrayItLi4EE3EndEv,   (const char *)_ZNK5ArrayItLi4EE4SizeEv,
         (const char *)_ZN5ArrayItLi4EE2AtEi,     (const char *)_ZNK5ArrayItLi4EE2AtEi,
    (const char *)_ZNK5ArrayItLi4EE6OffsetEv,                                     NULL,
                                        NULL,
};
void *vtbl_SellMenu[] = {
    (void *)SellMenu_Dtor, (void *)SellMenu_DeletingDtor, (void *)SellMenu_Update,
    (void *)SellMenu_Draw, (void *)SellMenu_DrawMain, (void *)SellMenu_LoadVram,
    (void *)SellMenu_Leave, (void *)State_DefaultOnNewDay, (void *)State_DefaultVfunc20,
    (void *)State_DefaultVfunc24, (void *)TalkState_OnMessage, NULL,
    NULL, (void *)ArrayU8x92_Dtor, (void *)ArrayU8x92_DeletingDtor,
    (void *)_ZN5ArrayIhLi92EE5BeginEv, (void *)_ZNK5ArrayIhLi92EE5BeginEv, (void *)_ZN5ArrayIhLi92EE3EndEv,
    (void *)_ZNK5ArrayIhLi92EE3EndEv, (void *)_ZNK5ArrayIhLi92EE4SizeEv, (void *)_ZN5ArrayIhLi92EE2AtEi,
    (void *)_ZNK5ArrayIhLi92EE2AtEi, (void *)_ZNK5ArrayIhLi92EE6OffsetEv, NULL,
    NULL,
};
void *vtbl_BgTileRef0218688c[] = {
    (void *)BgTileRef0218688c_Dtor, (void *)BgTileRef0218688c_DeletingDtor, NULL,
    NULL,
};
void *vtbl_BgTileRef0218689c[] = {
    (void *)BgTileRef0218689c_Dtor, (void *)BgTileRef0218689c_DeletingDtor, NULL,
    NULL, (void *)BottomWindow_Dtor, (void *)BottomWindow_DeletingDtor,
    NULL, NULL, (void *)_ZN2vt9U16Buf768D1Ev,
    (void *)_ZN2vt9U16Buf768D0Ev, (void *)_ZN2vt9U16Buf7683PtrEi, (void *)_ZNK2vt9U16Buf7683PtrEi,
    (void *)_ZN2vt9U16Buf7684DataEv, (void *)_ZNK2vt9U16Buf7684DataEv, (void *)_ZNK2vt9U16Buf7688ByteSizeEv,
    NULL, NULL, (void *)_ZThn12_N2vt9U16Buf768D1Ev,
    (void *)_ZThn12_N2vt9U16Buf768D0Ev, (void *)_ZN5ArrayItLi768EE5BeginEv, (void *)_ZNK5ArrayItLi768EE5BeginEv,
    (void *)_ZN5ArrayItLi768EE3EndEv, (void *)_ZNK5ArrayItLi768EE3EndEv, (void *)_ZNK5ArrayItLi768EE4SizeEv,
    (void *)_ZN5ArrayItLi768EE2AtEi, (void *)_ZNK5ArrayItLi768EE2AtEi, (void *)_ZNK5ArrayItLi768EE6OffsetEv,
    NULL, NULL, (void *)ConsObj_Dtor,
    (void *)ConsObj_DeletingDtor, NULL, NULL,
    (void *)_ZN2vt12UiMenuButtonD1Ev, (void *)_ZN2vt12UiMenuButtonD0Ev, (void *)_ZN12UiButtonBase4DrawEv,
    (void *)_ZN12UiButtonBase6UpdateEv, (void *)_ZN12UiButtonBase7VFunc10Ev, NULL,
    NULL, (void *)_ZThn48_N2vt12UiMenuButtonD1Ev, (void *)_ZThn48_N2vt12UiMenuButtonD0Ev,
    NULL, NULL, (void *)_ZN12UiButtonBaseD1Ev,
    (void *)_ZN12UiButtonBaseD0Ev, (void *)_ZN12UiButtonBase4DrawEv, (void *)_ZN12UiButtonBase6UpdateEv,
    (void *)_ZN12UiButtonBase7VFunc10Ev, NULL, NULL,
    (void *)_ZThn48_N12UiButtonBaseD1Ev, (void *)_ZThn48_N12UiButtonBaseD0Ev, NULL,
    NULL, (void *)_ZN11UiTouchBaseD1Ev, (void *)_ZN11UiTouchBaseD0Ev,
    NULL, NULL, (void *)ScreenBuf_Dtor,
    (void *)ScreenBuf_DeletingDtor, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL, (void *)HeapArrayU8_Dtor,
    (void *)HeapArrayU8_DeletingDtor, (void *)HeapArrayU8_Begin, (void *)HeapArrayU8_BeginConst,
    (void *)HeapArrayU8_End, (void *)HeapArrayU8_EndConst, (void *)HeapArrayU8_Size,
    (void *)HeapArrayU8_At, (void *)HeapArrayU8_AtConst, (void *)HeapArrayU8_Offset,
    NULL, NULL, (void *)Vt02174868_Dtor,
    (void *)Vt02174868_DeletingDtor, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    (void *)BufRectSrc_Dtor, (void *)BufRectSrc_DeletingDtor, (void *)BufRect_Index,
    NULL, NULL, (void *)BufRectDst_Dtor,
    (void *)BufRectDst_DeletingDtor, (void *)BufRect_Index, NULL,
    NULL, (void *)ArrayU16x4_Dtor, (void *)ArrayU16x4_DeletingDtor,
    (void *)_ZN5ArrayItLi4EE5BeginEv, (void *)_ZNK5ArrayItLi4EE5BeginEv, (void *)_ZN5ArrayItLi4EE3EndEv,
    (void *)_ZNK5ArrayItLi4EE3EndEv, (void *)_ZNK5ArrayItLi4EE4SizeEv, (void *)_ZN5ArrayItLi4EE2AtEi,
    (void *)_ZNK5ArrayItLi4EE2AtEi, (void *)_ZNK5ArrayItLi4EE6OffsetEv, NULL,
    NULL, (void *)ArrayU16x768_Dtor, (void *)ArrayU16x768_DeletingDtor,
    (void *)_ZN5ArrayItLi768EE5BeginEv, (void *)_ZNK5ArrayItLi768EE5BeginEv, (void *)_ZN5ArrayItLi768EE3EndEv,
    (void *)_ZNK5ArrayItLi768EE3EndEv, (void *)_ZNK5ArrayItLi768EE4SizeEv, (void *)_ZN5ArrayItLi768EE2AtEi,
    (void *)_ZNK5ArrayItLi768EE2AtEi, (void *)_ZNK5ArrayItLi768EE6OffsetEv, NULL,
    NULL, (void *)HeapArrayU16_Dtor, (void *)HeapArrayU16_DeletingDtor,
    (void *)_ZN9HeapArrayItE5BeginEv, (void *)_ZNK9HeapArrayItE5BeginEv, (void *)_ZN9HeapArrayItE3EndEv,
    (void *)_ZNK9HeapArrayItE3EndEv, (void *)_ZNK9HeapArrayItE4SizeEv, (void *)_ZN9HeapArrayItE2AtEi,
    (void *)_ZNK9HeapArrayItE2AtEi, (void *)_ZNK9HeapArrayItE6OffsetEv, NULL,
    NULL, (void *)Vt02174c8c_Dtor, (void *)Vt02174c8c_DeletingDtor,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, (void *)SizeBase_VDtor, (void *)SizeBase_DeletingDtor,
    NULL, NULL, NULL,
    NULL, (void *)RectObj_Dtor, (void *)RectObj_DeletingDtor,
    (void *)0x1, NULL, NULL,
    NULL, NULL, (void *)BufRect_Dtor,
    (void *)BufRect_DeletingDtor, (void *)BufRect_Index,
};
char s_Txt_SellMenu60_SellMenu60_1_DE[] = "AR";
char s_Txt_SellMenu60_SellMenu60_1_EN[] = "EQ";
char s_Txt_SellMenu60_SellMenu60_2_IT[] = "Zaino";
char s_Txt_SellMenu60_SellMenu60_2_ES[] = "Mochila";
char s_Txt_SellMenu60_SellMenu60_2_EN[] = "Rucksack";
char s_Txt_SellMenu60_SellMenu60_2_FR[] = "Sac \xbc dos";
char s_Txt_SellMenu60_SellMenu60_0[] = "";
char s_Txt_SellMenu_Update_0_0[] = "How many do you";
char s_Txt_SellMenu_Update_0_1[] = "want to sell?";
char s_Txt_SellMenu_Update_0_2[] = "Combien veux-tu";
char s_Txt_SellMenu_Update_0_3[] = "en vendre ?";
char s_Txt_SellMenu_Update_0_4[] = "Wie viel willst";
char s_Txt_SellMenu_Update_0_5[] = "du verkaufen?";
char s_Txt_SellMenu_Update_0_6[] = "Quale quantit\xbc";
char s_Txt_SellMenu_Update_0_7[] = "vuoi vendere?";
char s_Txt_SellMenu_Update_0_8[] = "\xd3Qu\xc2 cantidad";
char s_Txt_SellMenu_Update_0_9[] = "quieres vender?";
char s_Txt_SellMenu_Update_1_0[] = "Sell";
char s_Txt_SellMenu_Update_1_1[] = "Cancel";
char s_Txt_SellMenu_Update_1_2[] = "Vendre";
char s_Txt_SellMenu_Update_1_3[] = "Annuler";
char s_Txt_SellMenu_Update_1_4[] = "Verkaufen";
char s_Txt_SellMenu_Update_1_5[] = "Abbruch";
char s_Txt_SellMenu_Update_1_6[] = "Vendi";
char s_Txt_SellMenu_Update_1_7[] = "Annulla";
char s_Txt_SellMenu_Update_1_8[] = "Vender";
char s_Txt_SellMenu_Update_1_9[] = "Cancelar";
char s_Fmt_SellMenu_Update_0[] = "%3d";
char s_Txt_SellMenu_DrawPage_0[] = "%d/%d";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
