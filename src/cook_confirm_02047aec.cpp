// State 0x7E (item list screen, game/ItemListMenu.h): constructor and slot 12.

#include "game/ItemListMenu.h"
#include "game/TextPrinter.h"
#include "game/GameData.h"

extern "C" {
ItemListMenu *_ZN12RecipeScreenC2EP12StateMachineii(ItemListMenu *self, StateMachine *owner, int id);

extern char vtbl_HeapArrayU8[];
extern char _ZTV12UiButtonBase[];
extern char _ZTV12UiButtonBase[];
extern char _ZTV11UiTouchBase[];
extern char _ZTV13UiTouchButton[];
extern char _ZTV13UiTouchButton[];
extern const u32 s_CookConfirm_Redraw_0;
extern char g_TextStyle[];
extern const char *s_CookConfirm_Redraw_FR[];
extern const char *s_CookConfirm_Redraw_DE[];
extern const char *s_CookConfirm_Redraw_IT[];
extern const char *s_CookConfirm_Redraw_ES[];
extern const char *s_CookConfirm_Redraw_EN[];
extern char vtbl_CookConfirm[];
extern char s_Txt_CookConfirm_Redraw_FR[];
extern char s_Txt_CookConfirm_Redraw_DE[];
extern char s_Txt_CookConfirm_Redraw_IT[];
extern char s_Txt_CookConfirm_Redraw_ES[];
extern char s_Txt_CookConfirm_Redraw_EN[];
extern char s_Fmt_CookConfirm_Redraw_FR[];
extern char s_Txt_CookConfirm_Redraw_1_FR[];
extern char s_Txt_CookConfirm_Redraw_1_DE[];
extern char s_Txt_CookConfirm_Redraw_1_IT[];
extern char s_Txt_CookConfirm_Redraw_1_ES[];
extern char s_Txt_CookConfirm_Redraw_1_EN[];
extern char s_Txt_CookConfirm_Redraw_2_FR[];
extern char s_Txt_CookConfirm_Redraw_2_DE[];
extern char s_Txt_CookConfirm_Redraw_2_IT[];
extern char s_Txt_CookConfirm_Redraw_2_ES[];
extern char s_Txt_CookConfirm_Redraw_2_EN[];
extern int g_CookUtensil;
extern GameData *g_GameData;
void RecipeScreen_UpdateSlots(ItemListMenu *self);
int Cooking_GetIngredientList(Item *out);
void *_Znam(u32 size);
void _ZdaPv(void *p);
void GXS_LoadBG1Char(const void *src, u32 offset, u32 size);
void DC_FlushRange(const void *p, u32 size);

}  // extern "C"

/*
 * Stand-in for the polymorphic base part of a local HeapArray: a base class with a non-trivial
 * (empty, inline) destructor keeps the object address in a register across the allocation.
 */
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

/* Copy of the item shown in one slot (8 bytes, ItemSlotView in game/StorageMenu.h). */
struct ListSlotView {
    Item item;    /* 0x0 */
    u8 changed;   /* 0x4 */
    u8 redraw;    /* 0x5 */
    u8 shown;     /* 0x6 */
    u8 pad7;
};

/*
 * View of the slot fields in Screen02035fcc::unk5B78 (ListMenu.h keeps them raw). Indexing the
 * view's member arrays folds the field offset into `self` (no strength reduction of the slot
 * loop); the enabled flags are written as unk5B78[0x50 + i] instead, as through the view mwcc
 * strength-reduces that loop to a pointer.
 */
struct ItemListSlots {
    u8 head[0x5B78];
    ListSlotView slots[10];  /* 0x5B78 */
    u8 enabled[10];          /* 0x5BC8 */
};

static inline ItemListSlots *SlotsView(ItemListMenu *self) {
    return (ItemListSlots *)self;
}

extern "C" {

// 0x02047aec
CookConfirmScreen *CookConfirm_Construct(CookConfirmScreen *self, StateMachine *owner, int id) {
    _ZN12RecipeScreenC2EP12StateMachineii(self, owner, id);
    self->vtable = vtbl_CookConfirm;
    ConsObj_Construct(&self->cells5C6C);
    LIST_BUTTON_CONSTRUCT(b0, self->btns[0], 5, 0x10, 0x6c);
    LIST_BUTTON_CONSTRUCT(b1, self->btns[1], 5, 0x10, 0x84);
    LIST_BUTTON_CONSTRUCT_P(b2, self->btns[2], 5, 0x10, 0x9c);
    LIST_BUTTON_CONSTRUCT(b3, self->btns[3], 5, 0x10, 0xb4);
    self->timer = 0;
    return self;
}

// 0x02047d28
void CookConfirm_Redraw(CookConfirmScreen *self) {
    ConsObj_Load(&self->cells5C6C, 0xe, 1, 1, 0);
    CellSprite_LoadCells(&self->btns[0], &self->cells5C6C, 0);
    CellSprite_LoadCells(&self->btns[1], &self->cells5C6C, 1);
    CellSprite_LoadCells(&self->btns[2], &self->cells5C6C, 2);
    CellSprite_LoadCells(&self->btns[3], &self->cells5C6C, 3);
    self->tool = g_CookUtensil;
    self->ingredientCount = Cooking_GetIngredientList(self->ingredients);
    for (int i = 0; i < 10; i++) {
        self->unk5B78[0x50 + i] = i < self->ingredientCount + 2 ? 1 : 0;
    }
    ByteBuf glyphs(0xd00);
    TextPrinter printer;
    TextPrinter_Construct(&printer, &self->screen2, s_CookConfirm_Redraw_0, glyphs.data, &g_TextStyle);
    if (g_GameData->language == 2) {
        printer.Draw(6, 0xd, s_Txt_CookConfirm_Redraw_FR);
    } else if (g_GameData->language == 3) {
        printer.Draw(6, 0xd, s_Txt_CookConfirm_Redraw_DE);
    } else if (g_GameData->language == 4) {
        printer.Draw(6, 0xd, s_Txt_CookConfirm_Redraw_IT);
    } else if (g_GameData->language == 5) {
        printer.Draw(6, 0xd, s_Txt_CookConfirm_Redraw_ES);
    } else if (g_GameData->language == 1) {
        printer.Draw(6, 0xd, s_Txt_CookConfirm_Redraw_EN);
    }
    if (g_GameData->language == 2) {
        TextPrinter_Printf(&printer, 6, 0xf, s_Fmt_CookConfirm_Redraw_FR, s_CookConfirm_Redraw_FR[self->tool]);
        printer.Draw(6, 0x13, s_Txt_CookConfirm_Redraw_1_FR);
    } else if (g_GameData->language == 3) {
        TextPrinter_Printf(&printer, 6, 0xf, s_Fmt_CookConfirm_Redraw_FR, s_CookConfirm_Redraw_DE[self->tool]);
        printer.Draw(6, 0x13, s_Txt_CookConfirm_Redraw_1_DE);
    } else if (g_GameData->language == 4) {
        TextPrinter_Printf(&printer, 6, 0xf, s_Fmt_CookConfirm_Redraw_FR, s_CookConfirm_Redraw_IT[self->tool]);
        printer.Draw(6, 0x13, s_Txt_CookConfirm_Redraw_1_IT);
    } else if (g_GameData->language == 5) {
        TextPrinter_Printf(&printer, 6, 0xf, s_Fmt_CookConfirm_Redraw_FR, s_CookConfirm_Redraw_ES[self->tool]);
        printer.Draw(6, 0x13, s_Txt_CookConfirm_Redraw_1_ES);
    } else if (g_GameData->language == 1) {
        TextPrinter_Printf(&printer, 6, 0xf, s_Fmt_CookConfirm_Redraw_FR, s_CookConfirm_Redraw_EN[self->tool]);
        printer.Draw(6, 0x13, s_Txt_CookConfirm_Redraw_1_EN);
    }
    u32 size = glyphs.Arr()->Size();
    DC_FlushRange(&glyphs.Arr()->At(0), size);
    size = glyphs.Arr()->Size();
    GXS_LoadBG1Char(&glyphs.Arr()->At(0), s_CookConfirm_Redraw_0 << 5, size);
    glyphs.Destroy();
    RecipeScreen_UpdateSlots(self);
    for (int i = 1; i < self->ingredientCount + 2; i++) {
        SlotsView(self)->slots[i].changed = SlotsView(self)->slots[i].redraw = 1;
    }
    if (g_GameData->language == 2) {
        StateMachine_PostText(self->owner, s_Txt_CookConfirm_Redraw_2_FR, 0, 0, 0);
    } else if (g_GameData->language == 3) {
        StateMachine_PostText(self->owner, s_Txt_CookConfirm_Redraw_2_DE, 0, 0, 0);
    } else if (g_GameData->language == 4) {
        StateMachine_PostText(self->owner, s_Txt_CookConfirm_Redraw_2_IT, 0, 0, 0);
    } else if (g_GameData->language == 5) {
        StateMachine_PostText(self->owner, s_Txt_CookConfirm_Redraw_2_ES, 0, 0, 0);
    } else if (g_GameData->language == 1) {
        StateMachine_PostText(self->owner, s_Txt_CookConfirm_Redraw_2_EN, 0, 0, 0);
    }
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void CookConfirm_Dtor(void);
void CookConfirm_DeletingDtor(void);
void CookConfirm_Update(void);
void CookConfirm_Draw(void);
void State_DefaultDrawMain(void);
void RecipeScreen_Load(void);
void RecipeScreen_PostVBlank(void);
void State_DefaultOnNewDay(void);
void State_DefaultVfunc20(void);
void State_DefaultVfunc24(void);
void MenuState_OnMessage(void);
void CookConfirm_GetSlotItem(void);
void CookConfirm_Redraw(void);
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
extern char s_Txt_CookConfirm_Redraw_0[];
extern char s_Txt_CookConfirm_Redraw_1[];
extern char s_Txt_CookConfirm_Redraw_2[];
extern char s_Txt_CookConfirm_Redraw_3[];
extern char s_Txt_CookConfirm_Redraw_4[];
extern char s_Txt_CookConfirm_Redraw_5[];
extern char s_Txt_CookConfirm_Redraw_6[];
extern char s_Txt_CookConfirm_Redraw_7[];
extern char s_Txt_CookConfirm_Redraw_8[];
extern char s_Txt_CookConfirm_Redraw_9[];
extern char s_Txt_CookConfirm_Redraw_10[];
extern char s_Txt_CookConfirm_Redraw_11[];
extern char s_Txt_CookConfirm_Redraw_12[];
extern char s_Txt_CookConfirm_Redraw_13[];
extern char s_Txt_CookConfirm_Redraw_14[];
extern char s_Txt_CookConfirm_Redraw_15[];
extern char s_Txt_CookConfirm_Redraw_16[];
extern char s_Txt_CookConfirm_Redraw_17[];
extern char s_Txt_CookConfirm_Redraw_18[];
extern char s_Txt_CookConfirm_Redraw_19[];
extern char s_Txt_CookConfirm_Redraw_20[];
extern char s_Txt_CookConfirm_Redraw_21[];
extern char s_Txt_CookConfirm_Redraw_22[];
extern char s_Txt_CookConfirm_Redraw_23[];
extern char s_Txt_CookConfirm_Redraw_24[];
extern char s_Txt_CookConfirm_Redraw_25[];
extern char s_Txt_CookConfirm_Redraw_26[];
extern char s_Txt_CookConfirm_Redraw_27[];
#pragma explicit_zero_data on
u32 data_0217fd24[] = {
    0xffff0000, 0x00000002, 0x00000000, 0x00000004,
};
const char *s_CookConfirm_Redraw_FR[] = {
    s_Txt_CookConfirm_Redraw_0, s_Txt_CookConfirm_Redraw_1, s_Txt_CookConfirm_Redraw_2,
    s_Txt_CookConfirm_Redraw_3, s_Txt_CookConfirm_Redraw_4, s_Txt_CookConfirm_Redraw_5,
};
const char *s_CookConfirm_Redraw_DE[] = {
     s_Txt_CookConfirm_Redraw_6,  s_Txt_CookConfirm_Redraw_7,  s_Txt_CookConfirm_Redraw_8,
     s_Txt_CookConfirm_Redraw_9, s_Txt_CookConfirm_Redraw_10, s_Txt_CookConfirm_Redraw_11,
};
const char *s_CookConfirm_Redraw_IT[] = {
    s_Txt_CookConfirm_Redraw_12, s_Txt_CookConfirm_Redraw_13, s_Txt_CookConfirm_Redraw_14,
    s_Txt_CookConfirm_Redraw_15, s_Txt_CookConfirm_Redraw_16, s_Txt_CookConfirm_Redraw_17,
};
const char *s_CookConfirm_Redraw_ES[] = {
    s_Txt_CookConfirm_Redraw_18, s_Txt_CookConfirm_Redraw_19, s_Txt_CookConfirm_Redraw_20,
    s_Txt_CookConfirm_Redraw_21, s_Txt_CookConfirm_Redraw_22, s_Txt_CookConfirm_Redraw_23,
};
const char *s_CookConfirm_Redraw_EN[] = {
    s_Txt_CookConfirm_Redraw_24, s_Txt_CookConfirm_Redraw_25, s_Txt_CookConfirm_Redraw_26,
    s_Txt_CookConfirm_Redraw_15, s_Txt_CookConfirm_Redraw_27, s_Txt_CookConfirm_Redraw_23,
                           NULL,                        NULL,
};
void *vtbl_CookConfirm[] = {
    (void *)CookConfirm_Dtor, (void *)CookConfirm_DeletingDtor, (void *)CookConfirm_Update,
    (void *)CookConfirm_Draw, (void *)State_DefaultDrawMain, (void *)RecipeScreen_Load,
    (void *)RecipeScreen_PostVBlank, (void *)State_DefaultOnNewDay, (void *)State_DefaultVfunc20,
    (void *)State_DefaultVfunc24, (void *)MenuState_OnMessage, (void *)CookConfirm_GetSlotItem,
    (void *)CookConfirm_Redraw, NULL, NULL,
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
char s_Txt_CookConfirm_Redraw_0[] = "\x81@Po\xc3le \xbc frire";
char s_Txt_CookConfirm_Redraw_1[] = "\x81@Marmite";
char s_Txt_CookConfirm_Redraw_2[] = "\x81@Four";
char s_Txt_CookConfirm_Redraw_3[] = "\x81@Mixeur";
char s_Txt_CookConfirm_Redraw_4[] = "\x81@Cocotte-minute";
char s_Txt_CookConfirm_Redraw_5[] = "   Sans ustensile";
char s_Txt_CookConfirm_Redraw_6[] = "\x81@Bratpfanne";
char s_Txt_CookConfirm_Redraw_7[] = "\x81@Topf";
char s_Txt_CookConfirm_Redraw_8[] = "\x81@Ofen";
char s_Txt_CookConfirm_Redraw_9[] = "\x81@K\xd0" "chenmaschine";
char s_Txt_CookConfirm_Redraw_10[] = "\x81@D\xbfmpfer";
char s_Txt_CookConfirm_Redraw_11[] = "  Ohne Ger\xbft";
char s_Txt_CookConfirm_Redraw_12[] = "\x81@Padella";
char s_Txt_CookConfirm_Redraw_13[] = "\x81@Pentola";
char s_Txt_CookConfirm_Redraw_14[] = "\x81@Forno";
char s_Txt_CookConfirm_Redraw_15[] = "\x81@Mixer";
char s_Txt_CookConfirm_Redraw_16[] = "\x81@Pentola a vapore";
char s_Txt_CookConfirm_Redraw_17[] = "Nessuno";
char s_Txt_CookConfirm_Redraw_18[] = "\x81@Sart\xc2n";
char s_Txt_CookConfirm_Redraw_19[] = "\x81@Olla";
char s_Txt_CookConfirm_Redraw_20[] = "\x81@Horno";
char s_Txt_CookConfirm_Redraw_21[] = "\x81@Batidora";
char s_Txt_CookConfirm_Redraw_22[] = "\x81@Vaporera";
char s_Txt_CookConfirm_Redraw_23[] = "N/A";
char s_Txt_CookConfirm_Redraw_24[] = "\x81@Frying Pan";
char s_Txt_CookConfirm_Redraw_25[] = "\x81@Pot";
char s_Txt_CookConfirm_Redraw_26[] = "\x81@Oven";
char s_Txt_CookConfirm_Redraw_27[] = "\x81@Steamer";
char s_Txt_CookConfirm_Redraw_FR[] = "Ustensile de cuisine";
char s_Txt_CookConfirm_Redraw_DE[] = "Kochutensil";
char s_Txt_CookConfirm_Redraw_IT[] = "Utensili da cucina";
char s_Txt_CookConfirm_Redraw_ES[] = "Utensilios de cocina";
char s_Txt_CookConfirm_Redraw_EN[] = " Cooking Tools";
char s_Fmt_CookConfirm_Redraw_FR[] = "%s";
char s_Txt_CookConfirm_Redraw_1_FR[] = "Ingr\xc2" "dients ";
char s_Txt_CookConfirm_Redraw_1_DE[] = "Zutaten";
char s_Txt_CookConfirm_Redraw_1_IT[] = "Ingredienti";
char s_Txt_CookConfirm_Redraw_1_ES[] = "Ingredientes";
char s_Txt_CookConfirm_Redraw_1_EN[] = "Ingredients";
char s_Txt_CookConfirm_Redraw_2_FR[] = "Pr\xc3t \xbc cuisiner ?";
char s_Txt_CookConfirm_Redraw_2_DE[] = "Bereit zum Kochen?";
char s_Txt_CookConfirm_Redraw_2_IT[] = "Confermi?";
char s_Txt_CookConfirm_Redraw_2_ES[] = "\xd3" "Est\xbds listo para cocinar?";
char s_Txt_CookConfirm_Redraw_2_EN[] = "Ready to start cooking?";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
