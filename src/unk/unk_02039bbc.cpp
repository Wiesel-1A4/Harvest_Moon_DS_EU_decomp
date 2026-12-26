extern "C" {


}  // extern "C"

#include "game/ListMenu.h"
#include "game/GameData.h"

extern "C" {

extern u32 g_VramFreeOffset;
#define REG_DB_BG0CNT_F (*(vu16 *)0x04001008)
extern const char s_Txt_FarmAssetsMenu_DrawTitle_FR[];  /* "Biens de la ferme %s" */
extern const char s_Txt_FarmAssetsMenu_DrawTitle_DE[];  /* "%s Bauernhof - Bestand" */
extern const char s_Txt_FarmAssetsMenu_DrawTitle_IT[];  /* "Risorse fattoria %s" */
extern const char s_Txt_FarmAssetsMenu_DrawTitle_ES[];  /* "Recursos de la granja %s" */
extern const char s_Txt_FarmAssetsMenu_DrawTitle_EN[];  /* "%s Farm Assets" */
extern int g_FarmAssetsMenu_Construct_0;           /* scroll position of the page */
extern GameData *g_GameData;
MenuState *MenuTabState_Construct(MenuState *self, StateMachine *owner, int a2, int a3);
void MenuTabState_DtorBody(MenuState *self);
int MenuTabState_Update(MenuState *self);
void MenuTabState_Draw(MenuState *self);
void MenuTabState_Load(MenuState *self);
void MenuTabState_PostVBlank(MenuState *self, int arg);
void SizeBase_Dtor(void *self);
void HeapArrayU16_Dtor2(void *self);
void TextRenderer_Construct(TextRenderer *self, int a1);
void TextRenderer_SetArea1Chr(TextRenderer *self, u16 chr);
void TextRenderer_UseArea0(TextRenderer *self);
void TextRenderer_UseArea1(TextRenderer *self);
void TextWindow_Construct(TextWindow *self, int main);
void TextWindow_ScrollTo(TextWindow *self, int y);
void TextWindow_Update(TextWindow *self, int a1);
void TextWindow_Draw(TextWindow *self, int a1);
void TextWindow_LoadVram(TextWindow *self);
void *IconButton_Construct(void *self);
extern char vtbl_FarmAssetsMenu[];
void _ZN12UiIconButtonD1Ev(void *self);
void _ZN12UiIconSpriteD1Ev(void *self);
void FarmAssetsMenu_DrawTitle(FarmAssetsMenu *self);
void FarmAssetsMenu_Layout(FarmAssetsMenu *self, int msg);
void FarmAssetsMenu_LayoutMoney(FarmAssetsMenu *self, int x, int y, int msg);
BOOL FarmAssetsMenu_LayoutFamily(FarmAssetsMenu *self, int x, int y, int msg);
BOOL FarmAssetsMenu_LayoutPets(FarmAssetsMenu *self, int x, int y, int msg);
void FarmAssetsMenu_LayoutAnimals(FarmAssetsMenu *self, int x, int y, int msg);
void FarmAssetsMenu_LayoutSprites(FarmAssetsMenu *self, int x, int y, int msg);
void FarmAssetsMenu_LayoutRecipes(FarmAssetsMenu *self, int x, int y, int msg);
void FarmAssetsMenu_LayoutStock(FarmAssetsMenu *self, int x, int y, int msg);
void FarmAssetsMenu_LayoutBuildings(FarmAssetsMenu *self, int x, int y, int msg);
void FarmAssetsMenu_LayoutShipments(FarmAssetsMenu *self, int x, int y, int msg);
void FarmAssetsMenu_LayoutFish(FarmAssetsMenu *self, int x, int y, int msg);
void FarmAssetsMenu_LayoutGroupTotal(FarmAssetsMenu *self, int x, int y, int msg);
void FarmAssetsMenu_LayoutStatFlags(FarmAssetsMenu *self, int x, int y, int msg);
int Marriage_GetSpouse(void);
BOOL EventFlag_Is26ESet(void);
BOOL Child_Exists(void);
char *EntityName_Get(int slot);
void Fade_Start(int, int, int);
BOOL Fade_IsActive(int);
void _ZdaPv(void *p);
void Sound_PlaySeq(int, int);
void __cxa_vec_ctor(void *array, u32 count, u32 size, void *(*ctor)(void *), void (*dtor)(void *));
void __cxa_vec_cleanup(void *array, u32 count, u32 size, void (*dtor)(void *));
void _ZdlPv(void *p);

// 0x02039bbc
FarmAssetsMenu *FarmAssetsMenu_Construct(FarmAssetsMenu *self, StateMachine *owner) {
    MenuTabState_Construct(self, owner, 5, 1);
    self->vtable = vtbl_FarmAssetsMenu;
    self->nextState = 0;
    TextWindow_Construct(&self->window, 0);
    TextRenderer_Construct(&self->text, 0);
    int rows;
    u32 tile = g_VramFreeOffset >> 5;
    self->nextTile = tile;
    self->nextPalette = 0;
    __cxa_vec_ctor(self->buttons, 0x12, 0x2c, IconButton_Construct, _ZN12UiIconButtonD1Ev);
    __cxa_vec_ctor(self->icons, 6, 0x1c, (void *(*)(void *))UiIconSprite_Construct, _ZN12UiIconSpriteD1Ev);
    self->btnCount = 0;
    self->iconCount = 0;
    self->unk2FB8 = -1;
    self->unk2FBC = -1;
    self->unk2FC0 = -1;
    REG_DB_BG0CNT_F = (u16)((REG_DB_BG0CNT_F & ~3) | 2);
    rows = 0x23;
    if (Marriage_GetSpouse() != -1 || Child_Exists()) {
        rows += 4;
    }
    if (EventFlag_Is26ESet()) {
        rows += 4;
    }
    TextWindow_Setup(&self->window, 4, 4, 0x1c, 0x14, rows);
    TextWindow_FillFrame(&self->window, &self->screen.arr.At(0), 1);
    TextWindow_ScrollTo(&self->window, g_FarmAssetsMenu_Construct_0);
    TextRenderer_SetArea1Chr(&self->text, tile + 0x20);
    self->baseChr = self->text.chr;
    TextRenderer_UseArea0(&self->text);
    FarmAssetsMenu_DrawTitle(self);
    TextRenderer_UseArea1(&self->text);
    FarmAssetsMenu_Layout(self, 0x17);
    Fade_Start(1, 1, 0);
    return self;
}

// 0x02039db4
FarmAssetsMenu *FarmAssetsMenu_Dtor(FarmAssetsMenu *self) {
    g_FarmAssetsMenu_Construct_0 = 0;
    __cxa_vec_cleanup(self->icons, 6, 0x1c, _ZN12UiIconSpriteD1Ev);
    __cxa_vec_cleanup(self->buttons, 0x12, 0x2c, _ZN12UiIconButtonD1Ev);
    HeapArrayU8_Destroy(&self->text.buf);
    HeapArrayU16_Dtor2(&self->window.frame.arr);
    SizeBase_Dtor(&self->window.frame);
    HeapArrayU16_Dtor2(&self->window.screen.arr);
    SizeBase_Dtor(&self->window.screen);
    MenuTabState_DtorBody(self);
    return self;
}

// 0x02039e88
FarmAssetsMenu *FarmAssetsMenu_DeletingDtor(FarmAssetsMenu *self) {
    g_FarmAssetsMenu_Construct_0 = 0;
    __cxa_vec_cleanup(self->icons, 6, 0x1c, _ZN12UiIconSpriteD1Ev);
    __cxa_vec_cleanup(self->buttons, 0x12, 0x2c, _ZN12UiIconButtonD1Ev);
    HeapArrayU8_Destroy(&self->text.buf);
    HeapArrayU16_Dtor2(&self->window.frame.arr);
    SizeBase_Dtor(&self->window.frame);
    HeapArrayU16_Dtor2(&self->window.screen.arr);
    SizeBase_Dtor(&self->window.screen);
    MenuTabState_DtorBody(self);
    _ZdlPv(self);
    return self;
}

// 0x02039f64
void FarmAssetsMenu_Draw(FarmAssetsMenu *self) {
    MenuTabState_Draw(self);
    TextWindow_Draw(&self->window, 1);
}

// 0x02039f84
int FarmAssetsMenu_Update(FarmAssetsMenu *self) {
    if (MenuTabState_Update(self)) {
        return 1;
    }
    if (Fade_IsActive(0)) {
        return 0;
    }
    TextWindow_Update(&self->window, 1);
    for (int i = 0; i < 0x12; i++) {
        if (self->buttons[i].touch.state == 1) {
            Sound_PlaySeq(0x6d, 2);
            self->nextState = self->ids[i];
            return 1;
        }
    }
    return 0;
}

// 0x0203a018
void FarmAssetsMenu_Load(FarmAssetsMenu *self) {
    MenuTabState_Load(self);
    TextWindow_LoadVram(&self->window);
}

// 0x0203a034
void FarmAssetsMenu_PostVBlank(FarmAssetsMenu *self, int arg) {
    if (Fade_IsActive(0)) {
        return;
    }
    if (self->nextState != 0) {
        StateArg a;
        a.unk0 = 0;
        StateMachine_ChangeState(self->owner, self->nextState, &a, 0);
        return;
    }
    MenuTabState_PostVBlank(self, arg);
}

// 0x0203a09c
int FarmAssetsMenu_OnMessage(FarmAssetsMenu *self, StateMsg *msg) {
    switch (msg->type) {
    case 0xe:
    case 0xf:
    case 0x10:
    case 0x12:
    case 0x14:
    case 0x15:
    case 0x16:
        FarmAssetsMenu_Layout(self, msg->type);
        return 0;
    }
    return MenuState_OnMessage(self, msg);
}

// 0x0203a0f0
void FarmAssetsMenu_DrawTitle(FarmAssetsMenu *self) {
    u8 lang = g_GameData->language;
    if (lang == 2) {
        TextRenderer_Print(&self->text, &self->screen, 6, 1, s_Txt_FarmAssetsMenu_DrawTitle_FR, EntityName_Get(0));
    } else if (lang == 3) {
        TextRenderer_Print(&self->text, &self->screen, 5, 1, s_Txt_FarmAssetsMenu_DrawTitle_DE, EntityName_Get(0));
    } else if (lang == 4) {
        TextRenderer_Print(&self->text, &self->screen, 4, 1, s_Txt_FarmAssetsMenu_DrawTitle_IT, EntityName_Get(0));
    } else if (lang == 5) {
        TextRenderer_Print(&self->text, &self->screen, 4, 1, s_Txt_FarmAssetsMenu_DrawTitle_ES, EntityName_Get(0));
    } else if (lang == 1) {
        TextRenderer_Print(&self->text, &self->screen, 6, 1, s_Txt_FarmAssetsMenu_DrawTitle_EN, EntityName_Get(0));
    }
}

// 0x0203a268
/* Lays out the sections; `msg` selects what is redrawn (0x17 = everything). */
void FarmAssetsMenu_Layout(FarmAssetsMenu *self, int msg) {
    int y = 1;
    FarmAssetsMenu_LayoutMoney(self, 0, y, msg);
    y += 3;
    y += FarmAssetsMenu_LayoutFamily(self, 0, y, msg) ? 7 : 3;
    y += FarmAssetsMenu_LayoutPets(self, 0, y, msg) ? 8 : 4;
    FarmAssetsMenu_LayoutAnimals(self, 0, y, msg);
    FarmAssetsMenu_LayoutSprites(self, 0, y + 6, msg);
    FarmAssetsMenu_LayoutRecipes(self, 0, y + 9, msg);
    FarmAssetsMenu_LayoutStock(self, 0x10, y + 9, msg);
    FarmAssetsMenu_LayoutBuildings(self, 0, y + 0xc, msg);
    FarmAssetsMenu_LayoutShipments(self, 0, y + 0xf, msg);
    FarmAssetsMenu_LayoutFish(self, 0, y + 0x12, msg);
    FarmAssetsMenu_LayoutGroupTotal(self, 0x10, y + 0x12, msg);
    FarmAssetsMenu_LayoutStatFlags(self, 0, y + 0x15, msg);
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void FarmAssetsMenu_Dtor(void);
void FarmAssetsMenu_DeletingDtor(void);
void FarmAssetsMenu_Update(void);
void FarmAssetsMenu_Draw(void);
void State_DefaultDrawMain(void);
void FarmAssetsMenu_Load(void);
void FarmAssetsMenu_PostVBlank(void);
void State_DefaultOnNewDay(void);
void State_DefaultVfunc20(void);
void State_DefaultVfunc24(void);
void FarmAssetsMenu_OnMessage(void);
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
void _ZN16UiIconButtonBaseD1Ev(void);
void _ZN16UiIconButtonBaseD0Ev(void);
void _ZN16UiIconButtonBase4DrawEv(void);
void _ZN16UiIconButtonBase6UpdateEv(void);
void _ZN16UiIconButtonBase7VFunc10Ev(void);
void _ZThn28_N16UiIconButtonBaseD1Ev(void);
void _ZThn28_N16UiIconButtonBaseD0Ev(void);
void _ZN11UiTouchBaseD1Ev(void);
void _ZN11UiTouchBaseD0Ev(void);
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
extern char s_Txt_FarmAssetsMenu_LayoutRecipes_1_DE_IT[];
extern char s_Txt_FarmAssetsMenu_LayoutRecipes_1_DE_ES[];
extern char s_Txt_FarmAssetsMenu_LayoutRecipes_DE_FR[];
extern char s_Txt_FarmAssetsMenu_LayoutRecipes_DE_EN[];
extern char s_Txt_FarmAssetsMenu_LayoutRecipes_DE_DE[];
extern char s_Txt_FarmAssetsMenu_LayoutRecipes_DE_IT[];
extern char s_Txt_FarmAssetsMenu_LayoutRecipes_DE_ES[];
extern char s_Txt_FarmAssetsMenu_LayoutRecipes_1_DE_EN[];
extern char s_Txt_FarmAssetsMenu_LayoutRecipes_1_DE_FR[];
extern char s_Txt_FarmAssetsMenu_LayoutRecipes_1_DE_DE[];
#pragma explicit_zero_data on
u32 data_0217ce68[] = {
    0xffff0000, 0x00000002, 0x00000004, 0x00000033, 0x00000037, 0x00000000, 0x00000052, 0x00000001,
};
const char *s_FarmAssetsMenu_LayoutRecipes_DE[] = {
    s_Txt_FarmAssetsMenu_LayoutRecipes_DE_EN, s_Txt_FarmAssetsMenu_LayoutRecipes_DE_FR,
    s_Txt_FarmAssetsMenu_LayoutRecipes_DE_DE, s_Txt_FarmAssetsMenu_LayoutRecipes_DE_IT,
    s_Txt_FarmAssetsMenu_LayoutRecipes_DE_ES,
};
const char *s_FarmAssetsMenu_LayoutRecipes_1_DE[] = {
    s_Txt_FarmAssetsMenu_LayoutRecipes_1_DE_EN, s_Txt_FarmAssetsMenu_LayoutRecipes_1_DE_FR,
    s_Txt_FarmAssetsMenu_LayoutRecipes_1_DE_DE, s_Txt_FarmAssetsMenu_LayoutRecipes_1_DE_IT,
    s_Txt_FarmAssetsMenu_LayoutRecipes_1_DE_ES,                                       NULL,
                                          NULL,
};
void *vtbl_FarmAssetsMenu[] = {
    (void *)FarmAssetsMenu_Dtor, (void *)FarmAssetsMenu_DeletingDtor, (void *)FarmAssetsMenu_Update,
    (void *)FarmAssetsMenu_Draw, (void *)State_DefaultDrawMain, (void *)FarmAssetsMenu_Load,
    (void *)FarmAssetsMenu_PostVBlank, (void *)State_DefaultOnNewDay, (void *)State_DefaultVfunc20,
    (void *)State_DefaultVfunc24, (void *)FarmAssetsMenu_OnMessage, NULL,
    NULL, (void *)HeapArrayU8_Dtor, (void *)HeapArrayU8_DeletingDtor,
    (void *)HeapArrayU8_Begin, (void *)HeapArrayU8_BeginConst, (void *)HeapArrayU8_End,
    (void *)HeapArrayU8_EndConst, (void *)HeapArrayU8_Size, (void *)HeapArrayU8_At,
    (void *)HeapArrayU8_AtConst, (void *)HeapArrayU8_Offset, NULL,
    NULL, (void *)_ZN16UiIconButtonBaseD1Ev, (void *)_ZN16UiIconButtonBaseD0Ev,
    (void *)_ZN16UiIconButtonBase4DrawEv, (void *)_ZN16UiIconButtonBase6UpdateEv, (void *)_ZN16UiIconButtonBase7VFunc10Ev,
    NULL, NULL, (void *)_ZThn28_N16UiIconButtonBaseD1Ev,
    (void *)_ZThn28_N16UiIconButtonBaseD0Ev, NULL, NULL,
    (void *)_ZN11UiTouchBaseD1Ev, (void *)_ZN11UiTouchBaseD0Ev, NULL,
    NULL, (void *)HeapArrayU16_Dtor, (void *)HeapArrayU16_DeletingDtor,
    (void *)_ZN9HeapArrayItE5BeginEv, (void *)_ZNK9HeapArrayItE5BeginEv, (void *)_ZN9HeapArrayItE3EndEv,
    (void *)_ZNK9HeapArrayItE3EndEv, (void *)_ZNK9HeapArrayItE4SizeEv, (void *)_ZN9HeapArrayItE2AtEi,
    (void *)_ZNK9HeapArrayItE2AtEi, (void *)_ZNK9HeapArrayItE6OffsetEv,
};
char s_Txt_FarmAssetsMenu_LayoutRecipes_1_DE_IT[] = "%3d unit\xbc";
char s_Txt_FarmAssetsMenu_LayoutRecipes_1_DE_ES[] = "%3d unid.";
char s_Txt_FarmAssetsMenu_LayoutRecipes_DE_FR[] = "%3d cat\xc2g.";
char s_Txt_FarmAssetsMenu_LayoutRecipes_DE_EN[] = "%3d Type(s)";
char s_Txt_FarmAssetsMenu_LayoutRecipes_DE_DE[] = "%3d Art(en)";
char s_Txt_FarmAssetsMenu_LayoutRecipes_DE_IT[] = "%3d variet\xbc";
char s_Txt_FarmAssetsMenu_LayoutRecipes_DE_ES[] = "%3d tipo(s)";
char s_Txt_FarmAssetsMenu_LayoutRecipes_1_DE_EN[] = "%3d Piece(s)";
char s_Txt_FarmAssetsMenu_LayoutRecipes_1_DE_FR[] = "%3d pi\xc1" "ce(s)";
char s_Txt_FarmAssetsMenu_LayoutRecipes_1_DE_DE[] = "%3d St\xd0" "ck(e)";
char s_Txt_FarmAssetsMenu_DrawTitle_FR[] = "Biens de la ferme %s";
char s_Txt_FarmAssetsMenu_DrawTitle_DE[] = "%s Bauernhof - Bestand";
char s_Txt_FarmAssetsMenu_DrawTitle_IT[] = "Risorse fattoria %s";
char s_Txt_FarmAssetsMenu_DrawTitle_ES[] = "Recursos de la granja %s";
char s_Txt_FarmAssetsMenu_DrawTitle_EN[] = "%s Farm Assets";
u32 g_FarmAssetsMenu_Construct_0[1];
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
