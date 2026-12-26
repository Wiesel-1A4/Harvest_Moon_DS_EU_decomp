// State 0x33 destructors; states 0x68..0x6A (game/CardTable.h).

#include "game/Screen54608.h"
#include "game/UiScreenMsg.h"
#include "game/GameData.h"

struct GameScene;

static inline UiPos *SpritePos(ButtonSpriteRaw *obj) {
    return (UiPos *)obj->sprite;
}

static inline UiDrawable *Drawable(ButtonSpriteRaw *obj) {
    return (UiDrawable *)obj;
}

extern "C" {
extern u16 g_TouchY;
extern u16 g_TouchX;
void ConsObj_Dtor(void *self);
void _ZN14UiButtonSpriteD1Ev(void *self);
void SizeBase_Dtor(void *self);
void HeapArrayU16_Dtor2(void *self);
void TextWindow_Draw(void *self, int a1);
void TextWindow_LoadVram(void *self);
void CardTable_AnimateExtraSprites(CardTable *self);
void HighLowGame_Dtor(void *self);
void PickCardGame_Dtor(void *self);
void CardScreenBase_DtorBody(CardTable *self);
void CardScreenBase_DrawMain(CardTable *self);
void CardScreenBase_VBlank(CardTable *self);
void CardScreenBase_PostVBlank(CardTable *self, GameScene *scene);
void _ZdaPv(void *p);
int Rand_UpTo(int n);
void SpriteAnim_TickOnce(void *anim);
void SpriteMgr_Add(void *a0, int a1, int a2, UiPos *pos, int a4);
extern char g_SpriteMgr[];
int Sound_PlaySeq(int se, int a1);
void *FieldScene_GetEntity(GameScene *scene, int which);
void Entity_SetDir(void *obj, int a1);
void __cxa_vec_cleanup(void *arr, u32 n, u32 size, void (*dtor)(void *));

extern WindowMode4Data s_CT_PostMenuC_0;
extern WindowMode3Data s_CT_PostMenuC_1;
extern WindowMode3Data s_CT_PostMenuC_2;
extern char vtbl_HeapArrayU8[];
extern char vtbl_ConsObj[];
extern char vtbl_StateMsg[];
extern const u32 g_VramFreeOffset;
extern const char *s_CardTable_Construct_0[];
extern const char *s_CT_PostMenuC_3[];
extern const char *s_CT_PostMenuC_4[];
extern const char *s_CardTable_Update_0[];
extern const char *s_CardTable_Update_1[];
extern const char *s_CT_PostMenuC_5[];
extern const char *s_CardTable_Construct_1[];
extern const char *s_CardTable_Update_2[];
extern const char *s_CardTable_Update_3[];
extern const char *s_CardTable_Update_4[];
extern const char *s_CT_PostMenuC_6[];
extern char vtbl_CardTable[];
extern char s_Fmt_CardTable_Construct_0[];
extern char s_Fmt_CardTable_Construct_1[];
extern char s_Txt_CardTable_Update_0[];
extern char s_Txt_CardTable_Update_1[];
extern char s_Txt_CardTable_Update_2[];
extern char s_Txt_CardTable_Update_3[];
extern char s_Txt_CardTable_Update_4[];
extern char s_Txt_CardTable_Update_5[];
extern char s_Txt_CardTable_Update_6[];
extern char s_Txt_CardTable_Update_7[];
extern char s_Txt_CardTable_Update_8[];
extern char s_Txt_CardTable_Update_9[];
extern char s_Txt_CardTable_Update_10[];
extern char s_Txt_CardTable_Update_11[];
extern char s_Txt_CardTable_Update_12[];
extern char s_Txt_CardTable_Update_13[];
extern char s_Txt_CardTable_Update_14[];
extern GameData *g_GameData;
extern u8 g_TouchFlags;
extern u16 g_KeysPressed;
extern u16 g_KeysRepeated;
extern char g_SpriteMgr[];
void Icon_Load(void *self, int index, int tile, int palette, int mainScreen);
void ConsObj_LoadTiles(int index, void *tileDst, int palSlot, BOOL mainScreen);
TextRenderer *TextRenderer_Construct(TextRenderer *self, int main);
void TextRenderer_SetArea0Chr(TextRenderer *self, u16 chr);
void TextRenderer_SetArea1Chr(TextRenderer *self, u16 chr);
void TextRenderer_UseArea0(TextRenderer *self);
void TextRenderer_UseArea1(TextRenderer *self);
TextRenderer *TextRenderer_Print(TextRenderer *self, void *screen, int x, int y, const char *fmt, ...);
void TextRenderer_PrintAt(TextRenderer *self, u16 chr, void *screen, int x, int y, const char *fmt, ...);
void TextRenderer_DrawFrameBox(TextRenderer *self, void *screen, int a2, int a3, int a4, int a5);
TextWindow *TextWindow_Construct(TextWindow *self, int main);
void TextWindow_Setup(TextWindow *self, int x, int y, int w, int h, int rows);
void TextWindow_FillFrame(TextWindow *self, u16 *screen, int screenId);
void TextWindow_SetScrollSpeed(TextWindow *self, int a1, int a2);
void CardTable_LoadPart(ConsObj *cells, UiDrawable *obj, int part, int frame, s16 x, s16 y, s8 c, u8 show);
void CardTable_ShowExtraSprites(CardTable *self, int side);
void CardTable_SetExtraSpriteFrame(CardTable *self, int i);
void CardTable_HideExtraSprites(CardTable *self);
void CardMatch_NewGame(CardTable *self);
void CardMatch_OpponentChoose(CardTable *self);
void CardMatch_HitTest(CardTable *self, int x, int y, int card);
void CardMatch_TurnCard(CardTable *self, int se);
void CardMatch_CheckPair(CardTable *self);
void CardMatch_UpdateCard(CardTable *self, int i);
void CardMatch_DealCards(CardTable *self);
void CardMatch_UpdateMarks(CardTable *self);
HighLowGame *HighLowGame_Construct(HighLowGame *self);
void HighLowGame_Start(void *self);
void HighLowGame_Update(HighLowGame *self);
PickCardGame *PickCardGame_Construct(PickCardGame *self);
void PickCardGame_Start(void *self);
void PickCardGame_Update(PickCardGame *self);
CardTable *CardScreenBase_Construct(CardTable *self, StateMachine *owner, int id, int screen);
int CardScreenBase_Update(CardTable *self);
void CardScreenBase_DrawSub(CardTable *self);
void CardTable_DrawTitleTiles(CardTable *self, int a1, int a2);
void CardScreen_ShowPicture(CardTable *self, int index, int x, int y);
void CardScreen_ClearPicture(CardTable *self);
int GameVar_Get(int id);
void GameVar_Set(int id, int value);
void _Z9GetMedalsv(void);
const char *EntityName_Get(int index);
void Fade_Start(int a0, int a1, int a2);
void MI_CpuFill8(void *dst, u8 value, u32 size);
void __cxa_vec_ctor(void *array, u32 count, u32 size, void *ctor, void *dtor);

// 0x0205457c
StationProgram *StationOffAir_Dtor(StationProgram *self) {
    StationProgram_DtorBody(self);
    return self;
}

// 0x02054590
StationProgram *StationOffAir_DeletingDtor(StationProgram *self) {
    StationProgram_DtorBody(self);
    _ZdlPv(self);
    return self;
}

/* Loads part `part` of cons_obj entry 0x33 into `cells` and shows it as `obj` at (x, y). */

// 0x020545ac
void CardTable_LoadPart(ConsObj *cells, UiDrawable *obj, int part, int frame, s16 x, s16 y, s8 c, u8 show) {
    ConsObj_LoadPartCells(cells, 0x33, part, 0x20);
    CellSprite_LoadCells(obj, cells, frame);
    obj->pos.x = x << 8;
    obj->pos.y = y << 8;
    obj->pos.unkC = c;
    UiPos_SetShown(&obj->pos, show);
}

/* Inline destructor body. */
static inline void Screen54608_Destroy(CardTable *self) {
    __cxa_vec_cleanup(self->arr328C, 5, sizeof(ButtonSpriteRaw), _ZN14UiButtonSpriteD1Ev);
    self->cells3280.Destroy();
    __cxa_vec_cleanup(self->arr3190, 5, sizeof(ButtonSpriteRaw), _ZN14UiButtonSpriteD1Ev);
    self->cells3184.Destroy();
    __cxa_vec_cleanup(self->arr3124, 2, sizeof(ButtonSpriteRaw), _ZN14UiButtonSpriteD1Ev);
    self->cells3118.Destroy();
    __cxa_vec_cleanup(self->arr30B8, 2, sizeof(ButtonSpriteRaw), _ZN14UiButtonSpriteD1Ev);
    self->cells30AC.Destroy();
    self->cells3070.Destroy();
    __cxa_vec_cleanup(self->arr2DD0, 0xe, sizeof(ButtonSpriteRaw), _ZN14UiButtonSpriteD1Ev);
    __cxa_vec_cleanup(self->arr2D28, 0xe, 0xc, ConsObj_Dtor);
    self->cells2CEC.Destroy();
    HighLowGame_Dtor(&self->highLow);
    PickCardGame_Dtor(&self->pick);
    HeapArrayU8_Destroy(&self->text.buf);
    HeapArrayU16_Dtor2(&self->window.frame.arr);
    SizeBase_Dtor(&self->window.frame);
    HeapArrayU16_Dtor2(&self->window.screen.arr);
    SizeBase_Dtor(&self->window.screen);
    CardScreenBase_DtorBody(self);
}

}  // extern "C"

u32 GetMedals();

#define REG_BG0CNT (*(vu16 *)0x04000008)
#define REG_DB_BG1CNT (*(vu16 *)0x0400100a)

/* Entry array of the 32 x 24 BG screen of the screen base (MenuState::screen.arr at 0x1DB0). */
#define CT_SCREEN_ARR(self) ((IArray<u16> *)&(self)->base[0x1DB0 - 0xC])

/* ConsObj_Construct seen as returning its object. */
namespace ctview {
extern "C" ConsObj *ConsObj_Construct(ConsObj *self);
}
#define CT_CONSOBJ_CTOR(p) ctview::ConsObj_Construct(p)

#define CT_CALL_02055520(self) ((void (*)(CardTable *))CardMatch_NewGame)(self)

extern "C" {

// 0x02054608
CardTable *CardTable_Construct(CardTable *self, StateMachine *owner, int id, int variant) {
    u32 chr;

    CardScreenBase_Construct(self, owner, id, 3);
    self->vtable = vtbl_CardTable;
    self->nextState = id;
    self->closing = 0;
    TextWindow_Construct(&self->window, 1);
    TextRenderer_Construct(&self->text, 1);
    PickCardGame_Construct(&self->pick);
    HighLowGame_Construct(&self->highLow);
    CT_CONSOBJ_CTOR(&self->cells2CEC);
    UiButtonSprite_Construct2(&self->obj2CF8);
    __cxa_vec_ctor(self->arr2D28, 0xe, sizeof(ConsObj), (void *)ConsObj_Construct, (void *)ConsObj_Dtor);
    __cxa_vec_ctor(self->arr2DD0, 0xe, sizeof(ButtonSpriteView), (void *)UiButtonSprite_Construct2,
                   (void *)_ZN14UiButtonSpriteD1Ev);
    CT_CONSOBJ_CTOR(&self->cells3070);
    UiButtonSprite_Construct2(&self->cursor);
    CT_CONSOBJ_CTOR(&self->cells30AC);
    __cxa_vec_ctor(self->arr30B8, 2, sizeof(ButtonSpriteRaw), (void *)UiButtonSprite_Construct2,
                   (void *)_ZN14UiButtonSpriteD1Ev);
    CT_CONSOBJ_CTOR(&self->cells3118);
    __cxa_vec_ctor(self->arr3124, 2, sizeof(ButtonSpriteRaw), (void *)UiButtonSprite_Construct2,
                   (void *)_ZN14UiButtonSpriteD1Ev);
    CT_CONSOBJ_CTOR(&self->cells3184);
    __cxa_vec_ctor(self->arr3190, 5, sizeof(ButtonSpriteView), (void *)UiButtonSprite_Construct2,
                   (void *)_ZN14UiButtonSpriteD1Ev);
    CT_CONSOBJ_CTOR(&self->cells3280);
    __cxa_vec_ctor(self->arr328C, 5, sizeof(ButtonSpriteRaw), (void *)UiButtonSprite_Construct2,
                   (void *)_ZN14UiButtonSpriteD1Ev);
    UiIconSprite_Construct((IconSpriteView *)self->obj337C);
    REG_BG0CNT = (REG_BG0CNT & ~3) | 2;
    TextWindow_Setup(&self->window, 0, 4, 0x20, 0x14, 0x14);
    TextWindow_FillFrame(&self->window, &CT_SCREEN_ARR(self)->At(0), 3);
    TextWindow_SetScrollSpeed(&self->window, 0x10, 0);
    chr = (g_VramFreeOffset >> 5) + 0x20;
    TextRenderer_SetArea0Chr(&self->text, chr);
    TextRenderer_SetArea1Chr(&self->text, chr);
    TextRenderer_UseArea0(&self->text);
    self->medalsChr = self->text.chr;
    TextRenderer_PrintAt(&self->text, self->medalsChr, &self->base[0x1DA4 - 0xC], 0x12, 1, s_Fmt_CardTable_Construct_0,
                         GetMedals());
    TextRenderer_DrawFrameBox(&self->text, &self->base[0x1DA4 - 0xC], 0, 0x14, 0x20, 4);
    CardTable_DrawTitleTiles(self, 1, 0x15);
    self->winningsChr = self->text.chr + 100;
    TextRenderer_PrintAt(&self->text, self->winningsChr, &self->base[0x1DA4 - 0xC], 0x12, 0x15, s_Fmt_CardTable_Construct_0, 0);
    TextRenderer_UseArea1(&self->text);
    TextRenderer_Print(&self->text, &self->window, 5, 2, s_CardTable_Construct_0[variant]);
    TextRenderer_Print(&self->text, &self->window, 0xd, 7, s_CardTable_Construct_1[g_GameData->language - 1]);
    TextRenderer_Print(&self->text, &self->window, 0x14, 0xc, s_Fmt_CardTable_Construct_1, EntityName_Get(1));

    ConsObj_Load(&self->cells30AC, 0x2e, 0x20, 4, 1);
    CellSprite_LoadCells(Drawable(&self->arr30B8[0]), &self->cells30AC, 0);
    SpritePos(&self->arr30B8[0])->x = 0x2800;
    SpritePos(&self->arr30B8[0])->y = 0x4400;
    SpritePos(&self->arr30B8[0])->unkC = 2;
    CellSprite_LoadCells(Drawable(&self->arr30B8[1]), &self->cells30AC, 0);
    SpritePos(&self->arr30B8[1])->x = 0xa000;
    SpritePos(&self->arr30B8[1])->y = 0x4400;
    SpritePos(&self->arr30B8[1])->unkC = 2;

    ConsObj_Load(&self->cells3118, 0x2f, self->cells30AC.NextTileSlot(), 5, 1);
    CellSprite_LoadCells(Drawable(&self->arr3124[0]), &self->cells3118, 0);
    SpritePos(&self->arr3124[0])->x = 0x2f00;
    SpritePos(&self->arr3124[0])->y = 0x4c00;
    UiPos_SetShown(SpritePos(&self->arr3124[0]), 0);
    SpritePos(&self->arr3124[0])->unkC = 2;
    CellSprite_LoadCells(Drawable(&self->arr3124[1]), &self->cells3118, 0);
    SpritePos(&self->arr3124[1])->x = 0xa700;
    SpritePos(&self->arr3124[1])->y = 0x4c00;
    UiPos_SetShown(SpritePos(&self->arr3124[1]), 0);
    SpritePos(&self->arr3124[1])->unkC = 2;

    ConsObj_Load(&self->cells3280, 0x30, self->cells3118.NextTileSlot(), 6, 1);
    CellSprite_LoadCells(Drawable(&self->arr328C[0]), &self->cells3280, 1);
    SpritePos(&self->arr328C[0])->unkC = 0;
    UiPos_SetShown(SpritePos(&self->arr328C[0]), 0);
    CellSprite_LoadCells(Drawable(&self->arr328C[1]), &self->cells3280, 1);
    SpritePos(&self->arr328C[1])->unkC = 0;
    UiPos_SetShown(SpritePos(&self->arr328C[1]), 0);
    CellSprite_LoadCells(Drawable(&self->arr328C[2]), &self->cells3280, 1);
    SpritePos(&self->arr328C[2])->unkC = 0;
    UiPos_SetShown(SpritePos(&self->arr328C[2]), 0);
    CellSprite_LoadCells(Drawable(&self->arr328C[3]), &self->cells3280, 1);
    SpritePos(&self->arr328C[3])->unkC = 0;
    UiPos_SetShown(SpritePos(&self->arr328C[3]), 0);
    CellSprite_LoadCells(Drawable(&self->arr328C[4]), &self->cells3280, 1);
    SpritePos(&self->arr328C[4])->unkC = 0;
    UiPos_SetShown(SpritePos(&self->arr328C[4]), 0);

    Icon_Load(self->obj337C, 0x28, self->cells3280.NextTileSlot(), 7, 1);
    self->Obj337C()->pos.x = 0x1000;
    self->Obj337C()->pos.y = 0x1000;
    REG_DB_BG1CNT = REG_DB_BG1CNT & ~3;
    ConsObj_LoadTiles(0x33, (void *)0x06601000, 4, 0);
    self->medals = GetMedals();
    self->winnings = 0;
    CT_CALL_02055520(self);
    Fade_Start(1, 1, 1);
    Fade_Start(1, 1, 0);
    return self;
}

// 0x02054cf8
CardTable *CardTable_Dtor(CardTable *self) {
    Screen54608_Destroy(self);
    return self;
}

// 0x02054ec4
CardTable *CardTable_DeletingDtor(CardTable *self) {
    Screen54608_Destroy(self);
    _ZdlPv(self);
    return self;
}

/* Shows the sprite of arr328C[i] with a random frame (0 or 1). */

// 0x02055098
void CardTable_ShowExtraSprites(CardTable *self, int side) {
    UiPos_SetShown((UiPos *)self->arr328C[0].sprite, 1);
    UiPos_SetShown((UiPos *)self->arr328C[1].sprite, 1);
    UiPos_SetShown((UiPos *)self->arr328C[2].sprite, 1);
    UiPos_SetShown((UiPos *)self->arr328C[3].sprite, 1);
    UiPos_SetShown((UiPos *)self->arr328C[4].sprite, 1);
    self->rnd[0] = Rand_UpTo(0x1e);
    self->rnd[1] = Rand_UpTo(0x1e);
    self->rnd[2] = Rand_UpTo(0x1e);
    self->rnd[3] = Rand_UpTo(0x1e);
    self->rnd[4] = Rand_UpTo(0x1e);
    switch (side) {
    case 0:
        SpritePos(&self->arr328C[0])->x = 0xbe00;
        SpritePos(&self->arr328C[0])->y = 0x4600;
        SpritePos(&self->arr328C[1])->x = 0xaa00;
        SpritePos(&self->arr328C[1])->y = 0x5a00;
        SpritePos(&self->arr328C[2])->x = 0xd200;
        SpritePos(&self->arr328C[2])->y = 0x5a00;
        SpritePos(&self->arr328C[3])->x = 0xb400;
        SpritePos(&self->arr328C[3])->y = 0x7800;
        SpritePos(&self->arr328C[4])->x = 0xc800;
        SpritePos(&self->arr328C[4])->y = 0x7800;
        break;
    case 1:
        SpritePos(&self->arr328C[0])->x = 0x4400;
        SpritePos(&self->arr328C[0])->y = 0x4600;
        SpritePos(&self->arr328C[1])->x = 0x3000;
        SpritePos(&self->arr328C[1])->y = 0x5a00;
        SpritePos(&self->arr328C[2])->x = 0x5800;
        SpritePos(&self->arr328C[2])->y = 0x5a00;
        SpritePos(&self->arr328C[3])->x = 0x3a00;
        SpritePos(&self->arr328C[3])->y = 0x7800;
        SpritePos(&self->arr328C[4])->x = 0x4e00;
        SpritePos(&self->arr328C[4])->y = 0x7800;
        break;
    }
}

/* Animation state of a sprite of arr328C (UiDrawable +0x14, SpriteAnim_TickOnce). */
struct SpriteAnim {
    void *data;      /* 0x00: NULL = none */
    u8 unk4[0x13];
    u8 done;         /* 0x17 */
};

/* Advances the animation of sprite k when its delay ran out. */
#define ANIMATE_SPRITE(self, k)     do {         if ((self)->rnd[k] == 0) {             if (((SpriteAnim *)&(self)->arr328C[k].sprite[0x10])->data != NULL) {                 SpriteAnim_TickOnce(&(self)->arr328C[k].sprite[0x10]);                 SpriteMgr_Add(g_SpriteMgr, 0, 0, (UiPos *)(self)->arr328C[k].sprite, 0);             }         } else {             (self)->rnd[k]--;         }     } while (0)

/* Restarts the animation of sprite k with a random delay when it finished. */
#define RESTART_SPRITE(self, k)     do {         if (!((SpriteAnim *)&(self)->arr328C[k].sprite[0x10])->done) {             CardTable_SetExtraSpriteFrame(self, k);             (self)->rnd[k] = Rand_UpTo(0x3c);         }     } while (0)

// 0x020551ec
void CardTable_AnimateExtraSprites(CardTable *self) {
    ANIMATE_SPRITE(self, 0);
    ANIMATE_SPRITE(self, 1);
    ANIMATE_SPRITE(self, 2);
    ANIMATE_SPRITE(self, 3);
    ANIMATE_SPRITE(self, 4);
    RESTART_SPRITE(self, 0);
    RESTART_SPRITE(self, 1);
    RESTART_SPRITE(self, 2);
    RESTART_SPRITE(self, 3);
    RESTART_SPRITE(self, 4);
}

// 0x02055490
void CardTable_SetExtraSpriteFrame(CardTable *self, int i) {
    s8 frame = Rand_UpTo(1);
    CellSprite_LoadCells(Drawable(&self->arr328C[i]), &self->cells3280, frame);
}

// 0x020554c8
void CardTable_HideExtraSprites(CardTable *self) {
    UiPos_SetShown((UiPos *)self->arr328C[0].sprite, 0);
    UiPos_SetShown((UiPos *)self->arr328C[1].sprite, 0);
    UiPos_SetShown((UiPos *)self->arr328C[2].sprite, 0);
    UiPos_SetShown((UiPos *)self->arr328C[3].sprite, 0);
    UiPos_SetShown((UiPos *)self->arr328C[4].sprite, 0);
}

/* Starts a new round of the matching game: lays out the table sprites and deals the cards. */

// 0x02055520
void CardMatch_NewGame(CardTable *self) {
    UiPos_SetShown(SpritePos(&self->arr3124[0]), 0);
    UiPos_SetShown(SpritePos(&self->arr3124[1]), 0);
    CardTable_LoadPart(&self->cells2CEC, &self->obj2CF8, 0x37, 0, 200, 0x50, 2, 1);
    CardTable_LoadPart(&self->cells3070, (UiDrawable *)&self->cursor, 0x39, 2, 0x32, 0x98, 1, 1);
    CardTable_LoadPart(&self->cells3184, &self->arr3190[0], 0x38, 1, 0x28, 0x88, 1, 0);
    CardTable_LoadPart(&self->cells3184, &self->arr3190[1], 0x38, 1, 0x58, 0x88, 1, 0);
    CardTable_LoadPart(&self->cells3184, &self->arr3190[2], 0x38, 1, 0x88, 0x88, 1, 0);
    CardTable_LoadPart(&self->cells3184, &self->arr3190[3], 0x38, 1, 0xb8, 0x88, 1, 0);
    CardTable_LoadPart(&self->cells3184, &self->arr3190[4], 0x38, 1, 0xe8, 0x88, 1, 0);
    CardTable_LoadPart(&self->arr2D28[0], &self->arr2DD0[0], 0x35, 0, 0x20, 0x28, 2, 1);
    CardTable_LoadPart(&self->arr2D28[1], &self->arr2DD0[1], 0x35, 0, 0x50, 0x28, 2, 1);
    CardTable_LoadPart(&self->arr2D28[2], &self->arr2DD0[2], 0x35, 0, 0x80, 0x28, 2, 1);
    CardTable_LoadPart(&self->arr2D28[3], &self->arr2DD0[3], 0x35, 0, 0xb0, 0x28, 2, 1);
    CardTable_LoadPart(&self->arr2D28[4], &self->arr2DD0[4], 0x35, 0, 0xe0, 0x28, 2, 1);
    CardTable_LoadPart(&self->arr2D28[5], &self->arr2DD0[5], 0x35, 0, 0x20, 0x60, 2, 1);
    CardTable_LoadPart(&self->arr2D28[6], &self->arr2DD0[6], 0x35, 0, 0x50, 0x60, 2, 1);
    CardTable_LoadPart(&self->arr2D28[7], &self->arr2DD0[7], 0x35, 0, 0x80, 0x60, 2, 1);
    CardTable_LoadPart(&self->arr2D28[8], &self->arr2DD0[8], 0x35, 0, 0xb0, 0x60, 2, 1);
    CardTable_LoadPart(&self->arr2D28[9], &self->arr2DD0[9], 0x35, 0, 0x20, 0x98, 2, 1);
    CardTable_LoadPart(&self->arr2D28[10], &self->arr2DD0[10], 0x35, 0, 0x50, 0x98, 2, 1);
    CardTable_LoadPart(&self->arr2D28[11], &self->arr2DD0[11], 0x35, 0, 0x80, 0x98, 2, 1);
    CardTable_LoadPart(&self->arr2D28[12], &self->arr2DD0[12], 0x35, 0, 0xb0, 0x98, 2, 1);
    CardTable_LoadPart(&self->arr2D28[13], &self->arr2DD0[13], 0x35, 0, 0xe0, 0x98, 2, 1);
    MI_CpuFill8(self->state, 0, 0xe);
    MI_CpuFill8(self->history, 0xff, 5);
    MI_CpuFill8(self->opponentScript, 0xff, 10);
    MI_CpuFill8(self->rnd, 0, 5);
    self->unk33C0 = 0;
    self->touched = 0;
    self->unk33C2 = 0;
    self->numOpen = 0;
    self->open[0] = 0;
    self->open[1] = 0;
    self->unk33C6 = 0;
    self->checking = 0;
    self->matched = 0;
    self->unk33C9 = 0;
    self->unk33CA = 0;
    self->betState = 0;
    self->level = Rand_UpTo(2);
    self->unk33D7 = 0;
    self->opponentScriptPos = -1;
    self->delay = 10;
    self->game = 0;
    self->step = 0;
    self->unk33EB = 0;
    self->unk33EC = 0;
    self->unk33ED = 0;
    self->unk33EE = 0;
    CardMatch_DealCards(self);
}

}  // extern "C"

void SetMedals(u32 medals);

/*
 * Message 9 (menu) with three row texts from per-language tables (like StateMenuMsg in
 * game/UiScreenMsg.h; the zero for unk1C is created after the texts).
 */
struct CTMenu3Msg {
    void *vtable;  /* 0x00: vtbl_StateMsg */
    int type;      /* 0x04: 9 */
    u32 unk0;      /* 0x08: WindowMode3Data */
    U32x6 unk4;    /* 0x0C */
    u32 unk1C;     /* 0x24 */

    CTMenu3Msg(const WindowMode3Data &tmpl, const char *t1, const char *t2, const char *t3)
        : vtable(vtbl_StateMsg), type(9) {
        WindowMode3Data d = tmpl;
        d.unk4.w[0] = (u32)t1;
        d.unk4.w[1] = (u32)t2;
        d.unk4.w[2] = (u32)t3;
        d.unk1C = 0;
        unk0 = d.unk0;
        unk4 = d.unk4;
        unk1C = d.unk1C;
    }
};

inline int CT_PostMenu3(StateMachine *sm, const WindowMode3Data &tmpl, const char *t1, const char *t2,
                        const char *t3) {
    CTMenu3Msg msg(tmpl, t1, t2, t3);
    return StateMachine_Message(sm, (StateMsg *)&msg);
}

/*
 * Message 9 with two row texts: the zero for unk1C is created between the two texts (sm and the
 * language index first, the zero before the second text: the ROM's sm r5 / zero lr).
 */
struct CTMenu2Msg {
    void *vtable;
    int type;
    u32 unk0;
    U32x6 unk4;
    u32 unk1C;

    CTMenu2Msg(const WindowMode3Data &tmpl, const char *t1, const char *t2)
        : vtable(vtbl_StateMsg), type(9) {
        WindowMode3Data d = tmpl;
        d.unk4.w[0] = (u32)t1;
        d.unk1C = 0;
        d.unk4.w[1] = (u32)t2;
        unk0 = d.unk0;
        unk4 = d.unk4;
        unk1C = d.unk1C;
    }
};

inline int CT_PostMenu2(StateMachine *sm, const WindowMode3Data &tmpl, const char *t1, const char *t2) {
    CTMenu2Msg msg(tmpl, t1, t2);
    return StateMachine_Message(sm, (StateMsg *)&msg);
}

/*
 * Message 9 with constant (per-language) row texts [SH2]: the texts are u32 locals defined at the
 * call site in the order t3, t1, t2 and each stored twice with different casts in the constructor
 * (the front end drops the duplicates), so their values are created before the state machine
 * load (ROM: sm r7, template r5, &d r4, zero r6); vptr/type after the first text ([N2]).
 */
struct CTMenuCMsg {
    void *vtable;
    int type;
    u32 unk0;
    U32x6 unk4;
    u32 unk1C;

    CTMenuCMsg(const WindowMode3Data &tmpl, u32 t1, u32 t2, u32 t3) {
        WindowMode3Data d = tmpl;
        d.unk4.w[0] = t1;
        d.unk4.w[0] = (int)t1;
        vtable = vtbl_StateMsg;
        type = 9;
        d.unk4.w[1] = t2;
        d.unk4.w[1] = (int)t2;
        d.unk4.w[2] = t3;
        d.unk4.w[2] = (int)t3;
        d.unk1C = 0;
        unk0 = d.unk0;
        unk4 = d.unk4;
        unk1C = 0;
    }
};

inline int CT_PostMenuC(StateMachine *sm, const WindowMode3Data &tmpl, u32 t1, u32 t2, u32 t3) {
    CTMenuCMsg msg(tmpl, t1, t2, t3);
    return StateMachine_Message(sm, (StateMsg *)&msg);
}

#define LANG() (g_GameData->language)

#define MENU_TBL3(self)                                                                        \
    CT_PostMenu3((self)->owner, s_CT_PostMenuC_1, s_CT_PostMenuC_4[LANG() - 1],                      \
                 s_CT_PostMenuC_5[LANG() - 1], s_CT_PostMenuC_3[LANG() - 1])
#define MENU_TBL2(self) \
    CT_PostMenu2((self)->owner, s_CT_PostMenuC_2, s_CT_PostMenuC_5[LANG() - 1], s_CT_PostMenuC_3[LANG() - 1])
#define MENU_LANG(self, a, b, c)                                                               \
    do {                                                                                       \
        u32 c_ = (u32)(c);                                                                     \
        u32 a_ = (u32)(a);                                                                     \
        u32 b_ = (u32)(b);                                                                     \
        CT_PostMenuC((self)->owner, s_CT_PostMenuC_1, a_, b_, c_);                                \
    } while (0)
/* Message 10 (bet menu), texts s_CT_PostMenuC_6[lang * 3 - 3 .. - 1] ([GD] index form). */
#define MENU_BET(self)                                                                         \
    StateMachine_PostMenu4((self)->owner, s_CT_PostMenuC_0, s_CT_PostMenuC_6[LANG() * 3 - 3],        \
                           s_CT_PostMenuC_6[LANG() * 3 - 2], s_CT_PostMenuC_6[LANG() * 3 - 1], 0)

/* Result of the two sub-games (0 = still running). */
static inline s8 Result2B78(CardTable *self) {
    return *((s8 *)&self->highLow + 0x170);
}

static inline s8 Result29C4(CardTable *self) {
    return *((s8 *)&self->pick + 0x1A4);
}

/* Bottom-screen counters: winnings (row 0x15) and medals (row 1), format s_Fmt_CardTable_Construct_0. */
#define DRAW_WINNINGS(self) \
    TextRenderer_PrintAt(&(self)->text, (self)->winningsChr, &(self)->base[0x1DA4 - 0xC], 0x12, 0x15, \
                  s_Fmt_CardTable_Construct_0, (self)->winnings)
#define DRAW_MEDALS(self) \
    TextRenderer_PrintAt(&(self)->text, (self)->medalsChr, &(self)->base[0x1DA4 - 0xC], 0x12, 1, \
                  s_Fmt_CardTable_Construct_0, (self)->medals)

/* Calls of asm functions of this file that are still declared `void f(void)`. */

extern "C" {

// 0x02055adc
int CardTable_Update(CardTable *self) {
    if (CardScreenBase_Update(self)) {
        return 1;
    }
    if (Fade_IsActive(0)) {
        return 0;
    }

    if (self->step != 4) {
        if (self->game == 1) {
            s8 res = Result2B78(self);
            if (res == 0) {
                return 0;
            }
            if (g_KeysPressed & 1) {
                if (self->step != 0) {
                    return 0;
                }
                CardScreen_ClearPicture(self);
                if (res == 1 || res == 3) {
                    MENU_TBL3(self);
                    self->step = 1;
                    if (res == 1) {
                        self->winnings *= 2;
                        if (self->winnings > 1000000000) {
                            self->winnings = 1000000000;
                        }
                        DRAW_WINNINGS(self);
                    } else {
                        self->winnings *= 6;
                        if (self->winnings > 1000000000) {
                            self->winnings = 1000000000;
                        }
                        DRAW_WINNINGS(self);
                    }
                } else if (self->medals == 0) {
                    StateMachine_Post(self->owner, 8, (u32)s_CardTable_Update_1[LANG() - 1], 0, 1, 1);
                    self->step = 4;
                    self->medals = 0;
                } else {
                    MENU_TBL2(self);
                    self->step = 3;
                    self->winnings = 0;
                    DRAW_WINNINGS(self);
                }
                return 0;
            }
        } else if (self->game == 2) {
            s8 res = Result29C4(self);
            if (res == 0) {
                return 0;
            }
            if (g_KeysPressed & 1) {
                if (self->step != 0) {
                    return 0;
                }
                CardScreen_ClearPicture(self);
                if (res == 1) {
                    MENU_TBL3(self);
                    self->step = 1;
                    self->winnings *= 2;
                    if (self->winnings > 1000000000) {
                        self->winnings = 1000000000;
                    }
                    DRAW_WINNINGS(self);
                } else if (self->medals == 0) {
                    StateMachine_Post(self->owner, 8, (u32)s_CardTable_Update_1[LANG() - 1], 0, 1, 1);
                    self->step = 4;
                    self->medals = 0;
                } else {
                    MENU_TBL2(self);
                    self->step = 3;
                    self->winnings = 0;
                    DRAW_WINNINGS(self);
                }
                return 0;
            }
        }
    }
    if (self->unk33EC != 0) {
        if (self->step == 1) {
            if (StateMachine_Post(self->owner, 2) == 0) {
                self->step = 2;
                if (LANG() == 1) {
                    MENU_LANG(self, s_Txt_CardTable_Update_2, s_Txt_CardTable_Update_1, s_Txt_CardTable_Update_0);
                } else if (LANG() == 2) {
                    MENU_LANG(self, s_Txt_CardTable_Update_5, s_Txt_CardTable_Update_4, s_Txt_CardTable_Update_3);
                } else if (LANG() == 3) {
                    MENU_LANG(self, s_Txt_CardTable_Update_8, s_Txt_CardTable_Update_7, s_Txt_CardTable_Update_6);
                } else if (LANG() == 4) {
                    MENU_LANG(self, s_Txt_CardTable_Update_11, s_Txt_CardTable_Update_10, s_Txt_CardTable_Update_9);
                } else if (LANG() == 5) {
                    MENU_LANG(self, s_Txt_CardTable_Update_14, s_Txt_CardTable_Update_13, s_Txt_CardTable_Update_12);
                }
            } else if (StateMachine_Post(self->owner, 2) == 1) {
                self->medals += self->winnings;
                if (self->medals > 1000000000) {
                    self->medals = 1000000000;
                }
                self->winnings = 0;
                CardMatch_NewGame(self);
                DRAW_MEDALS(self);
                DRAW_WINNINGS(self);
                Fade_Start(6, 1, 0);
                self->unk33CA = 1;
            } else {
                self->medals += self->winnings;
                if (self->medals > 1000000000) {
                    self->medals = 1000000000;
                }
                self->winnings = 0;
                DRAW_MEDALS(self);
                DRAW_WINNINGS(self);
                StateMachine_Post(self->owner, 8, (u32)s_CardTable_Update_0[LANG() - 1], 0, 1, 1);
                self->step = 4;
            }
        } else if (self->step == 2) {
            if (StateMachine_Post(self->owner, 2) == 0) {
                self->game = 1;
                HighLowGame_Start(&self->highLow);
                self->step = 0;
                Fade_Start(6, 1, 0);
                self->unk33CA = 1;
            } else if (StateMachine_Post(self->owner, 2) == 1) {
                self->game = 2;
                PickCardGame_Start(&self->pick);
                self->step = 0;
                Fade_Start(6, 1, 0);
                self->unk33CA = 1;
            } else {
                MENU_TBL3(self);
                self->step = 1;
            }
        } else if (self->step == 3) {
            if (StateMachine_Post(self->owner, 2) == 0) {
                CardMatch_NewGame(self);
                self->winnings = 0;
                DRAW_MEDALS(self);
                DRAW_WINNINGS(self);
                Fade_Start(6, 1, 0);
                self->unk33CA = 1;
            } else {
                StateMachine_Post(self->owner, 8, (u32)s_CardTable_Update_0[LANG() - 1], 0, 1, 1);
                self->step = 4;
            }
        } else if (self->step == 4) {
            if (g_KeysPressed != 0 || (g_TouchFlags & 8)) {
                SetMedals(self->medals);
                Fade_Start(6, 1, 1);
                Fade_Start(6, 1, 0);
                self->closing = 1;
            }
        }
        return 0;
    }
    if (self->unk33EB != 0) {
        return 0;
    }
    if (self->betState != 0) {
        if (self->betState == 1) {
            if (StateMachine_Post(self->owner, 2) != 0) {
                self->unk33C0 = 1;
                CardMatch_OpponentChoose(self);
            }
            self->unk33EB = 1;
            return 0;
        }
        if ((g_KeysPressed & 1) || (g_KeysPressed & 0x40) || (g_KeysPressed & 0x80) ||
            (g_KeysPressed & 0x20) || (g_KeysPressed & 0x10) || (g_TouchFlags & 8) ||
            (g_KeysPressed & 0x400) || (g_KeysPressed & 0x800) || (g_KeysPressed & 0x200) ||
            (g_KeysPressed & 0x100)) {
            self->unk33EB = 1;
            g_KeysPressed = 0;
            return 0;
        }
    }
    if (g_KeysPressed & 2) {
        StateMachine_Post(self->owner, 8, (u32)s_CardTable_Update_0[LANG() - 1], 0, 1, 1);
        if (self->betState == 2) {
            self->medals += 10;
            self->winnings = 0;
        }
        self->step = 4;
        self->unk33EC = 1;
        return 0;
    }
    if (self->medals < 10) {
        StateMachine_Post(self->owner, 8, (u32)s_CardTable_Update_4[LANG() - 1], 0, 1, 1);
        self->step = 4;
        self->unk33EC = 1;
        return 0;
    }
    StateMachine_Post(self->owner, 8, (u32)s_CardTable_Update_2[LANG() - 1], 0, 1, 1);
    if (((g_KeysPressed & 1) || (g_KeysPressed & 0x40) || (g_KeysPressed & 0x80) ||
         (g_KeysPressed & 0x20) || (g_KeysPressed & 0x10) || (g_TouchFlags & 8) ||
         (g_KeysPressed & 0x400) || (g_KeysPressed & 0x800) || (g_KeysPressed & 0x200) ||
         (g_KeysPressed & 0x100)) &&
        self->betState != 2) {
        self->medals -= 10;
        self->winnings = 10;
        TextRenderer_SetArea0Chr(&self->text, (g_VramFreeOffset >> 5) + 0x20);
        TextRenderer_UseArea0(&self->text);
        DRAW_MEDALS(self);
        g_KeysPressed = 0;
        if (GameVar_Get(0x65) == 0) {
            MENU_BET(self);
            self->betState = 1;
        } else {
            StateMachine_Post(self->owner, 8, (u32)s_CardTable_Update_3[LANG() - 1], 0, 1, 1);
            self->betState = 2;
        }
    }
    return 0;
}

// 0x02056f4c
void CardTable_DrawMain(CardTable *self) {
    CardScreenBase_DrawMain(self);
    TextWindow_Draw(&self->window, 1);
    Drawable(&self->arr30B8[0])->VCall2();
    Drawable(&self->arr30B8[1])->VCall2();
    Drawable(&self->arr3124[0])->VCall2();
    Drawable(&self->arr3124[1])->VCall2();
    self->Obj337C()->VCall2();
    CardTable_AnimateExtraSprites(self);
}

}  // extern "C"

/* Message 9 with two menu rows (template s_CT_PostMenuC_2). */
struct CardMenu2Msg {
    void *vtable;  /* 0x00: vtbl_StateMsg */
    int type;      /* 0x04: 9 */
    u32 unk0;      /* 0x08: WindowMode3Data */
    U32x6 unk4;    /* 0x0C */
    u32 unk1C;     /* 0x24 */

    CardMenu2Msg(const WindowMode3Data &tmpl, const char *t1, const char *t2)
        : vtable(vtbl_StateMsg), type(9) {
        WindowMode3Data d = tmpl;
        d.unk4.w[0] = (u32)t1;
        d.unk4.w[1] = (u32)t2;
        d.unk1C = 0;
        unk0 = d.unk0;
        unk4 = d.unk4;
        unk1C = d.unk1C;
    }
};

static inline int CardTable_PostMenu2(StateMachine *sm, const WindowMode3Data &tmpl, const char *t1,
                                      const char *t2) {
    CardMenu2Msg msg(tmpl, t1, t2);
    return StateMachine_Message(sm, (StateMsg *)&msg);
}

#define CT_LANG() (g_GameData->language)

/* Bottom-screen counters: winnings (row 0x15) and medals (row 1), format s_Fmt_CardTable_Construct_0. */
#define CT_DRAW_WINNINGS(self) \
    TextRenderer_PrintAt(&(self)->text, (self)->winningsChr, &(self)->base[0x1DA4 - 0xC], 0x12, 0x15, \
                         s_Fmt_CardTable_Construct_0, (self)->winnings)
#define CT_DRAW_MEDALS(self) \
    TextRenderer_PrintAt(&(self)->text, (self)->medalsChr, &(self)->base[0x1DA4 - 0xC], 0x12, 1, \
                         s_Fmt_CardTable_Construct_0, (self)->medals)

#define CT_CALL_02058c04(self) ((void (*)(CardTable *))CardMatch_OpponentChoose)(self)

/* Advances the animations of the 14 card sprites. */
static inline void CardTable_TickCards(CardTable *self) {
    if (*(int *)self->arr2DD0[0].unk14 != 0) {
        SpriteAnim_TickOnce(self->arr2DD0[0].unk14);
        SpriteMgr_Add(g_SpriteMgr, 0, 0, &self->arr2DD0[0].pos, 0);
    }
    if (*(int *)self->arr2DD0[1].unk14 != 0) {
        SpriteAnim_TickOnce(self->arr2DD0[1].unk14);
        SpriteMgr_Add(g_SpriteMgr, 0, 0, &self->arr2DD0[1].pos, 0);
    }
    if (*(int *)self->arr2DD0[2].unk14 != 0) {
        SpriteAnim_TickOnce(self->arr2DD0[2].unk14);
        SpriteMgr_Add(g_SpriteMgr, 0, 0, &self->arr2DD0[2].pos, 0);
    }
    if (*(int *)self->arr2DD0[3].unk14 != 0) {
        SpriteAnim_TickOnce(self->arr2DD0[3].unk14);
        SpriteMgr_Add(g_SpriteMgr, 0, 0, &self->arr2DD0[3].pos, 0);
    }
    if (*(int *)self->arr2DD0[4].unk14 != 0) {
        SpriteAnim_TickOnce(self->arr2DD0[4].unk14);
        SpriteMgr_Add(g_SpriteMgr, 0, 0, &self->arr2DD0[4].pos, 0);
    }
    if (*(int *)self->arr2DD0[5].unk14 != 0) {
        SpriteAnim_TickOnce(self->arr2DD0[5].unk14);
        SpriteMgr_Add(g_SpriteMgr, 0, 0, &self->arr2DD0[5].pos, 0);
    }
    if (*(int *)self->arr2DD0[6].unk14 != 0) {
        SpriteAnim_TickOnce(self->arr2DD0[6].unk14);
        SpriteMgr_Add(g_SpriteMgr, 0, 0, &self->arr2DD0[6].pos, 0);
    }
    if (*(int *)self->arr2DD0[7].unk14 != 0) {
        SpriteAnim_TickOnce(self->arr2DD0[7].unk14);
        SpriteMgr_Add(g_SpriteMgr, 0, 0, &self->arr2DD0[7].pos, 0);
    }
    if (*(int *)self->arr2DD0[8].unk14 != 0) {
        SpriteAnim_TickOnce(self->arr2DD0[8].unk14);
        SpriteMgr_Add(g_SpriteMgr, 0, 0, &self->arr2DD0[8].pos, 0);
    }
    if (*(int *)self->arr2DD0[9].unk14 != 0) {
        SpriteAnim_TickOnce(self->arr2DD0[9].unk14);
        SpriteMgr_Add(g_SpriteMgr, 0, 0, &self->arr2DD0[9].pos, 0);
    }
    if (*(int *)self->arr2DD0[10].unk14 != 0) {
        SpriteAnim_TickOnce(self->arr2DD0[10].unk14);
        SpriteMgr_Add(g_SpriteMgr, 0, 0, &self->arr2DD0[10].pos, 0);
    }
    if (*(int *)self->arr2DD0[11].unk14 != 0) {
        SpriteAnim_TickOnce(self->arr2DD0[11].unk14);
        SpriteMgr_Add(g_SpriteMgr, 0, 0, &self->arr2DD0[11].pos, 0);
    }
    if (*(int *)self->arr2DD0[12].unk14 != 0) {
        SpriteAnim_TickOnce(self->arr2DD0[12].unk14);
        SpriteMgr_Add(g_SpriteMgr, 0, 0, &self->arr2DD0[12].pos, 0);
    }
    if (*(int *)self->arr2DD0[13].unk14 != 0) {
        SpriteAnim_TickOnce(self->arr2DD0[13].unk14);
        SpriteMgr_Add(g_SpriteMgr, 0, 0, &self->arr2DD0[13].pos, 0);
    }
}

extern "C" {

// 0x02056fd8
void CardTable_Draw(CardTable *self) {
    CardScreenBase_DrawSub(self);
    if (self->unk33CA != 0) {
        if (Fade_IsActive(0)) {
            return;
        }
        Fade_Start(1, 1, 0);
        self->unk33CA = 0;
    }
    if (self->game == 1) {
        HighLowGame_Update(&self->highLow);
        return;
    }
    if (self->game == 2) {
        PickCardGame_Update(&self->pick);
        return;
    }
    if (self->unk33EB == 0) {
        CardTable_TickCards(self);
        return;
    }

    if (self->unk33EC != 0) {
        if (self->step == 0 && ((g_KeysPressed & 1) || (g_KeysPressed & 2))) {
            CardScreen_ClearPicture(self);
            if (self->unk33ED == 0) {
                if (self->medals == 0) {
                    StateMachine_Post(self->owner, 8, (u32)s_CardTable_Update_1[CT_LANG() - 1], 0, 1, 1);
                    self->step = 4;
                    self->medals = 0;
                } else {
                    CardTable_PostMenu2(self->owner, s_CT_PostMenuC_2, s_CT_PostMenuC_5[CT_LANG() - 1],
                                        s_CT_PostMenuC_3[CT_LANG() - 1]);
                    self->step = 3;
                }
                GameVar_Set(0x65, 1);
            } else if (self->unk33ED == 1) {
                StateMachine_PostMenu(self->owner, s_CT_PostMenuC_1, s_CT_PostMenuC_4[CT_LANG() - 1],
                                      s_CT_PostMenuC_5[CT_LANG() - 1], s_CT_PostMenuC_3[CT_LANG() - 1]);
                self->step = 1;
                GameVar_Set(0x65, 0);
            } else if (self->unk33ED == 2) {
                CardTable_PostMenu2(self->owner, s_CT_PostMenuC_2, s_CT_PostMenuC_5[CT_LANG() - 1],
                                    s_CT_PostMenuC_3[CT_LANG() - 1]);
                self->step = 3;
                GameVar_Set(0x65, 0);
            }
        }
    } else if (self->checking == 0 && self->unk33C0 == 0) {
        if ((g_KeysRepeated | g_KeysPressed) & 0x40) {
            Sound_PlaySeq(0x6b, 2);
            if (self->touched == 0) {
                self->touched = 9;
            } else if (self->touched == 1) {
                self->touched = 10;
            } else if (self->touched == 2) {
                self->touched = 11;
            } else if (self->touched == 3) {
                self->touched = 12;
            } else if (self->touched == 4) {
                self->touched = 13;
            } else if (self->touched == 5) {
                self->touched = 0;
            } else if (self->touched == 6) {
                self->touched = 1;
            } else if (self->touched == 7) {
                self->touched = 2;
            } else if (self->touched == 8) {
                self->touched = 3;
            } else if (self->touched == 9) {
                self->touched = 5;
            } else if (self->touched == 10) {
                self->touched = 6;
            } else if (self->touched == 11) {
                self->touched = 7;
            } else if (self->touched == 12) {
                self->touched = 8;
            } else if (self->touched == 13) {
                self->touched = 4;
            }
        } else if ((g_KeysRepeated | g_KeysPressed) & 0x80) {
            Sound_PlaySeq(0x6b, 2);
            if (self->touched == 0) {
                self->touched = 5;
            } else if (self->touched == 1) {
                self->touched = 6;
            } else if (self->touched == 2) {
                self->touched = 7;
            } else if (self->touched == 3) {
                self->touched = 8;
            } else if (self->touched == 4) {
                self->touched = 13;
            } else if (self->touched == 5) {
                self->touched = 9;
            } else if (self->touched == 6) {
                self->touched = 10;
            } else if (self->touched == 7) {
                self->touched = 11;
            } else if (self->touched == 8) {
                self->touched = 12;
            } else if (self->touched == 9) {
                self->touched = 0;
            } else if (self->touched == 10) {
                self->touched = 1;
            } else if (self->touched == 11) {
                self->touched = 2;
            } else if (self->touched == 12) {
                self->touched = 3;
            } else if (self->touched == 13) {
                self->touched = 4;
            }
        }
        if ((g_KeysRepeated | g_KeysPressed) & 0x20) {
            Sound_PlaySeq(0x6b, 2);
            if (self->touched == 0) {
                self->touched = 4;
            } else if (self->touched == 1) {
                self->touched = 0;
            } else if (self->touched == 2) {
                self->touched = 1;
            } else if (self->touched == 3) {
                self->touched = 2;
            } else if (self->touched == 4) {
                self->touched = 3;
            } else if (self->touched == 5) {
                self->touched = 8;
            } else if (self->touched == 6) {
                self->touched = 5;
            } else if (self->touched == 7) {
                self->touched = 6;
            } else if (self->touched == 8) {
                self->touched = 7;
            } else if (self->touched == 9) {
                self->touched = 13;
            } else if (self->touched == 10) {
                self->touched = 9;
            } else if (self->touched == 11) {
                self->touched = 10;
            } else if (self->touched == 12) {
                self->touched = 11;
            } else if (self->touched == 13) {
                self->touched = 12;
            }
        } else if ((g_KeysRepeated | g_KeysPressed) & 0x10) {
            Sound_PlaySeq(0x6b, 2);
            if (self->touched == 0) {
                self->touched = 1;
            } else if (self->touched == 1) {
                self->touched = 2;
            } else if (self->touched == 2) {
                self->touched = 3;
            } else if (self->touched == 3) {
                self->touched = 4;
            } else if (self->touched == 4) {
                self->touched = 0;
            } else if (self->touched == 5) {
                self->touched = 6;
            } else if (self->touched == 6) {
                self->touched = 7;
            } else if (self->touched == 7) {
                self->touched = 8;
            } else if (self->touched == 8) {
                self->touched = 5;
            } else if (self->touched == 9) {
                self->touched = 10;
            } else if (self->touched == 10) {
                self->touched = 11;
            } else if (self->touched == 11) {
                self->touched = 12;
            } else if (self->touched == 12) {
                self->touched = 13;
            } else if (self->touched == 13) {
                self->touched = 9;
            }
        }
        if (g_KeysPressed & 1) {
            CardMatch_TurnCard(self, 1);
        } else if (g_TouchFlags & 8) {
            if (g_TouchX >= 200 && g_TouchX <= 0xf8 && g_TouchY >= 0x50 &&
                g_TouchY <= 0x70) {
                CardMatch_TurnCard(self, 0);
                Sprite_SetAnim(&self->obj2CF8, 1);
                self->unk33C6 = 0xf;
            } else {
                CardMatch_HitTest(self, 0x20, 0x28, 0);
                CardMatch_HitTest(self, 0x50, 0x28, 1);
                CardMatch_HitTest(self, 0x80, 0x28, 2);
                CardMatch_HitTest(self, 0xb0, 0x28, 3);
                CardMatch_HitTest(self, 0xe0, 0x28, 4);
                CardMatch_HitTest(self, 0x20, 0x60, 5);
                CardMatch_HitTest(self, 0x50, 0x60, 6);
                CardMatch_HitTest(self, 0x80, 0x60, 7);
                CardMatch_HitTest(self, 0xb0, 0x60, 8);
                CardMatch_HitTest(self, 0x20, 0x98, 9);
                CardMatch_HitTest(self, 0x50, 0x98, 10);
                CardMatch_HitTest(self, 0x80, 0x98, 11);
                CardMatch_HitTest(self, 0xb0, 0x98, 12);
                CardMatch_HitTest(self, 0xe0, 0x98, 13);
            }
        }
    } else if (self->unk33C0 == 0) {
        if (self->unk33C9 != 0x5b) {
            self->unk33C9++;
        }
        if (self->matched != 0) {
            if (self->unk33C9 == 0x1e) {
                CardScreen_ShowPicture(self, 0xd, 0, 0);
                Sound_PlaySeq(0xda, 2);
                CellSprite_LoadCells(Drawable(&self->arr3124[1]), &self->cells3118, self->unk33C2);
                UiPos_SetShown(SpritePos(&self->arr3124[1]), 1);
                self->unk33C2++;
                CardTable_ShowExtraSprites(self, 0);
            } else if (self->unk33C9 == 0x5a) {
                CardTable_HideExtraSprites(self);
                CardScreen_ClearPicture(self);
                if (self->unk33C2 == 4) {
                    Sound_PlaySeq(0xd8, 2);
                    CardScreen_ShowPicture(self, 0xf, 0, 0);
                    self->checking = 1;
                    self->unk33EC = 1;
                    self->unk33ED = 2;
                    self->winnings *= 10;
                    self->medals += self->winnings;
                    CT_DRAW_WINNINGS(self);
                } else if (self->unk33D7 == 3 && self->unk33C2 == 3) {
                    CardScreen_ShowPicture(self, 0xe, 0, 0);
                    self->checking = 1;
                    self->unk33EC = 1;
                    self->unk33ED = 2;
                    self->medals += self->winnings;
                    self->winnings = 0;
                    CT_DRAW_MEDALS(self);
                    CT_DRAW_WINNINGS(self);
                } else {
                    self->checking = 0;
                    self->matched = 0;
                    self->unk33C9 = 0;
                    self->state[self->open[0]] = 11;
                    self->state[self->open[1]] = 11;
                    self->history[0] = -1;
                    self->history[1] = -1;
                    CardMatch_UpdateMarks(self);
                }
            }
        } else {
            if (self->unk33C9 == 0x1e) {
                self->state[self->open[0]] = 6;
                self->state[self->open[1]] = 6;
                Sound_PlaySeq(0xdb, 2);
            }
            if (self->state[self->open[0]] == 10) {
                self->unk33C0 = 1;
                self->opponentScriptPos = -1;
                self->numOpen = 0;
                self->checking = 0;
                self->matched = 0;
                self->unk33C9 = 0;
                self->state[self->open[0]] = 0;
                self->state[self->open[1]] = 0;
            }
        }
    } else {
        s8 cmd = self->opponentScript[self->opponentScriptPos];
        if (cmd == 0x78) {
            if (self->state[self->touched] == 0) {
                Sound_PlaySeq(0x6e, 2);
                self->state[self->touched] = 1;
                self->open[self->numOpen - 1] = self->touched;
            } else if (self->state[self->touched] == 5) {
                if (self->numOpen == 2) {
                    self->opponentScript[self->opponentScriptPos] = 0x79;
                    CardMatch_CheckPair(self);
                } else {
                    self->opponentScriptPos = -1;
                }
            }
        } else if (cmd == 0x79) {
            if (self->unk33C9 != 0x5b) {
                self->unk33C9++;
            }
            if (self->matched != 0) {
                if (self->unk33C9 == 0x1e) {
                    CardScreen_ShowPicture(self, 0xd, 0, 0);
                    Sound_PlaySeq(0xda, 2);
                    CellSprite_LoadCells(Drawable(&self->arr3124[0]), &self->cells3118, self->unk33D7);
                    UiPos_SetShown(SpritePos(&self->arr3124[0]), 1);
                    self->unk33D7++;
                    CardTable_ShowExtraSprites(self, 1);
                } else if (self->unk33C9 == 0x5a) {
                    CardTable_HideExtraSprites(self);
                    CardScreen_ClearPicture(self);
                    if (self->unk33D7 == 4) {
                        Sound_PlaySeq(0xd9, 2);
                        CardScreen_ShowPicture(self, 0x10, 0, 0);
                        self->opponentScript[self->opponentScriptPos] = 0x7a;
                        self->unk33EC = 1;
                        self->unk33ED = 0;
                    } else if (self->unk33D7 == 3 && self->unk33C2 == 3) {
                        CardScreen_ShowPicture(self, 0xe, 0, 0);
                        self->opponentScript[self->opponentScriptPos] = 0x7a;
                        self->unk33EC = 1;
                        self->unk33ED = 2;
                        self->medals += self->winnings;
                        self->winnings = 0;
                        CT_DRAW_MEDALS(self);
                        CT_DRAW_WINNINGS(self);
                    } else {
                        self->matched = 0;
                        self->unk33C9 = 0;
                        self->unk33C0 = 1;
                        self->opponentScriptPos = -1;
                        self->numOpen = 0;
                        self->state[self->open[0]] = 11;
                        self->state[self->open[1]] = 11;
                        self->history[0] = -1;
                        self->history[1] = -1;
                        CardMatch_UpdateMarks(self);
                    }
                }
            } else {
                if (self->unk33C9 == 0x1e) {
                    self->state[self->open[0]] = 6;
                    self->state[self->open[1]] = 6;
                    Sound_PlaySeq(0xdb, 2);
                }
                if (self->state[self->open[0]] == 10) {
                    self->checking = 0;
                    self->matched = 0;
                    self->unk33C9 = 0;
                    self->unk33C0 = 0;
                    self->opponentScriptPos = -1;
                    self->numOpen = 0;
                    self->state[self->open[0]] = 0;
                    self->state[self->open[1]] = 0;
                }
            }
        } else if (cmd != 0x7a) {
            if (self->delay == 0) {
                self->delay = 10;
                Sound_PlaySeq(0x6d, 2);
                self->touched = self->opponentScript[self->opponentScriptPos];
                self->opponentScriptPos++;
            } else {
                self->delay--;
            }
        }
    }

    if (self->unk33C6 != 0) {
        self->unk33C6--;
        if (self->unk33C6 == 0) {
            Sprite_SetAnim(&self->obj2CF8, 0);
        }
    }
    CT_CALL_02058c04(self);
    CardMatch_UpdateCard(self, 0);
    CardMatch_UpdateCard(self, 1);
    CardMatch_UpdateCard(self, 2);
    CardMatch_UpdateCard(self, 3);
    CardMatch_UpdateCard(self, 4);
    CardMatch_UpdateCard(self, 5);
    CardMatch_UpdateCard(self, 6);
    CardMatch_UpdateCard(self, 7);
    CardMatch_UpdateCard(self, 8);
    CardMatch_UpdateCard(self, 9);
    CardMatch_UpdateCard(self, 10);
    CardMatch_UpdateCard(self, 11);
    CardMatch_UpdateCard(self, 12);
    CardMatch_UpdateCard(self, 13);
    if (self->touched == 0) {
        self->cursor.SetPos(0x1800, 0x2800);
    } else if (self->touched == 1) {
        self->cursor.SetPos(0x4800, 0x2800);
    } else if (self->touched == 2) {
        self->cursor.SetPos(0x7800, 0x2800);
    } else if (self->touched == 3) {
        self->cursor.SetPos(0xa800, 0x2800);
    } else if (self->touched == 4) {
        self->cursor.SetPos(0xd800, 0x2800);
    } else if (self->touched == 5) {
        self->cursor.SetPos(0x1800, 0x6000);
    } else if (self->touched == 6) {
        self->cursor.SetPos(0x4800, 0x6000);
    } else if (self->touched == 7) {
        self->cursor.SetPos(0x7800, 0x6000);
    } else if (self->touched == 8) {
        self->cursor.SetPos(0xa800, 0x6000);
    } else if (self->touched == 9) {
        self->cursor.SetPos(0x1800, 0x9800);
    } else if (self->touched == 10) {
        self->cursor.SetPos(0x4800, 0x9800);
    } else if (self->touched == 11) {
        self->cursor.SetPos(0x7800, 0x9800);
    } else if (self->touched == 12) {
        self->cursor.SetPos(0xa800, 0x9800);
    } else if (self->touched == 13) {
        self->cursor.SetPos(0xd800, 0x9800);
    }
    ((UiDrawable *)&self->obj2CF8)->VCall2();
    ((UiDrawable *)&self->cursor)->VCall2();
    CardTable_TickCards(self);
}

// 0x02058b6c
void CardTable_Load(CardTable *self) {
    CardScreenBase_VBlank(self);
    TextWindow_LoadVram(&self->window);
}

// 0x02058b88
void CardTable_PostVBlank(CardTable *self, GameScene *scene) {
    if (Fade_IsActive(0)) {
        return;
    }
    if (self->closing) {
        StateArg arg;
        arg.unk0 = 0;
        StateMachine_ChangeState(self->owner, self->nextState, &arg, 0);
        Entity_SetDir(FieldScene_GetEntity(scene, 0xab), 2);
        return;
    }
    CardScreenBase_PostVBlank(self, scene);
}

/*
 * The computer opponent picks its next card - a remembered pair if it knows one (history[], ranks
 * compared in place), else a random face-down card it has not seen - and writes the cursor path
 * from the touched card to it into opponentScript (positions 0..4 / 5..8 / 9..13 are the three rows of
 * the table, the path ends with 0x78). `found` holds the chosen card after the search (its second
 * lifetime: a split temp, which gives the ROM's target r2 / cur r0 / n r1); every path step is
 * `opponentScript[n] = v; n++;` and the downward steps store `cur - k` before `cur -= k`.
 */

// 0x02058c04
void CardMatch_OpponentChoose(CardTable *self) {
    s8 found;
    s8 idx;
    s8 cur;
    s8 n;
    s8 rank;
    s8 i;
    s8 j;
    s8 r2;

    if (self->unk33C0 == 0) {
        return;
    }
    found = FALSE;
    if (self->opponentScriptPos != -1) {
        return;
    }
    self->opponentScriptPos = 0;
    if (self->numOpen == 0) {
        for (i = 0; i < 5; i++) {
            if (self->history[i] != -1) {
                rank = self->cards[self->history[i]];
                if (rank >= 39) {
                    rank -= 39;
                } else if (rank >= 26) {
                    rank -= 26;
                } else if (rank >= 13) {
                    rank -= 13;
                }
                for (j = i + 1; j < 5; j++) {
                    if (self->history[j] != -1) {
                        r2 = self->cards[self->history[j]];
                        if (r2 >= 39) {
                            r2 -= 39;
                        } else if (r2 >= 26) {
                            r2 -= 26;
                        } else if (r2 >= 13) {
                            r2 -= 13;
                        }
                        if (rank == r2) {
                            idx = j;
                            found = TRUE;
                        }
                    }
                }
            }
        }
    } else {
        rank = self->cards[self->history[0]];
        if (rank >= 39) {
            rank -= 39;
        } else if (rank >= 26) {
            rank -= 26;
        } else if (rank >= 13) {
            rank -= 13;
        }
        for (j = 1; j < 5; j++) {
            if (self->history[j] != -1) {
                r2 = self->cards[self->history[j]];
                if (r2 >= 39) {
                    r2 -= 39;
                } else if (r2 >= 26) {
                    r2 -= 26;
                } else if (r2 >= 13) {
                    r2 -= 13;
                }
                if (rank == r2) {
                    idx = j;
                    found = TRUE;
                }
            }
        }
    }
    self->numOpen++;
    if (found == TRUE) {
        found = self->history[idx];
    } else {
        found = Rand_UpTo(0xd);
        do {
            found++;
            if (found == 0xe) {
                found = 0;
            }
        } while (self->state[found] != 0 ||
                 (self->history[0] != -1 && found == self->history[0]) ||
                 (self->history[1] != -1 && found == self->history[1]) ||
                 (self->history[2] != -1 && found == self->history[2]) ||
                 (self->history[3] != -1 && found == self->history[3]) ||
                 (self->history[4] != -1 && found == self->history[4]));
    }
    cur = self->touched;
    n = 0;
    if ((u8)found <= 4) {
        if ((u8)(s8)(cur - 5) <= 3) {
            cur = cur - 5;
            self->opponentScript[n] = cur;
            n++;
        }
        if ((u8)(s8)(cur - 9) <= 3) {
            self->opponentScript[n] = cur - 4;
            n++;
            cur -= 4;
            self->opponentScript[n] = cur - 5;
            n++;
            cur -= 5;
        }
        if (cur == 13) {
            cur = 4;
            self->opponentScript[n] = cur;
            n++;
        }
    } else if ((u8)(s8)(found - 5) <= 3) {
        if ((u8)cur <= 3) {
            cur = cur + 5;
            self->opponentScript[n] = cur;
            n++;
        }
        if ((u8)(s8)(cur - 9) <= 3) {
            self->opponentScript[n] = cur - 4;
            n++;
            cur -= 4;
        }
        if (cur == 4) {
            self->opponentScript[n] = 3;
            n++;
            cur = 8;
            self->opponentScript[n] = cur;
            n++;
        }
        if (cur == 13) {
            self->opponentScript[n] = 12;
            n++;
            cur = 8;
            self->opponentScript[n] = cur;
            n++;
        }
    } else if ((u8)(s8)(found - 9) <= 4) {
        if ((u8)(s8)(cur - 5) <= 3) {
            cur = cur + 4;
            self->opponentScript[n] = cur;
            n++;
        }
        if ((u8)cur <= 3) {
            cur = cur + 5;
            self->opponentScript[n] = cur;
            n++;
            cur = cur + 4;
            self->opponentScript[n] = cur;
            n++;
        }
        if (cur == 4) {
            cur = 13;
            self->opponentScript[n] = cur;
            n++;
        }
    }
    for (;;) {
        if (found == cur) {
            self->opponentScript[n] = 0x78;
            return;
        }
        if (found > cur) {
            cur++;
            self->opponentScript[n] = cur;
            n++;
        } else {
            self->opponentScript[n] = cur - 1;
            n++;
            cur--;
        }
    }
}

// 0x02059220
void CardMatch_HitTest(CardTable *self, int x, int y, int card) {
    if (self->state[card] > 10) {
        return;
    }
    if (g_TouchX < x - 0x10 || g_TouchX > x + 0x10) {
        return;
    }
    if (g_TouchY < y - 0x18 || g_TouchY > y + 0x18) {
        return;
    }
    Sound_PlaySeq(0x6d, 2);
    self->touched = card;
}

static inline void CheckPair(CardTable *self) {
    if (CardRank(self->cards[self->open[0]]) == CardRank(self->cards[self->open[1]])) {
        self->matched = 1;
    }
}

/* Turns the touched card; after the second one, compares the pair. */

// 0x020592a0
void CardMatch_TurnCard(CardTable *self, int se) {
    if (self->state[self->touched] == 0) {
        Sound_PlaySeq(se ? 0x65 : 0x6e, 2);
        self->state[self->touched] = 1;
        self->open[self->numOpen] = self->touched;
        self->numOpen++;
    }
    if (self->numOpen != 2) {
        return;
    }
    self->numOpen = 0;
    self->checking = 1;
    CheckPair(self);
}

// 0x020593f0
void CardMatch_CheckPair(CardTable *self) {
    CheckPair(self);
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void CardTable_Dtor(void);
void CardTable_DeletingDtor(void);
void CardTable_Update(void);
void CardTable_Draw(void);
void CardTable_DrawMain(void);
void CardTable_Load(void);
void CardTable_PostVBlank(void);
void State_DefaultOnNewDay(void);
void State_DefaultVfunc20(void);
void State_DefaultVfunc24(void);
void FieldStateBase_OnMessage(void);
void StateMsg_Dtor(void);
void StateMsg_DeletingDtor(void);
void ConsObj_Dtor(void);
void ConsObj_DeletingDtor(void);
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
extern char s_Txt_CT_PostMenuC_6_7[];
extern char s_Txt_CardTable_Construct_0_2[];
extern char s_Txt_CardTable_Construct_0_1[];
extern char s_Txt_CT_PostMenuC_6_8[];
extern char s_Txt_CardTable_Construct_0_0[];
extern char s_Txt_CT_PostMenuC_3_0[];
extern char s_Txt_CT_PostMenuC_3_3[];
extern char s_Txt_CardTable_Construct_1_EN[];
extern char s_Txt_CT_PostMenuC_6_10[];
extern char s_Txt_CT_PostMenuC_3_4[];
extern char s_Txt_CT_PostMenuC_6_1[];
extern char s_Txt_CardTable_Construct_1_ES[];
extern char s_Txt_CardTable_Construct_1_DE[];
extern char s_Txt_CT_PostMenuC_6_2[];
extern char s_Txt_CardTable_Construct_1_FR[];
extern char s_Txt_CT_PostMenuC_6_13[];
extern char s_Txt_CT_PostMenuC_6_14[];
extern char s_Txt_CT_PostMenuC_3_2[];
extern char s_Txt_CT_PostMenuC_3_1[];
extern char s_Txt_CT_PostMenuC_6_11[];
extern char s_Txt_CT_PostMenuC_4_3[];
extern char s_Txt_CT_PostMenuC_4_2[];
extern char s_Txt_CT_PostMenuC_6_4[];
extern char s_Txt_CT_PostMenuC_6_5[];
extern char s_Txt_CT_PostMenuC_4_4[];
extern char s_Txt_CT_PostMenuC_5_2[];
extern char s_Txt_CT_PostMenuC_5_3[];
extern char s_Txt_CT_PostMenuC_4_1[];
extern char s_Txt_CT_PostMenuC_4_0[];
extern char s_Txt_CT_PostMenuC_5_0[];
extern char s_Txt_CT_PostMenuC_6_6[];
extern char s_Txt_CT_PostMenuC_6_12[];
extern char s_Txt_CardTable_Update_0_0[];
extern char s_Txt_CardTable_Update_0_3[];
extern char s_Txt_CT_PostMenuC_5_1[];
extern char s_Txt_CT_PostMenuC_5_4[];
extern char s_Txt_CT_PostMenuC_6_9[];
extern char s_Txt_CT_PostMenuC_6_0[];
extern char s_Txt_CardTable_Update_0_4[];
extern char s_Txt_CardTable_Update_0_1[];
extern char s_Txt_CT_PostMenuC_6_3[];
extern char s_Txt_CardTable_Update_0_2[];
extern char s_Txt_CardTable_Update_2_0[];
extern char s_Txt_CardTable_Update_4_0[];
extern char s_Txt_CardTable_Update_2_4[];
extern char s_Txt_CardTable_Update_2_3[];
extern char s_Txt_CardTable_Update_2_1[];
extern char s_Txt_CardTable_Update_4_3[];
extern char s_Txt_CardTable_Update_2_2[];
extern char s_Txt_CardTable_Update_4_1[];
extern char s_Txt_CardTable_Update_1_3[];
extern char s_Txt_CardTable_Update_1_0[];
extern char s_Txt_CardTable_Update_4_4[];
extern char s_Txt_CardTable_Update_4_2[];
extern char s_Txt_CardTable_Update_1_4[];
extern char s_Txt_CardTable_Update_3_4[];
extern char s_Txt_CardTable_Update_3_0[];
extern char s_Txt_CardTable_Update_1_1[];
extern char s_Txt_CardTable_Update_1_2[];
extern char s_Txt_CardTable_Update_3_3[];
extern char s_Txt_CardTable_Update_3_2[];
extern char s_Txt_CardTable_Update_3_1[];
#pragma explicit_zero_data on
u32 data_021828dc[] = {
    0xffff0000, 0x00000004, 0x00000002, 0x00000000,
};
const char *s_CardTable_Construct_0[] = {
    s_Txt_CardTable_Construct_0_0, s_Txt_CardTable_Construct_0_1, s_Txt_CardTable_Construct_0_2,
};
const char *s_CT_PostMenuC_3[] = {
    s_Txt_CT_PostMenuC_3_0, s_Txt_CT_PostMenuC_3_1, s_Txt_CT_PostMenuC_3_2, s_Txt_CT_PostMenuC_3_3,
    s_Txt_CT_PostMenuC_3_4,
};
const char *s_CT_PostMenuC_4[] = {
    s_Txt_CT_PostMenuC_4_0, s_Txt_CT_PostMenuC_4_1, s_Txt_CT_PostMenuC_4_2, s_Txt_CT_PostMenuC_4_3,
    s_Txt_CT_PostMenuC_4_4,
};
const char *s_CardTable_Update_0[] = {
    s_Txt_CardTable_Update_0_0, s_Txt_CardTable_Update_0_1, s_Txt_CardTable_Update_0_2,
    s_Txt_CardTable_Update_0_3, s_Txt_CardTable_Update_0_4,
};
const char *s_CardTable_Update_1[] = {
    s_Txt_CardTable_Update_1_0, s_Txt_CardTable_Update_1_1, s_Txt_CardTable_Update_1_2,
    s_Txt_CardTable_Update_1_3, s_Txt_CardTable_Update_1_4,
};
const char *s_CT_PostMenuC_5[] = {
    s_Txt_CT_PostMenuC_5_0, s_Txt_CT_PostMenuC_5_1, s_Txt_CT_PostMenuC_5_2, s_Txt_CT_PostMenuC_5_3,
    s_Txt_CT_PostMenuC_5_4,
};
const char *s_CardTable_Construct_1[] = {
    s_Txt_CardTable_Construct_1_EN, s_Txt_CardTable_Construct_1_FR, s_Txt_CardTable_Construct_1_DE,
    s_Txt_CardTable_Construct_1_EN, s_Txt_CardTable_Construct_1_ES,
};
const char *s_CardTable_Update_2[] = {
    s_Txt_CardTable_Update_2_0, s_Txt_CardTable_Update_2_1, s_Txt_CardTable_Update_2_2,
    s_Txt_CardTable_Update_2_3, s_Txt_CardTable_Update_2_4,
};
const char *s_CardTable_Update_3[] = {
    s_Txt_CardTable_Update_3_0, s_Txt_CardTable_Update_3_1, s_Txt_CardTable_Update_3_2,
    s_Txt_CardTable_Update_3_3, s_Txt_CardTable_Update_3_4,
};
const char *s_CardTable_Update_4[] = {
    s_Txt_CardTable_Update_4_0, s_Txt_CardTable_Update_4_1, s_Txt_CardTable_Update_4_2,
    s_Txt_CardTable_Update_4_3, s_Txt_CardTable_Update_4_4,
};
const char *s_CT_PostMenuC_6[] = {
     s_Txt_CT_PostMenuC_6_0,  s_Txt_CT_PostMenuC_6_1,  s_Txt_CT_PostMenuC_6_2,  s_Txt_CT_PostMenuC_6_3,
     s_Txt_CT_PostMenuC_6_4,  s_Txt_CT_PostMenuC_6_5,  s_Txt_CT_PostMenuC_6_6,  s_Txt_CT_PostMenuC_6_7,
     s_Txt_CT_PostMenuC_6_8,  s_Txt_CT_PostMenuC_6_9, s_Txt_CT_PostMenuC_6_10, s_Txt_CT_PostMenuC_6_11,
    s_Txt_CT_PostMenuC_6_12, s_Txt_CT_PostMenuC_6_13, s_Txt_CT_PostMenuC_6_14,                    NULL,
                       NULL,
};
void *vtbl_CardTable[] = {
    (void *)CardTable_Dtor, (void *)CardTable_DeletingDtor, (void *)CardTable_Update,
    (void *)CardTable_Draw, (void *)CardTable_DrawMain, (void *)CardTable_Load,
    (void *)CardTable_PostVBlank, (void *)State_DefaultOnNewDay, (void *)State_DefaultVfunc20,
    (void *)State_DefaultVfunc24, (void *)FieldStateBase_OnMessage, NULL,
    NULL, (void *)StateMsg_Dtor, (void *)StateMsg_DeletingDtor,
    NULL, NULL, (void *)ConsObj_Dtor,
    (void *)ConsObj_DeletingDtor, NULL, NULL,
    (void *)HeapArrayU8_Dtor, (void *)HeapArrayU8_DeletingDtor, (void *)HeapArrayU8_Begin,
    (void *)HeapArrayU8_BeginConst, (void *)HeapArrayU8_End, (void *)HeapArrayU8_EndConst,
    (void *)HeapArrayU8_Size, (void *)HeapArrayU8_At, (void *)HeapArrayU8_AtConst,
    (void *)HeapArrayU8_Offset, NULL, NULL,
    (void *)HeapArrayU16_Dtor, (void *)HeapArrayU16_DeletingDtor, (void *)_ZN9HeapArrayItE5BeginEv,
    (void *)_ZNK9HeapArrayItE5BeginEv, (void *)_ZN9HeapArrayItE3EndEv, (void *)_ZNK9HeapArrayItE3EndEv,
    (void *)_ZNK9HeapArrayItE4SizeEv, (void *)_ZN9HeapArrayItE2AtEi, (void *)_ZNK9HeapArrayItE2AtEi,
    (void *)_ZNK9HeapArrayItE6OffsetEv,
};
char s_Txt_CT_PostMenuC_6_7[] = "Ja";
char s_Txt_CardTable_Construct_0_2[] = "Jum";
char s_Txt_CardTable_Construct_0_1[] = "Tep";
char s_Txt_CT_PostMenuC_6_8[] = "Nein";
char s_Txt_CardTable_Construct_0_0[] = "Hops";
char s_Txt_CT_PostMenuC_3_0[] = "Quit";
char s_Txt_CT_PostMenuC_3_3[] = "Esci";
char s_Txt_CardTable_Construct_1_EN[] = "  VS";
char s_Txt_CT_PostMenuC_6_10[] = "Primo";
char s_Txt_CT_PostMenuC_3_4[] = "Salir";
char s_Txt_CT_PostMenuC_6_1[] = "First";
char s_Txt_CardTable_Construct_1_ES[] = "contra";
char s_Txt_CardTable_Construct_1_DE[] = " gegen";
char s_Txt_CT_PostMenuC_6_2[] = "Second";
char s_Txt_CardTable_Construct_1_FR[] = "Contre";
char s_Txt_CT_PostMenuC_6_13[] = "Primero";
char s_Txt_CT_PostMenuC_6_14[] = "Segundo";
char s_Txt_CT_PostMenuC_3_2[] = "Beenden";
char s_Txt_CT_PostMenuC_3_1[] = "Quitter";
char s_Txt_CT_PostMenuC_6_11[] = "Secondo";
char s_Txt_CT_PostMenuC_4_3[] = "Raddoppia";
char s_Txt_CT_PostMenuC_4_2[] = "Verdoppeln";
char s_Txt_CT_PostMenuC_6_4[] = "En premier";
char s_Txt_CT_PostMenuC_6_5[] = "En deuxi\xc1me";
char s_Txt_CT_PostMenuC_4_4[] = "Doble o nada";
char s_Txt_CT_PostMenuC_5_2[] = "Memory spielen";
char s_Txt_CT_PostMenuC_5_3[] = "Gioca a memory";
char s_Txt_CT_PostMenuC_4_1[] = "Quitte ou double";
char s_Txt_CT_PostMenuC_4_0[] = "Go for Double Up";
char s_Txt_CT_PostMenuC_5_0[] = "Play Matching Game";
char s_Txt_CT_PostMenuC_6_6[] = "Willst du anfangen?";
char s_Txt_CT_PostMenuC_6_12[] = "\"\xd3Quieres comenzar?\"";
char s_Txt_CardTable_Update_0_0[] = "\"Come back anytime\x81\xf4\"\x05";
char s_Txt_CardTable_Update_0_3[] = "\"Torna quando vuoi.\x81\xf4\"\x05";
char s_Txt_CT_PostMenuC_5_1[] = "Jouer au jeu de m\xc2moire";
char s_Txt_CT_PostMenuC_5_4[] = "Jugar a adivinar parejas";
char s_Txt_CT_PostMenuC_6_9[] = "\"Vuoi iniziare prima tu?\"";
char s_Txt_CT_PostMenuC_6_0[] = "\"Do you want to go first?\"";
char s_Txt_CardTable_Update_0_4[] = "\"Vuelve cuando quieras.\x81\xf4\"\x05";
char s_Txt_CardTable_Update_0_1[] = "\"Reviens quand tu veux !\x81\xf4\"\x05";
char s_Txt_CT_PostMenuC_6_3[] = "\"Veux-tu jouer en premier ?\"";
char s_Txt_CardTable_Update_0_2[] = "\"Komm bald mal wieder\nvorbei.\x81\xf4\"\x05";
char s_Txt_CardTable_Update_2_0[] = "\"You can play once\nwith 10 medals.\"\x05";
char s_Txt_CardTable_Update_4_0[] = "You need at least 10 medals\nto play\x81" "c\x05";
char s_Txt_CardTable_Update_2_4[] = "\"Puedes jugar una vez\ncon 10 medallas.\"\x05";
char s_Txt_CardTable_Update_2_3[] = "\"Puoi giocare una volta\ncon 10 medaglie.\"\x05";
char s_Txt_CardTable_Update_2_1[] = "\"Tu peux jouer une fois\navec 10 m\xc2" "dailles.\"\x05";
char s_Txt_CardTable_Update_4_3[] = "Ti servono almeno 10 medaglie\nper giocare\x81" "c\x05";
char s_Txt_CardTable_Update_2_2[] = "\"Mit 10 Medaillen kannst\ndu einmal spielen.\"\x05";
char s_Txt_CardTable_Update_4_1[] = "Il te faut au moins 10\nm\xc2" "dailles pour jouer\x81" "c\x05";
char s_Txt_CardTable_Update_1_3[] = "\"Non hai altre medaglie.\nTorna quando vuoi.\x81\xf4\"\x05";
char s_Txt_CardTable_Update_1_0[] = "\"You have no more medals\x81\x99\nCome back anytime\x81\xf4\"\x05";
char s_Txt_CardTable_Update_4_4[] = "Necesitas un m\xc5nimo de 10\nmedallas para jugar\x81" "c\x05";
char s_Txt_CardTable_Update_4_2[] = "Zum Spielen brauchst du\nmindestens 10 Medaillen\x81" "c\x05";
char s_Txt_CardTable_Update_1_4[] = "\"No tienes m\xbds medallas\x81\x99\nVuelve cuando quieras.\x81\xf4\"\x05";
char s_Txt_CardTable_Update_3_4[] = "\"Gan\xc2 la \xceltima vez,\nas\xc5 que elijo.\nJuego segundo.\"\x05";
char s_Txt_CardTable_Update_3_0[] = "\"I won last time,\nso I get to pick.\nI'll go second.\"\x05";
char s_Txt_CardTable_Update_1_1[] = "\"Tu n'as plus de m\xc2" "dailles !\x81\x99\nReviens quand tu veux !\x81\xf4\"\x05";
char s_Txt_CardTable_Update_1_2[] = "\"Du hast keine Medaillen\nmehr\x81\x99 Komm bald mal wieder\nvorbei.\x81\xf4\"\x05";
char s_Txt_CardTable_Update_3_3[] = "\"L'ultima volta hai perso, \nquindi tocca a me scegliere.\nGioco dopo di te.\"\x05";
char s_Txt_CardTable_Update_3_2[] = "Ich habe letztes Mal gewon-\nnen, also darf ich entschei-\nden. Ich spiele als Zweiter.\x05";
char s_Txt_CardTable_Update_3_1[] = "\"J'ai gagn\xc2 la derni\xc1re fois,\nalors c'est \xbc moi de choisir.\nJe vais jouer en deuxi\xc1me.\"\x05";
char s_Fmt_CardTable_Construct_0[] = "%10d";
char s_Fmt_CardTable_Construct_1[] = "%s";
char s_Txt_CardTable_Update_0[] = "Back";
char s_Txt_CardTable_Update_1[] = "Go for High Select";
char s_Txt_CardTable_Update_2[] = "Go for High and Low";
char s_Txt_CardTable_Update_3[] = "Retour";
char s_Txt_CardTable_Update_4[] = "Jouer au High Select";
char s_Txt_CardTable_Update_5[] = "Jouer le plus haut/le plus bas";
char s_Txt_CardTable_Update_6[] = "Zur\xd0" "ck";
char s_Txt_CardTable_Update_7[] = "\"High Select\" ausw\xbfhlen";
char s_Txt_CardTable_Update_8[] = "\"High and Low\" ausw\xbfhlen";
char s_Txt_CardTable_Update_9[] = "Indietro";
char s_Txt_CardTable_Update_10[] = "Scegli Alto";
char s_Txt_CardTable_Update_11[] = "Scegli Alto e Basso";
char s_Txt_CardTable_Update_12[] = "Volver";
char s_Txt_CardTable_Update_13[] = "Jugar a seleccionar la mayor";
char s_Txt_CardTable_Update_14[] = "Jugar a mayor y menor";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
