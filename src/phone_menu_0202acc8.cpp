// Telephone menu (state 0x41, game/PhoneMenu.h): constructor, destructors, draw.

#include "game/PhoneMenu.h"
#include "game/GameData.h"

extern "C" {

extern char data_0217a22c[];  /* PhoneMenuState vtable */
extern const char data_0217a2f4[];
extern const char data_0217a30c[];
extern const char data_0217a31c[];
extern const char data_0217a330[];
extern const char data_0217a33c[];
extern const char data_0217a350[];
extern const char data_0217a364[];
extern const char data_0217a36c[];
extern const char data_0217a378[];
extern const char data_0217a384[];
extern const char data_0217a394[];
extern const char data_0217a3a0[];
extern const char data_0217a3ac[];
extern const char data_0217a3c0[];
extern const char data_0217a3d8[];
extern const char data_0217a3e0[];
extern const char data_0217a3ec[];
extern const char data_0217a3f8[];
extern const char data_0217a410[];
extern const char data_0217a420[];
extern const char data_0217a430[];
extern const char data_0217a444[];
extern const char data_0217a458[];
extern const char data_0217a460[];
extern const char data_0217a470[];
extern const char data_0217a484[];
extern const char data_0217a4a0[];
extern const char data_0217a4b0[];
extern const char data_0217a4c0[];
extern const char data_0217a4d4[];
extern const char data_0217a4e4[];
extern const char data_0217a4ec[];
extern const char data_0217a4fc[];
extern const char data_0217a510[];
extern const char data_0217a520[];
extern const char data_0217a52c[];
extern const char data_0217a538[];
extern const char data_0217a550[];
extern char data_02190400[];
extern u32 g_VramFreeOffset;
extern GameData *g_GameData;
void HeapArrayU16_Dtor2(void *self);
void MenuState_Draw(void *self);
void MenuState_Load(void *self);
void CellSprite_SetAnimation(UiDrawable *self, const void *cells, int a2, int a3);
TextRenderer *TextRenderer_Construct(TextRenderer *self, int a1);
void TextRenderer_SetArea0Chr(TextRenderer *self, u16 chr);
void TextRenderer_SetArea1Chr(TextRenderer *self, u16 chr);
void TextRenderer_UseArea0(TextRenderer *self);
void TextRenderer_UseArea1(TextRenderer *self);
/* printf-like (variadic: the prototype decides the argument scheduling of the callers) */
int TextRenderer_Print(TextRenderer *self, void *screen, int x, int y, const char *fmt, ...);
TextWindow *TextWindow_Construct(TextWindow *self, int a1);
void TextWindow_Setup(void *win, int x, int y, int w, int h, int rows);
void TextWindow_FillFrame(void *win, u16 *screen, int a2);
void TextWindow_ScrollTo(void *win, int y);
void TextWindow_LoadVram(void *win);
void Fade_Start(int a0, int a1, int a2);

/* Draws the title into the menu screen and the seven entries into the text window. */
static inline void PhoneMenu_DrawTexts(PhoneMenuState *self, const char *title, const char *s0,
                                       const char *s1, const char *s2, const char *s3, const char *s4,
                                       const char *s5, const char *s6) {
    u32 chr = (g_VramFreeOffset >> 5) + 0x20;
    TextRenderer_SetArea0Chr(&self->text, chr);
    TextRenderer_UseArea0(&self->text);
    TextRenderer_Print(&self->text, &self->screen, 6, 1, title);
    TextRenderer_SetArea1Chr(&self->text, chr);
    TextRenderer_UseArea1(&self->text);
    TextRenderer_Print(&self->text, &self->window, 6, 1, s0);
    TextRenderer_Print(&self->text, &self->window, 6, 3, s1);
    TextRenderer_Print(&self->text, &self->window, 6, 5, s2);
    TextRenderer_Print(&self->text, &self->window, 6, 7, s3);
    TextRenderer_Print(&self->text, &self->window, 6, 9, s4);
    TextRenderer_Print(&self->text, &self->window, 6, 0xb, s5);
    TextRenderer_Print(&self->text, &self->window, 6, 0xd, s6);
}

/*
 * Constructor (state 0x41): cursor sprite, text window with the seven entries (title "Make a phone
 * call?" and the entries in the game language), cursor on the first entry.
 */
// 0x0202acc8
PhoneMenuState *PhoneMenu_Construct(PhoneMenuState *self, StateMachine *owner) {
    MenuState_Construct(self, owner, 0x41, 1);
    self->vtable = data_0217a22c;
    {
        UiButton *p = &self->cursor;
        UiButtonSprite_ConstructAt(p, 0, 0, 0, 0, 0);
        p->touch.vtable = (_ZTV11UiTouchBase + 0x8);
        p->touch.x = -0x10;
        p->touch.y = -4;
        p->touch.w = 0x10;
        p->touch.h = 0x10;
        p->touch.state = 0;
        *(void **)&self->cursor = (_ZTV12UiButtonBase + 0x8);
        p->touch.vtable = (_ZTV12UiButtonBase + 0x24);
    }
    TextWindow_Construct(&self->window, 0);
    TextRenderer_Construct(&self->text, 0);
    TextWindow_Setup(&self->window, 6, 4, 0x1a, 0x14, 0x40);
    TextWindow_FillFrame(&self->window, &self->screen.arr.At(0), 1);
    self->scroll = 0;
    u8 lang = g_GameData->language;
    if (lang == 2) {
        PhoneMenu_DrawTexts(self, data_0217a2f4, data_0217a30c, data_0217a31c, data_0217a330, data_0217a33c,
                            data_0217a350, data_0217a364, data_0217a36c);
    } else if (lang == 3) {
        PhoneMenu_DrawTexts(self, data_0217a378, data_0217a384, data_0217a394, data_0217a3a0, data_0217a3ac,
                            data_0217a3c0, data_0217a3d8, data_0217a3e0);
    } else if (lang == 4) {
        PhoneMenu_DrawTexts(self, data_0217a3ec, data_0217a3f8, data_0217a410, data_0217a420, data_0217a430,
                            data_0217a444, data_0217a458, data_0217a460);
    } else if (lang == 5) {
        PhoneMenu_DrawTexts(self, data_0217a470, data_0217a484, data_0217a4a0, data_0217a4b0, data_0217a4c0,
                            data_0217a4d4, data_0217a4e4, data_0217a4ec);
    } else if (lang == 1) {
        PhoneMenu_DrawTexts(self, data_0217a4fc, data_0217a510, data_0217a520, data_0217a52c, data_0217a538,
                            data_0217a550, data_0217a364, data_0217a3e0);
    }
    CellSprite_SetAnimation(&self->cursor, data_02190400, 0, 0);
    self->cursorX = 6;
    self->cursorY = 6;
    self->selected = 0;
    self->leaving = 0;
    self->scriptIdle = 0;
    self->waited = 0;
    self->cancelled = 0;
    self->pressed = 0;
    Fade_Start(1, 1, 1);
    Fade_Start(1, 1, 0);
    return self;
}

/* Inline destructor body (members in reverse order, then the menu base). */
static inline void PhoneMenuState_Destroy(PhoneMenuState *self) {
    HeapArrayU8_Destroy(&self->text.buf);
    HeapArrayU16_Dtor2(&self->window.frame.arr);
    SizeBase_Dtor(&self->window.frame);
    HeapArrayU16_Dtor2(&self->window.screen.arr);
    SizeBase_Dtor(&self->window.screen);
    MenuState_DtorBody(self);
}

/* D1 */
// 0x0202b5cc
PhoneMenuState *PhoneMenu_Dtor(PhoneMenuState *self) {
    PhoneMenuState_Destroy(self);
    return self;
}

/* D0 */
// 0x0202b650
PhoneMenuState *PhoneMenu_DeletingDtor(PhoneMenuState *self) {
    PhoneMenuState_Destroy(self);
    _ZdlPv(self);
    return self;
}

/* Draw: base, text window, cursor at its tile position. */
// 0x0202b6dc
void PhoneMenu_Draw(PhoneMenuState *self) {
    MenuState_Draw(self);
    TextWindow_ScrollTo(&self->window, self->scroll);
    self->cursor.pos.x = self->cursorX << 11;
    self->cursor.pos.y = self->cursorY << 11;
    self->cursor.VCall2();
}

/* vfunc14: base, then loads the text window. */
// 0x0202b72c
void PhoneMenu_Load(PhoneMenuState *self) {
    MenuState_Load(self);
    TextWindow_LoadVram(&self->window);
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void PhoneMenu_Dtor(void);
void PhoneMenu_DeletingDtor(void);
void PhoneMenu_Update(void);
void PhoneMenu_Draw(void);
void State_DefaultDrawMain(void);
void PhoneMenu_Load(void);
void PhoneMenu_PostVBlank(void);
void PhoneMenu_OnNewDay(void);
void State_DefaultVfunc20(void);
void State_DefaultVfunc24(void);
void MenuState_OnMessage(void);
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
u32 data_0217a214[] = {
    0xffff0000, 0x00000002, 0x00000004, 0x00000000, 0x00000000, 0x00000000,
};
void *data_0217a22c[] = {
    (void *)PhoneMenu_Dtor, (void *)PhoneMenu_DeletingDtor, (void *)PhoneMenu_Update,
    (void *)PhoneMenu_Draw, (void *)State_DefaultDrawMain, (void *)PhoneMenu_Load,
    (void *)PhoneMenu_PostVBlank, (void *)PhoneMenu_OnNewDay, (void *)State_DefaultVfunc20,
    (void *)State_DefaultVfunc24, (void *)MenuState_OnMessage, NULL,
    NULL, (void *)_ZN12UiButtonBaseD1Ev, (void *)_ZN12UiButtonBaseD0Ev,
    (void *)_ZN12UiButtonBase4DrawEv, (void *)_ZN12UiButtonBase6UpdateEv, (void *)_ZN12UiButtonBase7VFunc10Ev,
    NULL, NULL, (void *)_ZThn48_N12UiButtonBaseD1Ev,
    (void *)_ZThn48_N12UiButtonBaseD0Ev, NULL, NULL,
    (void *)_ZN11UiTouchBaseD1Ev, (void *)_ZN11UiTouchBaseD0Ev, NULL,
    NULL, (void *)HeapArrayU8_Dtor, (void *)HeapArrayU8_DeletingDtor,
    (void *)HeapArrayU8_Begin, (void *)HeapArrayU8_BeginConst, (void *)HeapArrayU8_End,
    (void *)HeapArrayU8_EndConst, (void *)HeapArrayU8_Size, (void *)HeapArrayU8_At,
    (void *)HeapArrayU8_AtConst, (void *)HeapArrayU8_Offset, NULL,
    NULL, (void *)HeapArrayU16_Dtor, (void *)HeapArrayU16_DeletingDtor,
    (void *)_ZN9HeapArrayItE5BeginEv, (void *)_ZNK9HeapArrayItE5BeginEv, (void *)_ZN9HeapArrayItE3EndEv,
    (void *)_ZNK9HeapArrayItE3EndEv, (void *)_ZNK9HeapArrayItE4SizeEv, (void *)_ZN9HeapArrayItE2AtEi,
    (void *)_ZNK9HeapArrayItE2AtEi, (void *)_ZNK9HeapArrayItE6OffsetEv,
};
char data_0217a2f4[] = "Passer un coup de fil ?";
char data_0217a30c[] = "Ferme avicole";
char data_0217a31c[] = "Ferme tyrolienne";
char data_0217a330[] = "Supermarch\xc2";
char data_0217a33c[] = "Saibara le forgeron";
char data_0217a350[] = "Gotz le charpentier";
char data_0217a364[] = "Temple";
char data_0217a36c[] = "T\xc2l\xc2-achat";
char data_0217a378[] = "Anrufen?";
char data_0217a384[] = "Gefl\xd0gelfarm";
char data_0217a394[] = "Jodel-Ranch";
char data_0217a3a0[] = "Supermarkt";
char data_0217a3ac[] = "Gray, der Schmied";
char data_0217a3c0[] = "G\xcctz, der Holzf\xbfller";
char data_0217a3d8[] = "Tempel";
char data_0217a3e0[] = "TV-Shopping";
char data_0217a3ec[] = "Telefonare?";
char data_0217a3f8[] = "Allevamento di polli";
char data_0217a410[] = "Fattoria Yodel";
char data_0217a420[] = "Supermercato";
char data_0217a430[] = "Saibara il fabbro";
char data_0217a444[] = "Gotz il taglialegna";
char data_0217a458[] = "Tempio";
char data_0217a460[] = "Shopping in TV";
char data_0217a470[] = "\xd3Hacer una llamada?";
char data_0217a484[] = "Granja de aves de corral";
char data_0217a4a0[] = "Rancho Yodel";
char data_0217a4b0[] = "Supermercado";
char data_0217a4c0[] = "Saibara el herrero";
char data_0217a4d4[] = "Gotz el le\xc8" "ador";
char data_0217a4e4[] = "Templo";
char data_0217a4ec[] = "Compras de TV";
char data_0217a4fc[] = "Make a phone call?";
char data_0217a510[] = "Poultry Farm";
char data_0217a520[] = "Yodel Ranch";
char data_0217a52c[] = "Supermarket";
char data_0217a538[] = "Saibara the Blacksmith";
char data_0217a550[] = "Gotz the Woodcutter";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
