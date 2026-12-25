// Animal contest entry screen (ContestEntry.h): constructor and destructors.

#include "game/ContestEntry.h"
#include "game/GameData.h"

#define REG_BG0CNT (*(vu16 *)0x04000008)

extern "C" {

extern char vtbl_ContestEntry[];
void SizeBase_Dtor(void *self);
void HeapArrayU16_Dtor2(void *self);
TalkScreenState *TalkScreenMain_DtorBody(TalkScreenState *self);
void _ZN12UiIconSpriteD1Ev(void *self);
void __cxa_vec_cleanup(void *array, u32 count, u32 size, void *dtor);
extern u32 g_VramFreeOffset;
extern const char s_Txt_ContestEntry_Construct_0[];  /* "%9dG" */
extern GameData *g_GameData;
TalkScreenState *TalkScreenMain_Construct(TalkScreenState *self, StateMachine *owner, int id, TalkArg *arg, int screen);
ButtonSpriteView *UiButtonSprite_ConstructAt(ButtonSpriteView *self, int a1, int a2, int a3, int x, int y);
void TextRenderer_Construct(TextRenderer *self, int a1);
void TextRenderer_SetArea0Chr(TextRenderer *self, u16 chr);
void TextRenderer_SetArea1Chr(TextRenderer *self, u16 chr);
void TextRenderer_UseArea0(TextRenderer *self);
void TextRenderer_UseArea1(TextRenderer *self);
void TextWindow_Construct(TextWindow *self, int a1);
void TextWindow_SetScrollSpeed(TextWindow *self, int a1, int a2);
void ContestEntry_BuildList(ContestEntryState *self);
void Fade_Start(int a0, int a1, int a2);
void __cxa_vec_ctor(void *array, u32 count, u32 size, void *ctor, void *dtor);

/* Inline destructor body (members in reverse order, then the talk-screen base). */
static inline void ContestEntryState_Destroy(ContestEntryState *self) {
    HeapArrayU8_Destroy(&self->text.buf);
    HeapArrayU16_Dtor2(&self->window.frame.arr);
    SizeBase_Dtor(&self->window.frame);
    HeapArrayU16_Dtor2(&self->window.screen.arr);
    SizeBase_Dtor(&self->window.screen);
    __cxa_vec_cleanup(self->icons[4], 28, sizeof(IconSpriteView), (void *)_ZN12UiIconSpriteD1Ev);
    __cxa_vec_cleanup(self->icons[3], 28, sizeof(IconSpriteView), (void *)_ZN12UiIconSpriteD1Ev);
    __cxa_vec_cleanup(self->icons[2], 28, sizeof(IconSpriteView), (void *)_ZN12UiIconSpriteD1Ev);
    __cxa_vec_cleanup(self->icons[1], 28, sizeof(IconSpriteView), (void *)_ZN12UiIconSpriteD1Ev);
    __cxa_vec_cleanup(self->icons[0], 28, sizeof(IconSpriteView), (void *)_ZN12UiIconSpriteD1Ev);
    self->res2510.Destroy();
    TalkScreenMain_DtorBody(self);
}

// 0x0205bf9c
ContestEntryState *ContestEntry_Construct(ContestEntryState *self, StateMachine *owner, int prevState, int kind) {
    TalkArg arg;
    u32 chr;

    arg.unk0 = 1;
    arg.sub = TalkArgSub(prevState == 0x42 ? 0x23 : (prevState == 0x43 ? 0x2a : -1), -1,
                         prevState == 0x42 ? 0x23 : (prevState == 0x43 ? 0x2a : -1), -1, 0, 0, 0x19);
    TalkScreenMain_Construct(self, owner, kind + 0x5a, &arg, 3);
    self->vtable = vtbl_ContestEntry;
    ConsObj_Construct(&self->res2510);
    UI_BUTTON_CONSTRUCT(b, self->button251C, (_ZTV13UiTouchButton + 0x8), (_ZTV13UiTouchButton + 0x24));
    self->unk255D = 0;
    {
        UiButton *b2 = &self->button2570;
        UiButtonSprite_ConstructAt(b2, 0, 0, 0, 0, 0);
        b2->touch.vtable = (_ZTV11UiTouchBase + 0x8);
        b2->touch.x = -16;
        b2->touch.y = -4;
        b2->touch.w = 16;
        b2->touch.h = 16;
        b2->touch.state = 0;
        *(void **)&self->button2570 = (_ZTV12UiButtonBase + 0x8);
        b2->touch.vtable = (_ZTV12UiButtonBase + 0x24);
    }
    __cxa_vec_ctor(self->icons[0], 28, sizeof(IconSpriteView), (void *)UiIconSprite_Construct, (void *)_ZN12UiIconSpriteD1Ev);
    __cxa_vec_ctor(self->icons[1], 28, sizeof(IconSpriteView), (void *)UiIconSprite_Construct, (void *)_ZN12UiIconSpriteD1Ev);
    __cxa_vec_ctor(self->icons[2], 28, sizeof(IconSpriteView), (void *)UiIconSprite_Construct, (void *)_ZN12UiIconSpriteD1Ev);
    __cxa_vec_ctor(self->icons[3], 28, sizeof(IconSpriteView), (void *)UiIconSprite_Construct, (void *)_ZN12UiIconSpriteD1Ev);
    __cxa_vec_ctor(self->icons[4], 28, sizeof(IconSpriteView), (void *)UiIconSprite_Construct, (void *)_ZN12UiIconSpriteD1Ev);
    self->iconTile = 0x20;
    self->iconPalette = 5;
    self->entryCount = 0;
    self->prevState = prevState;
    self->kind = kind;
    TextWindow_Construct(&self->window, 1);
    TextRenderer_Construct(&self->text, 1);
    REG_BG0CNT = (REG_BG0CNT & ~3) | 2;
    TextWindow_Setup(&self->window, 4, 4, 0x1c, 0x14, 0xaa);
    TextWindow_FillFrame(&self->window, &self->screen.arr.At(0), 3);
    TextWindow_SetScrollSpeed(&self->window, 0x30, 0);
    UiPos_SetShown((UiPos *)&self->window.up.x, 0);
    UiPos_SetShown((UiPos *)&self->window.down.x, 0);
    chr = g_VramFreeOffset >> 5;
    TextRenderer_SetArea0Chr(&self->text, chr);
    TextRenderer_UseArea0(&self->text);
    if ((u32)(self->prevState - 0x42) <= 1 && g_GameData->language != 0) {
        TextRenderer_Print(&self->text, &self->screen, 6, 1, s_Txt_ContestEntry_Construct_0, g_GameData->money);
    }
    TextRenderer_SetArea1Chr(&self->text, chr);
    TextRenderer_UseArea1(&self->text);
    self->done = 0;
    self->buying = 0;
    self->askEnter = 0;
    self->askQuit = 0;
    self->fadeOut = 0;
    self->runScript = 0;
    self->waitScript = 0;
    ContestEntry_BuildList(self);
    ListCursor_Init(&self->cursor, &self->button2570, 2, 7, self->entryCount);
    self->cursor.step = 6;
    Fade_Start(1, 1, 1);
    return self;
}

// 0x0205c410
ContestEntryState *ContestEntry_Dtor(ContestEntryState *self) {
    ContestEntryState_Destroy(self);
    return self;
}

// 0x0205c534
ContestEntryState *ContestEntry_DeletingDtor(ContestEntryState *self) {
    ContestEntryState_Destroy(self);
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
void ContestEntry_Dtor(void);
void ContestEntry_DeletingDtor(void);
void ContestEntry_Update(void);
void TalkScreenMain_Draw(void);
void ContestEntry_DrawMain(void);
void ContestEntry_VBlank(void);
void ContestEntry_PostVBlank(void);
void State_DefaultOnNewDay(void);
void State_DefaultVfunc20(void);
void State_DefaultVfunc24(void);
void TalkState_OnMessage(void);
void StateMsg_Dtor(void);
void StateMsg_DeletingDtor(void);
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
#pragma explicit_zero_data on
u32 data_02183420[] = {
    0xffff0000, 0x00000002, 0x00000052, 0x00000037, 0x00000000, 0x00000004, 0x00000000, 0x00000000,
};
void *vtbl_ContestEntry[] = {
    (void *)ContestEntry_Dtor, (void *)ContestEntry_DeletingDtor, (void *)ContestEntry_Update,
    (void *)TalkScreenMain_Draw, (void *)ContestEntry_DrawMain, (void *)ContestEntry_VBlank,
    (void *)ContestEntry_PostVBlank, (void *)State_DefaultOnNewDay, (void *)State_DefaultVfunc20,
    (void *)State_DefaultVfunc24, (void *)TalkState_OnMessage, NULL,
    NULL, (void *)StateMsg_Dtor, (void *)StateMsg_DeletingDtor,
    NULL, NULL, (void *)ConsObj_Dtor,
    (void *)ConsObj_DeletingDtor, NULL, NULL,
    (void *)_ZN12UiButtonBaseD1Ev, (void *)_ZN12UiButtonBaseD0Ev, (void *)_ZN12UiButtonBase4DrawEv,
    (void *)_ZN12UiButtonBase6UpdateEv, (void *)_ZN12UiButtonBase7VFunc10Ev, NULL,
    NULL, (void *)_ZThn48_N12UiButtonBaseD1Ev, (void *)_ZThn48_N12UiButtonBaseD0Ev,
    NULL, NULL, (void *)_ZN11UiTouchBaseD1Ev,
    (void *)_ZN11UiTouchBaseD0Ev, NULL, NULL,
    (void *)HeapArrayU8_Dtor, (void *)HeapArrayU8_DeletingDtor, (void *)HeapArrayU8_Begin,
    (void *)HeapArrayU8_BeginConst, (void *)HeapArrayU8_End, (void *)HeapArrayU8_EndConst,
    (void *)HeapArrayU8_Size, (void *)HeapArrayU8_At, (void *)HeapArrayU8_AtConst,
    (void *)HeapArrayU8_Offset, NULL, NULL,
    (void *)HeapArrayU16_Dtor, (void *)HeapArrayU16_DeletingDtor, (void *)_ZN9HeapArrayItE5BeginEv,
    (void *)_ZNK9HeapArrayItE5BeginEv, (void *)_ZN9HeapArrayItE3EndEv, (void *)_ZNK9HeapArrayItE3EndEv,
    (void *)_ZNK9HeapArrayItE4SizeEv, (void *)_ZN9HeapArrayItE2AtEi, (void *)_ZNK9HeapArrayItE2AtEi,
    (void *)_ZNK9HeapArrayItE6OffsetEv,
};
char s_Txt_ContestEntry_Construct_0[] = "%9dG";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
