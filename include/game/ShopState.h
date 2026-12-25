#ifndef GAME_SHOPSTATE_H
#define GAME_SHOPSTATE_H

#include "types.h"
#include "game/TalkScreenState.h"
#include "game/UiScreen.h"
#include "game/Shop.h"
#include "game/TalkArg.h"
#include "game/TextPrinter.h"
#include "game/ScriptVM.h"
#include "game/GameData.h"

/*
 * Shop screens, states 0x42..0x4E (0x42..0x46 are also reached from the telephone menu:
 * Poultry Farm, Yodel Ranch, Supermarket, Saibara, Gotz). Each one is a talk window with its own
 * screen (TalkScreenState, main-engine variant TalkScreenMain_Construct) showing the shopkeeper, the
 * player's money ("%10dG") and a scrolling price list ("%6dG" + item name from cons_msg block
 * 0xB) of the entries of a static table whose condition holds (Shop_IsGoodsAvailable). Buying takes the
 * price (AddMoney(-price)); leaving runs a script and changes to the state given to the
 * constructor. Every shop has its own TU with its own layout (src/shop_*.cpp).
 */

#define SHOP_ASSERT_OFFSET(type, field, off) \
    typedef char __check_##type##_##field[((unsigned long)&((type *)0)->field == (off)) ? 1 : -1]

/* The argument of State::vfunc08 / vfunc18 here: the game scene, with its script runner at +8. */
struct ShopScene {
    u8 unk0[8];
    ScriptRunner runner;  /* 0x8 */
};

extern "C" {
extern const u32 g_VramFreeOffset;  /* first free BG character * 32 (TextRenderer) */
extern GameData *g_GameData;
void SizeBase_Dtor(void *self);
void HeapArrayU16_Dtor2(void *self);
TalkScreenState *TalkScreenMain_Construct(TalkScreenState *self, StateMachine *owner, int id, TalkArg *arg, int screen);
TalkScreenState *TalkScreenMain_DtorBody(TalkScreenState *self);
int TalkScreenMain_Update(TalkScreenState *self, ShopScene *scene);
void TalkScreenMain_DrawMain(TalkScreenState *self);
void TalkScreenMain_VBlank(TalkScreenState *self);
void TalkScreenMain_PostVBlank(TalkScreenState *self, ShopScene *scene);
ButtonSpriteView *UiButtonSprite_ConstructAt(ButtonSpriteView *self, int a1, int a2, int a3, int x, int y);
void _ZN12UiIconSpriteD1Ev(void *self);
TextRenderer *TextRenderer_Construct(TextRenderer *self, int main);
void TextRenderer_SetArea0Chr(TextRenderer *self, u16 chr);
void TextRenderer_SetArea1Chr(TextRenderer *self, u16 chr);
void TextRenderer_UseArea0(TextRenderer *self);
void TextRenderer_UseArea1(TextRenderer *self);
/* printf-like (variadic: the prototype decides the argument scheduling of the callers) */
int TextRenderer_Print(TextRenderer *self, void *screen, int x, int y, const char *fmt, ...);
int TextRenderer_PrintAt(TextRenderer *self, u16 chr, void *screen, int x, int y, const char *fmt, ...);
TextWindow *TextWindow_Construct(TextWindow *self, int main);
void TextWindow_Setup(TextWindow *self, int x, int y, int w, int h, int rows);
void TextWindow_FillFrame(TextWindow *self, u16 *screen, int a2);
void TextWindow_SetScrollSpeed(TextWindow *self, int a1, int a2);
void TextWindow_SetRows(TextWindow *self, int rows);
void TextWindow_ScrollTo(TextWindow *self, int y);
void TextWindow_Draw(TextWindow *self, int a1);
void TextWindow_LoadVram(TextWindow *self);
void TextWindow_AddItem(TextWindow *self, void *item);
BOOL Shop_IsGoodsAvailable(ShopStock *self, int item);
BOOL Shop_ApplyPurchase(ShopStock *self, int item);
int Shop_Buy(ShopStock *self, Item item, u32 price, bool medals);
BOOL Shop_CanAfford(ShopStock *self, u32 price);
BOOL _Z12Item_GetNamePK4ItemPc(const Item *item, u8 *text);
BOOL GameFlag_Test(int flag);
void GameFlag_Set(int flag);
u8 GameCounter_Get(int id);
void GameCounter_Add(int id, int amount);
void Fade_Start(int a0, int a1, int a2);
void _ZdaPv(void *p);
void ScriptMgr_RunScript(ScriptRunner *self, int index, int a0, int a1, int a2, int a3, int a4, int a5,
                         int a6);
BOOL ScriptRunner_IsRunning(ScriptRunner *self);
void *__cxa_vec_ctor(void *arr, u32 n, u32 size, void *(*ctor)(void *), void (*dtor)(void *));
void __cxa_vec_cleanup(void *arr, u32 n, u32 size, void (*dtor)(void *));
}

u32 AddMoney(int amount);

/*
 * The button member constructors as the real-class shop constructors call them: without a result
 * (docs/idioms/cpp_classes.md [SH2]). A call of a function returning a value emits one more pcode
 * (the result copy), which moves mwcc's 100-pcode block split (CodeGenStmts.c FUN_004ffc90) and
 * with it the cursor touch-area store order in 0x45/0x46/0x47/0x49/0x4D/0x4E.
 */
namespace shopctor {
extern "C" void UiButtonSprite_Construct(void *self);
extern "C" void UiButtonSprite_ConstructAt(void *self, int a1, int a2, int a3, int x, int y);
}

/* Runs script `index` of the scene without arguments. */
static inline void Shop_RunScript(ShopScene *scene, int index) {
    ScriptMgr_RunScript(&scene->runner, index, 0, 0, 0, 0, 0, 0, 0);
}

#define REG_BG0CNT (*(volatile u16 *)0x04000008)

#endif
