extern "C" {

extern char s_RecipeToolStates[];
extern char s_RecipeScreen_InitScreen_0[];

extern char vtbl_TouchRect[];
extern char s_EmptyString[];
extern char vtbl_ArrU16Buf4[];
extern char vtbl_ArrU16Buf4_Array[];
extern char vtbl_ArrayU8_92[];
extern const unsigned int s_CookConfirm_Redraw_0;
extern char g_TextStyle[];
extern const char *const s_RecipeToolNames_FR[];
extern const char *const s_RecipeToolNames_DE[];
extern const char *const s_RecipeToolNames_IT[];
extern const char *const s_RecipeToolNames_ES[];
extern const char *const s_RecipeToolNames_EN[];
extern char vtbl_RecipeScreen[];
extern char vtbl_RecipeChrBase[];
extern char s_Fmt_RecipeScreen_Redraw_0[];
extern char s_Txt_RecipeScreen_Redraw_FR[];
extern char s_Txt_RecipeScreen_Redraw_DE[];
extern char s_Txt_RecipeScreen_Redraw_IT[];
extern char s_Txt_RecipeScreen_Redraw_ES[];
extern char s_Txt_RecipeScreen_Redraw_EN[];
extern char s_Txt_RecipeScreen_Redraw_1_FR[];
extern char s_Txt_RecipeScreen_Redraw_1_DE[];
extern char s_Txt_RecipeScreen_Redraw_1_IT[];
extern char s_Txt_RecipeScreen_Redraw_1_ES[];
extern char s_Txt_RecipeScreen_Redraw_1_EN[];
extern char s_RucksackBg1Chars[];
extern char s_TabPalette2[];
extern char s_CardListCells[];
extern char g_RecipeShown[];

extern char g_TouchFlags[];
extern char g_TouchY[];
extern char g_TouchX[];
extern char g_SpriteMgr[];
void ScreenBuf_CopyFrom(void *buf, const void *src);
void ScreenBuf_Blit(void *dst, void *src, int x, int y);
void UiButtonSprite_ConstructAt(void *self, int a1, int a2, int a3, int x, int y);
void ArrayU16x4_Construct(void *self);
void SpriteMgr_AddDefault(void *pos);
void BgChar_LoadSolid(void (*load)(const void *, unsigned int, unsigned int), int slot, int blocks, int color);
void Cooking_SetIngredientList(int a, int b);
void _Z17Recipe_GetUtensili(void);
void _Z21Recipe_GetIngredientsP4Itemi(void);

void _Z12Item_GetNamePK4ItemPc(void);
void *_Znam(unsigned int size);
void _ZdaPv(void *p);
void Pal_LoadBg(const void *src, int a1, int size, int a3);
void Pal_MarkObjExtDirty(int a);
void Pal_ApplyObjExtBlend(int a);
void SpriteMgr_Add(void *a, int b, int c, void *pos, int e);
void __cxa_vec_ctor(void *arr, unsigned int n, unsigned int size, void *ctor, void *dtor);

}  // extern "C"

#include "game/ListMenu.h"
#include "game/TouchRect.h"
#include "game/TextPrinter.h"
#include "game/item.h"
#include "game/GameData.h"
#include "game/data_table.h"

int Recipe_GetUtensil(int recipe);
extern "C" const char *Item_GetNameStr(const Item &item);
extern "C" GameData *g_GameData;

/* Item shown in a slot (ItemSlotView in game/StorageMenu.h). */
struct RecipeSlotView {
    Item item;    /* 0x0 */
    u8 changed;   /* 0x4: item changed since the last refresh */
    u8 redraw;    /* 0x5 */
    u8 shown;     /* 0x6: OBJ tile/palette bank of the icon */
    u8 pad7;
};

/* The slot fields of Screen02035fcc::unk5B78 (as in src/cook_recipe_020433e0.cpp). */
struct RecipeSlotFields {
    u8 base[0x5B78];
    RecipeSlotView views[10];  /* 0x5B78: dish, tool, ingredients */
    u8 marks[10];              /* 0x5BC8 */
};

static inline RecipeSlotFields *RecipeSlots(Screen02035fcc *self) {
    return (RecipeSlotFields *)self;
}

extern "C" const Item s_EmptyItem;  /* empty item */
extern "C" IconSpriteView *UiIconSprite_Construct(IconSpriteView *self);

/* Slot view with the inline constructor the original's member array loop runs. */
struct RecipeSlotInit {
    Item item;
    u8 changed;
    u8 redraw;
    u8 shown;
    u8 pad7;

    RecipeSlotInit() : item(s_EmptyItem), changed(0), redraw(0), shown(0) {}
};

#define REG_DB_BG1CNT (*(volatile u16 *)0x0400100A)
/* Item built from a dish id (passed as a temporary), as in src/cook_recipe_020433e0.cpp. */
struct RecipeDishItem : Item {
    RecipeDishItem(int item) { id = item; }
};

/* Local HeapArray<u8> (vtable vtbl_HeapArrayU8), as ByteBuf in src/cook_recipe_020433e0.cpp. */
extern "C" char vtbl_HeapArrayU8[];
struct RecipeGlyphVt {
    void *vtable;
    ~RecipeGlyphVt() {}
};
struct RecipeGlyphBuf : RecipeGlyphVt {
    int count;     /* 0x4 */
    u8 *data;      /* 0x8 */

    HeapArray<u8> *Arr() { return (HeapArray<u8> *)this; }
    RecipeGlyphBuf(int n) {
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

static inline int RecipePostMsg8(StateMachine *sm, u32 v) {
    return StateMachine_Post(sm, 8, v, 0, 0, 0);
}

/* Message 8 with the empty text s_EmptyString. */
static inline int RecipeClearText(StateMachine *sm) {
    return RecipePostMsg8(sm, (u32)s_EmptyString);
}

/* Name buffer of the touched slot (an array object at +0x5BD4). */
static inline IArray<char> *RecipeName(Screen02035fcc *self) {
    return (IArray<char> *)((u8 *)self + 0x5BD4);
}

/* Virtual slots of the recipe screen (vtable vtbl_RecipeScreen; declared for the calls only). */
class RecipeV {
public:
    virtual ~RecipeV();
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual BOOL GetSlotItem(int slot, Item *out);  /* slot 11 (0x2C): RecipeScreen_GetSlotItem */
    virtual void Redraw();                          /* slot 12 (0x30): RecipeScreen_Redraw */
};

/* Local ArrU16Buf<4> (2x2 tiles, vtables vtbl_ArrU16Buf4 / vtbl_ArrU16Buf4_Array), as LocalU16Buf4 in
   src/rucksack_02026db8.cpp. */
extern "C" void *SizeBase_Construct(void *self, int width, int height);
struct RecipeVtBase {
    void *vtable;
    ~RecipeVtBase() {}
};
struct RecipeSizeBase : RecipeVtBase {
    int width;
    int height;
    RecipeSizeBase(int w, int h) { SizeBase_Construct(this, w, h); }
};
struct RecipeU16Buffer : RecipeSizeBase {
    RecipeU16Buffer(int w, int h) : RecipeSizeBase(w, h) { vtable = vtbl_LocalU16Buffer; }
};
struct RecipeU16Buf4 : RecipeU16Buffer {
    u8 arr[0xC];
    RecipeU16Buf4() : RecipeU16Buffer(2, 2) {
        ArrayU16x4_Construct(arr);
        vtable = vtbl_ArrU16Buf4;
        *(void **)arr = vtbl_ArrU16Buf4_Array;
    }
    IArray<u16> *Arr() { return (IArray<u16> *)arr; }
};

/* Slot position {x, y} in pixels. */
struct RecipeSlotPos {
    u16 x;
    u16 y;
};

extern "C" {
extern const RecipeSlotPos s_RecipeSlotPos[];  /* touch cells of the slots (24x24) */
int RecipeScreen_SlotAtPoint(u16 x, u16 y);
BOOL Item_IsNone(const Item *item);
BOOL Item_Equals(const Item *a, const Item *b);
void RecipeScreen_UpdateSlots(Screen02035fcc *self);
void ItemIcon_Load(int id, int variant, u16 tile, u16 palette, BOOL sub);
void ItemIcon_SetOam(int id, u16 tile, u16 palette, UiPos *pos);
BOOL RecipeScreen_LoadIcon(Screen02035fcc *self, int slot);
}

int Recipe_GetDish(int recipe);
BOOL Item_GetName(const Item *item, char *buf);

extern "C" {

extern u32 g_MenuTextFirstChr;
int MenuState_Load(MenuState *self);
void ScreenBuf_Load(void *buf, void (*load)(const void *, u32, u32), int offset);
void RecipeScreen_DrawSlotFrame(Screen02035fcc *self, int slot, int arg);
void RecipeScreen_UpdateIcon(Screen02035fcc *self, int slot);
int RecipeScreen_SlotToPos(Screen02035fcc *self, int slot);
void GXS_LoadBG1Char(const void *src, u32 offset, u32 size);
void GXS_LoadBG1Scr(const void *src, u32 offset, u32 size);
void DC_FlushRange(const void *p, u32 size);
void __cxa_vec_cleanup(void *array, u32 count, u32 size, void (*dtor)(void *));
void _ZN12UiIconSpriteD1Ev(void *self);
BOOL Fade_IsActive(int);
void _ZdlPv(void *p);
void Fade_Start(int, int, int);
void Sound_PlaySeq(int, int);
void MenuState_Draw(MenuState *self, int arg);
void SizeBase_Dtor(void *self);
void IArrayU16_DtorBody(void *self);
void _Z14Recipe_GetDishi(void);
void *SizeBase_Construct(void *self, int width, int height);
void ArrayU16x768_Construct(void *self);
int MenuState_Update(MenuState *self);
MenuState *MenuState_Construct(MenuState *self, StateMachine *owner, int id, int screen);
void MenuState_DtorBody(MenuState *self);
void RecipeScreen_DrawSlotFrames(Screen02035fcc *self);
int RecipeScreen_GetSlotX(int slot);
extern const int s_RecipeToolItems[];  /* cooking tool item ids */
int RecipeScreen_GetSlotY(int slot);
u16 RecipeScreen_GetIconTile(int slot, BOOL b);
u16 RecipeScreen_GetIconPalette(int slot, BOOL b);

}  // extern "C"

/*
 * The recipe screen as a real class (layout of Screen02035fcc in game/ListMenu.h): its constructor is
 * emitted twice, C1 at 0x02035FCC (new, StateMachine_CreateState) and C2 at 0x020362C4 (base of the item list
 * screens CookRecipe_Construct / CookConfirm_Construct). The members are stand-ins with inline constructors (no
 * compiler vtables: this file does not own its data yet); the slot views are a member array of the
 * class, which gives the compiler's array construction loop [CT].
 */
struct RecipeScreenBase {
    void *vtable;
    u8 rest[0x23B0];

    RecipeScreenBase(StateMachine *owner, int id) {
        MenuState_Construct((MenuState *)this, owner, id, 0);
        vtable = vtbl_RecipeScreen;
    }
};

/* Member at +0x23B4 (vtable vtbl_RecipeChrBase {D1 RecipeChrBase_Dtor, D0 RecipeChrBase_DeletingDtor}): BG1 character / palette base. */
struct RecipeChrBase {
    void *vtable;
    int chr;  /* 0x23B8 */
    int pal;  /* 0x23BC */

    RecipeChrBase() : vtable(vtbl_RecipeChrBase), chr(1), pal(1) {}
};

struct RecipeCells {
    ConsObj obj;

    RecipeCells() { ConsObj_Construct(&obj); }
};

struct RecipeButton {
    u8 raw[0x40];

    RecipeButton(int py) {
        UiButton *ptr = (UiButton *)this;
        UiButtonSprite_ConstructAt(ptr, 5, 0, 0, 0x10, py);
        ptr->touch.vtable = (_ZTV11UiTouchBase + 0x8);
        ptr->touch.x = -16;
        ptr->touch.y = -12;
        ptr->touch.w = 0x20;
        ptr->touch.h = 0x18;
        ptr->touch.state = 0;
        *(void **)this = (_ZTV12UiButtonBase + 0x8);
        ptr->touch.vtable = (_ZTV12UiButtonBase + 0x24);
        *(void **)this = (_ZTV13UiTouchButton + 0x8);
        ptr->touch.vtable = (_ZTV13UiTouchButton + 0x24);
    }
};

struct RecipeIcons {
    u8 icons[10][0x1C];

    RecipeIcons() { __cxa_vec_ctor(icons, 10, 0x1c, (void *)UiIconSprite_Construct, (void *)_ZN12UiIconSpriteD1Ev); }
};

struct RecipeScreenBuf {
    u8 raw[0x610];

    RecipeScreenBuf() {
        U16Buf<768> *p_ = (U16Buf<768> *)this;
        SizeBase_Construct(p_, 0x20, 0x18);
        *(void **)this = vtbl_LocalU16Buffer;
        ArrayU16x768_Construct(&p_->arr);
        *(void **)this = (_ZTVN2vt9U16Buf768E + 0x8);
        *(void **)&p_->arr = (_ZTVN2vt9U16Buf768E + 0x2c);
    }
};

struct RecipeNameBuf {
    void *vtable;
    u8 rest[0x5C];

    RecipeNameBuf() : vtable(vtbl_ArrayU8_92) {}
};

class RecipeScreen : public RecipeScreenBase {
public:
    RecipeChrBase chrBase;     /* 0x23B4 */
    u8 chars[0x3000];          /* 0x23C0 */
    RecipeCells res53C0;       /* 0x53C0 */
    RecipeButton button53CC;   /* 0x53CC */
    RecipeButton button540C;   /* 0x540C */
    u8 refreshSlots;           /* 0x544C */
    u8 unk544D[3];
    RecipeIcons icons;         /* 0x5450 */
    RecipeScreenBuf screen2;   /* 0x5568 */
    RecipeSlotInit views[10];  /* 0x5B78 */
    u8 marks[10];              /* 0x5BC8 */
    u8 unk5BD2[2];
    RecipeNameBuf name;        /* 0x5BD4 */
    u8 redraw;                 /* 0x5C34 */
    u8 unk5C35[3];
    int nextState;             /* 0x5C38 */

    RecipeScreen(StateMachine *owner, int id);
    RecipeScreen(StateMachine *owner, int id, BOOL asBase);

    inline void InitScreen();
};

LM_ASSERT_OFFSET(RecipeScreen, res53C0, 0x53C0);
LM_ASSERT_OFFSET(RecipeScreen, icons, 0x5450);
LM_ASSERT_OFFSET(RecipeScreen, views, 0x5B78);
LM_ASSERT_OFFSET(RecipeScreen, name, 0x5BD4);
LM_ASSERT_OFFSET(RecipeScreen, nextState, 0x5C38);

/* Body shared by the two constructors. */
#define RECIPE_SCREEN_INIT(owner, id)                                                  \
    RecipeScreenBase(owner, id), button53CC(0x9c), button540C(0xb4), refreshSlots(1), \
        redraw(1), nextState(id)

void RecipeScreen::InitScreen() {
    REG_DB_BG1CNT = (REG_DB_BG1CNT & 0x43) | 0x208;
    REG_DB_BG1CNT = (REG_DB_BG1CNT & ~3) | 2;
    ScreenBuf_CopyFrom(&screen2, s_RecipeScreen_InitScreen_0);
    BgChar_LoadSolid(GXS_LoadBG1Char, 0, 1, 0);
    GXS_LoadBG1Char(s_RucksackBg1Chars, 0x20, (s_CardListCells - 0x20) - s_RucksackBg1Chars);
    Pal_LoadBg(s_TabPalette2, 0x20, s_CardListCells - s_TabPalette2, 0);
    Fade_Start(1, 1, 0);
}

// 0x02035fcc
/* Complete-object constructor (C1) of the state factory StateMachine_CreateState; its C2 copy is dead-stripped. */
RecipeScreen::RecipeScreen(StateMachine *owner, int id) : RECIPE_SCREEN_INIT(owner, id) {
    InitScreen();
}

extern "C" {

// 0x020362c0
/* D1 of the member at +0x23B4 (vtable vtbl_RecipeChrBase). */
void *RecipeChrBase_Dtor(void *self) {
    return self;
}

}  // extern "C"

// 0x020362c4
/* Second, identical constructor: the item list screens (CookRecipe_Construct, CookConfirm_Construct) call its base-object
   copy (C2); its C1 copy is dead-stripped [CT]. */
RecipeScreen::RecipeScreen(StateMachine *owner, int id, BOOL) : RECIPE_SCREEN_INIT(owner, id) {
    InitScreen();
}

extern "C" {

// 0x020365b8
void RecipeScreen_Redraw(Screen02035fcc *self) {  // Redraw (slot 12): dish, tool and ingredient texts
    ConsObj_Load(&self->res53C0, 0xb, 1, 1, 0);
    CellSprite_LoadCells(&self->button53CC, &self->res53C0, 0);
    CellSprite_LoadCells(&self->button540C, &self->res53C0, 1);
    self->recipe = *(int *)g_RecipeShown;
    self->tool = Recipe_GetUtensil(self->recipe);
    self->ingredientCount = Recipe_GetIngredients(self->ingredients, self->recipe);
    for (int i = 0; i < 10; i++) {
        self->unk5B78[0x50 + i] = i < self->ingredientCount + 2 ? 1 : 0;
    }
    RecipeGlyphBuf glyphs(0x1480);
    TextPrinter printer;
    TextPrinter_Construct(&printer, &self->screen2, s_CookConfirm_Redraw_0, glyphs.data, g_TextStyle);
    TextPrinter_Printf(&printer, 6, 9, s_Fmt_RecipeScreen_Redraw_0, Item_GetNameStr(RecipeDishItem(Recipe_GetDish(self->recipe))));
    if (g_GameData->language == 2) {
        TextPrinter_Printf(&printer, 6, 0xd, s_Txt_RecipeScreen_Redraw_FR);
    } else if (g_GameData->language == 3) {
        TextPrinter_Printf(&printer, 6, 0xd, s_Txt_RecipeScreen_Redraw_DE);
    } else if (g_GameData->language == 4) {
        TextPrinter_Printf(&printer, 6, 0xd, s_Txt_RecipeScreen_Redraw_IT);
    } else if (g_GameData->language == 5) {
        TextPrinter_Printf(&printer, 6, 0xd, s_Txt_RecipeScreen_Redraw_ES);
    }
    if (g_GameData->language == 1) {
        TextPrinter_Printf(&printer, 6, 0xd, s_Txt_RecipeScreen_Redraw_EN);
    }
    if (g_GameData->language == 2) {
        TextPrinter_Printf(&printer, 6, 0xf, s_Fmt_RecipeScreen_Redraw_0, s_RecipeToolNames_FR[self->tool]);
        TextPrinter_Printf(&printer, 6, 0x13, s_Txt_RecipeScreen_Redraw_1_FR);
    } else if (g_GameData->language == 3) {
        TextPrinter_Printf(&printer, 6, 0xf, s_Fmt_RecipeScreen_Redraw_0, s_RecipeToolNames_DE[self->tool]);
        TextPrinter_Printf(&printer, 6, 0x13, s_Txt_RecipeScreen_Redraw_1_DE);
    } else if (g_GameData->language == 4) {
        TextPrinter_Printf(&printer, 6, 0xf, s_Fmt_RecipeScreen_Redraw_0, s_RecipeToolNames_IT[self->tool]);
        TextPrinter_Printf(&printer, 6, 0x13, s_Txt_RecipeScreen_Redraw_1_IT);
    } else if (g_GameData->language == 5) {
        TextPrinter_Printf(&printer, 6, 0xf, s_Fmt_RecipeScreen_Redraw_0, s_RecipeToolNames_ES[self->tool]);
        TextPrinter_Printf(&printer, 6, 0x13, s_Txt_RecipeScreen_Redraw_1_ES);
    } else if (g_GameData->language == 1) {
        TextPrinter_Printf(&printer, 6, 0xf, s_Fmt_RecipeScreen_Redraw_0, s_RecipeToolNames_EN[self->tool]);
        TextPrinter_Printf(&printer, 6, 0x13, s_Txt_RecipeScreen_Redraw_1_EN);
    }
    u32 size = glyphs.Arr()->Size();
    DC_FlushRange(&glyphs.Arr()->At(0), size);
    size = glyphs.Arr()->Size();
    GXS_LoadBG1Char(&glyphs.Arr()->At(0), s_CookConfirm_Redraw_0 << 5, size);
    glyphs.Destroy();
    RecipeScreen_UpdateSlots(self);
    for (int k = 0; k < self->ingredientCount + 2; k++) {
        RecipeSlots(self)->views[k].changed = RecipeSlots(self)->views[k].redraw = 1;
    }
    RecipeClearText(self->owner);
}

static inline void RecipePostNoName(Screen02035fcc *self) {
    StateMachine_Post(self->owner, 8, (u32)s_EmptyString, 0, 0, 0);
}

// 0x02036ac0
int RecipeScreen_Update(Screen02035fcc *self) {  // Update
    int busy = (MenuState_Update(self) | Fade_IsActive(0)) ? TRUE : FALSE;
    ((UiDrawable *)&self->button53CC)->VCall3();
    ((UiDrawable *)&self->button540C)->VCall3();
    if (self->button53CC.touch.state == 1) {
        if (self->nextState == self->id) {
            self->nextState = ((const int *)s_RecipeToolStates)[self->tool];
            Sound_PlaySeq(0x6d, 2);
            if (self->nextState != self->id) {
                Fade_Start(6, 1, 0);
            }
        }
    } else if (self->button540C.touch.state == 1 && self->nextState == self->id) {
        self->nextState = 5;
        Sound_PlaySeq(0x6d, 2);
        if (self->nextState != self->id) {
            Cooking_SetIngredientList(0, 0);
            Fade_Start(6, 1, 0);
        }
    }
    if (!busy && (*(u8 *)g_TouchFlags & 8)) {
        int slot = RecipeScreen_SlotAtPoint(*(u16 *)g_TouchX, *(u16 *)g_TouchY);
        if (slot != -1) {
            RecipeSlotView *views = RecipeSlots(self)->views;
            int off = slot * 8;
            if (((Item *)((u8 *)views + off))->id == -1) {
                RecipePostNoName(self);
            } else if (Item_GetName((Item *)((u8 *)views + off), &RecipeName(self)->At(0))) {
                StateMachine_Post(self->owner, 8, (u32)&((IArray<char> *)&self->unk5B78[0x5C])->At(0), 0, 0, 0);
            }
        }
    }
    return busy;
}

// 0x02036d3c
void RecipeScreen_Draw(Screen02035fcc *self, int arg) {
    if (self->redraw) {
        self->redraw = 0;
        ((RecipeV *)self)->Redraw();
    }
    MenuState_Draw(self, arg);
    if (self->refreshSlots) {
        RecipeScreen_DrawSlotFrames(self);
        self->refreshSlots = 0;
    }
    BOOL loaded = FALSE;
    for (int i = 0; i < self->ingredientCount + 2; i++) {
        loaded = (loaded | RecipeScreen_LoadIcon(self, i)) ? TRUE : FALSE;
        if (i != 1 || self->tool != 5) {
            SpriteMgr_Add(g_SpriteMgr, 0, 0, &((IconSpriteView *)self->icons[i])->pos, 1);
        }
    }
    if (loaded) {
        Pal_ApplyObjExtBlend(0);
        Pal_MarkObjExtDirty(0);
    }
    ((UiDrawable *)&self->button53CC)->VCall2();
    SpriteMgr_AddDefault(&self->button53CC.pos);
    ((UiDrawable *)&self->button540C)->VCall2();
    SpriteMgr_AddDefault(&self->button540C.pos);
}

// 0x02036e84
void RecipeScreen_Load(Screen02035fcc *self) {
    MenuState_Load(self);
    DC_FlushRange(self->chars, 0x3000);
    GXS_LoadBG1Char(self->chars, g_MenuTextFirstChr << 5, 0x3000);
    ScreenBuf_Load(&self->screen2, GXS_LoadBG1Scr, 0);
    for (int i = 0; i < 10; i++) {
        RecipeScreen_UpdateIcon(self, i);
    }
}

// 0x02036ef0
void RecipeScreen_PostVBlank(Screen02035fcc *self, int arg) {
    if (Fade_IsActive(0)) {
        return;
    }
    if (self->nextState != self->id) {
        StateArg a;
        a.unk0 = 0;
        StateMachine_ChangeState(self->owner, self->nextState, &a, 0);
    }
    MenuState_PostVBlank(self, arg);
}

// 0x02036f54
void RecipeScreen_DrawSlotFrames(Screen02035fcc *self) {
    for (int i = 0; i < 10; i++) {
        int v = RecipeScreen_SlotToPos(self, i);
        if (i > 1) {
            RecipeScreen_DrawSlotFrame(self, i, v);
        }
    }
}

// 0x02036f94
void RecipeScreen_UpdateSlots(Screen02035fcc *self) {
    for (int i = 0; i < 10; i++) {
        Item item;
        ((RecipeV *)self)->GetSlotItem(RecipeScreen_SlotToPos(self, i), &item);
        RecipeSlots(self)->views[i].changed = !Item_Equals(&item, &RecipeSlots(self)->views[i].item);
        RecipeSlots(self)->views[i].redraw = item.unk3 != RecipeSlots(self)->views[i].item.unk3;
        RecipeSlots(self)->views[i].item.id = item.id;
        RecipeSlots(self)->views[i].item.variant = item.variant;
        RecipeSlots(self)->views[i].item.unk3 = item.unk3;
    }
}

// 0x02037060
void RecipeScreen_DrawSlotFrame(Screen02035fcc *self, int slot, int arg) {
    if (slot == -1) {
        return;
    }
    int bank = 0;
    if ((s8)RecipeSlots(self)->marks[arg] != 0) {
        bank = 2;
    }
    RecipeU16Buf4 frame;
    for (int i = 0; i < 4; i++) {
        int chr = i + (self->unk23B8 + bank * 4);
        int pal = self->unk23BC;
        u16 v = (chr & 0x3FF) | ((u32)(pal << 28) >> 16);
        frame.Arr()->At(i) = v;
    }
    int y = RecipeScreen_GetSlotY(slot);
    ScreenBuf_Blit(&self->screen2, &frame, RecipeScreen_GetSlotX(slot) >> 3, y >> 3);
    IArrayU16_DtorBody(frame.arr);
    SizeBase_Dtor(&frame);
}

// 0x02037174
BOOL RecipeScreen_LoadIcon(Screen02035fcc *self, int slot) {
    RecipeSlotView *view = &RecipeSlots(self)->views[slot];
    if (view->item.id == -1) {
        return FALSE;
    }
    if (view->changed && !Item_IsNone(&view->item)) {
        u16 tile = RecipeScreen_GetIconTile(slot, !view->shown);
        u16 palette = RecipeScreen_GetIconPalette(slot, !view->shown);
        ItemIcon_Load(view->item.id, view->item.variant, tile, palette, 0);
        return TRUE;
    }
    return FALSE;
}

// 0x0203722c
void RecipeScreen_UpdateIcon(Screen02035fcc *self, int slot) {
    RecipeSlotView *view = &RecipeSlots(self)->views[slot];
    if (view->item.id == -1 || !view->changed) {
        return;
    }
    IconSpriteView *icon = (IconSpriteView *)self->icons[slot];
    if (Item_IsNone(&view->item)) {
        UiPos_SetVisible(&icon->pos, 0);
    } else {
        u16 tile = RecipeScreen_GetIconTile(slot, !view->shown);
        u16 palette = RecipeScreen_GetIconPalette(slot, !view->shown);
        ItemIcon_SetOam(view->item.id, tile, palette, &icon->pos);
        icon->pos.x = (RecipeScreen_GetSlotX(slot) + 8) << 8;
        icon->pos.y = (RecipeScreen_GetSlotY(slot) + 8) << 8;
        icon->pos.unkC = 1;
        UiPos_SetVisible(&icon->pos, 1);
        view->shown = !view->shown;
    }
    view->changed = 0;
}

// 0x0203732c
/* Item shown in a slot: 0 the dish, 1 the cooking tool, 2.. the ingredients (id -1 = empty). */
BOOL RecipeScreen_GetSlotItem(Screen02035fcc *self, int slot, Item *out) {
    if (slot != -1) {
        switch (slot) {
        case 0:
            out->id = Recipe_GetDish(self->recipe);
            return TRUE;
        case 1:
            out->id = s_RecipeToolItems[self->tool];
            return TRUE;
        default:
            slot -= 2;
            if (slot < self->ingredientCount) {
                out->id = self->ingredients[slot].id;
                out->variant = self->ingredients[slot].variant;
                out->unk3 = self->ingredients[slot].unk3;
            } else {
                out->id = -1;
            }
            return TRUE;
        }
    }
    return FALSE;
}

// 0x020373d4
/* Slot x position. */
int RecipeScreen_GetSlotX(int slot) {
    switch (slot) {
    case 0:
        return 0x20;
    case 1:
        return 0x30;
    default:
        return (slot - 2) * 0x18 + 0x30;
    }
}

// 0x0203740c
/* Slot y position. */
int RecipeScreen_GetSlotY(int slot) {
    switch (slot) {
    case 0:
        return 0x48;
    case 1:
        return 0x78;
    default:
        return 0xa8;
    }
}

// 0x02037438
u16 RecipeScreen_GetIconTile(int slot, BOOL b) {
    return slot * 2 + 0x1b + (b ? 0 : 0x14);
}

// 0x0203745c
u16 RecipeScreen_GetIconPalette(int slot, BOOL b) {
    return slot + (b ? 0 : 10);
}

// 0x02037478
int RecipeScreen_SlotAtPoint(u16 x, u16 y) {
    for (u32 i = 2; i < 10; i++) {
        if (TouchRect(s_RecipeSlotPos[i].x, s_RecipeSlotPos[i].y, 0x18, 0x18).Contains(x, y)) {
            return i;
        }
    }
    return -1;
}

// 0x0203755c
int RecipeScreen_SlotToPos(Screen02035fcc *self, int slot) {
    return slot;
}

// 0x02037564
/* D0 of the member at +0x23B4. */
void *RecipeChrBase_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

// 0x02037578
Screen02035fcc *RecipeScreen_Dtor(Screen02035fcc *self) {
    __cxa_vec_cleanup(self->icons, 10, 0x1c, _ZN12UiIconSpriteD1Ev);
    self->res53C0.Destroy();
    MenuState_DtorBody(self);
    return self;
}

// 0x020375c8
Screen02035fcc *RecipeScreen_DeletingDtor(Screen02035fcc *self) {
    __cxa_vec_cleanup(self->icons, 10, 0x1c, _ZN12UiIconSpriteD1Ev);
    self->res53C0.Destroy();
    MenuState_DtorBody(self);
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
void RecipeScreen_Dtor(void);
void RecipeScreen_DeletingDtor(void);
void RecipeScreen_Update(void);
void RecipeScreen_Draw(void);
void State_DefaultDrawMain(void);
void RecipeScreen_Load(void);
void RecipeScreen_PostVBlank(void);
void State_DefaultOnNewDay(void);
void State_DefaultVfunc20(void);
void State_DefaultVfunc24(void);
void MenuState_OnMessage(void);
void RecipeScreen_GetSlotItem(void);
void RecipeScreen_Redraw(void);
void RecipeChrBase_Dtor(void);
void RecipeChrBase_DeletingDtor(void);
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
void ConsObj_Dtor(void);
void ConsObj_DeletingDtor(void);
void _ZN12UiButtonBaseD1Ev(void);
void _ZN12UiButtonBaseD0Ev(void);
void _ZN12UiButtonBase4DrawEv(void);
void _ZN12UiButtonBase6UpdateEv(void);
void _ZN12UiButtonBase7VFunc10Ev(void);
void _ZThn48_N12UiButtonBaseD1Ev(void);
void _ZThn48_N12UiButtonBaseD0Ev(void);
void _ZN11UiTouchBaseD1Ev(void);
void _ZN11UiTouchBaseD0Ev(void);
void ScreenBuf_Dtor(void);
void ScreenBuf_DeletingDtor(void);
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
extern char s_Txt_RecipeScreen_DeletingDtor_0[];
extern char s_Txt_RecipeScreen_DeletingDtor_1[];
extern char s_Txt_RecipeScreen_DeletingDtor_2[];
extern char s_Txt_RecipeScreen_DeletingDtor_3[];
extern char s_Txt_RecipeScreen_DeletingDtor_4[];
extern char s_Txt_RecipeScreen_DeletingDtor_5[];
extern char s_Txt_RecipeScreen_DeletingDtor_6[];
extern char s_Txt_RecipeScreen_DeletingDtor_7[];
extern char s_Txt_RecipeScreen_DeletingDtor_8[];
extern char s_Txt_RecipeScreen_DeletingDtor_9[];
extern char s_Txt_RecipeScreen_DeletingDtor_10[];
extern char s_Txt_RecipeScreen_DeletingDtor_11[];
extern char s_Txt_RecipeScreen_DeletingDtor_12[];
extern char s_Txt_RecipeScreen_DeletingDtor_13[];
extern char s_Txt_RecipeScreen_DeletingDtor_14[];
extern char s_Txt_RecipeScreen_DeletingDtor_15[];
extern char s_Txt_RecipeScreen_DeletingDtor_16[];
extern char s_Txt_RecipeScreen_DeletingDtor_17[];
extern char s_Txt_RecipeScreen_DeletingDtor_18[];
extern char s_Txt_RecipeScreen_DeletingDtor_19[];
extern char s_Txt_RecipeScreen_DeletingDtor_20[];
extern char s_Txt_RecipeScreen_DeletingDtor_21[];
extern char s_Txt_RecipeScreen_DeletingDtor_22[];
extern char s_Txt_RecipeScreen_DeletingDtor_23[];
extern char s_Txt_RecipeScreen_DeletingDtor_24[];
extern char s_Txt_RecipeScreen_DeletingDtor_25[];
extern char s_Txt_RecipeScreen_DeletingDtor_26[];
extern char s_Txt_RecipeScreen_DeletingDtor_27[];
extern char s_Txt_RecipeScreen_DeletingDtor_28[];
#pragma explicit_zero_data on
/* Per cooking tool: the state to change to (frying pan, pot, oven, mixer, steamer, no tool). */
extern const int s_RecipeToolStates[] = {
    20, 21, 22, 23, 24, 25,
};
/* Item id of each cooking tool, same order; -1 = none. */
extern const int s_RecipeToolItems[] = {
    195, 197, 196, 194, 198,  -1,
};
/* Pixel corners; RecipeScreen_SlotAtPoint tests entries 2..9, the ingredient slots. */
extern const RecipeSlotPos s_RecipeSlotPos[] = {
    {  52, 164 },
    {  52, 164 },
    {  52, 164 },
    {  76, 164 },
    { 100, 164 },
    { 124, 164 },
    { 148, 164 },
    { 172, 164 },
    { 196, 164 },
    { 220, 164 },
    {  32,  24 },
    {  24,  24 },
    { 164,  92 },
    {  52,  16 },
    {   8,  16 },
    {  16, 168 },
    {  96,  56 },
    {   4,   4 },
};
extern const U8Table<4> s_RecipeScreen_InitScreen_0 = { {
    0, 0, 0, 0,
} };
extern const MenuTemplates s_MenuTemplates_0214b09c = { { { 0, 4 }, { 0, 2 }, { 0, 3 } }, { { 2 }, { 6 }, { 5 }, { 4 }, { 3 } } };
u32 data_0217bd64[] = {
    0xffff0000, 0x00000002, 0x00000000, 0x00000004,
};
/* Cooking tool names per language, same order. */
const char *s_RecipeToolNames_FR[] = {
    s_Txt_RecipeScreen_DeletingDtor_0, s_Txt_RecipeScreen_DeletingDtor_1,
    s_Txt_RecipeScreen_DeletingDtor_2, s_Txt_RecipeScreen_DeletingDtor_3,
    s_Txt_RecipeScreen_DeletingDtor_4, s_Txt_RecipeScreen_DeletingDtor_5,
};
const char *s_RecipeToolNames_DE[] = {
     s_Txt_RecipeScreen_DeletingDtor_6,  s_Txt_RecipeScreen_DeletingDtor_7,
     s_Txt_RecipeScreen_DeletingDtor_8,  s_Txt_RecipeScreen_DeletingDtor_9,
    s_Txt_RecipeScreen_DeletingDtor_10, s_Txt_RecipeScreen_DeletingDtor_11,
};
const char *s_RecipeToolNames_IT[] = {
    s_Txt_RecipeScreen_DeletingDtor_12, s_Txt_RecipeScreen_DeletingDtor_13,
    s_Txt_RecipeScreen_DeletingDtor_14, s_Txt_RecipeScreen_DeletingDtor_15,
    s_Txt_RecipeScreen_DeletingDtor_16, s_Txt_RecipeScreen_DeletingDtor_17,
};
const char *s_RecipeToolNames_ES[] = {
    s_Txt_RecipeScreen_DeletingDtor_18, s_Txt_RecipeScreen_DeletingDtor_19,
    s_Txt_RecipeScreen_DeletingDtor_20, s_Txt_RecipeScreen_DeletingDtor_21,
    s_Txt_RecipeScreen_DeletingDtor_22, s_Txt_RecipeScreen_DeletingDtor_23,
};
const char *s_RecipeToolNames_EN[] = {
      s_Txt_RecipeScreen_DeletingDtor_24,   s_Txt_RecipeScreen_DeletingDtor_25,
      s_Txt_RecipeScreen_DeletingDtor_26,   s_Txt_RecipeScreen_DeletingDtor_15,
      s_Txt_RecipeScreen_DeletingDtor_27,   s_Txt_RecipeScreen_DeletingDtor_28,
                                    NULL,                                 NULL,
            (const char *)TouchRect_Dtor, (const char *)TouchRect_DeletingDtor,
                                    NULL,                                 NULL,
};
void *vtbl_RecipeScreen[] = {
    (void *)RecipeScreen_Dtor, (void *)RecipeScreen_DeletingDtor, (void *)RecipeScreen_Update,
    (void *)RecipeScreen_Draw, (void *)State_DefaultDrawMain, (void *)RecipeScreen_Load,
    (void *)RecipeScreen_PostVBlank, (void *)State_DefaultOnNewDay, (void *)State_DefaultVfunc20,
    (void *)State_DefaultVfunc24, (void *)MenuState_OnMessage, (void *)RecipeScreen_GetSlotItem,
    (void *)RecipeScreen_Redraw, NULL, NULL,
};
void *vtbl_RecipeChrBase[] = {
    (void *)RecipeChrBase_Dtor, (void *)RecipeChrBase_DeletingDtor, NULL,
    NULL, (void *)_ZN2vt7U16Buf4D1Ev, (void *)_ZN2vt7U16Buf4D0Ev,
    (void *)_ZN2vt7U16Buf43PtrEi, (void *)_ZNK2vt7U16Buf43PtrEi, (void *)_ZN2vt7U16Buf44DataEv,
    (void *)_ZNK2vt7U16Buf44DataEv, (void *)_ZNK2vt7U16Buf48ByteSizeEv, NULL,
    NULL, (void *)_ZThn12_N2vt7U16Buf4D1Ev, (void *)_ZThn12_N2vt7U16Buf4D0Ev,
    (void *)_ZN5ArrayItLi4EE5BeginEv, (void *)_ZNK5ArrayItLi4EE5BeginEv, (void *)_ZN5ArrayItLi4EE3EndEv,
    (void *)_ZNK5ArrayItLi4EE3EndEv, (void *)_ZNK5ArrayItLi4EE4SizeEv, (void *)_ZN5ArrayItLi4EE2AtEi,
    (void *)_ZNK5ArrayItLi4EE2AtEi, (void *)_ZNK5ArrayItLi4EE6OffsetEv, NULL,
    NULL, (void *)ArrayU8x92_Dtor, (void *)ArrayU8x92_DeletingDtor,
    (void *)_ZN5ArrayIhLi92EE5BeginEv, (void *)_ZNK5ArrayIhLi92EE5BeginEv, (void *)_ZN5ArrayIhLi92EE3EndEv,
    (void *)_ZNK5ArrayIhLi92EE3EndEv, (void *)_ZNK5ArrayIhLi92EE4SizeEv, (void *)_ZN5ArrayIhLi92EE2AtEi,
    (void *)_ZNK5ArrayIhLi92EE2AtEi, (void *)_ZNK5ArrayIhLi92EE6OffsetEv, NULL,
    NULL, (void *)StateMsg_Dtor, (void *)StateMsg_DeletingDtor,
    NULL, NULL, (void *)_ZN2vt9U16Buf768D1Ev,
    (void *)_ZN2vt9U16Buf768D0Ev, (void *)_ZN2vt9U16Buf7683PtrEi, (void *)_ZNK2vt9U16Buf7683PtrEi,
    (void *)_ZN2vt9U16Buf7684DataEv, (void *)_ZNK2vt9U16Buf7684DataEv, (void *)_ZNK2vt9U16Buf7688ByteSizeEv,
    NULL, NULL, (void *)_ZThn12_N2vt9U16Buf768D1Ev,
    (void *)_ZThn12_N2vt9U16Buf768D0Ev, (void *)_ZN5ArrayItLi768EE5BeginEv, (void *)_ZNK5ArrayItLi768EE5BeginEv,
    (void *)_ZN5ArrayItLi768EE3EndEv, (void *)_ZNK5ArrayItLi768EE3EndEv, (void *)_ZNK5ArrayItLi768EE4SizeEv,
    (void *)_ZN5ArrayItLi768EE2AtEi, (void *)_ZNK5ArrayItLi768EE2AtEi, (void *)_ZNK5ArrayItLi768EE6OffsetEv,
    NULL, NULL, (void *)HeapArrayU8_Dtor,
    (void *)HeapArrayU8_DeletingDtor, (void *)HeapArrayU8_Begin, (void *)HeapArrayU8_BeginConst,
    (void *)HeapArrayU8_End, (void *)HeapArrayU8_EndConst, (void *)HeapArrayU8_Size,
    (void *)HeapArrayU8_At, (void *)HeapArrayU8_AtConst, (void *)HeapArrayU8_Offset,
    NULL, NULL, (void *)Vt02174868_Dtor,
    (void *)Vt02174868_DeletingDtor, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL, (void *)ConsObj_Dtor,
    (void *)ConsObj_DeletingDtor, NULL, NULL,
    (void *)_ZN12UiButtonBaseD1Ev, (void *)_ZN12UiButtonBaseD0Ev, (void *)_ZN12UiButtonBase4DrawEv,
    (void *)_ZN12UiButtonBase6UpdateEv, (void *)_ZN12UiButtonBase7VFunc10Ev, NULL,
    NULL, (void *)_ZThn48_N12UiButtonBaseD1Ev, (void *)_ZThn48_N12UiButtonBaseD0Ev,
    NULL, NULL, (void *)_ZN11UiTouchBaseD1Ev,
    (void *)_ZN11UiTouchBaseD0Ev, NULL, NULL,
    (void *)ScreenBuf_Dtor, (void *)ScreenBuf_DeletingDtor, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, (void *)BufRectSrc_Dtor, (void *)BufRectSrc_DeletingDtor,
    (void *)BufRect_Index, NULL, NULL,
    (void *)BufRectDst_Dtor, (void *)BufRectDst_DeletingDtor, (void *)BufRect_Index,
    NULL, NULL, (void *)ArrayU16x4_Dtor,
    (void *)ArrayU16x4_DeletingDtor, (void *)_ZN5ArrayItLi4EE5BeginEv, (void *)_ZNK5ArrayItLi4EE5BeginEv,
    (void *)_ZN5ArrayItLi4EE3EndEv, (void *)_ZNK5ArrayItLi4EE3EndEv, (void *)_ZNK5ArrayItLi4EE4SizeEv,
    (void *)_ZN5ArrayItLi4EE2AtEi, (void *)_ZNK5ArrayItLi4EE2AtEi, (void *)_ZNK5ArrayItLi4EE6OffsetEv,
    NULL, NULL, (void *)ArrayU16x768_Dtor,
    (void *)ArrayU16x768_DeletingDtor, (void *)_ZN5ArrayItLi768EE5BeginEv, (void *)_ZNK5ArrayItLi768EE5BeginEv,
    (void *)_ZN5ArrayItLi768EE3EndEv, (void *)_ZNK5ArrayItLi768EE3EndEv, (void *)_ZNK5ArrayItLi768EE4SizeEv,
    (void *)_ZN5ArrayItLi768EE2AtEi, (void *)_ZNK5ArrayItLi768EE2AtEi, (void *)_ZNK5ArrayItLi768EE6OffsetEv,
    NULL, NULL, (void *)Vt02174c8c_Dtor,
    (void *)Vt02174c8c_DeletingDtor, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL, (void *)SizeBase_VDtor,
    (void *)SizeBase_DeletingDtor, NULL, NULL,
    NULL, NULL, (void *)RectObj_Dtor,
    (void *)RectObj_DeletingDtor, (void *)0x1, NULL,
    NULL, NULL, NULL,
    (void *)BufRect_Dtor, (void *)BufRect_DeletingDtor, (void *)BufRect_Index,
};
char s_Txt_RecipeScreen_DeletingDtor_0[] = "\x81@Po\xc3le \xbc frire";
char s_Txt_RecipeScreen_DeletingDtor_1[] = "\x81@Marmite";
char s_Txt_RecipeScreen_DeletingDtor_2[] = "\x81@Four";
char s_Txt_RecipeScreen_DeletingDtor_3[] = "\x81@Mixeur";
char s_Txt_RecipeScreen_DeletingDtor_4[] = "\x81@Cocotte-minute";
char s_Txt_RecipeScreen_DeletingDtor_5[] = "  Sans ustensile";
char s_Txt_RecipeScreen_DeletingDtor_6[] = "\x81@Bratpfanne";
char s_Txt_RecipeScreen_DeletingDtor_7[] = "\x81@Topf";
char s_Txt_RecipeScreen_DeletingDtor_8[] = "\x81@Ofen";
char s_Txt_RecipeScreen_DeletingDtor_9[] = "\x81@K\xd0" "chenmaschine";
char s_Txt_RecipeScreen_DeletingDtor_10[] = "\x81@D\xbfmpfer";
char s_Txt_RecipeScreen_DeletingDtor_11[] = "  Ohne Ger\xbft";
char s_Txt_RecipeScreen_DeletingDtor_12[] = "\x81@Padella";
char s_Txt_RecipeScreen_DeletingDtor_13[] = "\x81@Pentola";
char s_Txt_RecipeScreen_DeletingDtor_14[] = "\x81@Forno";
char s_Txt_RecipeScreen_DeletingDtor_15[] = "\x81@Mixer";
char s_Txt_RecipeScreen_DeletingDtor_16[] = "\x81@Pentola a vapore";
char s_Txt_RecipeScreen_DeletingDtor_17[] = "Nessuno";
char s_Txt_RecipeScreen_DeletingDtor_18[] = "\x81@Sart\xc2n";
char s_Txt_RecipeScreen_DeletingDtor_19[] = "\x81@Olla";
char s_Txt_RecipeScreen_DeletingDtor_20[] = "\x81@Horno";
char s_Txt_RecipeScreen_DeletingDtor_21[] = "\x81@Batidora";
char s_Txt_RecipeScreen_DeletingDtor_22[] = "\x81@Vaporera";
char s_Txt_RecipeScreen_DeletingDtor_23[] = "N/P";
char s_Txt_RecipeScreen_DeletingDtor_24[] = "\x81@Frying Pan";
char s_Txt_RecipeScreen_DeletingDtor_25[] = "\x81@Pot";
char s_Txt_RecipeScreen_DeletingDtor_26[] = "\x81@Oven";
char s_Txt_RecipeScreen_DeletingDtor_27[] = "\x81@Steamer";
char s_Txt_RecipeScreen_DeletingDtor_28[] = "N/A";
char s_Fmt_RecipeScreen_Redraw_0[] = "%s";
char s_Txt_RecipeScreen_Redraw_FR[] = "Ustensile de cuisine";
char s_Txt_RecipeScreen_Redraw_DE[] = "Kochutensil";
char s_Txt_RecipeScreen_Redraw_IT[] = " Utensili da cucina";
char s_Txt_RecipeScreen_Redraw_ES[] = " Utensilios de cocina";
char s_Txt_RecipeScreen_Redraw_EN[] = " Cooking Tools";
char s_Txt_RecipeScreen_Redraw_1_FR[] = "Ingr\xc2" "dients";
char s_Txt_RecipeScreen_Redraw_1_DE[] = "Zutaten";
char s_Txt_RecipeScreen_Redraw_1_IT[] = "Ingredienti";
char s_Txt_RecipeScreen_Redraw_1_ES[] = "Ingredientes";
char s_Txt_RecipeScreen_Redraw_1_EN[] = "Ingredients";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
