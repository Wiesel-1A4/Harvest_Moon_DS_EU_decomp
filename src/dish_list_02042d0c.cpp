#include "game/RecordPage.h"

bool Recipe_IsKnown(u32 recipe);
int Recipe_CountForUtensil(int category);
int Recipe_GetIngredients(Item *out, int recipe);

/* Dish list state shared with the recipe page (g_CookSession). */
struct DishListShared {
    u8 unk0;     /* 0x0 */
    u8 unk1;     /* 0x1: the hint script 0x213 was started */
    u8 pad2[6];
    int recipe;  /* 0x8: recipe opened from the list */
};

extern "C" {

extern const char *const s_DishListMenu_DrawTitle_FR[];
extern const char *const s_DishListMenu_DrawTitle_DE[];
extern const char *const s_DishListMenu_DrawTitle_IT[];
extern const char *const s_DishListMenu_DrawTitle_ES[];
extern const char *const s_DishListMenu_DrawTitle_EN[];
extern char vtbl_DishListMenu[];
extern char s_Txt_DishListMenu_DrawTitle_FR[];
extern char s_Txt_DishListMenu_DrawTitle_1_FR[];
extern char s_Txt_DishListMenu_DrawTitle_DE[];
extern char s_Txt_DishListMenu_DrawTitle_1_DE[];
extern char s_Txt_DishListMenu_DrawTitle_IT[];
extern char s_Txt_DishListMenu_DrawTitle_1_IT[];
extern char s_Txt_DishListMenu_DrawTitle_ES[];
extern char s_Txt_DishListMenu_DrawTitle_1_ES[];
extern char s_Txt_DishListMenu_DrawTitle_EN[];
extern char s_Txt_DishListMenu_DrawTitle_1_EN[];
extern DishListShared g_CookSession;
extern GameData *g_GameData;
extern volatile u8 g_TouchFlags;
extern volatile u16 g_TouchY;
extern volatile u16 g_TouchX;
RecipeListMenu *RecipeListMenu_Construct(RecipeListMenu *self, StateMachine *owner, int id, int category);
int Recipe_GetCategoryStart(int category);
void Cooking_SetIngredientList(Item *items, int count);
BOOL Recipe_IsCategoryKnown(int i);
void Fade_Start(int a0, int a1, int a2);
void Sound_PlaySeq(int se, int arg);
void ScriptMgr_RunScript(void *runner, int index, int a0, int a1, int a2, int a3, int a4, int a5, int a6);

// 0x02042d0c
RecipeListMenu *DishListMenu_Construct(RecipeListMenu *self, StateMachine *owner, int id, int category) {
    RecipeListMenu_Construct(self, owner, id, category);
    self->vtable = vtbl_DishListMenu;
    self->count = Recipe_CountForUtensil(category);
    g_CookSession.unk0 = 0;
    g_CookSession.unk1 = 0;
    return self;
}

/* Update: hint script once, touching a known recipe opens it (state 0x7A). */
// 0x02042d54
int DishListMenu_Update(RecipeListMenu *self, int arg) {
    if (self->cmdCount != 0 && ((RecordCmdButton *)self->cmds[0].button)->vfunc0C() && !g_CookSession.unk1) {
        Sound_PlaySeq(0x6d, 2);
        ScriptMgr_RunScript((u8 *)arg + 8, 0x213, 0, 0, 0, 0, 0, 0, 0);
        g_CookSession.unk1 = 1;
    }
    if (TextListMenu_Update(self, arg)) {
        return 1;
    }
    if (g_TouchFlags & 8) {
        int tx = g_TouchX >> 3;
        if (tx >= 5 && tx < 0x1c) {
            int ty = g_TouchY >> 3;
            u16 scroll;
            int row = ty - 4;
            if (ty >= 4) {
                scroll = self->window.scrollY;
                self->selected = Recipe_GetCategoryStart(self->category) + (scroll >> 4) + (row >> 1);
                if (Recipe_IsKnown(self->selected)) {
                    g_CookSession.recipe = self->selected;
                    Item items[8];
                    Cooking_SetIngredientList(items, Recipe_GetIngredients(items, self->selected));
                    Sound_PlaySeq(0x6d, 2);
                    self->nextState = 0x7a;
                    Fade_Start(6, 1, 0);
                }
                return 1;
            }
        }
    }
    return 0;
}

// 0x02042ee8
void DishListMenu_PostVBlank(RecipeListMenu *self, int arg) {
    if (Fade_IsActive(0)) {
        return;
    }
    if (self->nextState != self->id) {
        StateArg arg;
        arg.sub.unk0 = self->selected;
        arg.unk0 = 3;
        StateMachine_ChangeState(self->owner, self->nextState, &arg, 0);
    }
    MenuState_PostVBlank(self, arg);
}

// 0x02042f5c
void DishListMenu_InitCommands(RecipeListMenu *self) {
    ListMenuBase_LoadCommandCells(self, 10);
    ListMenuBase_AddCommand(self, 6, 5);
    if (Recipe_IsCategoryKnown(5)) {
        ListMenuBase_AddCommand(self, 5, 0x79);
    }
    if (Recipe_IsCategoryKnown(4)) {
        ListMenuBase_AddCommand(self, 4, 0x78);
    }
    if (Recipe_IsCategoryKnown(3)) {
        ListMenuBase_AddCommand(self, 3, 0x77);
    }
    if (Recipe_IsCategoryKnown(2)) {
        ListMenuBase_AddCommand(self, 2, 0x76);
    }
    if (Recipe_IsCategoryKnown(1)) {
        ListMenuBase_AddCommand(self, 1, 0x75);
    }
    if (Recipe_IsCategoryKnown(0)) {
        ListMenuBase_AddCommand(self, 0, 0x74);
    }
}

/* Title "%s Dish List" with the utensil, or "No Tool Dish List". */
// 0x02043040
void DishListMenu_DrawTitle(RecipeListMenu *self) {
    if (g_GameData->language == 2) {
        if (self->category < 5) {
            TextRenderer_Print(&self->text, &self->screen, 4, 1, s_Txt_DishListMenu_DrawTitle_FR, s_DishListMenu_DrawTitle_FR[self->category]);
        } else {
            TextRenderer_Print(&self->text, &self->screen, 4, 1, s_Txt_DishListMenu_DrawTitle_1_FR);
        }
    } else if (g_GameData->language == 3) {
        if (self->category < 5) {
            TextRenderer_Print(&self->text, &self->screen, 4, 1, s_Txt_DishListMenu_DrawTitle_DE, s_DishListMenu_DrawTitle_DE[self->category]);
        } else {
            TextRenderer_Print(&self->text, &self->screen, 4, 1, s_Txt_DishListMenu_DrawTitle_1_DE);
        }
    } else if (g_GameData->language == 4) {
        if (self->category < 5) {
            TextRenderer_Print(&self->text, &self->screen, 4, 1, s_Txt_DishListMenu_DrawTitle_IT, s_DishListMenu_DrawTitle_IT[self->category]);
        } else {
            TextRenderer_Print(&self->text, &self->screen, 4, 1, s_Txt_DishListMenu_DrawTitle_1_IT);
        }
    } else if (g_GameData->language == 5) {
        if (self->category < 5) {
            TextRenderer_Print(&self->text, &self->screen, 4, 1, s_Txt_DishListMenu_DrawTitle_ES, s_DishListMenu_DrawTitle_ES[self->category]);
        } else {
            TextRenderer_Print(&self->text, &self->screen, 4, 1, s_Txt_DishListMenu_DrawTitle_1_ES);
        }
    }
    if (g_GameData->language == 1) {
        if (self->category < 5) {
            TextRenderer_Print(&self->text, &self->screen, 4, 1, s_Txt_DishListMenu_DrawTitle_EN, s_DishListMenu_DrawTitle_EN[self->category]);
        } else {
            TextRenderer_Print(&self->text, &self->screen, 4, 1, s_Txt_DishListMenu_DrawTitle_1_EN);
        }
    }
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void DishListMenu_Dtor(void);
void DishListMenu_DeletingDtor(void);
void DishListMenu_Update(void);
void ListMenuBase_Draw(void);
void State_DefaultDrawMain(void);
void ListMenuBase_Load(void);
void DishListMenu_PostVBlank(void);
void State_DefaultOnNewDay(void);
void State_DefaultVfunc20(void);
void State_DefaultVfunc24(void);
void MenuState_OnMessage(void);
void RecipeListMenu_InitWindow(void);
void DishListMenu_InitCommands(void);
void DishListMenu_DrawTitle(void);
void RecipeListMenu_Refresh(void);
void ListMenuBase_Vfunc3C(void);
extern char s_Txt_DishListMenu_DrawTitle_0[];
extern char s_Txt_DishListMenu_DrawTitle_1[];
extern char s_Txt_DishListMenu_DrawTitle_2[];
extern char s_Txt_DishListMenu_DrawTitle_3[];
extern char s_Txt_DishListMenu_DrawTitle_4[];
extern char s_Txt_DishListMenu_DrawTitle_5[];
extern char s_Txt_DishListMenu_DrawTitle_6[];
extern char s_Txt_DishListMenu_DrawTitle_7[];
extern char s_Txt_DishListMenu_DrawTitle_8[];
extern char s_Txt_DishListMenu_DrawTitle_9[];
extern char s_Txt_DishListMenu_DrawTitle_10[];
extern char s_Txt_DishListMenu_DrawTitle_11[];
extern char s_Txt_DishListMenu_DrawTitle_12[];
extern char s_Txt_DishListMenu_DrawTitle_13[];
extern char s_Txt_DishListMenu_DrawTitle_14[];
extern char s_Txt_DishListMenu_DrawTitle_15[];
extern char s_Txt_DishListMenu_DrawTitle_16[];
extern char s_Txt_DishListMenu_DrawTitle_17[];
extern char s_Txt_DishListMenu_DrawTitle_18[];
extern char s_Txt_DishListMenu_DrawTitle_19[];
extern char s_Txt_DishListMenu_DrawTitle_20[];
extern char s_Txt_DishListMenu_DrawTitle_21[];
extern char s_Txt_DishListMenu_DrawTitle_22[];
extern char s_Txt_DishListMenu_DrawTitle_23[];
#pragma explicit_zero_data on
u32 data_0217ee20[] = {
    0xffff0000, 0x00000004, 0x00000000, 0x00000002,
};
const char *s_DishListMenu_DrawTitle_FR[] = {
    s_Txt_DishListMenu_DrawTitle_0, s_Txt_DishListMenu_DrawTitle_1, s_Txt_DishListMenu_DrawTitle_2,
    s_Txt_DishListMenu_DrawTitle_3, s_Txt_DishListMenu_DrawTitle_4,
};
const char *s_DishListMenu_DrawTitle_DE[] = {
    s_Txt_DishListMenu_DrawTitle_5, s_Txt_DishListMenu_DrawTitle_6, s_Txt_DishListMenu_DrawTitle_7,
    s_Txt_DishListMenu_DrawTitle_8, s_Txt_DishListMenu_DrawTitle_9,
};
const char *s_DishListMenu_DrawTitle_IT[] = {
    s_Txt_DishListMenu_DrawTitle_10, s_Txt_DishListMenu_DrawTitle_11, s_Txt_DishListMenu_DrawTitle_12,
    s_Txt_DishListMenu_DrawTitle_13, s_Txt_DishListMenu_DrawTitle_14,
};
const char *s_DishListMenu_DrawTitle_ES[] = {
    s_Txt_DishListMenu_DrawTitle_15, s_Txt_DishListMenu_DrawTitle_16, s_Txt_DishListMenu_DrawTitle_17,
    s_Txt_DishListMenu_DrawTitle_18, s_Txt_DishListMenu_DrawTitle_19,
};
const char *s_DishListMenu_DrawTitle_EN[] = {
    s_Txt_DishListMenu_DrawTitle_20, s_Txt_DishListMenu_DrawTitle_21, s_Txt_DishListMenu_DrawTitle_22,
    s_Txt_DishListMenu_DrawTitle_13, s_Txt_DishListMenu_DrawTitle_23,                            NULL,
                               NULL,
};
void *vtbl_DishListMenu[] = {
    (void *)DishListMenu_Dtor, (void *)DishListMenu_DeletingDtor, (void *)DishListMenu_Update,
    (void *)ListMenuBase_Draw, (void *)State_DefaultDrawMain, (void *)ListMenuBase_Load,
    (void *)DishListMenu_PostVBlank, (void *)State_DefaultOnNewDay, (void *)State_DefaultVfunc20,
    (void *)State_DefaultVfunc24, (void *)MenuState_OnMessage, (void *)RecipeListMenu_InitWindow,
    (void *)DishListMenu_InitCommands, (void *)DishListMenu_DrawTitle, (void *)RecipeListMenu_Refresh,
    (void *)ListMenuBase_Vfunc3C,
};
char s_Txt_DishListMenu_DrawTitle_0[] = "Po\xc3le \xbc frire";
char s_Txt_DishListMenu_DrawTitle_1[] = "Marmite";
char s_Txt_DishListMenu_DrawTitle_2[] = "Four";
char s_Txt_DishListMenu_DrawTitle_3[] = "Mixeur";
char s_Txt_DishListMenu_DrawTitle_4[] = "Cocotte-minute";
char s_Txt_DishListMenu_DrawTitle_5[] = "Bratpfanne";
char s_Txt_DishListMenu_DrawTitle_6[] = "Topf";
char s_Txt_DishListMenu_DrawTitle_7[] = "Ofen";
char s_Txt_DishListMenu_DrawTitle_8[] = "K\xd0" "chenmaschine";
char s_Txt_DishListMenu_DrawTitle_9[] = "D\xbfmpfer";
char s_Txt_DishListMenu_DrawTitle_10[] = "Padella";
char s_Txt_DishListMenu_DrawTitle_11[] = "Pentola";
char s_Txt_DishListMenu_DrawTitle_12[] = "Forno";
char s_Txt_DishListMenu_DrawTitle_13[] = "Mixer";
char s_Txt_DishListMenu_DrawTitle_14[] = "Pent. a vap.";
char s_Txt_DishListMenu_DrawTitle_15[] = "Sart\xc2n";
char s_Txt_DishListMenu_DrawTitle_16[] = "Olla";
char s_Txt_DishListMenu_DrawTitle_17[] = "Horno";
char s_Txt_DishListMenu_DrawTitle_18[] = "Batidora";
char s_Txt_DishListMenu_DrawTitle_19[] = "Vaporera";
char s_Txt_DishListMenu_DrawTitle_20[] = "Frying Pan";
char s_Txt_DishListMenu_DrawTitle_21[] = "Pot";
char s_Txt_DishListMenu_DrawTitle_22[] = "Oven";
char s_Txt_DishListMenu_DrawTitle_23[] = "Steamer";
char s_Txt_DishListMenu_DrawTitle_FR[] = "Menu %s";
char s_Txt_DishListMenu_DrawTitle_1_FR[] = "Liste plats sans ustensiles";
char s_Txt_DishListMenu_DrawTitle_DE[] = "%s-Rezepte";
char s_Txt_DishListMenu_DrawTitle_1_DE[] = "Rezepte ohne Utensilien";
char s_Txt_DishListMenu_DrawTitle_IT[] = "Elenco piatti %s";
char s_Txt_DishListMenu_DrawTitle_1_IT[] = "Elenco piatti senza utensili";
char s_Txt_DishListMenu_DrawTitle_ES[] = "Men\xce para %s";
char s_Txt_DishListMenu_DrawTitle_1_ES[] = "Lista platos sin utensilios";
char s_Txt_DishListMenu_DrawTitle_EN[] = "%s Dish List";
char s_Txt_DishListMenu_DrawTitle_1_EN[] = "No Tool Dish List";
u32 g_CookSession[2];  /* one object with the three below (DishListShared / CookSession + items) [DA] */
u32 g_RecipeShown[1];
u32 g_CookUtensil[1];
u32 g_Cooking_SetIngredientList_0[8];
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
