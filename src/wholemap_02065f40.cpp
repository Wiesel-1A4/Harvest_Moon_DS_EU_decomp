// Harvest Sprite map selection screen (/console/wholemap.bin; SpriteHelpers.h): constructor and
// destructors.

#include "game/SpriteHelpers.h"
#include "game/GameData.h"
#include "game/File.h"
#include "game/GameClock.h"
#include "game/StateMachine.h"

extern "C" {
void _ZdaPv(void *p);
void FileObj_Seek(FileObj *file, int offset, int whence);

extern char vtbl_HeapArrayU8[];
extern char vtbl_ConsObj[];
extern char _ZTV12UiButtonBase[];
extern char _ZTV12UiButtonBase[];
extern char _ZTV11UiTouchBase[];
extern char vtbl_ClosingFile[];
extern char vtbl_StateMsg[];
extern char _ZTVN2vt9U16Buf768E[];
extern char _ZTVN2vt9U16Buf768E[];
extern char vtbl_LocalU16Buffer[];
extern char _ZTV13UiTouchButton[];
extern char _ZTV13UiTouchButton[];
extern const char *s_SpriteMapScreen_Init_0[];
extern char vtbl_SpriteMapScreen[];
extern char vtbl_ClockVar[];
extern char s_TabTiles[];
extern char s_TabTiles_FR[];
extern char s_TabScreen[];
extern char s_WholeMapScreen[];
extern u16 s_WholeMap_Construct_2[];
extern u8 g_ChosenMapCount;
extern u8 g_ChosenMaps[];
void SizeBase_Construct(void *self, int width, int height);
void ArrayU16x768_Construct(void *self);
TalkScreenState *TalkScreenSub_Construct(TalkScreenState *self, StateMachine *owner, int id, TalkArg *arg, int screen);
void UiButtonSprite_ConstructAt(void);
void TextRenderer_Construct(TextRenderer *self, int a1);
void ScreenBuf_Load(void *buf, void (*load)(const void *, u32, u32), int offset);
void TextWindow_Construct(TextWindow *self, int a1);
void Fade_Start(int a0, int a1, int a2);
void *_Znwm(u32 size);
void Pal_LoadBg(void *src, int a1, int size, int a3);
void GXS_LoadBG1Scr(const void *src, u32 offset, u32 size);
void GXS_LoadBG2Scr(const void *src, u32 offset, u32 size);
void GXS_LoadBG1Char(const void *src, u32 offset, u32 size);
void GX_LoadBG3Char(const void *src, u32 offset, u32 size);
void DC_FlushRange(const void *p, u32 size);
void MIi_CpuCopyFast(const void *src, void *dst, u32 size);
void __cxa_vec_ctor(void *array, u32 count, u32 size, void *ctor, void *dtor);
extern GameData *g_GameData;
void _ZN14UiButtonSpriteD1Ev(void *self);
void IArrayU16_DtorBody(void *self);
TalkScreenState *TalkScreenSub_DtorBody(TalkScreenState *self);
void __cxa_vec_cleanup(void *array, u32 count, u32 size, void *dtor);

/* Inline destructor body. */
static inline void SpriteMapScreen_Destroy(SpriteMapScreen *self) {
    SPRITE_TEXT_DESTROY(self);
    __cxa_vec_cleanup(self->marks, 10, sizeof(ButtonSpriteView), (void *)_ZN14UiButtonSpriteD1Ev);
    self->res31F4.Destroy();
    self->res3148.Destroy();
    U16BUF_DESTROY(self->screen2B24);
    U16BUF_DESTROY(self->screen2514);
    TalkScreenSub_DtorBody(self);
}

/* Views of the callees as this constructor calls them ([SH2] block split). */
namespace mpview {
extern "C" void UiButtonSprite_ConstructAt(void *self, int a1, int a2, int a3, int x, int y);
}

/* Members of SpriteMapScreen inside its unk3195 gap (header: 0x3198 UiButton, 0x31E4 int). */
#define MAP_BUTTON3198(self) (*(UiButton *)&(self)->unk3195[0x3198 - 0x3195])
#define MAP_UNK31E4(self) (*(int *)&(self)->unk3195[0x31E4 - 0x3195])
#define MAP_PREV(self) (*(int *)(self)->unk3134)

#define MAP_MARK(arr, off) ((ButtonSpriteView *)((u8 *)(arr) + (off)))
#define MAP_AT(self, off) ((SpriteMapScreen *)((u8 *)(self) + (off)))
#define REG_DB_BG1CNT (*(vu16 *)0x0400100a)
#define REG_DB_BG2CNT (*(vu16 *)0x0400100c)

#pragma opt_strength_reduction off
#pragma opt_common_subs off
/* Class-pointer result views ([SH2] block split, +1 pcode per call). */
namespace mpret {
extern "C" ScreenBuf *SizeBase_Construct(void *self, int width, int height);
extern "C" ConsObj *ConsObj_Construct(ConsObj *self);
extern "C" ButtonSpriteView *UiButtonSprite_ConstructAt(ButtonSpriteView *self, int a1, int a2, int a3, int x, int y);
extern "C" TextWindow *TextWindow_Construct(TextWindow *self, int a1);
extern "C" TextRenderer *TextRenderer_Construct(TextRenderer *self, int a1);
}

// 0x02065f40
SpriteMapScreen *SpriteMapScreen_Init(SpriteMapScreen *self, StateMachine *owner, int prevState, int value) {
    TalkArg arg;
    int i;
    int off;
    u8 *picked;

    arg.unk0 = 1;
    arg.sub = TalkArgSub(0xa7, -1, 0xa7, -1, 0, 0, 0x29);
    TalkScreenSub_Construct(self, owner, 0x4f, &arg, 7);
    self->vtable = vtbl_SpriteMapScreen;
    {
        U16Buf<768> *s = &self->screen2514;
        SizeBase_Construct(s, 0x20, 0x18);
        *(void **)&self->screen2514 = vtbl_LocalU16Buffer;
        ArrayU16x768_Construct(&s->arr);
        *(void **)&self->screen2514 = (_ZTVN2vt9U16Buf768E + 0x8);
        *(void **)&s->arr = (_ZTVN2vt9U16Buf768E + 0x2c);
    }
    {
        U16Buf<768> *s = &self->screen2B24;
        SizeBase_Construct(s, 0x20, 0x18);
        *(void **)&self->screen2B24 = vtbl_LocalU16Buffer;
        ArrayU16x768_Construct(&s->arr);
        *(void **)&self->screen2B24 = (_ZTVN2vt9U16Buf768E + 0x8);
        *(void **)&s->arr = (_ZTVN2vt9U16Buf768E + 0x2c);
    }
    MAP_PREV(self) = prevState;
    self->value = value;
    mpret::ConsObj_Construct(&self->res3148);
    UI_BUTTON_CONSTRUCT(b, self->button3154, (_ZTV13UiTouchButton + 0x8), (_ZTV13UiTouchButton + 0x24));
    self->done = 0;
    {
        UiButton *b2 = &MAP_BUTTON3198(self);
        mpview::UiButtonSprite_ConstructAt(b2, 0, 0, 0, 0, 0);
        b2->touch.vtable = (_ZTV11UiTouchBase + 0x8);
        b2->touch.x = -16;
        b2->touch.y = -4;
        b2->touch.w = 16;
        b2->touch.h = 16;
        b2->touch.state = 0;
        *(void **)&MAP_BUTTON3198(self) = (_ZTV12UiButtonBase + 0x8);
        b2->touch.vtable = (_ZTV12UiButtonBase + 0x24);
    }
    mpret::ConsObj_Construct(&self->res31F4);
    UiButtonSprite_Construct2(&self->spr3200);
    __cxa_vec_ctor(self->marks, 10, sizeof(ButtonSpriteView), (void *)UiButtonSprite_Construct2, (void *)_ZN14UiButtonSpriteD1Ev);
    UiButtonSprite_Construct2(&self->spr3410);
    mpret::TextWindow_Construct(&self->window, 1);
    mpret::TextRenderer_Construct(&self->text, 1);
    MAP_UNK31E4(self) = MAP_PREV(self);
    REG_DB_BG1CNT = (REG_DB_BG1CNT & 0x43) | 0x208;
    REG_DB_BG2CNT = (REG_DB_BG2CNT & 0x43) | 0x8 | 0x400;
    REG_DB_BG1CNT = (REG_DB_BG1CNT & ~3) | 2;
    REG_DB_BG2CNT = (REG_DB_BG2CNT & ~3) | 1;
    const char *path = s_SpriteMapScreen_Init_0[4];
    FileObj f;
    f.Open(path);
    u8 *buf = (u8 *)_Znwm(0x66c0);
    FileObj_Seek(&f, GameClockObj()->GetSeason() * 0x66c0, 0);
    f.Read(0x66c0, buf);
    DC_FlushRange(buf, 0x6600);
    GXS_LoadBG1Char(buf, 0, 0x6600);
    DC_FlushRange(buf + 0x6600, 0xc0);
    Pal_LoadBg(buf + 0x6600, 0x80, 0xc0, 0);
    _ZdaPv(buf);
    if (g_GameData->language == 2) {
        GX_LoadBG3Char(s_TabScreen - 0x4a0, 0, s_TabTiles_FR - s_TabTiles);
    } else {
        GX_LoadBG3Char(s_TabTiles, 0, s_TabTiles_FR - s_TabTiles);
    }
    U16BUF_COPY(s_TabScreen, self->screen2514);
    U16BUF_COPY(s_WholeMapScreen, self->screen2B24);
    self->screen2B24.Buf()->At(self->screen2B24.width + 0x17) = s_WholeMap_Construct_2[0];
    self->screen2B24.Buf()->At(self->screen2B24.width + 0x1a) = s_WholeMap_Construct_2[0];
    ScreenBuf_Load(&self->screen2514, GXS_LoadBG1Scr, 0);
    ScreenBuf_Load(&self->screen2B24, GXS_LoadBG2Scr, 0);
    ConsObj_Load(&self->res31F4, 0x2b, 1, 1, 0);
    CellSprite_LoadCells(&self->spr3200, &self->res31F4, 1);
    self->spr3200.pos.x = 0x3600;
    self->spr3200.pos.y = 0x1800;
    self->unk3440 = 1;
    self->unk3444 = 0;
    picked = g_ChosenMaps;
    for (i = 0, off = 0; i < 10; off += sizeof(ButtonSpriteView), i++) {
        CellSprite_LoadCells(MAP_MARK(self->marks, off), &self->res31F4, 0);
        switch (i) {
        case 0:
            MAP_AT(self, off)->marks[0].pos.x = 0x3600;
            MAP_AT(self, off)->marks[0].pos.y = 0x1600;
            break;
        case 1:
            MAP_AT(self, off)->marks[0].pos.x = 0x6800;
            MAP_AT(self, off)->marks[0].pos.y = 0x1600;
            break;
        case 2:
            MAP_AT(self, off)->marks[0].pos.x = 0xa300;
            MAP_AT(self, off)->marks[0].pos.y = 0x1600;
            break;
        case 3:
            MAP_AT(self, off)->marks[0].pos.x = 0xe200;
            MAP_AT(self, off)->marks[0].pos.y = 0x1600;
            break;
        case 4:
            MAP_AT(self, off)->marks[0].pos.x = 0x5c00;
            MAP_AT(self, off)->marks[0].pos.y = 0x4600;
            break;
        case 5:
            MAP_AT(self, off)->marks[0].pos.x = 0xd200;
            MAP_AT(self, off)->marks[0].pos.y = 0x4600;
            break;
        case 6:
            MAP_AT(self, off)->marks[0].pos.x = 0x5c00;
            MAP_AT(self, off)->marks[0].pos.y = 0x7b00;
            break;
        case 7:
            MAP_AT(self, off)->marks[0].pos.x = 0xd200;
            MAP_AT(self, off)->marks[0].pos.y = 0x7b00;
            break;
        case 8:
            MAP_AT(self, off)->marks[0].pos.x = 0x3a00;
            MAP_AT(self, off)->marks[0].pos.y = 0xab00;
            break;
        case 9:
            MAP_AT(self, off)->marks[0].pos.x = 0x6c00;
            MAP_AT(self, off)->marks[0].pos.y = 0xab00;
            break;
        }
        UiPos_SetShown(&MAP_MARK(self->marks, off)->pos, 0);
        *picked++ = 0xff;
        g_ChosenMapCount = 0;
    }
    CellSprite_LoadCells(&self->spr3410, &self->res31F4, 3);
    self->spr3410.pos.x = 0x2a00;
    self->spr3410.pos.y = 0xa000;
    UiPos_SetShown(&self->spr3410.pos, 1);
    self->unk3142 = 0;
    {
        StateMsg msg(5);
        msg.arg.value = 1;
        *(u32 *)&msg.arg.b4 = 0;
        StateMachine_Message(self->owner, &msg);
    }
    Fade_Start(1, 1, 0);
    return self;
}
#pragma opt_strength_reduction reset
#pragma opt_common_subs reset

// 0x02066704
SpriteMapScreen *SpriteMapScreen_Dtor(SpriteMapScreen *self) {
    SpriteMapScreen_Destroy(self);
    return self;
}

// 0x02066810
SpriteMapScreen *SpriteMapScreen_Delete(SpriteMapScreen *self) {
    SpriteMapScreen_Destroy(self);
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
void HeapArrayChar_Dtor(void);
void HeapArrayChar_DeletingDtor(void);
void HeapArrayChar_Begin(void);
void HeapArrayChar_BeginConst(void);
void HeapArrayChar_End(void);
void HeapArrayChar_EndConst(void);
void HeapArrayChar_Size(void);
void HeapArrayChar_At(void);
void HeapArrayChar_AtConst(void);
void HeapArrayChar_Offset(void);
void IArrayChar_Dtor(void);
void IArrayChar_DeletingDtor(void);
void _ZN2vt7U16Buf6D1Ev(void);
void _ZN2vt7U16Buf6D0Ev(void);
void _ZN2vt7U16Buf63PtrEi(void);
void _ZNK2vt7U16Buf63PtrEi(void);
void _ZN2vt7U16Buf64DataEv(void);
void _ZNK2vt7U16Buf64DataEv(void);
void _ZNK2vt7U16Buf68ByteSizeEv(void);
void _ZThn12_N2vt7U16Buf6D1Ev(void);
void _ZThn12_N2vt7U16Buf6D0Ev(void);
void _ZN5ArrayItLi6EE5BeginEv(void);
void _ZNK5ArrayItLi6EE5BeginEv(void);
void _ZN5ArrayItLi6EE3EndEv(void);
void _ZNK5ArrayItLi6EE3EndEv(void);
void _ZNK5ArrayItLi6EE4SizeEv(void);
void _ZN5ArrayItLi6EE2AtEi(void);
void _ZNK5ArrayItLi6EE2AtEi(void);
void _ZNK5ArrayItLi6EE6OffsetEv(void);
void _ZN2vt7U16Buf9D1Ev(void);
void _ZN2vt7U16Buf9D0Ev(void);
void _ZN2vt7U16Buf93PtrEi(void);
void _ZNK2vt7U16Buf93PtrEi(void);
void _ZN2vt7U16Buf94DataEv(void);
void _ZNK2vt7U16Buf94DataEv(void);
void _ZNK2vt7U16Buf98ByteSizeEv(void);
void _ZThn12_N2vt7U16Buf9D1Ev(void);
void _ZThn12_N2vt7U16Buf9D0Ev(void);
void _ZN5ArrayItLi9EE5BeginEv(void);
void _ZNK5ArrayItLi9EE5BeginEv(void);
void _ZN5ArrayItLi9EE3EndEv(void);
void _ZNK5ArrayItLi9EE3EndEv(void);
void _ZNK5ArrayItLi9EE4SizeEv(void);
void _ZN5ArrayItLi9EE2AtEi(void);
void _ZNK5ArrayItLi9EE2AtEi(void);
void _ZNK5ArrayItLi9EE6OffsetEv(void);
void SpriteMapScreen_Dtor(void);
void SpriteMapScreen_Delete(void);
void SpriteMapScreen_Update(void);
void SpriteMapScreen_Draw(void);
void SpriteMapScreen_DrawMain(void);
void SpriteMapScreen_Load(void);
void SpriteMapScreen_ChangeState(void);
void State_DefaultOnNewDay(void);
void State_DefaultVfunc20(void);
void State_DefaultVfunc24(void);
void TalkState_OnMessage(void);
void StateMsg_Dtor(void);
void StateMsg_DeletingDtor(void);
void _ZN2vt9U16Buf768D1Ev(void);
void _ZN2vt9U16Buf768D0Ev(void);
void _ZN2vt9U16Buf7683PtrEi(void);
void _ZNK2vt9U16Buf7683PtrEi(void);
void _ZN2vt9U16Buf7684DataEv(void);
void _ZNK2vt9U16Buf7684DataEv(void);
void _ZNK2vt9U16Buf7688ByteSizeEv(void);
void _ZThn12_N2vt9U16Buf768D1Ev(void);
void _ZThn12_N2vt9U16Buf768D0Ev(void);
void _ZN5ArrayItLi768EE5BeginEv(void);
void _ZNK5ArrayItLi768EE5BeginEv(void);
void _ZN5ArrayItLi768EE3EndEv(void);
void _ZNK5ArrayItLi768EE3EndEv(void);
void _ZNK5ArrayItLi768EE4SizeEv(void);
void _ZN5ArrayItLi768EE2AtEi(void);
void _ZNK5ArrayItLi768EE2AtEi(void);
void _ZNK5ArrayItLi768EE6OffsetEv(void);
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
void ScreenBuf_Dtor(void);
void ScreenBuf_DeletingDtor(void);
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
void _ZN11ClosingFileD1Ev(void);
void _ZN11ClosingFileD0Ev(void);
void _ZN2vt15PureVirtualBaseD1Ev(void);
void _ZN2vt15PureVirtualBaseD0Ev(void);
void BufRectSrc_Dtor(void);
void BufRectSrc_DeletingDtor(void);
void BufRect_Index(void);
void BufRectDst_Dtor(void);
void BufRectDst_DeletingDtor(void);
void ArrayU16x6_Dtor(void);
void ArrayU16x6_DeletingDtor(void);
void ArrayU16x9_Dtor(void);
void ArrayU16x9_DeletingDtor(void);
void ArrayU16x768_Dtor(void);
void ArrayU16x768_DeletingDtor(void);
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
void Vt02174c8c_Dtor(void);
void Vt02174c8c_DeletingDtor(void);
void SizeBase_VDtor(void);
void SizeBase_DeletingDtor(void);
void RectObj_Dtor(void);
void RectObj_DeletingDtor(void);
void BufRect_Dtor(void);
void BufRect_DeletingDtor(void);
extern char s_Txt_SpriteMapScreen_Init_0_4[];
#pragma explicit_zero_data on
const char *s_SpriteMapScreen_Init_0[] = {
                    (const char *)0xffff0000,                        (const char *)0x2,
                           (const char *)0x4,                                     NULL,
              s_Txt_SpriteMapScreen_Init_0_4,                                     NULL,
                                        NULL,         (const char *)HeapArrayChar_Dtor,
    (const char *)HeapArrayChar_DeletingDtor,        (const char *)HeapArrayChar_Begin,
      (const char *)HeapArrayChar_BeginConst,          (const char *)HeapArrayChar_End,
        (const char *)HeapArrayChar_EndConst,         (const char *)HeapArrayChar_Size,
              (const char *)HeapArrayChar_At,      (const char *)HeapArrayChar_AtConst,
          (const char *)HeapArrayChar_Offset,                                     NULL,
                                        NULL,            (const char *)IArrayChar_Dtor,
       (const char *)IArrayChar_DeletingDtor,                                     NULL,
                                        NULL,                                     NULL,
                                        NULL,                                     NULL,
                                        NULL,                                     NULL,
                                        NULL,                                     NULL,
                                        NULL,         (const char *)_ZN2vt7U16Buf6D1Ev,
            (const char *)_ZN2vt7U16Buf6D0Ev,       (const char *)_ZN2vt7U16Buf63PtrEi,
         (const char *)_ZNK2vt7U16Buf63PtrEi,      (const char *)_ZN2vt7U16Buf64DataEv,
        (const char *)_ZNK2vt7U16Buf64DataEv, (const char *)_ZNK2vt7U16Buf68ByteSizeEv,
                                        NULL,                                     NULL,
      (const char *)_ZThn12_N2vt7U16Buf6D1Ev,   (const char *)_ZThn12_N2vt7U16Buf6D0Ev,
      (const char *)_ZN5ArrayItLi6EE5BeginEv,  (const char *)_ZNK5ArrayItLi6EE5BeginEv,
        (const char *)_ZN5ArrayItLi6EE3EndEv,    (const char *)_ZNK5ArrayItLi6EE3EndEv,
      (const char *)_ZNK5ArrayItLi6EE4SizeEv,      (const char *)_ZN5ArrayItLi6EE2AtEi,
        (const char *)_ZNK5ArrayItLi6EE2AtEi, (const char *)_ZNK5ArrayItLi6EE6OffsetEv,
                                        NULL,                                     NULL,
            (const char *)_ZN2vt7U16Buf9D1Ev,         (const char *)_ZN2vt7U16Buf9D0Ev,
          (const char *)_ZN2vt7U16Buf93PtrEi,      (const char *)_ZNK2vt7U16Buf93PtrEi,
         (const char *)_ZN2vt7U16Buf94DataEv,     (const char *)_ZNK2vt7U16Buf94DataEv,
    (const char *)_ZNK2vt7U16Buf98ByteSizeEv,                                     NULL,
                                        NULL,   (const char *)_ZThn12_N2vt7U16Buf9D1Ev,
      (const char *)_ZThn12_N2vt7U16Buf9D0Ev,   (const char *)_ZN5ArrayItLi9EE5BeginEv,
     (const char *)_ZNK5ArrayItLi9EE5BeginEv,     (const char *)_ZN5ArrayItLi9EE3EndEv,
       (const char *)_ZNK5ArrayItLi9EE3EndEv,   (const char *)_ZNK5ArrayItLi9EE4SizeEv,
         (const char *)_ZN5ArrayItLi9EE2AtEi,     (const char *)_ZNK5ArrayItLi9EE2AtEi,
    (const char *)_ZNK5ArrayItLi9EE6OffsetEv,                                     NULL,
                                        NULL,
};
void *vtbl_SpriteMapScreen[] = {
    (void *)SpriteMapScreen_Dtor, (void *)SpriteMapScreen_Delete, (void *)SpriteMapScreen_Update,
    (void *)SpriteMapScreen_Draw, (void *)SpriteMapScreen_DrawMain, (void *)SpriteMapScreen_Load,
    (void *)SpriteMapScreen_ChangeState, (void *)State_DefaultOnNewDay, (void *)State_DefaultVfunc20,
    (void *)State_DefaultVfunc24, (void *)TalkState_OnMessage, NULL,
    NULL, (void *)StateMsg_Dtor, (void *)StateMsg_DeletingDtor,
    NULL, NULL, (void *)_ZN2vt9U16Buf768D1Ev,
    (void *)_ZN2vt9U16Buf768D0Ev, (void *)_ZN2vt9U16Buf7683PtrEi, (void *)_ZNK2vt9U16Buf7683PtrEi,
    (void *)_ZN2vt9U16Buf7684DataEv, (void *)_ZNK2vt9U16Buf7684DataEv, (void *)_ZNK2vt9U16Buf7688ByteSizeEv,
    NULL, NULL, (void *)_ZThn12_N2vt9U16Buf768D1Ev,
    (void *)_ZThn12_N2vt9U16Buf768D0Ev, (void *)_ZN5ArrayItLi768EE5BeginEv, (void *)_ZNK5ArrayItLi768EE5BeginEv,
    (void *)_ZN5ArrayItLi768EE3EndEv, (void *)_ZNK5ArrayItLi768EE3EndEv, (void *)_ZNK5ArrayItLi768EE4SizeEv,
    (void *)_ZN5ArrayItLi768EE2AtEi, (void *)_ZNK5ArrayItLi768EE2AtEi, (void *)_ZNK5ArrayItLi768EE6OffsetEv,
    NULL, NULL, (void *)ConsObj_Dtor,
    (void *)ConsObj_DeletingDtor, NULL, NULL,
    (void *)_ZN12UiButtonBaseD1Ev, (void *)_ZN12UiButtonBaseD0Ev, (void *)_ZN12UiButtonBase4DrawEv,
    (void *)_ZN12UiButtonBase6UpdateEv, (void *)_ZN12UiButtonBase7VFunc10Ev, NULL,
    NULL, (void *)_ZThn48_N12UiButtonBaseD1Ev, (void *)_ZThn48_N12UiButtonBaseD0Ev,
    NULL, NULL, (void *)_ZN11UiTouchBaseD1Ev,
    (void *)_ZN11UiTouchBaseD0Ev, NULL, NULL,
    (void *)ScreenBuf_Dtor, (void *)ScreenBuf_DeletingDtor, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    (void *)HeapArrayU8_Dtor, (void *)HeapArrayU8_DeletingDtor, (void *)HeapArrayU8_Begin,
    (void *)HeapArrayU8_BeginConst, (void *)HeapArrayU8_End, (void *)HeapArrayU8_EndConst,
    (void *)HeapArrayU8_Size, (void *)HeapArrayU8_At, (void *)HeapArrayU8_AtConst,
    (void *)HeapArrayU8_Offset, NULL, NULL,
    (void *)_ZN11ClosingFileD1Ev, (void *)_ZN11ClosingFileD0Ev, NULL,
    NULL, (void *)_ZN2vt15PureVirtualBaseD1Ev, (void *)_ZN2vt15PureVirtualBaseD0Ev,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    (void *)BufRectSrc_Dtor, (void *)BufRectSrc_DeletingDtor, (void *)BufRect_Index,
    NULL, NULL, (void *)BufRectDst_Dtor,
    (void *)BufRectDst_DeletingDtor, (void *)BufRect_Index, NULL,
    NULL, (void *)ArrayU16x6_Dtor, (void *)ArrayU16x6_DeletingDtor,
    (void *)_ZN5ArrayItLi6EE5BeginEv, (void *)_ZNK5ArrayItLi6EE5BeginEv, (void *)_ZN5ArrayItLi6EE3EndEv,
    (void *)_ZNK5ArrayItLi6EE3EndEv, (void *)_ZNK5ArrayItLi6EE4SizeEv, (void *)_ZN5ArrayItLi6EE2AtEi,
    (void *)_ZNK5ArrayItLi6EE2AtEi, (void *)_ZNK5ArrayItLi6EE6OffsetEv, NULL,
    NULL, (void *)ArrayU16x9_Dtor, (void *)ArrayU16x9_DeletingDtor,
    (void *)_ZN5ArrayItLi9EE5BeginEv, (void *)_ZNK5ArrayItLi9EE5BeginEv, (void *)_ZN5ArrayItLi9EE3EndEv,
    (void *)_ZNK5ArrayItLi9EE3EndEv, (void *)_ZNK5ArrayItLi9EE4SizeEv, (void *)_ZN5ArrayItLi9EE2AtEi,
    (void *)_ZNK5ArrayItLi9EE2AtEi, (void *)_ZNK5ArrayItLi9EE6OffsetEv, NULL,
    NULL, (void *)ArrayU16x768_Dtor, (void *)ArrayU16x768_DeletingDtor,
    (void *)_ZN5ArrayItLi768EE5BeginEv, (void *)_ZNK5ArrayItLi768EE5BeginEv, (void *)_ZN5ArrayItLi768EE3EndEv,
    (void *)_ZNK5ArrayItLi768EE3EndEv, (void *)_ZNK5ArrayItLi768EE4SizeEv, (void *)_ZN5ArrayItLi768EE2AtEi,
    (void *)_ZNK5ArrayItLi768EE2AtEi, (void *)_ZNK5ArrayItLi768EE6OffsetEv, NULL,
    NULL, (void *)HeapArrayU16_Dtor, (void *)HeapArrayU16_DeletingDtor,
    (void *)_ZN9HeapArrayItE5BeginEv, (void *)_ZNK9HeapArrayItE5BeginEv, (void *)_ZN9HeapArrayItE3EndEv,
    (void *)_ZNK9HeapArrayItE3EndEv, (void *)_ZNK9HeapArrayItE4SizeEv, (void *)_ZN9HeapArrayItE2AtEi,
    (void *)_ZNK9HeapArrayItE2AtEi, (void *)_ZNK9HeapArrayItE6OffsetEv, NULL,
    NULL, (void *)Vt02174c8c_Dtor, (void *)Vt02174c8c_DeletingDtor,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, (void *)SizeBase_VDtor, (void *)SizeBase_DeletingDtor,
    NULL, NULL, NULL,
    NULL, (void *)RectObj_Dtor, (void *)RectObj_DeletingDtor,
    (void *)0x1, NULL, NULL,
    NULL, NULL, (void *)BufRect_Dtor,
    (void *)BufRect_DeletingDtor, (void *)BufRect_Index,
};
char s_Txt_SpriteMapScreen_Init_0_4[] = "/console/wholemap.bin";
u32 g_ChosenMapCount[1];
u32 g_ChosenMaps[3];
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
