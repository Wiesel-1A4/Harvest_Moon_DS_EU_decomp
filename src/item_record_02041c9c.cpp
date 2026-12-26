#include "game/RecordPage.h"

extern "C" {

extern char vtbl_ItemRecordMenu[];
extern int g_ItemRecordMenu_Construct_0;
extern char g_SpriteMgr[];
void UiButtonSprite_ConstructAt2(ButtonSpriteView *self, int id, int a, int b, int x, int y);
void SpriteMgr_Add(void *oam, int a, int b, void *sprite, int c);

// 0x02041c9c
ItemRecordMenu *ItemRecordMenu_Construct(ItemRecordMenu *self, StateMachine *owner, int id) {
    TextListMenu_Construct(self, owner, id, 8, TRUE);
    self->vtable = vtbl_ItemRecordMenu;
    ConsObj_Construct(&self->cells);
    UiButtonSprite_ConstructAt2(&self->marks[0], 5, 0, 0, 0x80, 0xf);
    UiButtonSprite_ConstructAt2(&self->marks[1], 5, 0, 0, 0xa0, 0xf);
    UiButtonSprite_ConstructAt2(&self->marks[2], 5, 0, 0, 0xc0, 0xf);
    UiButtonSprite_ConstructAt2(&self->marks[3], 5, 0, 0, 0xe0, 0xf);
    self->item = g_ItemRecordMenu_Construct_0;
    return self;
}

/* Draws a sprite (its position block). */
static inline void DrawSprite(UiDrawable *obj, int c) {
    SpriteMgr_Add(g_SpriteMgr, 0, 0, &obj->pos, c);
}

/* Draw: the base page, the item icon and the four column headers. */
// 0x02041d8c
void ItemRecordMenu_Draw(ItemRecordMenu *self, int arg) {
    ListMenuBase_Draw(self, arg);
    DrawSprite(&self->icons[self->itemIcon], 1);
    SpriteMgr_Add(g_SpriteMgr, 0, 0, &self->marks[0].pos, 0);
    SpriteMgr_Add(g_SpriteMgr, 0, 0, &self->marks[1].pos, 0);
    SpriteMgr_Add(g_SpriteMgr, 0, 0, &self->marks[2].pos, 0);
    SpriteMgr_Add(g_SpriteMgr, 0, 0, &self->marks[3].pos, 0);
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void ItemRecordMenu_Dtor(void);
void ItemRecordMenu_DeletingDtor(void);
void TextListMenu_Update(void);
void ItemRecordMenu_Draw(void);
void State_DefaultDrawMain(void);
void ListMenuBase_Load(void);
void ListMenuBase_PostVBlank(void);
void State_DefaultOnNewDay(void);
void State_DefaultVfunc20(void);
void State_DefaultVfunc24(void);
void ItemRecordMenu_OnMessage(void);
void ItemRecordMenu_InitWindow(void);
void ItemRecordMenu_InitCommands(void);
void ItemRecordMenu_DrawTitle(void);
void ItemRecordMenu_Refresh(void);
void ListMenuBase_Vfunc3C(void);
void ConsObj_Dtor(void);
void ConsObj_DeletingDtor(void);
extern char s_Txt_ItemRecordMenu_Draw_0[];
extern char s_Txt_ItemRecordMenu_Draw_1[];
extern char s_Txt_ItemRecordMenu_Draw_2[];
#pragma explicit_zero_data on
u32 data_0217eb60[] = {
    0xffff0000, 0x00000002, 0x00000000, 0x00000004,
};
const char *s_ItemRecordMenu_DrawRows_0[] = {
    s_Txt_ItemRecordMenu_Draw_0, s_Txt_ItemRecordMenu_Draw_1, s_Txt_ItemRecordMenu_Draw_2,
                           NULL,                        NULL,
};
void *vtbl_ItemRecordMenu[] = {
    (void *)ItemRecordMenu_Dtor, (void *)ItemRecordMenu_DeletingDtor, (void *)TextListMenu_Update,
    (void *)ItemRecordMenu_Draw, (void *)State_DefaultDrawMain, (void *)ListMenuBase_Load,
    (void *)ListMenuBase_PostVBlank, (void *)State_DefaultOnNewDay, (void *)State_DefaultVfunc20,
    (void *)State_DefaultVfunc24, (void *)ItemRecordMenu_OnMessage, (void *)ItemRecordMenu_InitWindow,
    (void *)ItemRecordMenu_InitCommands, (void *)ItemRecordMenu_DrawTitle, (void *)ItemRecordMenu_Refresh,
    (void *)ListMenuBase_Vfunc3C, NULL, NULL,
    (void *)ConsObj_Dtor, (void *)ConsObj_DeletingDtor,
};
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
