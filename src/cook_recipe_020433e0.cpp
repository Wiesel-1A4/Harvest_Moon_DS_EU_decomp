// State 0x7A (item list screen, game/ItemListMenu.h): constructor and slot 12.

#include "game/ItemListMenu.h"
#include "game/StorageMenu.h"
#include "game/GameData.h"
#include "game/TextPrinter.h"
#include "game/item.h"

int Recipe_GetUtensil(int recipe);

/* Fields of the recipe screen in Screen02035fcc::unk5B78. */
struct ItemListFields {
    u8 base[0x5B78];
    ItemSlotView views[10];  /* 0x5B78: dish, tool, ingredients */
    u8 marks[10];            /* 0x5BC8: ingredient in the rucksack (from slot 2) */
};

static inline ItemListFields *Fields(ItemListMenu *self) {
    return (ItemListFields *)self;
}

/* Item built from a dish id (passed as a temporary). */
struct DishItem : Item {
    DishItem(int item) { id = item; }
};

extern "C" char vtbl_HeapArrayU8[];
extern "C" char s_EmptyString[];
extern "C" void *_Znam(u32 size);
extern "C" void _ZdaPv(void *p);

/* Stand-in for the polymorphic base part of a local HeapArray (see src/rucksack_02026db8.cpp). */
struct VtBase {
    void *vtable;  /* 0x0 */
    ~VtBase() {}
};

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

static inline int PostMsg8(StateMachine *sm, u32 v) {
    return StateMachine_Post(sm, 8, v, 0, 0, 0);
}

/* Message 8 with the empty text s_EmptyString. */
static inline int ClearText(StateMachine *sm) {
    return PostMsg8(sm, (u32)s_EmptyString);
}

extern "C" {
ItemListMenu *_ZN12RecipeScreenC2EP12StateMachineii(ItemListMenu *self, StateMachine *owner, int id);

extern char vtbl_HeapArrayU8[];
extern char _ZTV12UiButtonBase[];
extern char _ZTV12UiButtonBase[];
extern char _ZTV11UiTouchBase[];
extern char vtbl_StateMsg[];
extern char s_EmptyString[];
extern char _ZTV13UiTouchButton[];
extern char _ZTV13UiTouchButton[];
extern const u32 s_CookConfirm_Redraw_0;
extern char g_TextStyle[];
extern const char *const s_CookRecipe_Redraw_FR[];
extern const char *const s_CookRecipe_Redraw_DE[];
extern const char *const s_CookRecipe_Redraw_IT[];
extern const char *const s_CookRecipe_Redraw_ES[];
extern const char *const s_CookRecipe_Redraw_EN[];
extern char vtbl_CookRecipe[];
extern char s_Fmt_CookRecipe_Redraw_0[];
extern char s_Txt_CookRecipe_Redraw_FR[];
extern char s_Txt_CookRecipe_Redraw_DE[];
extern char s_Txt_CookRecipe_Redraw_IT[];
extern char s_Txt_CookRecipe_Redraw_ES[];
extern char s_Txt_CookRecipe_Redraw_EN[];
extern char s_Txt_CookRecipe_Redraw_1_FR[];
extern char s_Txt_CookRecipe_Redraw_1_DE[];
extern char s_Txt_CookRecipe_Redraw_1_IT[];
extern char s_Txt_CookRecipe_Redraw_1_ES[];
extern char s_Txt_CookRecipe_Redraw_1_EN[];
extern int g_RecipeShown;
extern int g_CookUtensil;
extern GameData *g_GameData;
void RecipeScreen_UpdateSlots(ItemListMenu *self);
BOOL Inventory_HasInRucksackOrFridge(const Item *item);
const char *Item_GetNameStr(const Item &item);
void GXS_LoadBG1Char(const void *src, u32 offset, u32 size);
void DC_FlushRange(const void *p, u32 size);

// 0x020433e0
CookRecipeScreen *CookRecipe_Construct(CookRecipeScreen *self, StateMachine *owner, int id) {
    _ZN12RecipeScreenC2EP12StateMachineii(self, owner, id);
    self->vtable = vtbl_CookRecipe;
    self->unk5C68 = 1;
    self->unk5C69 = 0;
    self->unk5C6A = 0;
    ConsObj_Construct(&self->cells5C6C);
    LIST_BUTTON_CONSTRUCT(b0, self->btn5C78, 5, 0x10, 0x84);
    LIST_BUTTON_CONSTRUCT(b1, self->btn5CB8, 5, 0x10, 0x9c);
    LIST_BUTTON_CONSTRUCT_P(b2, self->btn5CF8, 5, 0x10, 0xb4);
    return self;
}

// 0x020435b4
void CookRecipe_Redraw(CookRecipeScreen *self) {
    ConsObj_Load(&self->cells5C6C, 0xc, 1, 1, 0);
    CellSprite_LoadCells(&self->btn5C78, &self->cells5C6C, 0);
    CellSprite_LoadCells(&self->btn5CB8, &self->cells5C6C, 1);
    CellSprite_LoadCells(&self->btn5CF8, &self->cells5C6C, 2);
    self->recipe = g_RecipeShown;
    g_CookUtensil = self->tool = Recipe_GetUtensil(self->recipe);
    self->ingredientCount = Recipe_GetIngredients(self->ingredients, self->recipe);
    /* The marks (0x5BC8) are indexed through unk5B78: a separate array member gets the loops
       strength-reduced into pointers, which the original does not do. */
    for (int i = 0; i < 10; i++) {
        self->unk5B78[0x50 + i] = 0;
    }
    for (int j = 0; j < self->ingredientCount; j++) {
        if (Inventory_HasInRucksackOrFridge(&self->ingredients[j])) {
            self->unk5B78[0x50 + j + 2] = 1;
        } else {
            self->unk5C68 = 0;
        }
    }
    ByteBuf glyphs(0x1480);
    TextPrinter printer;
    TextPrinter_Construct(&printer, &self->screen2, s_CookConfirm_Redraw_0, glyphs.data, &g_TextStyle);
    TextPrinter_Printf(&printer, 6, 9, s_Fmt_CookRecipe_Redraw_0, Item_GetNameStr(DishItem(Recipe_GetDish(self->recipe))));
    if (g_GameData->language == 2) {
        TextPrinter_Printf(&printer, 6, 0xd, s_Txt_CookRecipe_Redraw_FR);
    } else if (g_GameData->language == 3) {
        TextPrinter_Printf(&printer, 6, 0xd, s_Txt_CookRecipe_Redraw_DE);
    } else if (g_GameData->language == 4) {
        TextPrinter_Printf(&printer, 6, 0xd, s_Txt_CookRecipe_Redraw_IT);
    } else if (g_GameData->language == 5) {
        TextPrinter_Printf(&printer, 6, 0xd, s_Txt_CookRecipe_Redraw_ES);
    } else if (g_GameData->language == 1) {
        TextPrinter_Printf(&printer, 6, 0xd, s_Txt_CookRecipe_Redraw_EN);
    }
    if (g_GameData->language == 2) {
        TextPrinter_Printf(&printer, 6, 0xf, s_Fmt_CookRecipe_Redraw_0, s_CookRecipe_Redraw_FR[self->tool]);
        TextPrinter_Printf(&printer, 6, 0x13, s_Txt_CookRecipe_Redraw_1_FR);
    } else if (g_GameData->language == 3) {
        TextPrinter_Printf(&printer, 6, 0xf, s_Fmt_CookRecipe_Redraw_0, s_CookRecipe_Redraw_DE[self->tool]);
        TextPrinter_Printf(&printer, 6, 0x13, s_Txt_CookRecipe_Redraw_1_DE);
    } else if (g_GameData->language == 4) {
        TextPrinter_Printf(&printer, 6, 0xf, s_Fmt_CookRecipe_Redraw_0, s_CookRecipe_Redraw_IT[self->tool]);
        TextPrinter_Printf(&printer, 6, 0x13, s_Txt_CookRecipe_Redraw_1_IT);
    } else if (g_GameData->language == 5) {
        TextPrinter_Printf(&printer, 6, 0xf, s_Fmt_CookRecipe_Redraw_0, s_CookRecipe_Redraw_ES[self->tool]);
        TextPrinter_Printf(&printer, 6, 0x13, s_Txt_CookRecipe_Redraw_1_ES);
    } else if (g_GameData->language == 1) {
        TextPrinter_Printf(&printer, 6, 0xf, s_Fmt_CookRecipe_Redraw_0, s_CookRecipe_Redraw_EN[self->tool]);
        TextPrinter_Printf(&printer, 6, 0x13, s_Txt_CookRecipe_Redraw_1_EN);
    }
    u32 size = glyphs.Arr()->Size();
    DC_FlushRange(&glyphs.Arr()->At(0), size);
    size = glyphs.Arr()->Size();
    GXS_LoadBG1Char(&glyphs.Arr()->At(0), s_CookConfirm_Redraw_0 << 5, size);
    glyphs.Destroy();
    RecipeScreen_UpdateSlots(self);
    for (int k = 0; k < self->ingredientCount + 2; k++) {
        Fields(self)->views[k].changed = Fields(self)->views[k].redraw = 1;
    }
    ClearText(self->owner);
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void CookRecipe_Dtor(void);
void CookRecipe_DeletingDtor(void);
void CookRecipe_Update(void);
void CookRecipe_Draw(void);
void State_DefaultDrawMain(void);
void RecipeScreen_Load(void);
void RecipeScreen_PostVBlank(void);
void State_DefaultOnNewDay(void);
void State_DefaultVfunc20(void);
void State_DefaultVfunc24(void);
void MenuState_OnMessage(void);
void RecipeScreen_GetSlotItem(void);
void CookRecipe_Redraw(void);
void StateMsg_Dtor(void);
void StateMsg_DeletingDtor(void);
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
extern char s_Txt_CookRecipe_Redraw_0[];
extern char s_Txt_CookRecipe_Redraw_1[];
extern char s_Txt_CookRecipe_Redraw_2[];
extern char s_Txt_CookRecipe_Redraw_3[];
extern char s_Txt_CookRecipe_Redraw_4[];
extern char s_Txt_CookRecipe_Redraw_5[];
extern char s_Txt_CookRecipe_Redraw_6[];
extern char s_Txt_CookRecipe_Redraw_7[];
extern char s_Txt_CookRecipe_Redraw_8[];
extern char s_Txt_CookRecipe_Redraw_9[];
extern char s_Txt_CookRecipe_Redraw_10[];
extern char s_Txt_CookRecipe_Redraw_11[];
extern char s_Txt_CookRecipe_Redraw_12[];
extern char s_Txt_CookRecipe_Redraw_13[];
extern char s_Txt_CookRecipe_Redraw_14[];
extern char s_Txt_CookRecipe_Redraw_15[];
extern char s_Txt_CookRecipe_Redraw_16[];
extern char s_Txt_CookRecipe_Redraw_17[];
extern char s_Txt_CookRecipe_Redraw_18[];
extern char s_Txt_CookRecipe_Redraw_19[];
extern char s_Txt_CookRecipe_Redraw_20[];
extern char s_Txt_CookRecipe_Redraw_21[];
extern char s_Txt_CookRecipe_Redraw_22[];
extern char s_Txt_CookRecipe_Redraw_23[];
extern char s_Txt_CookRecipe_Redraw_24[];
extern char s_Txt_CookRecipe_Redraw_25[];
extern char s_Txt_CookRecipe_Redraw_26[];
extern char s_Txt_CookRecipe_Redraw_27[];
#pragma explicit_zero_data on
u32 data_0217f094[] = {
    0xffff0000, 0x00000002, 0x00000000, 0x00000004,
};
const char *s_CookRecipe_Redraw_FR[] = {
    s_Txt_CookRecipe_Redraw_0, s_Txt_CookRecipe_Redraw_1, s_Txt_CookRecipe_Redraw_2,
    s_Txt_CookRecipe_Redraw_3, s_Txt_CookRecipe_Redraw_4, s_Txt_CookRecipe_Redraw_5,
};
const char *s_CookRecipe_Redraw_DE[] = {
     s_Txt_CookRecipe_Redraw_6,  s_Txt_CookRecipe_Redraw_7,  s_Txt_CookRecipe_Redraw_8,
     s_Txt_CookRecipe_Redraw_9, s_Txt_CookRecipe_Redraw_10, s_Txt_CookRecipe_Redraw_11,
};
const char *s_CookRecipe_Redraw_IT[] = {
    s_Txt_CookRecipe_Redraw_12, s_Txt_CookRecipe_Redraw_13, s_Txt_CookRecipe_Redraw_14,
    s_Txt_CookRecipe_Redraw_15, s_Txt_CookRecipe_Redraw_16, s_Txt_CookRecipe_Redraw_17,
};
const char *s_CookRecipe_Redraw_ES[] = {
    s_Txt_CookRecipe_Redraw_18, s_Txt_CookRecipe_Redraw_19, s_Txt_CookRecipe_Redraw_20,
    s_Txt_CookRecipe_Redraw_21, s_Txt_CookRecipe_Redraw_22, s_Txt_CookRecipe_Redraw_23,
};
const char *s_CookRecipe_Redraw_EN[] = {
    s_Txt_CookRecipe_Redraw_24, s_Txt_CookRecipe_Redraw_25, s_Txt_CookRecipe_Redraw_26,
    s_Txt_CookRecipe_Redraw_15, s_Txt_CookRecipe_Redraw_27, s_Txt_CookRecipe_Redraw_23,
                          NULL,                       NULL,
};
void *vtbl_CookRecipe[] = {
    (void *)CookRecipe_Dtor, (void *)CookRecipe_DeletingDtor, (void *)CookRecipe_Update,
    (void *)CookRecipe_Draw, (void *)State_DefaultDrawMain, (void *)RecipeScreen_Load,
    (void *)RecipeScreen_PostVBlank, (void *)State_DefaultOnNewDay, (void *)State_DefaultVfunc20,
    (void *)State_DefaultVfunc24, (void *)MenuState_OnMessage, (void *)RecipeScreen_GetSlotItem,
    (void *)CookRecipe_Redraw, NULL, NULL,
    (void *)StateMsg_Dtor, (void *)StateMsg_DeletingDtor, NULL,
    NULL, (void *)HeapArrayU8_Dtor, (void *)HeapArrayU8_DeletingDtor,
    (void *)HeapArrayU8_Begin, (void *)HeapArrayU8_BeginConst, (void *)HeapArrayU8_End,
    (void *)HeapArrayU8_EndConst, (void *)HeapArrayU8_Size, (void *)HeapArrayU8_At,
    (void *)HeapArrayU8_AtConst, (void *)HeapArrayU8_Offset, NULL,
    NULL, (void *)Vt02174868_Dtor, (void *)Vt02174868_DeletingDtor,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, (void *)ConsObj_Dtor, (void *)ConsObj_DeletingDtor,
    NULL, NULL, (void *)_ZN12UiButtonBaseD1Ev,
    (void *)_ZN12UiButtonBaseD0Ev, (void *)_ZN12UiButtonBase4DrawEv, (void *)_ZN12UiButtonBase6UpdateEv,
    (void *)_ZN12UiButtonBase7VFunc10Ev, NULL, NULL,
    (void *)_ZThn48_N12UiButtonBaseD1Ev, (void *)_ZThn48_N12UiButtonBaseD0Ev, NULL,
    NULL, (void *)_ZN11UiTouchBaseD1Ev, (void *)_ZN11UiTouchBaseD0Ev,
};
char s_Txt_CookRecipe_Redraw_0[] = "\x81@Po\xc3le \xbc frire";
char s_Txt_CookRecipe_Redraw_1[] = "\x81@Marmite";
char s_Txt_CookRecipe_Redraw_2[] = "\x81@Four";
char s_Txt_CookRecipe_Redraw_3[] = "\x81@Mixeur";
char s_Txt_CookRecipe_Redraw_4[] = "\x81@Cocotte-minute";
char s_Txt_CookRecipe_Redraw_5[] = "  Sans ustensile";
char s_Txt_CookRecipe_Redraw_6[] = "\x81@Bratpfanne";
char s_Txt_CookRecipe_Redraw_7[] = "\x81@Topf";
char s_Txt_CookRecipe_Redraw_8[] = "\x81@Ofen";
char s_Txt_CookRecipe_Redraw_9[] = "\x81@K\xd0" "chenmaschine";
char s_Txt_CookRecipe_Redraw_10[] = "\x81@D\xbfmpfer";
char s_Txt_CookRecipe_Redraw_11[] = "  Ohne Ger\xbft";
char s_Txt_CookRecipe_Redraw_12[] = "\x81@Padella";
char s_Txt_CookRecipe_Redraw_13[] = "\x81@Pentola";
char s_Txt_CookRecipe_Redraw_14[] = "\x81@Forno";
char s_Txt_CookRecipe_Redraw_15[] = "\x81@Mixer";
char s_Txt_CookRecipe_Redraw_16[] = "\x81@Pentola a vapore";
char s_Txt_CookRecipe_Redraw_17[] = "Nessuno";
char s_Txt_CookRecipe_Redraw_18[] = "\x81@Sart\xc2n";
char s_Txt_CookRecipe_Redraw_19[] = "\x81@Olla";
char s_Txt_CookRecipe_Redraw_20[] = "\x81@Horno";
char s_Txt_CookRecipe_Redraw_21[] = "\x81@Batidora";
char s_Txt_CookRecipe_Redraw_22[] = "\x81@Vaporera";
char s_Txt_CookRecipe_Redraw_23[] = "N/A";
char s_Txt_CookRecipe_Redraw_24[] = "\x81@Frying Pan";
char s_Txt_CookRecipe_Redraw_25[] = "\x81@Pot";
char s_Txt_CookRecipe_Redraw_26[] = "\x81@Oven";
char s_Txt_CookRecipe_Redraw_27[] = "\x81@Steamer";
char s_Fmt_CookRecipe_Redraw_0[] = "%s";
char s_Txt_CookRecipe_Redraw_FR[] = "Ustensile de cuisine";
char s_Txt_CookRecipe_Redraw_DE[] = "Kochutensil";
char s_Txt_CookRecipe_Redraw_IT[] = "Utensili da cucina";
char s_Txt_CookRecipe_Redraw_ES[] = "Utensilios de cocina";
char s_Txt_CookRecipe_Redraw_EN[] = " Cooking Tools";
char s_Txt_CookRecipe_Redraw_1_FR[] = "Ingr\xc2" "dients ";
char s_Txt_CookRecipe_Redraw_1_DE[] = "Zutaten";
char s_Txt_CookRecipe_Redraw_1_IT[] = "Ingredienti";
char s_Txt_CookRecipe_Redraw_1_ES[] = "Ingredientes";
char s_Txt_CookRecipe_Redraw_1_EN[] = "Ingredients";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
