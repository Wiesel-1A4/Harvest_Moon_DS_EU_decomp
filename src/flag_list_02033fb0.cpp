// Collection flag list (FlagListMenu, include/game/ListMenu.h): constructor, update, draw and
// the command / window setup.

#include "game/ListMenu.h"

/*
 * Unreferenced .data words at the start of the TU, {4, 2}: const-ref
 * temporaries of an unused static function (code dropped by mwcc, globals_data.md [DP]).
 */
static void TuRef(const int &v);
static void Unused() {
    TuRef(4);
    TuRef(2);
}

extern "C" {

extern TextStyle g_TextStyle;
extern void *data_0217b76c[];  /* defined at the end of the file */
extern volatile u8 g_TouchFlags;
extern volatile u16 g_TouchY;
extern volatile u16 g_TouchX;
extern u8 g_SpriteMgr[];
ButtonSpriteView *UiButtonSprite_ConstructAt2(ButtonSpriteView *self, int id, int a2, int a3, int x, int y);
void TextWindow_InitFrame(TextWindow *self, int a1);
void CardList_CountCollected(int category, int *count, int *total);
const char *FlagListMenu_ShowEntryName(int index);
void SpriteMgr_Add(void *a0, int a1, int a2, UiPos *pos, int a4);

/* Draws a sprite (its position block) on the sub screen. */
static inline void DrawSprite(UiDrawable *obj) {
    SpriteMgr_Add(g_SpriteMgr, 0, 0, &obj->pos, 0);
}

// 0x02033fb0
FlagListMenu *FlagListMenu_Construct(FlagListMenu *self, StateMachine *owner, int id) {
    TextListMenu_Construct(self, owner, id, 6, 1);
    *(void **)self = data_0217b76c;
    self->selected = -1;
    self->sm = owner;
    ConsObj_Construct(&self->headerCells);
    UiButtonSprite_ConstructAt2(&self->headers[0], 5, 0, 0, 0x60, 0xF);
    UiButtonSprite_ConstructAt2(&self->headers[1], 5, 0, 0, 0x80, 0xF);
    UiButtonSprite_ConstructAt2(&self->headers[2], 5, 0, 0, 0xA0, 0xF);
    UiButtonSprite_ConstructAt2(&self->headers[3], 5, 0, 0, 0xC0, 0xF);
    UiButtonSprite_ConstructAt2(&self->headers[4], 5, 0, 0, 0xE0, 0xF);
    self->showing = 0;
    CardList_CountCollected(0, 0, &self->count);
    return self;
}

// 0x020340e8
void FlagListMenu_Draw(FlagListMenu *self, int arg) {
    ListMenuBase_Draw(self, arg);
    if (self->showing) {
        return;
    }
    SpriteMgr_Add(g_SpriteMgr, 0, 0, &self->headers[0].pos, 0);
    SpriteMgr_Add(g_SpriteMgr, 0, 0, &self->headers[1].pos, 0);
    SpriteMgr_Add(g_SpriteMgr, 0, 0, &self->headers[2].pos, 0);
    SpriteMgr_Add(g_SpriteMgr, 0, 0, &self->headers[3].pos, 0);
    SpriteMgr_Add(g_SpriteMgr, 0, 0, &self->headers[4].pos, 0);
}

// 0x020341a4
BOOL FlagListMenu_Update(FlagListMenu *self, int arg) {
    if (TextListMenu_Update(self, arg)) {
        return TRUE;
    }
    if (g_TouchFlags & 8) {
        int x = g_TouchX >> 3;
        if (self->showing) {
            StateMachine_Post(self->sm, 1);
            self->showing = 0;
            self->windowEnabled = 1;
            return TRUE;
        }
        if (x >= 4 && x < 8) {
            int row = ((g_TouchY >> 3) - 4) >> 1;
            if (row >= 0 && row < self->count) {
                StateMachine_Post(self->sm, 8, (u32)FlagListMenu_ShowEntryName(row + (self->window.scrollY >> 4)), 0, 0, 0);
                self->showing = 1;
                self->windowEnabled = 0;
                return TRUE;
            }
        }
    }
    return FALSE;
}

// 0x02034308
void FlagListMenu_InitWindow(FlagListMenu *self) {
    TextWindow_Setup(&self->window, 4, 4, 0x1C, 0x14, 0x4C0);
    TextWindow_InitFrame(&self->window, 0);
    TextWindow_FillFrame(&self->window, &((IArray<u16> *)&self->screen.arr)->At(0), self->screenId);
    self->text.SetStyle(g_TextStyle);
}

// 0x020343d0
void FlagListMenu_InitCommands(FlagListMenu *self) {
    self->cmdButtons[6].pos.unkC = 1;
    self->cmdButtons[5].pos.unkC = 1;
    self->cmdButtons[4].pos.unkC = 1;
    self->cmdButtons[3].pos.unkC = 1;
    self->cmdButtons[2].pos.unkC = 1;
    self->cmdButtons[1].pos.unkC = 1;
    self->cmdButtons[0].pos.unkC = 1;
    ListMenuBase_LoadCommandCells(self, 0x11);
    ListMenuBase_AddCommand(self, 6, 5);
    ListMenuBase_AddCommand(self, 5, 0x28);
    int count;
    CardList_CountCollected(4, &count, 0);
    if (count) {
        ListMenuBase_AddCommand(self, 4, 0x27);
    }
    CardList_CountCollected(3, &count, 0);
    if (count) {
        ListMenuBase_AddCommand(self, 3, 0x26);
    }
    CardList_CountCollected(2, &count, 0);
    if (count) {
        ListMenuBase_AddCommand(self, 2, 0x25);
    }
    CardList_CountCollected(1, &count, 0);
    if (count) {
        ListMenuBase_AddCommand(self, 1, 0x24);
    }
    CardList_CountCollected(0, &count, 0);
    if (count) {
        ListMenuBase_AddCommand(self, 0, 0x23);
    }
}

// 0x02034510
void FlagListMenu_DrawTitle(FlagListMenu *self) {
    ConsObj_Load(&self->headerCells, 0x11, self->nextTile, 1, 0);
    self->nextTile = self->headerCells.NextTileSlot();
    CellSprite_LoadCells(&self->headers[0], &self->headerCells, 0);
    CellSprite_LoadCells(&self->headers[1], &self->headerCells, 1);
    CellSprite_LoadCells(&self->headers[2], &self->headerCells, 2);
    CellSprite_LoadCells(&self->headers[3], &self->headerCells, 3);
    CellSprite_LoadCells(&self->headers[4], &self->headerCells, 4);
}

}  // extern "C"

/* Vtables of the TU ({0, 0} header, then the slots), written out. */
namespace vtfn {
extern "C" void FlagListMenu_Dtor(void);
extern "C" void FlagListMenu_DeletingDtor(void);
extern "C" void FlagListMenu_Update(void);
extern "C" void FlagListMenu_Draw(void);
extern "C" void State_DefaultDrawMain(void);
extern "C" void ListMenuBase_Load(void);
extern "C" void ListMenuBase_PostVBlank(void);
extern "C" void State_DefaultOnNewDay(void);
extern "C" void State_DefaultVfunc20(void);
extern "C" void State_DefaultVfunc24(void);
extern "C" void MenuState_OnMessage(void);
extern "C" void FlagListMenu_InitWindow(void);
extern "C" void FlagListMenu_InitCommands(void);
extern "C" void FlagListMenu_DrawTitle(void);
extern "C" void FlagListMenu_Refresh(void);
extern "C" void ListMenuBase_Vfunc3C(void);
extern "C" void StateMsg_Dtor(void);
extern "C" void StateMsg_DeletingDtor(void);
extern "C" void ConsObj_Dtor(void);
extern "C" void ConsObj_DeletingDtor(void);
}
#pragma explicit_zero_data on
static void *s_unk0217b764[] = {NULL, NULL};  /* vtable header */
#pragma explicit_zero_data reset
extern "C" void *data_0217b76c[] = {
    (void *)vtfn::FlagListMenu_Dtor, (void *)vtfn::FlagListMenu_DeletingDtor, (void *)vtfn::FlagListMenu_Update,
    (void *)vtfn::FlagListMenu_Draw, (void *)vtfn::State_DefaultDrawMain, (void *)vtfn::ListMenuBase_Load,
    (void *)vtfn::ListMenuBase_PostVBlank, (void *)vtfn::State_DefaultOnNewDay, (void *)vtfn::State_DefaultVfunc20,
    (void *)vtfn::State_DefaultVfunc24, (void *)vtfn::MenuState_OnMessage, (void *)vtfn::FlagListMenu_InitWindow,
    (void *)vtfn::FlagListMenu_InitCommands, (void *)vtfn::FlagListMenu_DrawTitle, (void *)vtfn::FlagListMenu_Refresh,
    (void *)vtfn::ListMenuBase_Vfunc3C,
};
#pragma explicit_zero_data on
static void *s_unk0217b7ac[] = {NULL, NULL};  /* vtable header */
#pragma explicit_zero_data reset
static void *s_unk0217b7b4[] = {
    (void *)vtfn::StateMsg_Dtor, (void *)vtfn::StateMsg_DeletingDtor,
};  /* unreferenced copy */
#pragma explicit_zero_data on
static void *s_unk0217b7bc[] = {NULL, NULL};  /* vtable header */
#pragma explicit_zero_data reset
static void *s_unk0217b7c4[] = {
    (void *)vtfn::ConsObj_Dtor, (void *)vtfn::ConsObj_DeletingDtor,
};  /* unreferenced copy */
