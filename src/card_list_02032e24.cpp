// Card list screen (Screen02032e24, include/game/CollectionList.h): constructor and the card
// constructor/destructor.

#include "game/CollectionList.h"

/*
 * Inline constructor of a page button (UiButtonY: cell sprite `cell` at px, py with a 16 x 16 touch
 * area at (tx, ty)): the base parts go through a pointer to the member, the vptr through the
 * owner; final vtables vt0/vt30.
 */
#define CARD_BUTTON_CONSTRUCT(member, cell, px, py, tx, ty, vt0, vt30) \
    do {                                                       \
        UiButtonY *ptr = &(member);                            \
        UiButtonSprite_ConstructAt(ptr, cell, 0, 0, px, py);                \
        ptr->touch.vtable = (_ZTV11UiTouchBase + 0x8);                     \
        ptr->touch.x = tx;                                     \
        ptr->touch.y = ty;                                     \
        ptr->touch.w = 0x10;                                   \
        ptr->touch.h = 0x10;                                   \
        ptr->touch.state = 0;                                  \
        *(void **)&(member) = (_ZTV12UiButtonBase + 0x8);                   \
        ptr->touch.vtable = (_ZTV12UiButtonBase + 0x24);                     \
        *(void **)&(member) = vtbl_MenuButton;                   \
        ptr->touch.vtable = vtbl_MenuButton_Touch;                     \
        ptr->baseY = py;                                       \
        *(void **)&(member) = vt0;                             \
        ptr->touch.vtable = vt30;                              \
    } while (0)

/*
 * Unreferenced .data words at the start of the TU, {(int)0xFFFF0000, 2, 0, 4}: const-ref
 * temporaries of an unused static function (code dropped by mwcc, globals_data.md [DP]).
 */
static void TuRef(const int &v);
static void Unused() {
    TuRef(0);
    TuRef(2);
    TuRef((int)0xFFFF0000);
    TuRef(4);
}

extern "C" {

extern char _ZTV17UiTouchButtonDown[];
extern char _ZTV17UiTouchButtonDown[];
extern char _ZTV15UiTouchButtonUp[];
extern char _ZTV15UiTouchButtonUp[];
extern char vtbl_MenuButton[];
extern char vtbl_MenuButton_Touch[];
extern void *data_0217b62c[];  /* defined at the end of the file */
extern char s_CardListMenu_Construct_0[];
PictureIcon *PictureIcon_Construct(PictureIcon *self);
void _ZN14UiButtonSpriteD1Ev(void *self);
void *UiButtonSprite_ConstructAt(void *self, int a1, int a2, int a3, int x, int y);
void CellSprite_SetAnimation(UiButtonY *self, void *cells, int a2, int a3);
CardElem *CardElem_Dtor(CardElem *self);
CardElem *CardElem_Construct(CardElem *self);
void __cxa_vec_ctor(void *array, u32 count, u32 size, void *ctor, void *dtor);
void __cxa_vec_cleanup(void *array, u32 count, u32 size, void *dtor);

// 0x02032e24
Screen02032e24 *CardListMenu_Construct(Screen02032e24 *self, StateMachine *owner, int id, int category) {
    ListMenuBase_Construct(self, owner, id, 1, 1, 0);
    *(void **)self = data_0217b62c;
    CARD_BUTTON_CONSTRUCT(self->prevButton, 0x18, 0xF8, 0x38, -8, -16, (_ZTV15UiTouchButtonUp + 0x8), (_ZTV15UiTouchButtonUp + 0x24));
    CARD_BUTTON_CONSTRUCT(self->nextButton, 0x19, 0xF8, 0xB0, -8, 0, (_ZTV17UiTouchButtonDown + 0x8), (_ZTV17UiTouchButtonDown + 0x24));
    self->sePlayed = 0;
    self->sm = owner;
    self->category = category;
    self->page = 0;
    self->lastPage = 0;
    ConsObj_Construct(&self->digitRes);
    ConsObj_Construct(&self->frameRes);
    __cxa_vec_ctor(self->elems, 6, sizeof(CardElem), (void *)CardElem_Construct, (void *)CardElem_Dtor);
    UiButtonSprite_Construct2(&self->cursor);
    self->showing = 0;
    CellSprite_SetAnimation(&self->prevButton, s_CardListMenu_Construct_0, 0, 0);
    CellSprite_SetAnimation(&self->nextButton, s_CardListMenu_Construct_0, 1, 0);
    self->selCol = -1;
    self->selRow = -1;
    return self;
}

// 0x02033058
CardElem *CardElem_Dtor(CardElem *self) {
    __cxa_vec_cleanup(self->digits, 3, sizeof(ButtonSpriteView), (void *)_ZN14UiButtonSpriteD1Ev);
    return self;
}

// 0x02033080
CardElem *CardElem_Construct(CardElem *self) {
    UiButtonSprite_Construct2(&self->frame);
    UiButtonSprite_Construct2(&self->icon);
    __cxa_vec_ctor(self->digits, 3, sizeof(ButtonSpriteView), (void *)UiButtonSprite_Construct2, (void *)_ZN14UiButtonSpriteD1Ev);
    PictureIcon_Construct(&self->gfx);
    return self;
}

}  // extern "C"

/* Vtables of the TU ({0, 0} header, then the slots), written out. */
namespace vtfn {
extern "C" void CardListMenu_Dtor(void);
extern "C" void CardListMenu_DeletingDtor(void);
extern "C" void CardListMenu_Update(void);
extern "C" void CardListMenu_Draw(void);
extern "C" void State_DefaultDrawMain(void);
extern "C" void ListMenuBase_Load(void);
extern "C" void ListMenuBase_PostVBlank(void);
extern "C" void State_DefaultOnNewDay(void);
extern "C" void State_DefaultVfunc20(void);
extern "C" void State_DefaultVfunc24(void);
extern "C" void MenuState_OnMessage(void);
extern "C" void ListMenuBase_InitWindow(void);
extern "C" void CardListMenu_InitCommands(void);
extern "C" void CardListMenu_DrawTitle(void);
extern "C" void CardListMenu_Refresh(void);
extern "C" void ListMenuBase_Vfunc3C(void);
extern "C" void StateMsg_Dtor(void);
extern "C" void StateMsg_DeletingDtor(void);
extern "C" void ConsMsg_Dtor(void);
extern "C" void ConsMsg_DeletingDtor(void);
extern "C" void ConsObj_Dtor(void);
extern "C" void ConsObj_DeletingDtor(void);
extern "C" void _ZN2vt12UiMenuButtonD1Ev(void);
extern "C" void _ZN2vt12UiMenuButtonD0Ev(void);
extern "C" void _ZN12UiButtonBase4DrawEv(void);
extern "C" void _ZN12UiButtonBase6UpdateEv(void);
extern "C" void _ZN12UiButtonBase7VFunc10Ev(void);
extern "C" void _ZThn48_N2vt12UiMenuButtonD1Ev(void);
extern "C" void _ZThn48_N2vt12UiMenuButtonD0Ev(void);
extern "C" void _ZN12UiButtonBaseD1Ev(void);
extern "C" void _ZN12UiButtonBaseD0Ev(void);
extern "C" void _ZThn48_N12UiButtonBaseD1Ev(void);
extern "C" void _ZThn48_N12UiButtonBaseD0Ev(void);
extern "C" void _ZN11UiTouchBaseD1Ev(void);
extern "C" void _ZN11UiTouchBaseD0Ev(void);
}
#pragma explicit_zero_data on
static void *s_unk0217b624[] = {NULL, NULL};  /* vtable header */
#pragma explicit_zero_data reset
extern "C" void *data_0217b62c[] = {
    (void *)vtfn::CardListMenu_Dtor, (void *)vtfn::CardListMenu_DeletingDtor, (void *)vtfn::CardListMenu_Update,
    (void *)vtfn::CardListMenu_Draw, (void *)vtfn::State_DefaultDrawMain, (void *)vtfn::ListMenuBase_Load,
    (void *)vtfn::ListMenuBase_PostVBlank, (void *)vtfn::State_DefaultOnNewDay, (void *)vtfn::State_DefaultVfunc20,
    (void *)vtfn::State_DefaultVfunc24, (void *)vtfn::MenuState_OnMessage, (void *)vtfn::ListMenuBase_InitWindow,
    (void *)vtfn::CardListMenu_InitCommands, (void *)vtfn::CardListMenu_DrawTitle, (void *)vtfn::CardListMenu_Refresh,
    (void *)vtfn::ListMenuBase_Vfunc3C,
};
#pragma explicit_zero_data on
static void *s_unk0217b66c[] = {NULL, NULL};  /* vtable header */
#pragma explicit_zero_data reset
static void *s_unk0217b674[] = {
    (void *)vtfn::StateMsg_Dtor, (void *)vtfn::StateMsg_DeletingDtor,
};  /* unreferenced copy */
#pragma explicit_zero_data on
static void *s_unk0217b67c[] = {NULL, NULL};  /* vtable header */
#pragma explicit_zero_data reset
static void *s_unk0217b684[] = {
    (void *)vtfn::ConsMsg_Dtor, (void *)vtfn::ConsMsg_DeletingDtor,
};  /* unreferenced copy */
#pragma explicit_zero_data on
static void *s_unk0217b68c[] = {NULL, NULL};  /* vtable header */
#pragma explicit_zero_data reset
static void *s_unk0217b694[] = {
    (void *)vtfn::ConsObj_Dtor, (void *)vtfn::ConsObj_DeletingDtor,
};  /* unreferenced copy */
#pragma explicit_zero_data on
static void *s_unk0217b69c[] = {NULL, NULL};  /* vtable header */
#pragma explicit_zero_data reset
static void *s_unk0217b6a4[] = {
    (void *)vtfn::_ZN2vt12UiMenuButtonD1Ev, (void *)vtfn::_ZN2vt12UiMenuButtonD0Ev, (void *)vtfn::_ZN12UiButtonBase4DrawEv,
    (void *)vtfn::_ZN12UiButtonBase6UpdateEv, (void *)vtfn::_ZN12UiButtonBase7VFunc10Ev,
};  /* unreferenced copy */
#pragma explicit_zero_data on
static void *s_unk0217b6b8[] = {NULL, NULL};  /* vtable header */
#pragma explicit_zero_data reset
static void *s_unk0217b6c0[] = {
    (void *)vtfn::_ZThn48_N2vt12UiMenuButtonD1Ev, (void *)vtfn::_ZThn48_N2vt12UiMenuButtonD0Ev,
};  /* unreferenced copy */
#pragma explicit_zero_data on
static void *s_unk0217b6c8[] = {NULL, NULL};  /* vtable header */
#pragma explicit_zero_data reset
static void *s_unk0217b6d0[] = {
    (void *)vtfn::_ZN12UiButtonBaseD1Ev, (void *)vtfn::_ZN12UiButtonBaseD0Ev, (void *)vtfn::_ZN12UiButtonBase4DrawEv,
    (void *)vtfn::_ZN12UiButtonBase6UpdateEv, (void *)vtfn::_ZN12UiButtonBase7VFunc10Ev,
};  /* unreferenced copy */
#pragma explicit_zero_data on
static void *s_unk0217b6e4[] = {NULL, NULL};  /* vtable header */
#pragma explicit_zero_data reset
static void *s_unk0217b6ec[] = {
    (void *)vtfn::_ZThn48_N12UiButtonBaseD1Ev, (void *)vtfn::_ZThn48_N12UiButtonBaseD0Ev,
};  /* unreferenced copy */
#pragma explicit_zero_data on
static void *s_unk0217b6f4[] = {NULL, NULL};  /* vtable header */
#pragma explicit_zero_data reset
static void *s_unk0217b6fc[] = {
    (void *)vtfn::_ZN11UiTouchBaseD1Ev, (void *)vtfn::_ZN11UiTouchBaseD0Ev,
};  /* unreferenced copy */
