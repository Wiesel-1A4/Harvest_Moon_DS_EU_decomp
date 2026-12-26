// Item picking screen of state 0x7B (game/IngredientMenu.h): constructors, destructors, drawing.

#include "game/GameData.h"
#include "game/ItemPickMenu.h"
#include "game/TextPrinter.h"

int Rucksack_GetLevel();

/* Stand-in for a local ArrU16Buf<4> (2x2 tiles); a base with an empty inline destructor keeps
   the object address in a register (as in src/rucksack_02026db8.cpp). */
struct VtBase {
    void *vtable;  /* 0x0 */
    ~VtBase() {}
};

extern "C" void SizeBase_Construct(void *self, int width, int height);
extern "C" void ArrayU16x4_Construct(void *self);
extern "C" char vtbl_LocalU16Buffer[];
extern "C" char vtbl_ArrU16Buf4[];
extern "C" char vtbl_ArrU16Buf4_Array[];

struct LocalSizeBase : VtBase {
    int width;     /* 0x4 */
    int height;    /* 0x8 */

    LocalSizeBase(int w, int h) { SizeBase_Construct(this, w, h); }
};

struct LocalU16Buffer : LocalSizeBase {
    LocalU16Buffer(int w, int h) : LocalSizeBase(w, h) { vtable = vtbl_LocalU16Buffer; }
};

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

/* The in-game scene passed to the states' frame functions (see src/rucksack_02026db8.cpp). */
struct ItemPickScene {
    u8 unk0[8];       /* 0x0000 */
    u8 runner[0xC84]; /* 0x0008: ScriptRunner */
};

/* Byte 0x23B4: script 0x213 (run by the exit button) was started. */
static inline u8 &ScriptStarted(IngredientMenu *self) {
    return *(u8 *)&self->unk23B4;
}

extern "C" char s_EmptyString[];

static inline int PostMsg8(StateMachine *sm, u32 v) {
    return StateMachine_Post(sm, 8, v, 0, 0, 0);
}

/* Message 8 with the empty text s_EmptyString. */
static inline int ClearText(StateMachine *sm) {
    return PostMsg8(sm, (u32)s_EmptyString);
}

/* Text buffer at 0x5D68 (Array<u8, 92>, as RucksackMenu::unk5F3C). */
static inline IArray<u8> *Arr5D68(IngredientMenu *self) {
    return (IArray<u8> *)self->unk5D68;
}

extern "C" {
extern const u32 g_MenuTextFirstChr;
extern char g_TextStyle[];
extern const char *const s_IngredientMenu_RefreshPage_0[];
extern GameData *g_GameData;
extern char g_SpriteMgr[];
void DC_FlushRange(const void *p, u32 size);
void GXS_LoadBG1Char(const void *src, u32 offset, u32 size);
void GXS_LoadBG1Scr(const void *src, u32 offset, u32 size);
void IArrayU16_DtorBody(void *self);
void SizeBase_Dtor(void *self);
void ScreenBuf_Blit(void *dst, void *src, int x, int y);
void _ZN12UiIconSpriteD1Ev(void *self);
void UiPos_SetVisible(UiPos *pos, int show);
void MenuState_Draw(void *self);
void MenuState_Load(void *self);
void MenuState_PostVBlank(void *self, void *scene);
void MenuState_DtorBody(void *self);
void SpriteMgr_AddDefault(UiPos *pos);
void ScreenBuf_Load(void *buf, void (*load)(const void *, u32, u32), int offset);
void IngredientMenu_RefreshPage(IngredientMenu *self);
void IngredientMenu_DrawSlotFrame(IngredientMenu *self, int slot, int pos);
void IngredientMenu_DrawSlotCount(IngredientMenu *self, int slot);
BOOL IngredientMenu_LoadIcon(IngredientMenu *self, int slot);
void IngredientMenu_UpdateIcon(IngredientMenu *self, int slot);
BOOL IngredientMenu_GetItemAt(IngredientMenu *self, int pos, Item *out);
int IngredientMenu_GetSlotX(int slot);
int IngredientMenu_GetSlotY(int slot);
u16 IngredientMenu_GetIconTile(int slot, BOOL second);
u16 IngredientMenu_GetIconPalette(int slot, BOOL second);
int IngredientMenu_SlotToPos(IngredientMenu *self, int slot);
BOOL Item_IsNone(const Item *item);
BOOL Item_Equals(const Item *a, const Item *b);
void Pal_MarkObjExtDirty(int a0);
void Pal_ApplyObjExtBlend(BOOL mainScreen);
void SpriteMgr_Add(void *a0, int a1, int a2, UiPos *pos, int a4);
void ItemIcon_SetOam(int id, u16 tile, u16 palette, UiPos *pos);
void ItemIcon_Load(int id, int variant, u16 tile, u16 palette, BOOL sub);
void __cxa_vec_cleanup(void *arr, u32 n, u32 size, void (*dtor)(void *));

extern char s_PickIsValidPos_0[];
extern const Item s_EmptyItem;
extern char vtbl_HeapArrayU8[];
extern char vtbl_ConsObj[];
extern char _ZTV12UiButtonBase[];
extern char _ZTV12UiButtonBase[];
extern char _ZTV11UiTouchBase[];
extern char vtbl_StateMsg[];
extern char _ZTVN2vt9U16Buf768E[];
extern char _ZTVN2vt9U16Buf768E[];
extern char vtbl_LocalU16Buffer[];
extern char s_EmptyString[];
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
extern char g_TextStyle[];
extern char vtbl_IngredientMenu[];
extern char vtbl_Vt0217f594[];
extern char vtbl_Vt0217f5a4[];
extern char s_Txt_PickIsValidPos_FR[];
extern char s_Txt_PickIsValidPos_DE[];
extern char s_Txt_IngredientMenu_Update_FR[];
extern char s_Txt_IngredientMenu_Update_DE[];
extern char s_Txt_IngredientMenu_Update_IT[];
extern char s_Txt_IngredientMenu_Update_ES[];
extern char s_Txt_IngredientMenu_Update_EN[];
extern char s_RucksackBg1Chars[];
extern char s_TabPalette2[];
extern char s_CardListCells[];
extern char g_CookSession[];
extern u8 g_TouchFlags;
extern u16 g_TouchY;
extern u16 g_TouchX;
extern char g_SpriteMgr[];
int MenuState_Update(MenuState *self);
void Cooking_SetIngredientList(const Item *items, int n);
void IngredientMenu_UpdateSlots(IngredientMenu *self);
void IngredientMenu_ShowEnoughText(IngredientMenu *self);
void IngredientMenu_ShowUnusableText(IngredientMenu *self);
int IngredientMenu_SlotAtPoint(int x, int y);
int IngredientMenu_CountPicked(IngredientMenu *self);
void IngredientMenu_MarkItem(IngredientMenu *self, ItemSlotView *view, int a2);
void IngredientMenu_StorePicked(IngredientMenu *self);
int Item_GetKind(const Item *item);
BOOL _Z12Item_GetNamePK4ItemPc(const Item *item, const u8 *text);
void _Z17Rucksack_GetLevelv(void);
int Sound_PlaySeq(int se, int a1);
void ScriptMgr_RunScript(void *runner, int index, int a0, int a1, int a2, int a3, int a4, int a5, int a6);

}  // extern "C"

/*
 * The item picking screen as a real class (layout of IngredientMenu in game/ItemPickMenu.h), as
 * RecipeScreen in src/recipe_screen_02035fcc.cpp: its constructor is emitted twice, C1 at 0x02044374
 * (new, StateMachine_CreateState) and C2 at 0x02044B8C (base of state 0x7C, RecipeIngredientMenu_Construct).
 * The members are stand-ins with inline constructors (this file does not own its data yet).
 */
extern "C" char vtbl_IngredientMenu[];
extern "C" char vtbl_Vt0217f594[];
extern "C" char vtbl_Vt0217f5a4[];
extern "C" char s_PickIsValidPos_0[];
extern "C" char s_RucksackBg1Chars[];
extern "C" char s_TabPalette2[];
extern "C" char s_CardListCells[];
extern "C" char g_CookSession[];
extern "C" const u32 s_CookConfirm_Redraw_0;
extern "C" char s_Txt_PickIsValidPos_FR[];
extern "C" char s_Txt_PickIsValidPos_DE[];
extern "C" void *_Znam(u32 size);
extern "C" void _ZdaPv(void *p);
extern "C" MenuState *MenuState_Construct(MenuState *self, StateMachine *owner, int id, int screen);
extern "C" ButtonSpriteView *UiButtonSprite_ConstructAt(void *self, int a1, int a2, int a3, int x, int y);
extern "C" void *ArrayU16x768_Construct(void *self);
/* Member constructors seen as returning their object (one result-copy pcode each: block split,
   scheduling.md [SH2]). */
namespace pickret {
extern "C" ScreenBuf *SizeBase_Construct(void *self, int width, int height);
extern "C" ScreenBuf *ArrayU16x768_Construct(void *self);
extern "C" ConsObj *ConsObj_Construct(ConsObj *self);
}
extern "C" void ScreenBuf_CopyFrom(void *buf, const void *src);
extern "C" void BgChar_LoadSolid(void (*load)(const void *, u32, u32), int slot, int blocks, int color);
extern "C" void Pal_LoadBg(const void *src, int a1, int size, int a3);
extern "C" void CellSprite_SetAnimation(void *self, const void *anim, int a2, int a3);
extern "C" void Fade_Start(int a0, int a1, int a2);
extern "C" int Cooking_GetIngredientList(Item *items);
extern "C" RucksackViewObj *RucksackView_Construct(RucksackViewObj *self);
extern "C" void _ZN18ScopedRucksackViewD1Ev(void *self);
extern "C" void *__cxa_vec_ctor(void *arr, u32 n, u32 size, void *ctor, void *dtor);
extern "C" IconSpriteView *UiIconSprite_Construct(IconSpriteView *self);
extern "C" void _ZN12UiIconSpriteD1Ev(void *self);
extern "C" void GXS_LoadBG1Char(const void *src, u32 offset, u32 size);
extern "C" void DC_FlushRange(const void *p, u32 size);
extern "C" BOOL IngredientMenu_GetItemAt(IngredientMenu *self, int pos, Item *out);
extern "C" void IngredientMenu_UpdateSlots(IngredientMenu *self);

#define REG_DB_BG1CNT (*(volatile u16 *)0x0400100A)

/* NitroSDK G2S_SetBG1Control / G2S_SetBG1Priority. */
static inline void G2S_SetBG1Control(int screenSize, int colorMode, int screenBase, int charBase, int extPltt) {
    REG_DB_BG1CNT = (u16)((REG_DB_BG1CNT & (0x3 | 0x40)) | (screenSize << 14) | (colorMode << 7) |
                          (screenBase << 8) | (charBase << 2) | (extPltt << 13));
}
static inline void G2S_SetBG1Priority(int priority) {
    REG_DB_BG1CNT = (u16)((REG_DB_BG1CNT & ~0x3) | (priority << 0));
}

struct PickScreenBase {
    void *vtable;
    u8 rest[0x23B0];

    PickScreenBase(StateMachine *owner) {
        MenuState_Construct((MenuState *)this, owner, 0x7b, 2);
        vtable = vtbl_IngredientMenu;
    }
};

/* Page button (UiButtonY): id, y, touch rectangle (tx, ty, 16, 16), final vtables. */
struct PickPageButton {
    u8 raw[0x44];

    PickPageButton(int id, int py, int tx, int ty, void *vt0, void *vt30) {
        UiButtonY *ptr = (UiButtonY *)this;
        UiButtonSprite_ConstructAt(ptr, id, 0, 0, 0xf8, py);
        ptr->touch.vtable = (_ZTV11UiTouchBase + 0x8);
        ptr->touch.x = tx;
        ptr->touch.y = ty;
        ptr->touch.w = 0x10;
        ptr->touch.h = 0x10;
        ptr->touch.state = 0;
        *(void **)this = (_ZTV12UiButtonBase + 0x8);
        ptr->touch.vtable = (_ZTV12UiButtonBase + 0x24);
        *(void **)this = vtbl_MenuButton;
        ptr->touch.vtable = vtbl_MenuButton_Touch;
        ptr->baseY = py;
        *(void **)this = vt0;
        ptr->touch.vtable = vt30;
    }
};

/* BgTileRef with its vtable (D1 Vt0217f594_Dtor / Vt0217f5a4_Dtor). */
struct PickTileRef {
    void *vtable;
    int tile;
    int palette;

    PickTileRef(void *vt, int t, int p) : vtable(vt), tile(t), palette(p) {}
};

struct PickIcons {
    u8 icons[0x15][0x1C];

    PickIcons() { __cxa_vec_ctor(icons, 0x15, 0x1c, (void *)UiIconSprite_Construct, (void *)_ZN12UiIconSpriteD1Ev); }
};

/* Slot view with the inline constructor the original's member array loop runs. */
struct PickSlotInit {
    Item item;
    u8 changed;
    u8 redraw;
    u8 shown;
    u8 pad7;

    PickSlotInit() : item(s_EmptyItem), changed(0), redraw(0), shown(0) {}
};

struct PickScreenBuf {
    u8 raw[0x610];

    PickScreenBuf() {
        U16Buf<768> *p_ = (U16Buf<768> *)this;
        pickret::SizeBase_Construct(p_, 0x20, 0x18);
        *(void **)this = vtbl_LocalU16Buffer;
        pickret::ArrayU16x768_Construct(&p_->arr);
        *(void **)this = (_ZTVN2vt9U16Buf768E + 0x8);
        *(void **)&p_->arr = (_ZTVN2vt9U16Buf768E + 0x2c);
    }
};

struct PickNameBuf {
    void *vtable;
    u8 rest[0x5C];

    PickNameBuf() : vtable(vtbl_ArrayU8_92) {}
};


struct PickCells {
    ConsObj obj;

    PickCells() { pickret::ConsObj_Construct(&obj); }
};

/* Bottom button. The touch area goes through its own pointer `t`: the dead address copy is the
   pcode that moves the 100-pcode block split before the BG1CNT writes (scheduling.md [SH2]). */
struct PickButton {
    u8 raw[0x40];

    PickButton(int py) {
        UiButton *ptr = (UiButton *)this;
        UiButtonSprite_ConstructAt(ptr, 5, 0, 0, 0x10, py);
        UiTouchArea *t = &ptr->touch;
        t->vtable = (_ZTV11UiTouchBase + 0x8);
        t->x = -16;
        t->y = -12;
        t->w = 0x20;
        t->h = 0x18;
        t->state = 0;
        *(void **)this = (_ZTV12UiButtonBase + 0x8);
        ptr->touch.vtable = (_ZTV12UiButtonBase + 0x24);
        *(void **)this = (_ZTV13UiTouchButton + 0x8);
        ptr->touch.vtable = (_ZTV13UiTouchButton + 0x24);
    }
};

/* Local HeapArray<u8> (vtable vtbl_HeapArrayU8); Destroy() = dtor. */
struct PickGlyphBuf : VtBase {
    int count;     /* 0x4 */
    u8 *data;      /* 0x8 */

    HeapArray<u8> *Arr() { return (HeapArray<u8> *)this; }
    PickGlyphBuf(int n) {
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

/* pos < number of positions (3 equipment slots, the rucksack, the storage) */
static inline BOOL PickIsValidPos(u32 pos) {
    RucksackViewObj view;
    RucksackView_Construct(&view);
    BOOL valid = pos < view.View()->Size() + 0xa5;
    _ZN18ScopedRucksackViewD1Ev(&view);
    return valid;
}

class ItemPickScreen : public PickScreenBase {
public:
    int unk23B4;               /* 0x23B4 */
    int unk23B8;               /* 0x23B8 */
    int page;                  /* 0x23BC */
    u8 redraw;                 /* 0x23C0 */
    u8 pad23C1[3];
    PickPageButton btn23C4;    /* 0x23C4 */
    PickPageButton btn2408;    /* 0x2408 */
    PickTileRef frameTiles;    /* 0x244C */
    PickTileRef digitTiles;    /* 0x2458 */
    PickIcons icons;           /* 0x2464 */
    PickSlotInit slots[0x15];  /* 0x26B0 */
    u8 glyphs[0x3000];         /* 0x2758 */
    PickScreenBuf counts;      /* 0x5758 */
    PickNameBuf unk5D68;       /* 0x5D68 */
    s8 marked[0xDC];           /* 0x5DC8 */
    PickCells cells5EA4;       /* 0x5EA4 */
    PickButton btn5EB0;        /* 0x5EB0 */
    PickButton btn5EF0;        /* 0x5EF0 */
    int nextState;             /* 0x5F30 */

    ItemPickScreen(StateMachine *owner);
    ItemPickScreen(StateMachine *owner, BOOL asBase);


};

#define PICK_SCREEN_INIT(owner)                                                                     \
    PickScreenBase(owner), unk23B8(Rucksack_GetLevel() + 9), page(0), redraw(1),                    \
        btn23C4(0x18, 0x50, -8, -16, _ZTV15UiTouchButtonUp + 0x8, _ZTV15UiTouchButtonUp + 0x24),         \
        btn2408(0x19, 0xb0, -8, 0, _ZTV17UiTouchButtonDown + 0x8, _ZTV17UiTouchButtonDown + 0x24),       \
        frameTiles(vtbl_Vt0217f5a4, 1, 1), digitTiles(vtbl_Vt0217f594, 0x13, 0), btn5EB0(0x9c),       \
        btn5EF0(0xb4), nextState(0x7b)

#define PICK_SCREEN_BODY()                                                                        \
    do {                                                                                          \
        IngredientMenu *self = (IngredientMenu *)this;                                            \
        G2S_SetBG1Control(0, 0, 2, 2, 0);                                                         \
        G2S_SetBG1Priority(2);                                                                    \
        ScreenBuf_CopyFrom(&counts, s_PickIsValidPos_0);                                               \
        BgChar_LoadSolid(GXS_LoadBG1Char, 0, 1, 0);                                               \
        GXS_LoadBG1Char(s_RucksackBg1Chars, 0x20, (s_CardListCells - 0x20) - s_RucksackBg1Chars);             \
        Pal_LoadBg(s_TabPalette2, 0x20, s_CardListCells - s_TabPalette2, 0);                        \
        CellSprite_SetAnimation(&btn23C4, s_TabPalette2 + 0x20, 0, 0);                            \
        CellSprite_SetAnimation(&btn2408, s_TabPalette2 + 0x20, 1, 0);                            \
        {                                                                                         \
            PickGlyphBuf glyphs(0x300);                                                           \
            TextPrinter printer;                                                                  \
            TextPrinter_Construct(&printer, &counts, s_CookConfirm_Redraw_0, glyphs.data, g_TextStyle);  \
            if (g_GameData->language == 2) {                                                      \
                TextPrinter_Printf(&printer, 5, 9, s_Txt_PickIsValidPos_FR);                                \
            } else if (g_GameData->language == 3) {                                               \
                TextPrinter_Printf(&printer, 5, 9, s_Txt_PickIsValidPos_DE);                                \
            } else if (g_GameData->language == 4) {                                               \
                TextPrinter_Printf(&printer, 5, 9, s_Txt_PickIsValidPos_FR);                                \
            } else if (g_GameData->language == 5) {                                               \
                TextPrinter_Printf(&printer, 5, 9, s_Txt_PickIsValidPos_FR);                                \
            } else if (g_GameData->language == 1) {                                               \
                TextPrinter_Printf(&printer, 5, 9, s_Txt_PickIsValidPos_FR);                                \
            }                                                                                     \
            u32 size = glyphs.Arr()->Size();                                                      \
            DC_FlushRange(&glyphs.Arr()->At(0), size);                                            \
            size = glyphs.Arr()->Size();                                                          \
            GXS_LoadBG1Char(&glyphs.Arr()->At(0), s_CookConfirm_Redraw_0 << 5, size);                      \
            glyphs.Destroy();                                                                     \
        }                                                                                         \
        IngredientMenu_UpdateSlots(self);                                                         \
        for (int i = 0; i < 0x15; i++) {                                                          \
            slots[i].changed = slots[i].redraw = 1;                                               \
        }                                                                                         \
        ClearText(self->owner);                                                                   \
        {                                                                                         \
            Item items[8];                                                                        \
            int n = Cooking_GetIngredientList(items);                                             \
            for (int pos = 0; PickIsValidPos(pos); pos++) {                                       \
                Item item;                                                                        \
                IngredientMenu_GetItemAt(self, pos, &item);                                       \
                BOOL found = FALSE;                                                               \
                int j;                                                                            \
                int id = item.id;                                                                 \
                if (id != -1) {                                                                   \
                    for (j = 0; j < n; j++) {                                                     \
                        if (items[j].id == id && items[j].variant == item.variant) {              \
                            found = TRUE;                                                         \
                            break;                                                                \
                        }                                                                         \
                    }                                                                             \
                }                                                                                 \
                marked[pos] = found;                                                              \
            }                                                                                     \
        }                                                                                         \
        ConsObj_Load(&cells5EA4.obj, 0xc, 1, 1, 0);                                               \
        CellSprite_LoadCells((UiDrawable *)&btn5EB0, &cells5EA4.obj, 0);                          \
        CellSprite_LoadCells((UiDrawable *)&btn5EF0, &cells5EA4.obj, 2);                          \
        ScriptStarted(self) = 0;                                                                  \
        ((CookSession *)g_CookSession)->unk0 = 1;                                                 \
        Fade_Start(1, 1, 0);                                                                      \
    } while (0)

// 0x02044374
/* Complete-object constructor (C1) of the state factory StateMachine_CreateState; its C2 copy is dead-stripped. */
ItemPickScreen::ItemPickScreen(StateMachine *owner) : PICK_SCREEN_INIT(owner) {
    PICK_SCREEN_BODY();
}

extern "C" {

// 0x02044b84
void Vt0217f594_Dtor(void *self) {
}

// 0x02044b88
void Vt0217f5a4_Dtor(void *self) {
}

/* Inline destructor body. */
static inline void ItemPickMenu_Destroy(IngredientMenu *self) {
    self->cells5EA4.Destroy();
    IArrayU16_DtorBody(self->counts.arr);
    SizeBase_Dtor(self->counts.base);
    __cxa_vec_cleanup(self->icons, 0x15, sizeof(IconSpriteView), _ZN12UiIconSpriteD1Ev);
    MenuState_DtorBody(self);
}

}  // extern "C"

// 0x02044b8c
/* Second, identical constructor: state 0x7C (RecipeIngredientMenu_Construct) calls its base-object copy (C2);
   its C1 copy is dead-stripped. */
ItemPickScreen::ItemPickScreen(StateMachine *owner, BOOL) : PICK_SCREEN_INIT(owner) {
    PICK_SCREEN_BODY();
}

extern "C" {

// 0x0204539c
IngredientMenu *IngredientMenu_Dtor(IngredientMenu *self) {
    ItemPickMenu_Destroy(self);
    return self;
}

// 0x02045404
IngredientMenu *IngredientMenu_DeletingDtor(IngredientMenu *self) {
    ItemPickMenu_Destroy(self);
    _ZdlPv(self);
    return self;
}

// 0x02045474
IngredientMenu *IngredientMenu_DtorBody(IngredientMenu *self) {
    ItemPickMenu_Destroy(self);
    return self;
}

static inline void DrawIcon(IconSpriteView *icon) {
    SpriteMgr_Add(g_SpriteMgr, 0, 0, &icon->pos, 1);
}

/* Update: touch on the slots, pages and buttons. */
// 0x020454dc
BOOL IngredientMenu_Update(IngredientMenu *self, ItemPickScene *scene) {
    BOOL done = (MenuState_Update(self) | Fade_IsActive(0)) ? TRUE : FALSE;
    self->btn23C4.VCall3();
    self->btn2408.VCall3();
    self->btn5EB0.VCall3();
    self->btn5EF0.VCall3();
    if (self->btn5EB0.touch.state == 1) {
        if (IngredientMenu_CountPicked(self) > 0) {
            if (self->nextState == self->id) {
                self->nextState = 0x7d;
                Sound_PlaySeq(0x6d, 2);
                if (self->nextState != self->id) {
                    IngredientMenu_StorePicked(self);
                    Fade_Start(6, 1, 0);
                }
            }
        } else if (g_GameData->language == 2) {
            StateMachine_PostText(self->owner, s_Txt_IngredientMenu_Update_FR, 0, 0, 0);
        } else if (g_GameData->language == 3) {
            StateMachine_PostText(self->owner, s_Txt_IngredientMenu_Update_DE, 0, 0, 0);
        } else if (g_GameData->language == 4) {
            StateMachine_PostText(self->owner, s_Txt_IngredientMenu_Update_IT, 0, 0, 0);
        } else if (g_GameData->language == 5) {
            StateMachine_PostText(self->owner, s_Txt_IngredientMenu_Update_ES, 0, 0, 0);
        } else if (g_GameData->language == 1) {
            StateMachine_PostText(self->owner, s_Txt_IngredientMenu_Update_EN, 0, 0, 0);
        }
    } else if (self->btn5EF0.touch.state == 1 && self->nextState == self->id && ScriptStarted(self) == 0) {
        Sound_PlaySeq(0x6d, 2);
        Cooking_SetIngredientList(NULL, 0);
        ScriptMgr_RunScript(scene->runner, 0x213, 0, 0, 0, 0, 0, 0, 0);
        ScriptStarted(self) = 1;
        return FALSE;
    }
    if (!done) {
        int page = self->page;
        if (self->btn23C4.touch.state == 2) {
            self->page = page <= 0 ? self->capacity : page - 1;
        }
        if (self->btn2408.touch.state == 2) {
            self->page = self->page >= self->capacity ? 0 : self->page + 1;
        }
        if (self->page != page) {
            IngredientMenu_UpdateSlots(self);
            self->redraw = 1;
            ClearText(self->owner);
        }
        int up = self->btn23C4.touch.state & 2 ? 1 : 0;
        int down = self->btn2408.touch.state & 2 ? 1 : 0;
        done = (up | down) ? 1 : 0;
    }
    if (!done && (g_TouchFlags & 8)) {
        int pos = IngredientMenu_SlotAtPoint(g_TouchX, g_TouchY);
        if (pos != -1) {
            ItemSlotView *view = &self->slots[pos];
            if (view->item.id == -1 || self->marked[IngredientMenu_SlotToPos(self, pos)] != 0) {
                ClearText(self->owner);
                IngredientMenu_MarkItem(self, view, 0);
                IngredientMenu_UpdateSlots(self);
                self->redraw = 1;
            } else if (IngredientMenu_CountPicked(self) >= 8) {
                IngredientMenu_ShowEnoughText(self);
            } else if (Item_GetKind(&view->item) != 1) {
                IngredientMenu_ShowUnusableText(self);
            } else if (_Z12Item_GetNamePK4ItemPc(&view->item, &Arr5D68(self)->At(0))) {
                StateMachine_PostText(self->owner, (const char *)&Arr5D68(self)->At(0), 0, 0, 0);
                IngredientMenu_MarkItem(self, view, 1);
                IngredientMenu_UpdateSlots(self);
                self->redraw = 1;
            }
        }
    }
    return done;
}

/* Draw: buttons, page text, slots and item icons. */
// 0x02045b80
void IngredientMenu_Draw(IngredientMenu *self) {
    MenuState_Draw(self);
    self->btn23C4.VCall2();
    self->btn2408.VCall2();
    if (self->redraw) {
        IngredientMenu_RefreshPage(self);
        self->redraw = 0;
    }
    BOOL any = FALSE;
    for (int i = 0; i < 0x15; i++) {
        IngredientMenu_DrawSlotCount(self, i);
        any = (any | IngredientMenu_LoadIcon(self, i)) ? TRUE : FALSE;
        DrawIcon(&self->icons[i]);
    }
    if (any) {
        Pal_ApplyObjExtBlend(0);
        Pal_MarkObjExtDirty(0);
    }
    self->btn5EB0.VCall2();
    SpriteMgr_AddDefault(&self->btn5EB0.pos);
    self->btn5EF0.VCall2();
    SpriteMgr_AddDefault(&self->btn5EF0.pos);
}

/* Loads the glyphs and the screen into VRAM. */

// 0x02045ca4
void IngredientMenu_Load(IngredientMenu *self) {
    MenuState_Load(self);
    DC_FlushRange(self->glyphs, 0x3000);
    GXS_LoadBG1Char(self->glyphs, g_MenuTextFirstChr << 5, 0x3000);
    ScreenBuf_Load(&self->counts, GXS_LoadBG1Scr, 0);
    for (int i = 0; i < 0x15; i++) {
        IngredientMenu_UpdateIcon(self, i);
    }
}

// 0x02045d18
void IngredientMenu_PostVBlank(IngredientMenu *self, void *scene) {
    if (Fade_IsActive(0)) {
        return;
    }
    if (self->nextState != self->id) {
        StateArg arg;
        arg.unk0 = 0;
        StateMachine_ChangeState(self->owner, self->nextState, &arg, 0);
    }
    MenuState_PostVBlank(self, scene);
}

/* Entry (x, y) of the BG screen of the menu state base. */
static inline u16 &ScreenAt(IngredientMenu *self, int x, int y) {
    return ((ScreenBuf *)&self->screen)->At(x + y * self->screen.width);
}

/* Refreshes the views of all slots. */

// 0x02045d7c
void IngredientMenu_RefreshPage(IngredientMenu *self) {
    if (self->capacity != 0) {
        if (self->page <= Rucksack_GetLevel()) {
            TextPrinter printer;
            TextPrinter_Construct(&printer, &self->counts, g_MenuTextFirstChr, self->glyphs, &g_TextStyle);
            TextPrinter_Printf(&printer, 0xc, 9, s_IngredientMenu_RefreshPage_0[g_GameData->language * 2 - 2], self->page + 1,
                          self->capacity + 1);
        } else {
            TextPrinter printer;
            TextPrinter_Construct(&printer, &self->counts, g_MenuTextFirstChr, self->glyphs, &g_TextStyle);
            TextPrinter_Printf(&printer, 0xc, 9, s_IngredientMenu_RefreshPage_0[g_GameData->language * 2 - 1], self->page + 1,
                          self->capacity + 1);
        }
    }
    for (int i = 0; i < 0x15; i++) {
        IngredientMenu_DrawSlotFrame(self, i, IngredientMenu_SlotToPos(self, i));
        IngredientMenu_DrawSlotCount(self, i);
    }
}

// 0x02045ee0
void IngredientMenu_UpdateSlots(IngredientMenu *self) {
    for (int slot = 0; slot < 0x15; slot++) {
        Item item;
        IngredientMenu_GetItemAt(self, IngredientMenu_SlotToPos(self, slot), &item);
        self->slots[slot].changed = !Item_Equals(&item, &self->slots[slot].item);
        self->slots[slot].redraw = item.unk3 != self->slots[slot].item.unk3;
        self->slots[slot].item = item;
    }
}

/* Draws the 2x2 frame of a slot (marked, held tool, equipment or plain). */
// 0x02045fa4
void IngredientMenu_DrawSlotFrame(IngredientMenu *self, int slot, int pos) {
    if (slot == -1) {
        return;
    }
    int bank = 0;
    if (self->marked[pos] != 0) {
        bank = 2;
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
    int y = IngredientMenu_GetSlotY(slot);
    ScreenBuf_Blit(&self->counts, &frame, IngredientMenu_GetSlotX(slot) >> 3, y >> 3);
    IArrayU16_DtorBody(frame.arr);
    SizeBase_Dtor(&frame);
}

/* Draws the two count digits of a slot (blank for counts below 2). */
// 0x020460e4
void IngredientMenu_DrawSlotCount(IngredientMenu *self, int slot) {
    ItemSlotView *view = &self->slots[slot];
    if (!view->redraw) {
        return;
    }
    int count = view->item.unk3;
    int x = IngredientMenu_GetSlotX(slot) >> 3;
    int ones;
    int y = (IngredientMenu_GetSlotY(slot) + 0x10) >> 3;
    int tens = count / 10;
    ones = count % 10;
    if (count > 1) {
        u16 tile;
        if (tens <= 0) {
            tile = 1;
        } else {
            tile = self->digitTiles.Entry(tens);
        }
        ScreenAt(self, x, y) = tile;
        ScreenAt(self, x + 1, y) = self->digitTiles.Entry(ones);
    } else {
        ScreenAt(self, x, y) = 1;
        ScreenAt(self, x + 1, y) = 1;
    }
    view->redraw = 0;
}

/* Draws the item icon of a slot into its OBJ tile/palette bank. */

// 0x02046260
BOOL IngredientMenu_LoadIcon(IngredientMenu *self, int slot) {
    ItemSlotView *view = &self->slots[slot];
    if (view->changed && !Item_IsNone(&view->item)) {
        u16 tile = IngredientMenu_GetIconTile(slot, !view->shown);
        u16 palette = IngredientMenu_GetIconPalette(slot, !view->shown);
        ItemIcon_Load(view->item.id, view->item.variant, tile, palette, 0);
        return TRUE;
    }
    return FALSE;
}

/* Updates the icon sprite of a slot after IngredientMenu_LoadIcon (hidden when the slot is empty). */

// 0x020462fc
void IngredientMenu_UpdateIcon(IngredientMenu *self, int slot) {
    ItemSlotView *view = &self->slots[slot];
    if (!view->changed) {
        return;
    }
    IconSpriteView *icon = &self->icons[slot];
    if (Item_IsNone(&view->item)) {
        UiPos_SetVisible(&icon->pos, 0);
    } else {
        u16 tile = IngredientMenu_GetIconTile(slot, !view->shown);
        u16 palette = IngredientMenu_GetIconPalette(slot, !view->shown);
        ItemIcon_SetOam(view->item.id, tile, palette, &icon->pos);
        icon->pos.x = (IngredientMenu_GetSlotX(slot) + 8) << 8;
        icon->pos.y = (IngredientMenu_GetSlotY(slot) + 8) << 8;
        icon->pos.unkC = 1;
        UiPos_SetVisible(&icon->pos, 1);
        view->shown = !view->shown;
    }
    view->changed = 0;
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
void IngredientMenu_Dtor(void);
void IngredientMenu_DeletingDtor(void);
void IngredientMenu_Update(void);
void IngredientMenu_Draw(void);
void State_DefaultDrawMain(void);
void IngredientMenu_Load(void);
void IngredientMenu_PostVBlank(void);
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
void Vt0217f594_Dtor(void);
void Vt0217f594_DeletingDtor(void);
void Vt0217f5a4_Dtor(void);
void Vt0217f5a4_DeletingDtor(void);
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
extern char s_Txt_IngredientMenu_RefreshPage_0_0[];
extern char s_Txt_IngredientMenu_RefreshPage_0_1[];
extern char s_Txt_IngredientMenu_RefreshPage_0_2[];
extern char s_Txt_IngredientMenu_RefreshPage_0_3[];
extern char s_Txt_IngredientMenu_RefreshPage_0_4[];
extern char s_Txt_IngredientMenu_RefreshPage_0_5[];
extern char s_Txt_IngredientMenu_RefreshPage_0_6[];
extern char s_Txt_IngredientMenu_RefreshPage_0_7[];
extern char s_Txt_IngredientMenu_RefreshPage_0_8[];
extern char s_Txt_IngredientMenu_RefreshPage_0_9[];
#pragma explicit_zero_data on
u32 data_0217f48c[] = {
    0xffff0000, 0x00000000, 0x00000002, 0x00000004,
};
const char *s_IngredientMenu_RefreshPage_0[] = {
        s_Txt_IngredientMenu_RefreshPage_0_0,     s_Txt_IngredientMenu_RefreshPage_0_1,
        s_Txt_IngredientMenu_RefreshPage_0_2,     s_Txt_IngredientMenu_RefreshPage_0_3,
        s_Txt_IngredientMenu_RefreshPage_0_4,     s_Txt_IngredientMenu_RefreshPage_0_5,
        s_Txt_IngredientMenu_RefreshPage_0_6,     s_Txt_IngredientMenu_RefreshPage_0_7,
        s_Txt_IngredientMenu_RefreshPage_0_8,     s_Txt_IngredientMenu_RefreshPage_0_9,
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
void *vtbl_IngredientMenu[] = {
    (void *)IngredientMenu_Dtor, (void *)IngredientMenu_DeletingDtor, (void *)IngredientMenu_Update,
    (void *)IngredientMenu_Draw, (void *)State_DefaultDrawMain, (void *)IngredientMenu_Load,
    (void *)IngredientMenu_PostVBlank, (void *)State_DefaultOnNewDay, (void *)State_DefaultVfunc20,
    (void *)State_DefaultVfunc24, (void *)MenuState_OnMessage, NULL,
    NULL, (void *)ArrayU8x92_Dtor, (void *)ArrayU8x92_DeletingDtor,
    (void *)_ZN5ArrayIhLi92EE5BeginEv, (void *)_ZNK5ArrayIhLi92EE5BeginEv, (void *)_ZN5ArrayIhLi92EE3EndEv,
    (void *)_ZNK5ArrayIhLi92EE3EndEv, (void *)_ZNK5ArrayIhLi92EE4SizeEv, (void *)_ZN5ArrayIhLi92EE2AtEi,
    (void *)_ZNK5ArrayIhLi92EE2AtEi, (void *)_ZNK5ArrayIhLi92EE6OffsetEv, NULL,
    NULL,
};
void *vtbl_Vt0217f594[] = {
    (void *)Vt0217f594_Dtor, (void *)Vt0217f594_DeletingDtor, NULL,
    NULL,
};
void *vtbl_Vt0217f5a4[] = {
    (void *)Vt0217f5a4_Dtor, (void *)Vt0217f5a4_DeletingDtor, NULL,
    NULL, (void *)StateMsg_Dtor, (void *)StateMsg_DeletingDtor,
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
char s_Txt_PickIsValidPos_FR[] = "EQ";
char s_Txt_PickIsValidPos_DE[] = "AR";
char s_Txt_IngredientMenu_Update_FR[] = "Choisis les ingr\xc2" "dients.";
char s_Txt_IngredientMenu_Update_DE[] = "Zutaten ausw\xbfhlen!";
char s_Txt_IngredientMenu_Update_IT[] = "Seleziona gli ingredienti.";
char s_Txt_IngredientMenu_Update_ES[] = "Selecciona los ingredientes.";
char s_Txt_IngredientMenu_Update_EN[] = "Select ingredients.";
char s_Txt_IngredientMenu_RefreshPage_0_0[] = "Rucksack    %2d/%2d";
char s_Txt_IngredientMenu_RefreshPage_0_1[] = "Refrigerator%2d/%2d";
char s_Txt_IngredientMenu_RefreshPage_0_2[] = "%2d/%2dsac \xbc dos    ";
char s_Txt_IngredientMenu_RefreshPage_0_3[] = "%2d/%2dr\xc2" "frig\xc2rateur";
char s_Txt_IngredientMenu_RefreshPage_0_4[] = "Rucksack   %2d/%2d";
char s_Txt_IngredientMenu_RefreshPage_0_5[] = "K\xd0hlschrank%2d/%2d";
char s_Txt_IngredientMenu_RefreshPage_0_6[] = "Zaino      %2d/%2d";
char s_Txt_IngredientMenu_RefreshPage_0_7[] = "Frigorifero%2d/%2d";
char s_Txt_IngredientMenu_RefreshPage_0_8[] = "Mochila    %2d/%2d";
char s_Txt_IngredientMenu_RefreshPage_0_9[] = "Frigor\xc5" "fico%2d/%2d";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
