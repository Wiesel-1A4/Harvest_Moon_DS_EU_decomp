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
extern char s_BuildPlacement_Construct_FR[];
extern char s_WholeMap_Construct_1[];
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
        GX_LoadBG3Char(s_BuildPlacement_Construct_FR - 0x4a0, 0, s_TabTiles_FR - s_TabTiles);
    } else {
        GX_LoadBG3Char(s_TabTiles, 0, s_TabTiles_FR - s_TabTiles);
    }
    U16BUF_COPY(s_BuildPlacement_Construct_FR, self->screen2514);
    U16BUF_COPY(s_WholeMap_Construct_1, self->screen2B24);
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
