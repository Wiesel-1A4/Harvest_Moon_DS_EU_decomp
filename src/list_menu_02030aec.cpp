/*
 * List menu base (ListMenuBase, include/game/ListMenu.h): constructor, destructors, update /
 * draw, the command buttons and the sprite / text helpers used by the derived menus.
 */

#include "game/ListMenu.h"
#include "game/GameData.h"
#include "game/UiSprite.h"

/*
 * The file owns its data [T3]: autoall objects after the functions, except the two weak vtable
 * copies the compiler emits from EmitVtables (UiIconButtonBase 0x0217AFF0 with its thunks, then
 * UiTouchBase 0x0217B01C: reverse class definition order, after all other shared .data). The
 * HeapArray<u16> vtable copy after them (0x0217B02C) is in a second section lm_data2
 * (cpp_classes.md [T2]); the season names are char arrays (own sections).
 */
#pragma define_section lm_data2 ".data" ".bss" abs32 RW

extern "C" {

extern char vtbl_HeapArrayU8[];
extern char vtbl_ConsObj[];
extern char _ZTV12UiButtonBase[];
extern char _ZTV12UiButtonBase[];
extern char _ZTV11UiTouchBase[];
extern char _ZTV13UiTouchButton[];
extern char _ZTV13UiTouchButton[];
extern char _ZTV12UiIconButton[];
extern char _ZTV12UiIconButton[];
extern const u32 g_VramFreeOffset;  /* OBJ/BG VRAM offset of the free area (bytes) */
extern const char *s_ListMenuBase_AddGraphicIcon_0[];  /* season names: [language - 1][season] */
extern char vtbl_ListMenuBase[];
extern char _ZTV16UiIconButtonBase[];
extern GameData *g_GameData;
void SizeBase_Dtor(void *self);
void HeapArrayU16_Dtor2(void *self);
MenuState *MenuState_Construct(MenuState *self, StateMachine *owner, int id, int screen);
MenuState *MenuState_DtorBody(MenuState *self);
int MenuState_Update(MenuState *self);
void MenuState_Draw(MenuState *self, int arg);
void MenuState_Load(MenuState *self);
void MenuState_PostVBlank(MenuState *self, int arg);
IconSpriteView *UiIconSprite_Construct2(IconSpriteView *self);
u16 Sprite_GetEndTile(const IconSpriteView *self);
void *UiButtonSprite_ConstructAt(void *self, int a1, int a2, int a3, int x, int y);
void *_ZN12UiIconButtonD1Ev(void *self);
void *_ZN12UiIconSpriteD1Ev(void *self);
void SpriteMgr_AddDefault(UiPos *pos);
void ConsBg_Load(int index, void *tileDst, void *mapDst, int palSlot, u8 mainScreen);
void TextRenderer_Construct(TextRenderer *self, int main);
void TextRenderer_SetArea1Chr(TextRenderer *self, u16 chr);
void TextRenderer_UseArea0(TextRenderer *self);
void TextRenderer_UseArea1(TextRenderer *self);
void TextRenderer_PrintTiles(TextRenderer *self, TextWindow *window, int x, int y, const char *text);
void TextRenderer_SetGaugeTiles(TextRenderer *self, u32 chr, int a2);
void TextWindow_Construct(TextWindow *self, int a1);
void TextWindow_Setup(TextWindow *self, int x, int y, int w, int h, int rows);
void TextWindow_FillFrame(TextWindow *self, u16 *screen, int a2);
void TextWindow_SetScrollSpeed(TextWindow *self, int a1, int a2);
void TextWindow_Update(TextWindow *self, int a1);
void TextWindow_Draw(TextWindow *self, int a1);
void TextWindow_LoadVram(TextWindow *self);
void TextWindow_AddItem(TextWindow *self, IconSpriteView *sprite);
IconButton *IconButton_Construct(IconButton *self);
void *_ZN16UiIconButtonBaseD1Ev(void *self);
void *_ZN16UiIconButtonBaseD0Ev(void *self);
void Fade_Start(int a0, int a1, int a2);
int Sound_PlaySeq(int se, int a1);
/* __construct_array / __destroy_arr (returning the array matters for the scheduling) */
void *__cxa_vec_ctor(void *array, u32 count, u32 size, void *ctor, void *dtor);
void __cxa_vec_cleanup(void *array, u32 count, u32 size, void *dtor);

}  // extern "C"

/* Inlined destructor chain: text renderer, text window, sprite arrays, cells, MenuState. */
static inline void ListMenuBase_Destroy(ListMenuBase *self) {
    HeapArrayU8_Destroy(&self->text.buf);
    HeapArrayU16_Dtor2(&self->window.frame.arr);
    SizeBase_Dtor(&self->window.frame);
    HeapArrayU16_Dtor2(&self->window.screen.arr);
    SizeBase_Dtor(&self->window.screen);
    __cxa_vec_cleanup(self->icons, 0x3D, sizeof(IconSpriteView), _ZN12UiIconSpriteD1Ev);
    __cxa_vec_cleanup(self->buttons, 0x20, sizeof(IconButton), _ZN12UiIconButtonD1Ev);
    self->cmdCells.Destroy();
    MenuState_DtorBody(self);
}

#define REG_DB_BG0CNT (*(vu16 *)0x04001008)

/*
 * Inline constructor of a menu button (cell sprite 5 at x 0x10, touch area -16, -12, 32 x 24):
 * the base parts go through a pointer to the member, the vptr through the owner.
 */
#define BM_BUTTON_CONSTRUCT_(ptr, member, posY, vptrDst)  \
    do {                                                 \
        UiButton *ptr = &(member);                       \
        UiButtonSprite_ConstructAt(ptr, 5, 0, 0, 0x10, (posY));       \
        ptr->touch.vtable = (_ZTV11UiTouchBase + 0x8);               \
        ptr->touch.x = -16;                              \
        ptr->touch.y = -12;                              \
        ptr->touch.w = 0x20;                             \
        ptr->touch.h = 0x18;                             \
        ptr->touch.state = 0;                            \
        *(void **)(vptrDst) = (_ZTV12UiButtonBase + 0x8);             \
        ptr->touch.vtable = (_ZTV12UiButtonBase + 0x24);               \
        *(void **)(vptrDst) = (_ZTV13UiTouchButton + 0x8);             \
        ptr->touch.vtable = (_ZTV13UiTouchButton + 0x24);               \
    } while (0)
#define BM_BUTTON_CONSTRUCT(ptr, member, posY) BM_BUTTON_CONSTRUCT_(ptr, member, posY, &(member))
/* The same with the vptr stores through the member pointer (buttons 2 and 5 in the original). */
#define BM_BUTTON_CONSTRUCT_P(ptr, member, posY) BM_BUTTON_CONSTRUCT_(ptr, member, posY, ptr)

extern "C" {

/* Icon button constructor (element of ListMenuBase::buttons). */
// 0x02030aec
IconButton *IconButton_Construct(IconButton *self) {
    UiIconSprite_Construct2(self);
    self->touch.vtable = (_ZTV11UiTouchBase + 0x8);
    self->touch.x = 0;
    self->touch.y = 0;
    self->touch.w = 0;
    self->touch.h = 0;
    self->touch.state = 0;
    *(void **)self = (_ZTV16UiIconButtonBase + 0x8);
    self->touch.vtable = (_ZTV16UiIconButtonBase + 0x24);
    *(void **)self = (_ZTV12UiIconButton + 0x8);
    self->touch.vtable = (_ZTV12UiIconButton + 0x24);
    return self;
}

/* Constructor: (self, owner, id, screen, fade in, scroll the text window in). */
// 0x02030b54
ListMenuBase *ListMenuBase_Construct(ListMenuBase *self, StateMachine *owner, int id, int screen, bool fadeIn,
                            bool scroll) {
    MenuState_Construct(self, owner, id, screen);
    self->vtable = vtbl_ListMenuBase;
    ConsObj_Construct(&self->cmdCells);
    self->screenId = screen;
    BM_BUTTON_CONSTRUCT(b0, self->cmdButtons[0], 0x24);
    BM_BUTTON_CONSTRUCT(b1, self->cmdButtons[1], 0x3C);
    BM_BUTTON_CONSTRUCT_P(b2, self->cmdButtons[2], 0x54);
    BM_BUTTON_CONSTRUCT(b3, self->cmdButtons[3], 0x6C);
    BM_BUTTON_CONSTRUCT(b4, self->cmdButtons[4], 0x84);
    BM_BUTTON_CONSTRUCT_P(b5, self->cmdButtons[5], 0x9C);
    BM_BUTTON_CONSTRUCT(b6, self->cmdButtons[6], 0xB4);
    self->cmdCount = 0;
    self->windowEnabled = 1;
    __cxa_vec_ctor(self->buttons, 0x20, sizeof(IconButton), IconButton_Construct, _ZN12UiIconButtonD1Ev);
    __cxa_vec_ctor(self->icons, 0x3D, sizeof(IconSpriteView), UiIconSprite_Construct, _ZN12UiIconSpriteD1Ev);
    self->iconCount = 0;
    self->nextTile = g_VramFreeOffset >> 5;
    self->nextPalette = 0;
    self->nextState = id;
    TextWindow_Construct(&self->window, 0);
    TextRenderer_Construct(&self->text, 0);
    self->redraw = 1;
    self->unk382C = 0;
    REG_DB_BG0CNT = (REG_DB_BG0CNT & ~3) | 2;
    self->unk321C = 0;
    TextRenderer_SetArea1Chr(&self->text, (g_VramFreeOffset >> 5) + 0x20);
    self->firstChr = self->text.chr;
    if (fadeIn) {
        Fade_Start(1, 1, 0);
    }
    if (scroll) {
        TextWindow_SetScrollSpeed(&self->window, 0x10, 0);
    }
    return self;
}

// 0x0203103c
ListMenuBase *ListMenuBase_Dtor(ListMenuBase *self) {
    ListMenuBase_Destroy(self);
    return self;
}

// 0x0203111c
ListMenuBase *ListMenuBase_DeletingDtor(ListMenuBase *self) {
    ListMenuBase_Destroy(self);
    _ZdlPv(self);
    return self;
}

// 0x02031204
ListMenuBase *ListMenuBase_DtorBody(ListMenuBase *self) {
    ListMenuBase_Destroy(self);
    return self;
}

// 0x020312e4
int ListMenuBase_Update(ListMenuBase *self, int arg) {
    if (MenuState_Update(self)) {
        return 1;
    }
    if (Fade_IsActive(0)) {
        return 0;
    }
    if (self->windowEnabled) {
        TextWindow_Update(&self->window, 1);
    }
    if (self->windowEnabled) {
        for (int i = 0; i < self->cmdCount; i++) {
            self->cmds[i].button->VCall3();
            if (self->cmds[i].button->touch.state == 1) {
                if (self->nextState == self->id) {
                    self->nextState = self->cmds[i].nextState;
                    Sound_PlaySeq(0x6d, 2);
                    if (self->nextState != self->id) {
                        Fade_Start(6, 1, 0);
                    }
                }
                return 1;
            }
        }
    }
    return 0;
}

// 0x020313f8
void ListMenuBase_Draw(ListMenuBase *self, int arg) {
    if (self->redraw) {
        self->redraw = 0;
        ((ListMenuV *)self)->InitWindow();
        ((ListMenuV *)self)->InitCommands();
        TextRenderer_UseArea0(&self->text);
        ((ListMenuV *)self)->DrawTitle();
        TextRenderer_UseArea1(&self->text);
        ((ListMenuV *)self)->Refresh();
    }
    MenuState_Draw(self, arg);
    for (int i = 0; i < self->cmdCount; i++) {
        self->cmds[i].button->VCall2();
        SpriteMgr_AddDefault(&self->cmds[i].button->pos);
    }
    if (self->unk382C) {
        ((ListMenuV *)self)->vfunc3C();
        self->unk382C = 0;
    }
    if (self->windowEnabled) {
        TextWindow_Draw(&self->window, 1);
    }
}

// 0x0203151c
void ListMenuBase_Vfunc3C(ListMenuBase *self) {
}

// 0x02031520
void ListMenuBase_Refresh(ListMenuBase *self) {
}

// 0x02031524
void ListMenuBase_DrawTitle(ListMenuBase *self) {
}

// 0x02031528
void ListMenuBase_Load(ListMenuBase *self) {
    MenuState_Load(self);
    TextWindow_LoadVram(&self->window);
}

// 0x02031544
void ListMenuBase_PostVBlank(ListMenuBase *self, int arg) {
    if (Fade_IsActive(0)) {
        return;
    }
    if (self->nextState != self->id) {
        StateArg sa;
        sa.unk0 = 0;
        StateMachine_ChangeState(self->owner, self->nextState, &sa, 0);
        return;
    }
    MenuState_PostVBlank(self, arg);
}

// 0x020315b0
void ListMenuBase_InitWindow(ListMenuBase *self) {
    TextWindow_Setup(&self->window, 4, 4, 0x1c, 0x14, 0x14);
    TextWindow_FillFrame(&self->window, &((IArray<u16> *)&self->screen.arr)->At(0), self->screenId);
}

// 0x02031618
void ListMenuBase_InitCommands(ListMenuBase *self) {
    ListMenuBase_LoadCommandCells(self, 7);
    ListMenuBase_AddCommand(self, 3, 5);
}

// 0x0203163c
void ListMenuBase_LoadCommandCells(ListMenuBase *self, int cells) {
    ConsObj_Load(&self->cmdCells, cells, self->nextTile, 1, 0);
    self->nextTile = self->cmdCells.NextTileSlot();
    self->cmdCount = 0;
}

// 0x0203169c
void ListMenuBase_AddCommand(ListMenuBase *self, int cell, int nextState) {
    UiButton *buttons[7] = {
        &self->cmdButtons[6], &self->cmdButtons[5], &self->cmdButtons[4], &self->cmdButtons[3],
        &self->cmdButtons[2], &self->cmdButtons[1], &self->cmdButtons[0],
    };
    self->cmds[self->cmdCount].button = buttons[self->cmdCount];
    self->cmds[self->cmdCount].nextState = nextState;
    CellSprite_LoadCells(self->cmds[self->cmdCount].button, &self->cmdCells, cell);
    self->cmdCount++;
}

// 0x02031764
void ListMenuBase_AddIcon(ListMenuBase *self, int x, int y, IconSpriteView *sprite, int index) {
    Icon_Load256(sprite, index, self->nextTile, self->nextPalette, 0);
    sprite->pos.x = x << 8;
    sprite->pos.y = y << 8;
    sprite->pos.unkC = 3;
    TextWindow_AddItem(&self->window, sprite);
    self->nextTile = Sprite_GetEndTile(sprite);
    self->nextPalette++;
}

// 0x020317e0
void ListMenuBase_AddGraphicIcon(ListMenuBase *self, int x, int y, IconSpriteView *sprite, int index, int format,
                   bool addToWindow) {
    Icon_LoadGraphic(sprite, index, format, self->nextTile, self->nextPalette, 0);
    sprite->pos.x = x << 8;
    sprite->pos.y = y << 8;
    sprite->pos.unkC = 3;
    if (addToWindow) {
        TextWindow_AddItem(&self->window, sprite);
    }
    self->nextTile = Sprite_GetEndTile(sprite);
    self->nextPalette++;
}

// 0x02031878
const char *ListMenuBase_GetSeasonName(ListMenuBase *self, int season) {
    return s_ListMenuBase_AddGraphicIcon_0[g_GameData->language * 4 - 4 + season];
}

// 0x020318a8
void ListMenuBase_DrawBar(ListMenuBase *self, int x, int y, int value, int max) {
    char bar[12];
    int n = (int)(10.0f * ((float)value / (float)max));
    int i;
    for (i = 0; i < n; i++) {
        bar[i] = 'H';
    }
    bar[i] = 0;
    TextRenderer_PrintTiles(&self->text, &self->window, x, y, bar);
}

// 0x02031948
void ListMenuBase_InitGauge(ListMenuBase *self) {
    ConsBg_Load(0x19, (void *)((g_VramFreeOffset & ~0x1f) + 0x6218000), 0, 0, 0);
    ConsBg_Load(0x1a, 0, 0, 1, 0);
    /* reloaded after the calls: a non-const access */
    TextRenderer_SetGaugeTiles(&self->text, *(u32 *)&g_VramFreeOffset >> 5, 1);
}

// 0x020319bc
void *_ZN16UiIconButtonBaseD1Ev(void *self) {
    return self;
}

// 0x020319c0
void *_ZN16UiIconButtonBaseD0Ev(void *self) {
    _ZdlPv(self);
    return self;
}

/* 0x020319D4 / 0x020319E4: the this-adjusting thunks of UiIconButtonBase (compiler-generated). */

}  // extern "C"

/*
 * Never called: the placement construction makes mwcc emit the weak vtable copies of this TU
 * [T3]: UiIconButtonBase (0x0217AFF0, with the thunks) and, through the inline UiTouchBase
 * constructor, UiTouchBase (0x0217B01C; the code uses the copy in unk_02004070). UiIconSprite
 * has a declared constructor, so no UiOamSprite copy. Dead-stripped at link.
 */
static void EmitVtables(void *p) {
    new (p) UiIconButtonBase;
}

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void ListMenuBase_Dtor(void);
void ListMenuBase_DeletingDtor(void);
void ListMenuBase_Update(void);
void ListMenuBase_Draw(void);
void State_DefaultDrawMain(void);
void ListMenuBase_Load(void);
void ListMenuBase_PostVBlank(void);
void State_DefaultOnNewDay(void);
void State_DefaultVfunc20(void);
void State_DefaultVfunc24(void);
void MenuState_OnMessage(void);
void ListMenuBase_InitWindow(void);
void ListMenuBase_InitCommands(void);
void ListMenuBase_DrawTitle(void);
void ListMenuBase_Refresh(void);
void ListMenuBase_Vfunc3C(void);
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
void ConsObj_Dtor(void);
void ConsObj_DeletingDtor(void);
void _ZN12UiButtonBaseD1Ev(void);
void _ZN12UiButtonBaseD0Ev(void);
void _ZN12UiButtonBase4DrawEv(void);
void _ZN12UiButtonBase6UpdateEv(void);
void _ZN12UiButtonBase7VFunc10Ev(void);
void _ZThn48_N12UiButtonBaseD1Ev(void);
void _ZThn48_N12UiButtonBaseD0Ev(void);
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
extern char s_Txt_EmitVtables_0[];
extern char s_Txt_EmitVtables_1[];
extern char s_Txt_EmitVtables_2[];
extern char s_Txt_EmitVtables_3[];
extern char s_Txt_EmitVtables_4[];
extern char s_Txt_EmitVtables_5[];
extern char s_Txt_EmitVtables_6[];
extern char s_Txt_EmitVtables_7[];
extern char s_Txt_EmitVtables_8[];
extern char s_Txt_EmitVtables_9[];
extern char s_Txt_EmitVtables_10[];
extern char s_Txt_EmitVtables_11[];
extern char s_Txt_EmitVtables_12[];
extern char s_Txt_EmitVtables_13[];
extern char s_Txt_EmitVtables_14[];
extern char s_Txt_EmitVtables_15[];
extern char s_Txt_EmitVtables_16[];
extern char s_Txt_EmitVtables_17[];
#pragma explicit_zero_data on
u32 data_0217aedc[] = {
    0xffff0000, 0x00000002, 0x00000000, 0x00000004,
};
const char *s_ListMenuBase_AddGraphicIcon_0[] = {
     s_Txt_EmitVtables_0,  s_Txt_EmitVtables_1,  s_Txt_EmitVtables_2,  s_Txt_EmitVtables_3,
     s_Txt_EmitVtables_4,  s_Txt_EmitVtables_5,  s_Txt_EmitVtables_6,  s_Txt_EmitVtables_7,
     s_Txt_EmitVtables_8,  s_Txt_EmitVtables_9, s_Txt_EmitVtables_10,  s_Txt_EmitVtables_3,
    s_Txt_EmitVtables_11, s_Txt_EmitVtables_12, s_Txt_EmitVtables_13, s_Txt_EmitVtables_14,
    s_Txt_EmitVtables_11, s_Txt_EmitVtables_15, s_Txt_EmitVtables_16, s_Txt_EmitVtables_17,
                    NULL,                 NULL,
};
void *vtbl_ListMenuBase[] = {
    (void *)ListMenuBase_Dtor, (void *)ListMenuBase_DeletingDtor, (void *)ListMenuBase_Update,
    (void *)ListMenuBase_Draw, (void *)State_DefaultDrawMain, (void *)ListMenuBase_Load,
    (void *)ListMenuBase_PostVBlank, (void *)State_DefaultOnNewDay, (void *)State_DefaultVfunc20,
    (void *)State_DefaultVfunc24, (void *)MenuState_OnMessage, (void *)ListMenuBase_InitWindow,
    (void *)ListMenuBase_InitCommands, (void *)ListMenuBase_DrawTitle, (void *)ListMenuBase_Refresh,
    (void *)ListMenuBase_Vfunc3C, NULL, NULL,
    (void *)HeapArrayU8_Dtor, (void *)HeapArrayU8_DeletingDtor, (void *)HeapArrayU8_Begin,
    (void *)HeapArrayU8_BeginConst, (void *)HeapArrayU8_End, (void *)HeapArrayU8_EndConst,
    (void *)HeapArrayU8_Size, (void *)HeapArrayU8_At, (void *)HeapArrayU8_AtConst,
    (void *)HeapArrayU8_Offset, NULL, NULL,
    (void *)ConsObj_Dtor, (void *)ConsObj_DeletingDtor, NULL,
    NULL, (void *)_ZN12UiButtonBaseD1Ev, (void *)_ZN12UiButtonBaseD0Ev,
    (void *)_ZN12UiButtonBase4DrawEv, (void *)_ZN12UiButtonBase6UpdateEv, (void *)_ZN12UiButtonBase7VFunc10Ev,
    NULL, NULL, (void *)_ZThn48_N12UiButtonBaseD1Ev,
    (void *)_ZThn48_N12UiButtonBaseD0Ev,
};
/* (compiler-emitted vtable here) */
#pragma section lm_data2 begin
void *data_0217b02c[] = {
    NULL, NULL, (void *)HeapArrayU16_Dtor,
    (void *)HeapArrayU16_DeletingDtor, (void *)_ZN9HeapArrayItE5BeginEv, (void *)_ZNK9HeapArrayItE5BeginEv,
    (void *)_ZN9HeapArrayItE3EndEv, (void *)_ZNK9HeapArrayItE3EndEv, (void *)_ZNK9HeapArrayItE4SizeEv,
    (void *)_ZN9HeapArrayItE2AtEi, (void *)_ZNK9HeapArrayItE2AtEi, (void *)_ZNK9HeapArrayItE6OffsetEv,
};
#pragma section lm_data2 end
char s_Txt_EmitVtables_0[] = "Spring   ";
char s_Txt_EmitVtables_1[] = "Summer   ";
char s_Txt_EmitVtables_2[] = "Autumn   ";
char s_Txt_EmitVtables_3[] = "Winter   ";
char s_Txt_EmitVtables_4[] = "Printemps";
char s_Txt_EmitVtables_5[] = "Et\xc2      ";
char s_Txt_EmitVtables_6[] = "Automne  ";
char s_Txt_EmitVtables_7[] = "Hiver    ";
char s_Txt_EmitVtables_8[] = "Fr\xd0hling ";
char s_Txt_EmitVtables_9[] = "Sommer   ";
char s_Txt_EmitVtables_10[] = "Herbst   ";
char s_Txt_EmitVtables_11[] = "Primavera";
char s_Txt_EmitVtables_12[] = "Estate   ";
char s_Txt_EmitVtables_13[] = "Autunno  ";
char s_Txt_EmitVtables_14[] = "Inverno  ";
char s_Txt_EmitVtables_15[] = "Verano   ";
char s_Txt_EmitVtables_16[] = "Oto\xc8o    ";
char s_Txt_EmitVtables_17[] = "Invierno ";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
