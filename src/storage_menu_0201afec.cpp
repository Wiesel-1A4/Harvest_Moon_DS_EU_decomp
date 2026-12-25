/*
 * _ZN11StoreMenu61C1EP12StateMachinei (0x0201AFEC) [UX] draft: the storage menu (states 0x60..0x64) as a real C++
 * constructor in the SellMenu60 pattern (src/sell_menu_0206fc2c.cpp draft): base StoreBase61
 * (MenuState_Construct(self, owner, id, 2) + vptr vtbl_StorageMenu), then the members' inline
 * constructors in member order (message window, level..done init list, page buttons, two
 * ConstructAt2 sprites, tile refs, three touch buttons, cursor, cells, 39 icons, 39 slots, the
 * storage view slot (placement new in the body), two glyph areas, four U16Buf<768> screens without
 * the inline Array ctor, the name buffer), then the body.
 * Compiles to _ZN11StoreMenu61C1EP12StateMachinei (rename to _ZN11StoreMenu61C1EP12StateMachinei; the caller in
 * src/state_machine_02001fe4.cpp declares it void(void *, StateMachine *, int)).
 * Status (helper UXA): 96.8 %, adiff 47 of 1049 lines, same size (1049 instructions); every
 * instruction and register agrees except the chrSize/palSize pair (fixed with u32), what is left is
 * schedule only: the last screen's vt+0x2c store vs the name-buffer vptr store, the
 * MIi_CpuCopyFast `mov r2, r4` slot, the ScreenBuf_CopyFrom arguments interleaved with the first
 * BG1CNT writes in the ROM, the glyph-buffer field stores and the `lsl r6, r7, #5` (ROM after the
 * At(0) vcall). Block limits 60..124 and cc_nopress/nopost: no T or pass gives the ROM.
 * [HX] helper HXB: 98.7 %, adiff 24 (= 5 real spots + pool-word spellings). The `lsl r6, r7, #5` (chr << 5
 * CSE temp) now after the At(0) vcall as in the ROM: GXS_LoadBG1Char called through an inline wrapper
 * StUpload1(p, ofs, sz) - inline arguments are evaluated (At(0) vcall first) before the body's call.
 * Left: (a) last screen arr vptr / name vptr (ROM pass-1 order `ldr vt1; [add c000]; str vt1; ldr vt2`
 * = address of the name store selected before its value; ~15 forms + dead-double splits: no change);
 * (b) glyphs1 `add r6, sp, #0xb8` before the field stores and the TextPrinter `str r0, [sp]` slot.
 * The pool words shown as `data_X+-0x20` / `+0x20` / `s_TabTiles+0x460` are the twice-used
 * addresses written as offsets of their neighbours (globals_data.md [TL]); same values.
 */

#include "game/StorageMenu.h"
#include "game/TextPrinter.h"
#include "game/ConsObj.h"
#include "game/GameData.h"
#include "game/StateMachine.h"
#include "game/PlacementNew.h"
#include "game/data_table.h"

extern "C" {
extern char vtbl_StorageMenu[];
extern char vtbl_ArrayU8_92[];
extern char vtbl_BgTileRef02177f30[];
extern char vtbl_BgTileRef02177f40[];
extern char vtbl_MenuButton[];
extern char vtbl_MenuButton_Touch[];
extern char vtbl_HeapArrayU8[];
extern char vtbl_LocalU16Buffer[];
extern char _ZTV15UiTouchButtonUp[];
extern char _ZTV17UiTouchButtonDown[];
extern char _ZTVN2vt9U16Buf768E[];
extern const Item s_EmptyItem;
extern const ArgWords s_StorageEmptyMsgArg;
extern const char *const s_StorageRucksackLabels[];
extern const char *const s_StorageEquipLabels[];
extern const void *const s_WindowFrameTemplates[];
extern const char s_StoreMenu61_StoreMenu61_3[];
extern const char s_EmptyString[];
extern char s_Txt_StoreMenu61_StoreMenu61_0[];
extern char s_Txt_StoreMenu61_StoreMenu61_FR[];
extern char s_Txt_StoreMenu61_StoreMenu61_1_FR[];
extern char s_Txt_StoreMenu61_StoreMenu61_2_FR[];
extern char s_Txt_StoreMenu61_StoreMenu61_3_FR[];
extern char s_Txt_StoreMenu61_StoreMenu61_DE[];
extern char s_Txt_StoreMenu61_StoreMenu61_1_DE[];
extern char s_Txt_StoreMenu61_StoreMenu61_2_DE[];
extern char s_Txt_StoreMenu61_StoreMenu61_3_DE[];
extern char s_Txt_StoreMenu61_StoreMenu61_IT[];
extern char s_Txt_StoreMenu61_StoreMenu61_1_IT[];
extern char s_Txt_StoreMenu61_StoreMenu61_2_IT[];
extern char s_Txt_StoreMenu61_StoreMenu61_3_IT[];
extern char s_Txt_StoreMenu61_StoreMenu61_ES[];
extern char s_Txt_StoreMenu61_StoreMenu61_1_ES[];
extern char s_Txt_StoreMenu61_StoreMenu61_2_ES[];
extern char s_Txt_StoreMenu61_StoreMenu61_3_ES[];
extern char s_Txt_StoreMenu61_StoreMenu61_EN[];
extern char s_Txt_StoreMenu61_StoreMenu61_1_EN[];
extern char s_Txt_StoreMenu61_StoreMenu61_2_EN[];
extern char s_Txt_StoreMenu61_StoreMenu61_3_EN[];
extern const u32 s_CookConfirm_Redraw_0; /* const: TextPrinter outgoing-argument store not ordered behind the chr load ([MX]) */
extern char g_TextStyle[];
extern char s_TalkCells[];
extern char s_RucksackBg1Chars[];
extern char s_TabPalette2[];
extern char s_CardListCells[];
extern char s_TabTiles[];
extern char s_TabTiles_FR[];
extern GameData *g_GameData;

MenuState *MenuState_Construct(MenuState *self, StateMachine *owner, int id, int screen);
void BottomWindow_Construct(void *self);
int BottomWindow_ShowText(void *box, const ArgWords *arg);
ButtonSpriteView *UiButtonSprite_ConstructAt(ButtonSpriteView *self, int a1, int a2, int a3, int x, int y);
void UiButtonSprite_ConstructAt2(void *self, int a1, int a2, int a3, int x, int y);
void *__cxa_vec_ctor(void *array, u32 count, u32 size, void *ctor, void *dtor);
void _ZN12UiIconSpriteD1Ev(void *self);
void SizeBase_Construct(void *self, int width, int height);
void ArrayU16x768_Construct(void *self);
void ScreenBuf_CopyFrom(void *self, const void *src);
void BgChar_LoadSolid(void (*load)(const void *, u32, u32), int a1, int a2, int a3);
void Pal_LoadBg(const void *src, int a1, int size, int a3);
void CellSprite_SetAnimation(void *self, void *cells, int a2, int a3);
void MIi_CpuCopyFast(const void *src, void *dst, u32 size);
void DC_FlushRange(const void *p, u32 size);
void *_Znam(u32 size);
void MainScreen_InitDisplay(void);
void GX_LoadBG0Char(const void *src, u32 offset, u32 size);
void GX_LoadBG1Char(const void *src, u32 offset, u32 size);
void GXS_LoadBG1Char(const void *src, u32 offset, u32 size);
void Fade_Start(int a0, int a1, int a2);
void StorageMenu_RefreshRucksackSlots(void *self);
void StorageMenu_RefreshStorageSlots(void *self);
ItemViewObj *ToolBoxView_Construct(ItemViewObj *self);
ItemViewObj *ShelfView_Construct(ItemViewObj *self);
ItemViewObj *FridgeView_Construct(ItemViewObj *self);
ItemViewObj *BeautyBoxView_Construct(ItemViewObj *self);
}

#define ST_REG_DB_BG1CNT (*(vu16 *)0x0400100a)
#define ST_REG_BG0CNT (*(vu16 *)0x04000008)
#define ST_REG_BG1CNT (*(vu16 *)0x0400000a)
#define ST_CELLS (s_TabPalette2 + 0x20)

struct StoreBase61 {
    void *vtable;
    u8 rest[0x23B0];

    StoreBase61(StateMachine *owner, int id) {
        MenuState_Construct((MenuState *)this, owner, id, 2);
        vtable = vtbl_StorageMenu;
    }
};

struct StoreWindow61 {
    u8 raw[0x1D98];
    StoreWindow61() { BottomWindow_Construct(this); }
};

/* Page button: ConstructAt(id, 0, 0, 0xF8, y), touch (-8, ty, 16, 16), PageButton vtables, y. */
#define ST_PAGE_BUTTON(NAME, ID, PY, TY, VT0, VT30, VA, VB)                 \
    struct NAME {                                                          \
        u8 raw[0x44];                                                      \
        NAME() {                                                           \
            UiButtonY *p = (UiButtonY *)this;                              \
            UiButtonSprite_ConstructAt(p, ID, 0, 0, 0xf8, PY);             \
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
ST_PAGE_BUTTON(StorePageUp61, 0x18, 0x50, -0x10, (_ZTV15UiTouchButtonUp + 0x8), (_ZTV15UiTouchButtonUp + 0x24), this, this)
ST_PAGE_BUTTON(StorePageDown61, 0x19, 0xb0, 0, (_ZTV17UiTouchButtonDown + 0x8), (_ZTV17UiTouchButtonDown + 0x24), p, p)

struct StoreSprite61 {
    u8 raw[0x30];
    StoreSprite61(int y) { UiButtonSprite_ConstructAt2(this, 0x18, 0, 0, 0xf8, y); }
};

struct StoreTiles61 {
    void *vtable;
    int tile;
    int palette;
    StoreTiles61(void *vt, int t, int p) : vtable(vt), tile(t), palette(p) {}
};

/* Touch button: ConstructAt(0, 0, A3, x, y), touch (tx, ty, w, h), UiButtonBase and UiTouchButton vtables. */
#define ST_BUTTON(NAME, A3, PX, PY, TX, TY, TW, TH, V)                      \
    struct NAME {                                                          \
        u8 raw[0x40];                                                      \
        NAME() {                                                           \
            UiButton *p = (UiButton *)this;                                \
            UiButtonSprite_ConstructAt(p, 0, 0, A3, PX, PY);               \
            p->touch.vtable = (_ZTV11UiTouchBase + 0x8);                   \
            p->touch.x = TX;                                               \
            p->touch.y = TY;                                               \
            p->touch.w = TW;                                               \
            p->touch.h = TH;                                               \
            p->touch.state = 0;                                            \
            *(void **)V = (_ZTV12UiButtonBase + 0x8);                      \
            p->touch.vtable = (_ZTV12UiButtonBase + 0x24);                 \
            *(void **)V = (_ZTV13UiTouchButton + 0x8);                     \
            p->touch.vtable = (_ZTV13UiTouchButton + 0x24);                \
        }                                                                  \
    };
ST_BUTTON(StoreButtonA61, 1, 0x10, 0x84, -0x10, -0xc, 0x20, 0x18, this)
ST_BUTTON(StoreButtonB61, 1, 0x10, 0x9c, -0x10, -0xc, 0x20, 0x18, p)
ST_BUTTON(StoreButtonC61, 1, 0x10, 0xb4, -0x10, -0xc, 0x20, 0x18, this)

/* Cursor: base-part button only. */
struct StoreCursor61 {
    u8 raw[0x40];
    StoreCursor61() {
        UiButton *p = (UiButton *)this;
        UiButtonSprite_ConstructAt(p, 0, 0, 0, 0, 0);
        p->touch.vtable = (_ZTV11UiTouchBase + 0x8);
        p->touch.x = -0x10;
        p->touch.y = -4;
        p->touch.w = 0x10;
        p->touch.h = 0x10;
        p->touch.state = 0;
        *(void **)this = (_ZTV12UiButtonBase + 0x8);
        p->touch.vtable = (_ZTV12UiButtonBase + 0x24);
    }
};

struct StoreCells61 {
    ConsObj obj;
    StoreCells61() { ConsObj_Construct(&obj); }
};

struct StoreIcons61 {
    u32 raw[39][7];
    StoreIcons61() {
        __cxa_vec_ctor(raw, 39, 0x1c, (void *)UiIconSprite_Construct, (void *)_ZN12UiIconSpriteD1Ev);
    }
};

struct StoreSlot61 {
    Item item;
    u8 changed;
    u8 redraw;
    u8 shown;
    u8 pad7;
    StoreSlot61(Item i = s_EmptyItem) : item(i), changed(0), redraw(0), shown(0) {}
};

struct StoreRawU16Buf768 {
    void *vtable;
    int width;
    int height;
    struct { void *vtable; u16 m[768]; } arr;
};

namespace scv {
extern "C" StoreRawU16Buf768 *SizeBase_Construct(void *self, int width, int height);
extern "C" StoreRawU16Buf768 *ArrayU16x768_Construct(void *self);
}

struct StoreScreen61 {
    StoreRawU16Buf768 buf;
    StoreScreen61() {
        StoreRawU16Buf768 *p_ = &buf;
        void **vp = (void **)this;
        scv::SizeBase_Construct(p_, 0x20, 0x18);
        *vp = vtbl_LocalU16Buffer;
        ArrayU16x768_Construct(&p_->arr);
        *vp = (_ZTVN2vt9U16Buf768E + 0x8);
        *(void **)&p_->arr = (_ZTVN2vt9U16Buf768E + 0x2c);
    }
    IArray<u16> *Arr() { return (IArray<u16> *)&buf.arr; }
};

/* [KX] helper KXA: the name buffer (Array<u8, 92>) as a real polymorphic member (shadow classes, vtable
   _ZTVN2vt10ArrayU8x92E = vtbl_ArrayU8_92 - 8, symbol needed at 0x02177EF8): the compiler's own vptr store selects the
   member address (dd #0xc000) before the vtable literal, so the last screen's arr vptr and the name vptr share r1
   as in the ROM (spot (a) fixed, 24 -> 20 adiff lines). Left: glyphs1 dd r6, sp, #0xb8 + TextPrinter str r0, [sp]. */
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
typedef vt::ArrayU8x92 StoreNameBuf61;

/* The storage views (ItemView<162>, 8 bytes), built by placement new. */
#define ST_VIEW(NAME, CTOR)                                    \
    struct NAME {                                             \
        u8 raw[8];                                            \
        NAME() { CTOR((ItemViewObj *)this); }                 \
    };
ST_VIEW(StoreToolBox61, ToolBoxView_Construct)
ST_VIEW(StoreShelf61, ShelfView_Construct)
ST_VIEW(StoreFridge61, FridgeView_Construct)
ST_VIEW(StoreBeautyBox61, BeautyBoxView_Construct)

/* Local HeapArray<u8> (vtable vtbl_HeapArrayU8). */
struct StoreVtBase61 {
    void *vtable;
    ~StoreVtBase61() {}
};

struct StoreByteBuf61 : StoreVtBase61 {
    int count;
    u8 *data;

    HeapArray<u8> *Arr() { return (HeapArray<u8> *)this; }
    StoreByteBuf61(int n) {
        vtable = vtbl_HeapArrayU8;
        count = n;
        data = NULL;
        data = (u8 *)_Znam(n);
    }
    /* glyphs1 (ROM stores data = NULL before the vptr): a redundant second vptr store, same code */
    StoreByteBuf61(int n, int) {
        vtable = vtbl_HeapArrayU8;
        data = NULL;
        vtable = vtbl_HeapArrayU8;
        count = n;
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

class StoreMenu61 : public StoreBase61 {
public:
    StoreWindow61 msgWindow;    /* 0x23B4 */
    int level;                  /* 0x414C */
    int pageSecond;             /* 0x4150 */
    int pageFirst;              /* 0x4154 */
    int cursor;                 /* 0x4158 */
    int unk415C;                /* 0x415C */
    int unk4160;                /* 0x4160 */
    int selected;               /* 0x4164 */
    u8 cursorTimer;             /* 0x4168 */
    u8 redrawSecond;            /* 0x4169 */
    u8 redrawFirst;             /* 0x416A */
    u8 done;                    /* 0x416B */
    StorePageUp61 btn416C;      /* 0x416C */
    StorePageDown61 btn41B0;    /* 0x41B0 */
    StoreSprite61 spr41F4;      /* 0x41F4 */
    StoreSprite61 spr4224;      /* 0x4224 */
    StoreTiles61 frameTiles;    /* 0x4254 */
    StoreTiles61 digitTiles;    /* 0x4260 */
    StoreButtonA61 btn426C;     /* 0x426C */
    StoreButtonB61 btn42AC;     /* 0x42AC */
    StoreButtonC61 btn42EC;     /* 0x42EC */
    StoreCursor61 cursorSpr;    /* 0x432C */
    StoreCells61 cells436C;     /* 0x436C */
    StoreIcons61 icons;         /* 0x4378 */
    StoreSlot61 slots[39];      /* 0x47BC */
    u8 storage[8];              /* 0x48F4 */
    u8 glyphsFirst[0x3000];     /* 0x48FC */
    u8 glyphsSecond[0x3000];    /* 0x78FC */
    StoreScreen61 countsFirst;  /* 0xA8FC */
    StoreScreen61 framesFirst;  /* 0xAF0C */
    StoreScreen61 countsSecond; /* 0xB51C */
    StoreScreen61 framesSecond; /* 0xBB2C */
    StoreNameBuf61 name;        /* 0xC13C */

    StoreMenu61(StateMachine *owner, int id);
};

#define ST_ASSERT(field, off) \
    typedef char __check_StoreMenu61_##field[((unsigned long)&((StoreMenu61 *)0)->field == (off)) ? 1 : -1]
ST_ASSERT(msgWindow, 0x23B4);
ST_ASSERT(btn416C, 0x416C);
ST_ASSERT(frameTiles, 0x4254);
ST_ASSERT(cursorSpr, 0x432C);
ST_ASSERT(icons, 0x4378);
ST_ASSERT(slots, 0x47BC);
ST_ASSERT(storage, 0x48F4);
ST_ASSERT(countsFirst, 0xA8FC);
ST_ASSERT(framesSecond, 0xBB2C);
ST_ASSERT(name, 0xC13C);

#define ST_SM ((StorageMenu *)this)

static inline void StUpload1(const void *p, u32 ofs, u32 sz) { GXS_LoadBG1Char(p, ofs, sz); }
static inline void StCopyScreen(const void *src, StoreScreen61 &s) {
    u32 size_ = s.Arr()->Size() * 2;
    MIi_CpuCopyFast(src, &s.Arr()->At(0), size_);
}

#define ST_TEXT(T, VIEW)                          \
    TextPrinter_Printf(&printer2, 4, 9, T);       \
    new (storage) VIEW;                           \
    break;

#define ST_LANG(A, B, C, D)                       \
    switch (ST_SM->id) {                                 \
    case 0x61: ST_TEXT(A, StoreToolBox61)         \
    case 0x62: ST_TEXT(B, StoreShelf61)           \
    case 0x63: ST_TEXT(C, StoreFridge61)          \
    case 0x64: ST_TEXT(D, StoreBeautyBox61)       \
    }

// 0x0201afec
StoreMenu61::StoreMenu61(StateMachine *owner, int id)
    : StoreBase61(owner, id), level(Rucksack_GetLevel()), pageSecond(0), pageFirst(0), cursor(0x18),
      unk415C(6), unk4160(0), selected(-1), cursorTimer(0), redrawSecond(1), redrawFirst(1), done(0),
      spr41F4(0x50), spr4224(0xb0), frameTiles(vtbl_BgTileRef02177f40, 1, 1), digitTiles(vtbl_BgTileRef02177f30, 0x13, 0) {
    ST_SM->owner->unk28 = 1;
    ((u8 *)this)[0x1DA0] = 1;
    StCopyScreen(s_WindowFrameTemplates[2], countsFirst);
    ST_REG_DB_BG1CNT = (u16)((ST_REG_DB_BG1CNT & 0x43) | (2 << 2) | (2 << 8));
    ST_REG_DB_BG1CNT = (u16)((ST_REG_DB_BG1CNT & ~3) | 2);
    ScreenBuf_CopyFrom(&framesFirst, s_StoreMenu61_StoreMenu61_3);
    BgChar_LoadSolid(GXS_LoadBG1Char, 0, 1, 0);
    u32 chrSize = (s_CardListCells - 0x20) - s_RucksackBg1Chars;
    GXS_LoadBG1Char(s_RucksackBg1Chars, 0x20, chrSize);
    u32 palSize = s_CardListCells - s_TabPalette2;
    Pal_LoadBg(s_TabPalette2, 0x20, palSize, 0);
    CellSprite_SetAnimation(&btn416C, ST_CELLS, 0, 0);
    CellSprite_SetAnimation(&btn41B0, ST_CELLS, 1, 0);
    CellSprite_SetAnimation(&spr41F4, ST_CELLS, 0, 0);
    CellSprite_SetAnimation(&spr4224, ST_CELLS, 1, 0);
    UiPos_SetShown(&ST_SM->btn416C.pos, level != 0 ? 1 : 0);
    UiPos_SetShown(&ST_SM->btn41B0.pos, level != 0 ? 1 : 0);
    StoreByteBuf61 glyphs1(0x600, 1);
    u32 chr = s_CookConfirm_Redraw_0;
    chr = (u32)(int)chr; /* twice assigned: keeps chr its own node with the const read ([MX]) */
    TextPrinter printer1;
    TextPrinter_Construct(&printer1, &framesFirst, chr, glyphs1.data, g_TextStyle);
    TextPrinter_Printf(&printer1, 5, 9, s_StorageEquipLabels[g_GameData->language - 1]);
    TextPrinter_Printf(&printer1, 0xc, 9, s_StorageRucksackLabels[g_GameData->language - 1]);
    u32 size = glyphs1.Arr()->Size();
    DC_FlushRange(&glyphs1.Arr()->At(0), size);
    size = glyphs1.Arr()->Size();
    /* [GY] dead doubles: code-free pass-1 block boundary before the glyph upload */
    { double vxd0 = 0.0, vxd1 = 0.0, vxd2 = 0.0, vxd3 = 0.0, vxd4 = 0.0, vxd5 = 0.0, vxd6 = 0.0, vxd7 = 0.0, vxd8 = 0.0, vxd9 = 0.0, vxd10 = 0.0, vxd11 = 0.0, vxd12 = 0.0, vxd13 = 0.0, vxd14 = 0.0, vxd15 = 0.0, vxd16 = 0.0, vxd17 = 0.0, vxd18 = 0.0, vxd19 = 0.0, vxd20 = 0.0, vxd21 = 0.0, vxd22 = 0.0, vxd23 = 0.0, vxd24 = 0.0, vxd25 = 0.0; }
    StUpload1(&glyphs1.Arr()->At(0), chr << 5, size);
    glyphs1.Destroy();
    StCopyScreen(s_WindowFrameTemplates[0], countsSecond);
    MainScreen_InitDisplay();
    if (g_GameData->language == 2) {
        GX_LoadBG0Char(s_TabTiles + 0x460, 0, s_TabTiles_FR - s_TabTiles);
    } else {
        GX_LoadBG0Char(s_TabTiles, 0, s_TabTiles_FR - s_TabTiles);
    }
    ST_REG_BG0CNT = (u16)((ST_REG_BG0CNT & 0x43) | 0x204);
    ST_REG_BG1CNT = (u16)((ST_REG_BG1CNT & 0x43) | 8);
    ST_REG_BG1CNT = (u16)((ST_REG_BG1CNT & ~3) | 1);
    ScreenBuf_CopyFrom(&framesSecond, s_StoreMenu61_StoreMenu61_3);
    BgChar_LoadSolid(GX_LoadBG1Char, 0, 1, 0);
    GX_LoadBG1Char(s_RucksackBg1Chars, 0x20, chrSize);
    Pal_LoadBg(s_TabPalette2, 0x20, palSize, 1);
    StoreByteBuf61 glyphs2(0x600);
    TextPrinter printer2;
    TextPrinter_Construct(&printer2, &framesSecond, chr, glyphs2.data, g_TextStyle);
    TextPrinter_Printf(&printer2, 5, 9, s_Txt_StoreMenu61_StoreMenu61_0);
    if (g_GameData->language == 2) {
        ST_LANG(s_Txt_StoreMenu61_StoreMenu61_FR, s_Txt_StoreMenu61_StoreMenu61_1_FR, s_Txt_StoreMenu61_StoreMenu61_2_FR, s_Txt_StoreMenu61_StoreMenu61_3_FR)
    } else if (g_GameData->language == 3) {
        ST_LANG(s_Txt_StoreMenu61_StoreMenu61_DE, s_Txt_StoreMenu61_StoreMenu61_1_DE, s_Txt_StoreMenu61_StoreMenu61_2_DE, s_Txt_StoreMenu61_StoreMenu61_3_DE)
    } else if (g_GameData->language == 4) {
        ST_LANG(s_Txt_StoreMenu61_StoreMenu61_IT, s_Txt_StoreMenu61_StoreMenu61_1_IT, s_Txt_StoreMenu61_StoreMenu61_2_IT, s_Txt_StoreMenu61_StoreMenu61_3_IT)
    } else if (g_GameData->language == 5) {
        ST_LANG(s_Txt_StoreMenu61_StoreMenu61_ES, s_Txt_StoreMenu61_StoreMenu61_1_ES, s_Txt_StoreMenu61_StoreMenu61_2_ES, s_Txt_StoreMenu61_StoreMenu61_3_ES)
    } else if (g_GameData->language == 1) {
        ST_LANG(s_Txt_StoreMenu61_StoreMenu61_EN, s_Txt_StoreMenu61_StoreMenu61_1_EN, s_Txt_StoreMenu61_StoreMenu61_2_EN, s_Txt_StoreMenu61_StoreMenu61_3_EN)
    }
    size = glyphs2.Arr()->Size();
    DC_FlushRange(&glyphs2.Arr()->At(0), size);
    size = glyphs2.Arr()->Size();
    GX_LoadBG1Char(&glyphs2.Arr()->At(0), chr << 5, size);
    glyphs2.Destroy();
    StorageMenu_RefreshStorageSlots(this);
    StorageMenu_RefreshRucksackSlots(this);
    for (int i = 0; i < 39; i++) {
        slots[i].changed = 1;
        slots[i].redraw = 1;
    }
    StateMachine_Post(ST_SM->owner, 8, (u32)s_EmptyString, 0, 0, 0);
    ArgWords arg = s_StorageEmptyMsgArg;
    BottomWindow_ShowText(&msgWindow, &arg);
    ConsObj_Load(&cells436C.obj, 0x13, 1, 1, 0);
    CellSprite_LoadCells((UiDrawable *)&btn426C, &cells436C.obj, 0);
    CellSprite_LoadCells((UiDrawable *)&btn42AC, &cells436C.obj, 1);
    CellSprite_LoadCells((UiDrawable *)&btn42EC, &cells436C.obj, 2);
    CellSprite_SetAnimation(&cursorSpr, s_TalkCells, 0, 0);
    Fade_Start(1, 1, 1);
    Fade_Start(1, 1, 0);
}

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
void StorageMenu_Dtor(void);
void StorageMenu_DeletingDtor(void);
void StorageMenu_Update(void);
void StorageMenu_DrawSub(void);
void StorageMenu_DrawMain(void);
void StorageMenu_LoadVram(void);
void StorageMenu_PostVBlank(void);
void State_DefaultOnNewDay(void);
void State_DefaultVfunc20(void);
void State_DefaultVfunc24(void);
void MenuState_OnMessage(void);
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
void BgTileRef02177f30_Dtor(void);
void BgTileRef02177f30_DeletingDtor(void);
void BgTileRef02177f40_Dtor(void);
void BgTileRef02177f40_DeletingDtor(void);
void StateMsg_Dtor(void);
void StateMsg_DeletingDtor(void);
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
void Vt02174c8c_Dtor(void);
void Vt02174c8c_DeletingDtor(void);
void SizeBase_VDtor(void);
void SizeBase_DeletingDtor(void);
void RectObj_Dtor(void);
void RectObj_DeletingDtor(void);
void BufRect_Dtor(void);
void BufRect_DeletingDtor(void);
extern char s_Txt_StoreMenu61_StoreMenu61_0[];
extern char s_Txt_StoreMenu61_StoreMenu61_2_DE_2[];
extern char s_Txt_StoreMenu61_StoreMenu61_2_EN_2[];
extern char s_Txt_StoreMenu61_StoreMenu61_1_IT_2[];
extern char s_Txt_StoreMenu61_StoreMenu61_1_ES_2[];
extern char s_Txt_StoreMenu61_StoreMenu61_1_EN_2[];
extern char s_Txt_StoreMenu61_StoreMenu61_1_FR_2[];
#pragma explicit_zero_data on
extern const ArgWords s_StorageEmptyMsgArg = { (u32)s_Txt_StoreMenu61_StoreMenu61_0, 0 };
/* "Rucksack" and the equipment abbreviation by language (GameData::language - 1). */
extern const char *const s_StorageRucksackLabels[] = {
    s_Txt_StoreMenu61_StoreMenu61_1_EN_2, s_Txt_StoreMenu61_StoreMenu61_1_FR_2,
    s_Txt_StoreMenu61_StoreMenu61_1_EN_2, s_Txt_StoreMenu61_StoreMenu61_1_IT_2,
    s_Txt_StoreMenu61_StoreMenu61_1_ES_2,
};
extern const char *const s_StorageEquipLabels[] = {
    s_Txt_StoreMenu61_StoreMenu61_2_EN_2, s_Txt_StoreMenu61_StoreMenu61_2_EN_2,
    s_Txt_StoreMenu61_StoreMenu61_2_DE_2, s_Txt_StoreMenu61_StoreMenu61_2_EN_2,
    s_Txt_StoreMenu61_StoreMenu61_2_EN_2,
};
extern const MenuTemplates s_MenuTemplates_02149b50 = { { { 0, 4 }, { 0, 3 }, { 0, 2 } }, { { 6 }, { 5 }, { 4 }, { 3 }, { 2 } } };
/* Not referenced by name. */
u32 data_02177d78[] = {
    0xffff0000, 0x00000002,
};
/* Bounds (first, last) of the slot and item position ranges tested by the storage menu functions.
   Item positions: 0..2 equipment, 3..56 rucksack, 57..218 storage. Screen slots: 0..2 equipment,
   3..23 rucksack page, 24..41 storage page (StorageMenu_PosToSlot). */
int s_StorageRucksackPageLastSlot = 23;
int s_StoragePageLastSlot = 41;
int s_StorageRucksackPageFirstSlot[] = {
    6, 0,
};
int s_StoragePageFirstSlot = 24;
int s_StorageFirstStoragePos = 57;
int s_StorageLastStoragePos = 218;
int s_StorageFirstRucksackPos = 3;
int s_StorageLastRucksackPos = 56;
int s_StorageFirstEquipPos[] = {
    0, 4,
};
int s_StorageLastEquipPos = 2;
int s_StorageMove_ToRucksackFirst = 6;
int s_StorageMove_ToRucksackLast = 23;
int s_StorageMove_FromRucksackFirst = 6;
int s_StorageMove_FromRucksackLast = 23;
int s_StorageMove_ToStorageFirst = 24;
int s_StorageMove_ToStorageLast = 41;
int s_StorageMove_FromStorageFirst = 24;
int s_StorageMove_FromStorageLast = 41;
int s_StorageMove_ToItemSlotFirst = 3;
int s_StorageMove_ToItemSlotLast = 41;
int s_StorageMove_FromItemSlotFirst = 3;
int s_StorageMove_FromItemSlotLast = 41;
int s_StorageSwapStackA_FromFirst = 6;
int s_StorageSwapStackA_FromLast = 0x17;
int s_StorageSwapStackA_ToFirst = 6;
int s_StorageSwapStackA_ToLast = 0x17;
int s_StorageSwapStackB_FromFirst = 6;
int s_StorageSwapStackB_FromLast = 0x17;
int s_StorageSwapStackB_ToFirst = 6;
int s_StorageSwapStackB_ToLast = 0x17;
int s_StorageDragOnCellFirst = 6;
int s_StorageDragOnCellLast = 23;
int s_StorageDragOffCellFirst = 6;
int s_StorageDragOffCellLast = 23;
int s_StorageGetItemAt_RucksackFirst = 3;
int s_StorageGetItemAt_RucksackLast = 56;
int s_StorageGetItemAt_StorageFirst = 57;
int s_StorageGetItemAt_StorageLast = 218;
int s_StorageSetItemAt_RucksackFirst = 3;
int s_StorageSetItemAt_RucksackLast = 56;
int s_StorageSetItemAt_StorageFirst = 57;
int s_StorageSetItemAt_StorageLast = 218;
int s_StoragePosToSlot_RucksackFirst = 3;
int s_StoragePosToSlot_RucksackLast = 56;
int s_StoragePosToSlot_StorageFirst = 57;
int s_StoragePosToSlot_StorageLast = 218;
int s_StorageSlotToPos_RucksackFirst = 6;
int s_StorageSlotToPos_RucksackLast = 23;
int s_StorageSlotToPos_StorageFirst = 24;
int s_StorageSlotToPos_StorageLast = 41;
int s_StorageFrameFirstSlot = 3;
int s_StorageFrameLastSlot = 41;
int s_StorageCountFirstSlot = 3;
/* The words after the bound are the vtable of TouchRect. */
int s_StorageCountLastSlot[] = {
    41, 0, 0, (int)TouchRect_Dtor, (int)TouchRect_DeletingDtor, 0, 0,
};
void *vtbl_ArrU16Buf4[] = {
    (void *)_ZN2vt7U16Buf4D1Ev, (void *)_ZN2vt7U16Buf4D0Ev, (void *)_ZN2vt7U16Buf43PtrEi,
    (void *)_ZNK2vt7U16Buf43PtrEi, (void *)_ZN2vt7U16Buf44DataEv, (void *)_ZNK2vt7U16Buf44DataEv,
    (void *)_ZNK2vt7U16Buf48ByteSizeEv, NULL, NULL,
};
void *vtbl_ArrU16Buf4_Array[] = {
    (void *)_ZThn12_N2vt7U16Buf4D1Ev, (void *)_ZThn12_N2vt7U16Buf4D0Ev, (void *)_ZN5ArrayItLi4EE5BeginEv,
    (void *)_ZNK5ArrayItLi4EE5BeginEv, (void *)_ZN5ArrayItLi4EE3EndEv, (void *)_ZNK5ArrayItLi4EE3EndEv,
    (void *)_ZNK5ArrayItLi4EE4SizeEv, (void *)_ZN5ArrayItLi4EE2AtEi, (void *)_ZNK5ArrayItLi4EE2AtEi,
    (void *)_ZNK5ArrayItLi4EE6OffsetEv, NULL, NULL,
};
void *vtbl_StorageMenu[] = {
    (void *)StorageMenu_Dtor, (void *)StorageMenu_DeletingDtor, (void *)StorageMenu_Update,
    (void *)StorageMenu_DrawSub, (void *)StorageMenu_DrawMain, (void *)StorageMenu_LoadVram,
    (void *)StorageMenu_PostVBlank, (void *)State_DefaultOnNewDay, (void *)State_DefaultVfunc20,
    (void *)State_DefaultVfunc24, (void *)MenuState_OnMessage,
};
u32 _ZTVN2vt10ArrayU8x92E[] = {
    0x00000000, 0x00000000,
};
void *vtbl_ArrayU8_92[] = {
    (void *)ArrayU8x92_Dtor, (void *)ArrayU8x92_DeletingDtor, (void *)_ZN5ArrayIhLi92EE5BeginEv,
    (void *)_ZNK5ArrayIhLi92EE5BeginEv, (void *)_ZN5ArrayIhLi92EE3EndEv, (void *)_ZNK5ArrayIhLi92EE3EndEv,
    (void *)_ZNK5ArrayIhLi92EE4SizeEv, (void *)_ZN5ArrayIhLi92EE2AtEi, (void *)_ZNK5ArrayIhLi92EE2AtEi,
    (void *)_ZNK5ArrayIhLi92EE6OffsetEv, NULL, NULL,
};
void *vtbl_BgTileRef02177f30[] = {
    (void *)BgTileRef02177f30_Dtor, (void *)BgTileRef02177f30_DeletingDtor, NULL,
    NULL,
};
void *vtbl_BgTileRef02177f40[] = {
    (void *)BgTileRef02177f40_Dtor, (void *)BgTileRef02177f40_DeletingDtor, NULL,
    NULL, (void *)StateMsg_Dtor, (void *)StateMsg_DeletingDtor,
    NULL, NULL, (void *)BottomWindow_Dtor,
    (void *)BottomWindow_DeletingDtor, NULL, NULL,
    (void *)_ZN2vt9U16Buf768D1Ev, (void *)_ZN2vt9U16Buf768D0Ev, (void *)_ZN2vt9U16Buf7683PtrEi,
    (void *)_ZNK2vt9U16Buf7683PtrEi, (void *)_ZN2vt9U16Buf7684DataEv, (void *)_ZNK2vt9U16Buf7684DataEv,
    (void *)_ZNK2vt9U16Buf7688ByteSizeEv, NULL, NULL,
    (void *)_ZThn12_N2vt9U16Buf768D1Ev, (void *)_ZThn12_N2vt9U16Buf768D0Ev, (void *)_ZN5ArrayItLi768EE5BeginEv,
    (void *)_ZNK5ArrayItLi768EE5BeginEv, (void *)_ZN5ArrayItLi768EE3EndEv, (void *)_ZNK5ArrayItLi768EE3EndEv,
    (void *)_ZNK5ArrayItLi768EE4SizeEv, (void *)_ZN5ArrayItLi768EE2AtEi, (void *)_ZNK5ArrayItLi768EE2AtEi,
    (void *)_ZNK5ArrayItLi768EE6OffsetEv, NULL, NULL,
    (void *)ConsObj_Dtor, (void *)ConsObj_DeletingDtor, NULL,
    NULL,
};
void *vtbl_MenuButton[] = {
    (void *)_ZN2vt12UiMenuButtonD1Ev, (void *)_ZN2vt12UiMenuButtonD0Ev, (void *)_ZN12UiButtonBase4DrawEv,
    (void *)_ZN12UiButtonBase6UpdateEv, (void *)_ZN12UiButtonBase7VFunc10Ev, NULL,
    NULL,
};
void *vtbl_MenuButton_Touch[] = {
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
};
void *vtbl_ArrayU16x4[] = {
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
char s_Txt_StoreMenu61_StoreMenu61_0[] = "";
char s_Txt_StoreMenu61_StoreMenu61_2_DE_2[] = "AR";
char s_Txt_StoreMenu61_StoreMenu61_2_EN_2[] = "EQ";
char s_Txt_StoreMenu61_StoreMenu61_1_IT_2[] = "Zaino";
char s_Txt_StoreMenu61_StoreMenu61_1_ES_2[] = "Mochila";
char s_Txt_StoreMenu61_StoreMenu61_1_EN_2[] = "Rucksack";
char s_Txt_StoreMenu61_StoreMenu61_1_FR_2[] = "Sac \xbc dos";
char s_Txt_StoreMenu61_StoreMenu61_FR[] = "Bo\xc6te \xbc outils";
char s_Txt_StoreMenu61_StoreMenu61_1_FR[] = "Commode";
char s_Txt_StoreMenu61_StoreMenu61_2_FR[] = "R\xc2" "frig\xc2rateur";
char s_Txt_StoreMenu61_StoreMenu61_3_FR[] = "Bo\xc6te de beaut\xc2";
char s_Txt_StoreMenu61_StoreMenu61_DE[] = "Werkzeugkiste";
char s_Txt_StoreMenu61_StoreMenu61_1_DE[] = "Schrank";
char s_Txt_StoreMenu61_StoreMenu61_2_DE[] = "K\xd0hlschrank";
char s_Txt_StoreMenu61_StoreMenu61_3_DE[] = "Kosmetikkoffer";
char s_Txt_StoreMenu61_StoreMenu61_IT[] = "Cass. degli attrezzi";
char s_Txt_StoreMenu61_StoreMenu61_1_IT[] = "Armadietto";
char s_Txt_StoreMenu61_StoreMenu61_2_IT[] = "Frigorifero";
char s_Txt_StoreMenu61_StoreMenu61_3_IT[] = "Beauty case";
char s_Txt_StoreMenu61_StoreMenu61_ES[] = "Caja de herramientas";
char s_Txt_StoreMenu61_StoreMenu61_1_ES[] = "Estante";
char s_Txt_StoreMenu61_StoreMenu61_2_ES[] = "Frigor\xc5" "fico";
char s_Txt_StoreMenu61_StoreMenu61_3_ES[] = "Estuche de belleza";
char s_Txt_StoreMenu61_StoreMenu61_EN[] = "Tool Box";
char s_Txt_StoreMenu61_StoreMenu61_1_EN[] = "Shelf";
char s_Txt_StoreMenu61_StoreMenu61_2_EN[] = "Refrigerator";
char s_Txt_StoreMenu61_StoreMenu61_3_EN[] = "Beauty Box";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
