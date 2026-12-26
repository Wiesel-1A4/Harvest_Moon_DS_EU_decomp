#include "game/TalkState.h"
#include "game/MinMax.h"
#include "game/ListState.h"
#include "game/GameData.h"
#include "game/npc.h"
#include "game/U16Buf.h"
#include "game/FieldScene.h"
#include "game/data_table.h"

typedef Array<u8, 0xF00> ByteArrayF00;

/* {first, end} index range (table s_DvdCategoryRanges: 18 categories). */
struct U16Range {
    u16 start;
    u16 end;
};

/*
 * State 0x71 (constructor DvdList_Construct, vtable vtbl_DvdList = {D1 DvdList_Dtor, D0 DvdList_DeletingDtor,
 * DvdList_Update, DvdList_Draw, State default, DvdList_Load, DvdList_PostVBlank, State defaults,
 * FieldStateBase_OnMessage}): a list of 18 categories whose entries are unlocked by the flags
 * 0x47 + s_DvdCategoryRanges[category] (GameFlag_Test). Derived from the field-state base.
 * Only used fields are named.
 */
struct DvdList {
    void *vtable;            /* 0x0000 */
    int id;                  /* 0x0004: 0x71 */
    StateMachine *owner;     /* 0x0008 */
    u8 unkC[0xC];            /* 0x000C: field-state base object (vtable vtbl_BottomWindow) */
    u8 unk18[0xC];           /* 0x0018 */
    u8 unk24[0x1D80];        /* 0x0024 */
    ConsObj cells;       /* 0x1DA4 */
    u8 button[0x40];         /* 0x1DB0: button (ctor UiButtonSprite_Construct) */
    u8 done;                 /* 0x1DF0 */
    u8 pad1DF1[3];
    int category;            /* 0x1DF4: -1 = category list */
    int entry;               /* 0x1DF8: selected entry */
    int selected;            /* 0x1DFC: highlighted row, -1 = none */
    ListEntry entries[120];  /* 0x1E00 */
    u16 count;               /* 0x1FE0 */
    u16 unk1FE2;             /* 0x1FE2: first character slot of the text rows */
    u8 screen[0xC];          /* 0x1FE4: screen buffer (vtable _ZTVN2vt9U16Buf768E) */
    u8 screenArr[0x604];     /* 0x1FF0: its Array<u16, 768> */
    TextWindow window;       /* 0x25F4 */
    TextRenderer text2BCC;   /* 0x2BCC */
    u16 mode;                /* 0x2BFC: 1 = category list */
    u16 pad2BFE;
    ConsMsgObj msg2C00;        /* 0x2C00 */
    ConsMsgObj msg2C08;        /* 0x2C08 */
    u16 title;               /* 0x2C10: s_DvdCategoryTitles[category] */
    u16 textIndex;           /* 0x2C12: string index in msg2C08 */
    u8 skipTitle;            /* 0x2C14: the message file starts with a title string */
    u8 pad2C15[3];
    Array<u8, 0xF00> text;   /* 0x2C18 */
    const char *lines[120];  /* 0x3B1C */
    int lineCount;           /* 0x3CFC */
    u8 unk3D00;              /* 0x3D00 */
    u8 pad3D01[3];
    int categoryScrollY;     /* 0x3D04 */
    int categorySelected;    /* 0x3D08 */
    int entryScrollY;        /* 0x3D0C */
    int entrySelected;       /* 0x3D10 */
};

/* Virtual slots of the back button (declared for the calls only). */
class DvdButtonV {
public:
    virtual ~DvdButtonV();
    virtual void Draw();     /* slot 2 (0x08) */
    virtual BOOL Update();   /* slot 3 (0x0C) */
};

TS_ASSERT_OFFSET(DvdList, cells, 0x1DA4);
TS_ASSERT_OFFSET(DvdList, entries, 0x1E00);
TS_ASSERT_OFFSET(DvdList, screen, 0x1FE4);
TS_ASSERT_OFFSET(DvdList, window, 0x25F4);
TS_ASSERT_OFFSET(DvdList, text2BCC, 0x2BCC);
TS_ASSERT_OFFSET(DvdList, msg2C00, 0x2C00);
TS_ASSERT_OFFSET(DvdList, text, 0x2C18);
TS_ASSERT_OFFSET(DvdList, unk3D00, 0x3D00);

extern "C" char vtbl_RectObj[];

/* Touch button (UiButton in game/UiScreen.h, not included here: its prototypes differ). */
struct DbTouch {
    void *vtable;  /* 0x0 */
    s16 x;         /* 0x4 */
    s16 y;         /* 0x6 */
    s16 w;         /* 0x8 */
    s16 h;         /* 0xA */
    int state;     /* 0xC */
};
struct DbButton {
    void *vtable;   /* 0x00 */
    int x;          /* 0x04: 24.8 fixed point */
    int y;          /* 0x08 */
    u8 unkC[0x24];  /* 0x0C */
    DbTouch touch;  /* 0x30 */
};

extern "C" {

extern const u16 s_DvdCategoryTitles[];
extern const U16Range s_DvdCategoryRanges[];
extern char s_DvdCategoryTvIds[];
extern char s_WindowFrameTemplates[];
extern char vtbl_State[];
extern char vtbl_HeapArrayU8[];
extern char vtbl_BottomWindow[];
extern char vtbl_ConsObj[];
extern char _ZTV12UiButtonBase[];
extern char _ZTV11UiTouchBase[];
extern char vtbl_StateMsg[];
extern char _ZTVN2vt9U16Buf768E[];
extern char vtbl_LocalU16Buffer[];
extern char vtbl_RectObj[];
extern char vtbl_DvdList[];
extern char vtbl_ArrayU8xF00[];
extern char s_Txt_DvdList_ShowCategories_FR[];
extern char s_Txt_DvdList_ShowCategories_DE[];
extern char s_Txt_DvdList_ShowCategories_IT[];
extern char s_Txt_DvdList_ShowCategories_ES[];
extern char s_Txt_DvdList_ShowCategories_EN[];
extern char _ZTV13UiTouchButton[];
extern char vtbl_FieldStateBase[];
extern u32 g_VramFreeOffset;
extern TextStyle g_TextStyle;
extern TextStyle g_TextStyle2;
extern GameData *g_GameData;
extern volatile u8 g_TouchFlags;
extern volatile u16 g_KeysPressed;
extern volatile u16 g_TouchY;
extern volatile u16 g_KeysRepeated;
extern volatile u16 g_TouchX;
extern char g_SubOamBuffer[];
int StateMachine_ChangeState(StateMachine *self, int id, StateArg *arg, int arg4);
void State_Dtor(void *self);
void IArrayU16_DtorBody(void *self);
void SizeBase_Dtor(void *self);
void SizeBase_Construct(void *self, int width, int height);
void *ArrayU16x768_Construct(void *self);
void HeapArrayU16_Dtor2(void *self);
void TalkWindow_LoadBackground(int index, int palette, int mainScreen);
BOOL DvdList_CategoryInput(DvdList *self);
void DvdList_ShowCategories(DvdList *self);
void DvdList_ShowEntries(DvdList *self);
void DvdList_OpenEntry(DvdList *self);
void DvdList_ResetSubBg0(DvdList *self);
void DvdList_Highlight(DvdList *self, int sel);
void DvdList_Select(DvdList *self, int sel);
void DvdList_DrawLines(DvdList *self, int start);
void DvdList_OnScrollUp(DvdList *self);
void DvdList_OnScrollDown(DvdList *self);
void DvdList_AddEntry(DvdList *self, int id);
void DvdList_CollectCategories(DvdList *self);
void DvdList_CollectEntries(DvdList *self);
BOOL TouchArea_IsPressedRepeat(void *touch);
void *UiButtonSprite_Construct(void *self);
int State_GetReturnState(int);
void CellSprite_LoadCells(void *self, void *cells, int);
void *BottomWindow_Construct(void *self);
void BottomWindow_DestroyMode(void *self);
int BottomWindow_Update(void *self);
void BottomWindow_Draw(void *self);
void BottomWindow_LoadScreen(void *self);
void BottomWindow_ModeVfunc14(void *self);
void SubScreen_InitDisplay(void);
void Oam_SetDefaultAffine(void *);
void TextRenderer_Construct(void *self, int a1);
void TextRenderer_SetArea0Chr(TextRenderer *self, u16);
void TextRenderer_SetArea1Chr(TextRenderer *self, u16);
void TextRenderer_UseArea0(TextRenderer *self);
void TextRenderer_UseArea1(TextRenderer *self);
void TextRenderer_Print(TextRenderer *self, void *screen, int x, int y, const char *text);
void TextRenderer_PrintAt(void *self, u16 chr, void *win, int x, int y, const char *text);
void ScreenBuf_Load(void *buf, void (*load)(const void *, u32, u32), int offset);
void ScreenBuf_SetPalette(void *win, int x, int y, int w, int h, int pal);
void TextWindow_Construct(void *self, int a1);
void TextWindow_Setup(void *win, int x, int y, int w, int h, int rows);
void TextWindow_InitFrame(void *win, int);
void TextWindow_FillFrame(void *win, u16 *screen, int);
void TextWindow_SetScrollSpeed(void *win, int, int);
void TextWindow_ScrollTo(void *win, int y);
void TextWindow_Update(TextWindow *self, int a1);
void TextWindow_Draw(void *self, int);
void TextWindow_LoadVram(void *self);
void TextWindow_SetFramePalette(void *win, int x, int y, int w, int h, int pal);
BOOL GameFlag_Test(int flag);
void Fade_Start(int, int, int);
int Fade_IsActive(int);
void _ZdlPv(void *p);
void _ZdaPv(void *p);
int Sound_PlaySeq(int se, int a1);
void MapTv_Load(MapObj1C *self, int id);
void MapTv_Release(MapObj1C *self);
Map *FieldScene_GetMap(FieldScene *scene, int which);
void GXS_LoadBG0Scr(const void *src, u32 offset, u32 size);
void MIi_CpuCopyFast(const void *src, void *dst, u32 size);

#define REG_DB_BG0CNT (*(vu16 *)0x04001008)

/* Inlined destructor chain of state 0x71 (members, field-state base, State). */
static inline void DvdList_DestroyInline(DvdList *self) {
    self->msg2C08.vtable = vtbl_ConsMsg;
    ConsMsg_Free(&self->msg2C08);
    self->msg2C00.vtable = vtbl_ConsMsg;
    ConsMsg_Free(&self->msg2C00);
    *(void **)&self->text2BCC.buf = vtbl_HeapArrayU8;
    if (!self->text2BCC.buf.Offset()) {
        _ZdaPv(self->text2BCC.buf.data);
        self->text2BCC.buf.count = 0;
    }
    HeapArrayU16_Dtor2(&self->window.frame.arr);
    SizeBase_Dtor(&self->window.frame);
    HeapArrayU16_Dtor2(&self->window.screen.arr);
    SizeBase_Dtor(&self->window.screen);
    IArrayU16_DtorBody(self->screenArr);
    SizeBase_Dtor(self->screen);
    self->cells.vtable = vtbl_ConsObj;
    ConsObj_Free(&self->cells);
    self->vtable = vtbl_FieldStateBase;
    BottomWindow_ChangeMode((BottomWindow *)self->unkC, 0, WindowNoneMsg());
    *(void **)self->unkC = vtbl_BottomWindow;
    BottomWindow_DestroyMode(self->unkC);
    IArrayU16_DtorBody(self->unk24);
    SizeBase_Dtor(self->unk18);
    State_Dtor(self);
}


}  // extern "C"
namespace dcret {
extern "C" TextRenderer *TextWindow_Construct(void *self, int a1);
extern "C" TextRenderer *TextRenderer_Construct(void *self, int a1);
extern "C" TextRenderer *ConsMsg_Init(ConsMsgObj *msg);
}
extern "C" {
// 0x0200ed68
/* State 0x71 constructor; the dcret:: class-pointer return views move the 100-pcode block split to the ROM's place (scheduling.md [DR3]). */
DvdList *DvdList_Construct(DvdList *self, StateMachine *owner) {
    self->vtable = vtbl_State;
    self->id = 0x71;
    self->owner = owner;
    self->vtable = vtbl_FieldStateBase;
    BottomWindow_Construct(self->unkC);
    self->vtable = vtbl_DvdList;
    ConsObj_Construct(&self->cells);
    {
        DbButton *p = (DbButton *)self->button;
        UiButtonSprite_Construct(p);
        p->touch.vtable = (_ZTV11UiTouchBase + 0x8);
        p->touch.x = 0;
        p->touch.y = 0;
        p->touch.w = 0;
        p->touch.h = 0;
        p->touch.state = 0;
        *(void **)self->button = (_ZTV12UiButtonBase + 0x8);
        p->touch.vtable = (_ZTV12UiButtonBase + 0x24);
        *(void **)self->button = (_ZTV13UiTouchButton + 0x8);
        p->touch.vtable = (_ZTV13UiTouchButton + 0x24);
    }
    {
        U16Buf<768> *s = (U16Buf<768> *)self->screen;
        SizeBase_Construct(s, 0x20, 0x18);
        *(void **)self->screen = vtbl_LocalU16Buffer;
        ArrayU16x768_Construct(&s->arr);
        *(void **)self->screen = (_ZTVN2vt9U16Buf768E + 0x8);
        *(void **)&s->arr = (_ZTVN2vt9U16Buf768E + 0x2c);
    }
    dcret::TextWindow_Construct(&self->window, 0);
    dcret::TextRenderer_Construct(&self->text2BCC, 0);
    dcret::ConsMsg_Init(&self->msg2C00);
    ConsMsg_Init(&self->msg2C08);
    *(void **)&self->text = vtbl_ArrayU8xF00;
    SubScreen_InitDisplay();
    u32 size = ((IArray<u16> *)self->screenArr)->Size() * 2;
    MIi_CpuCopyFast(*(void **)(s_WindowFrameTemplates + 4), &((IArray<u16> *)self->screenArr)->At(0), size);
    ConsMsg_LoadBlock(&self->msg2C00, 0, 8);
    ConsObj_Load(&self->cells, 0x12, 0x20, 4, 0);
    CellSprite_LoadCells(self->button, &self->cells, 2);
    ((DbButton *)self->button)->x = 0x1000;
    ((DbButton *)self->button)->y = 0xB400;
    ((DbButton *)self->button)->touch.x = -0x10;
    ((DbButton *)self->button)->touch.y = -0xC;
    ((DbButton *)self->button)->touch.w = 0x20;
    ((DbButton *)self->button)->touch.h = 0x18;
    self->selected = -1;
    self->category = -1;
    self->entry = -1;
    self->mode = 0;
    self->unk3D00 = 0;
    self->done = 0;
    self->categoryScrollY = 0;
    self->categorySelected = -1;
    self->entryScrollY = 0;
    self->entrySelected = -1;
    return self;
}

/* Array<u8, 0xF00> D1 (empty) */
// 0x0200efbc
void *ArrayU8xF00_Dtor(void *self) {
    return self;
}

/* State 0x71 D1 */
// 0x0200efc0
DvdList *DvdList_Dtor(DvdList *self) {
    DvdList_DestroyInline(self);
    return self;
}

/* State 0x71 D0 */
// 0x0200f10c
DvdList *DvdList_DeletingDtor(DvdList *self) {
    DvdList_DestroyInline(self);
    _ZdlPv(self);
    return self;
}

// 0x0200f260
BOOL DvdList_Update(DvdList *self, FieldScene *scene) {
    if (Fade_IsActive(0) != 0) {
        return FALSE;
    }
    ((DvdButtonV *)self->button)->Update();
    if (*(int *)(self->button + 0x3C) == 1 || (g_KeysPressed & 2)) {
        Sound_PlaySeq(0x6d, 2);
        switch (self->mode) {
        case 1:
            self->done = TRUE;
            Fade_Start(6, 0, 0);
            return TRUE;
        case 3:
            self->mode = 0;
            Fade_Start(6, 0, 0);
            return TRUE;
        case 5:
        case 6:
            self->mode = 7;
            StateMachine_Post(self->owner, 0);
            Fade_Start(6, 0, 0);
            return TRUE;
        }
    }
    if (BottomWindow_Update(self->unkC)) {
        return TRUE;
    }
    switch (self->mode) {
    case 0:
        DvdList_ShowCategories(self);
        Fade_Start(1, 0, 0);
        self->unk3D00 = TRUE;
        self->mode++;
        return TRUE;
    case 1:
        if (DvdList_CategoryInput(self)) {
            return TRUE;
        }
        break;
    case 2:
        DvdList_ShowEntries(self);
        Fade_Start(1, 0, 0);
        self->unk3D00 = TRUE;
        self->mode++;
        return TRUE;
    case 3:
        if (DvdList_CategoryInput(self)) {
            return TRUE;
        }
        break;
    case 4:
        DvdList_OpenEntry(self);
        MapTv_Load(&FieldScene_GetMap(scene, 1)->unk1C, ((const u8 *)s_DvdCategoryTvIds)[self->category]);
        Fade_Start(1, 0, 0);
        self->unk3D00 = FALSE;
        self->mode++;
        return TRUE;
    case 5:
        return TRUE;
    case 6:
        Fade_Start(6, 0, 0);
        self->mode++;
        return TRUE;
    case 7:
        DvdList_ResetSubBg0(self);
        MapTv_Release(&FieldScene_GetMap(scene, 1)->unk1C);
        self->mode = 0;
        return TRUE;
    }
    if (self->unk3D00) {
        TextWindow_Update(&self->window, 1);
        if (TouchArea_IsPressedRepeat(&self->window.up.touch)) {
            DvdList_OnScrollUp(self);
        }
        if (TouchArea_IsPressedRepeat(&self->window.down.touch)) {
            DvdList_OnScrollDown(self);
        }
    }
    return FALSE;
}

// 0x0200f5bc
void DvdList_Draw(DvdList *self) {
    Oam_SetDefaultAffine(g_SubOamBuffer);
    BottomWindow_Draw(self->unkC);
    ((ButtonSpriteRawV *)self->button)->vfunc08();
    if (!self->unk3D00) {
        return;
    }
    TextWindow_Draw(&self->window, 1);
}

// 0x0200f610
void DvdList_Load(DvdList *self) {
    BottomWindow_LoadScreen(self->unkC);
    if (!self->unk3D00) {
        return;
    }
    ScreenBuf_Load(self->screen, GXS_LoadBG0Scr, 0);
    TextWindow_LoadVram(&self->window);
}

// 0x0200f658
void DvdList_PostVBlank(DvdList *self) {
    if (Fade_IsActive(0) != 0) {
        return;
    }
    if (self->done) {
        int next = State_GetReturnState(self->owner->prevState);
        StateArg arg;
        arg.unk0 = 0;
        StateMachine_ChangeState(self->owner, next, &arg, 0);
        return;
    }
    BottomWindow_ModeVfunc14(self->unkC);
}

/* Input in the category list: touch a row or move with up/down and confirm with A. */
// 0x0200f6c4
BOOL DvdList_CategoryInput(DvdList *self) {
    int scroll = self->window.scrollY;
    int top = scroll >> 4;
    if (g_TouchFlags & 8) {
        int x = g_TouchX >> 3;
        if (x >= 4 && x < 0x1c) {
            u32 row = ((g_TouchY >> 3) - 5) >> 1;
            if (row < 9 && row < self->count) {
                DvdList_Select(self, top + row);
                Fade_Start(6, 0, 0);
                self->mode++;
                self->entry = 0;
                self->mode = 4;
                return TRUE;
            }
        }
    } else {
        u16 trg = g_KeysPressed;
        u16 keys = trg | g_KeysRepeated;
        if (keys & 0x40) {
            if (self->selected == -1) {
                DvdList_Highlight(self, top);
            } else if (self->selected > 0) {
                if (self->selected <= top) {
                    TextWindow_ScrollTo(&self->window, scroll - 16);
                    DvdList_OnScrollUp(self);
                }
                DvdList_Highlight(self, self->selected - 1);
            }
            return TRUE;
        }
        if (keys & 0x80) {
            if (self->selected == -1) {
                DvdList_Highlight(self, top);
            } else if (self->selected < self->count - 1) {
                if (top + 7 < self->selected) {
                    TextWindow_ScrollTo(&self->window, scroll + 16);
                    DvdList_OnScrollDown(self);
                }
                DvdList_Highlight(self, self->selected + 1);
            }
            return TRUE;
        }
        if (trg & 1) {
            if (self->selected != -1) {
                DvdList_Select(self, self->selected);
                Fade_Start(6, 0, 0);
                self->entry = 0;
                self->mode = 4;
                return TRUE;
            }
        }
    }
    return FALSE;
}

/* Shows the category list (names, title in the game language, saved scroll and selection). */
// 0x0200f8d0
void DvdList_ShowCategories(DvdList *self) {
    DvdList_CollectCategories(self);
    int i;
    for (i = 0; i < self->count; i++) {
        self->lines[i] = ConsMsg_Get(&self->msg2C00, self->entries[i].id);
    }
    self->lineCount = self->count;
    int rows = self->lineCount * 2 + 2;
    if (rows <= 0x14) {
        rows = 0x14;
    }
    TextWindow_Setup(&self->window, 4, 4, 0x1c, 0x14, rows);
    TextWindow_InitFrame(&self->window, 1);
    TextWindow_FillFrame(&self->window, &((IArray<u16> *)self->screenArr)->At(0), 1);
    TextWindow_SetScrollSpeed(&self->window, 0x10, 0);
    TextWindow_ScrollTo(&self->window, self->categoryScrollY);
    u32 chr = g_VramFreeOffset >> 5;
    TextRenderer_SetArea0Chr(&self->text2BCC, chr);
    TextRenderer_SetArea1Chr(&self->text2BCC, chr);
    TextRenderer_UseArea0(&self->text2BCC);
    self->text2BCC.SetStyle(g_TextStyle2);
    u8 lang = g_GameData->language;
    if (lang == 2) {
        TextRenderer_Print(&self->text2BCC, self->screen, 5, 1, s_Txt_DvdList_ShowCategories_FR);
    } else if (lang == 3) {
        TextRenderer_Print(&self->text2BCC, self->screen, 5, 1, s_Txt_DvdList_ShowCategories_DE);
    } else if (lang == 4) {
        TextRenderer_Print(&self->text2BCC, self->screen, 5, 1, s_Txt_DvdList_ShowCategories_IT);
    } else if (lang == 5) {
        TextRenderer_Print(&self->text2BCC, self->screen, 5, 1, s_Txt_DvdList_ShowCategories_ES);
    } else if (lang == 1) {
        TextRenderer_Print(&self->text2BCC, self->screen, 5, 1, s_Txt_DvdList_ShowCategories_EN);
    }
    TextRenderer_UseArea1(&self->text2BCC);
    self->text2BCC.SetStyle(g_TextStyle);
    self->unk1FE2 = self->text2BCC.chr;
    DvdList_DrawLines(self, (self->categoryScrollY - 8) / 16);
    self->selected = self->categorySelected;
    if (self->selected == -1) {
        return;
    }
    ScreenBuf_SetPalette(&self->window, 4, self->selected * 2 + 1, 0x1b, 2, 1);
    TextWindow_SetFramePalette(&self->window, 4, self->selected * 2 + 1, 0x1b, 2, 1);
}

/*
 * Shows the entry list of the current category. TextRenderer_UseArea1 seen as returning its renderer
 * (+1 result-copy pcode) moves the 100-pcode block split (scheduling.md [SH2]) between word 0 and
 * word 1 of the second SetStyle copy, as in the ROM (was 93.3 %: word 0 in r7, word 1 stored first).
 */
}  // extern "C"
namespace dlview {
extern "C" TextRenderer *TextRenderer_UseArea1(TextRenderer *self);
}
extern "C" {
// 0x0200fc74
void DvdList_ShowEntries(DvdList *self) {
    DvdList_CollectEntries(self);
    int i;
    for (i = 0; i < self->count; i++) {
        self->lines[i] = ConsMsg_Get(&self->msg2C00, self->title + self->entries[i].id);
    }
    self->lineCount = self->count;
    int rows = self->lineCount * 2 + 2;
    if (rows <= 0x14) {
        rows = 0x14;
    }
    TextWindow_Setup(&self->window, 4, 4, 0x1c, 0x14, rows);
    TextWindow_InitFrame(&self->window, 1);
    TextWindow_FillFrame(&self->window, &((IArray<u16> *)self->screenArr)->At(0), 1);
    TextWindow_SetScrollSpeed(&self->window, 0x10, 0);
    TextWindow_ScrollTo(&self->window, self->entryScrollY);
    u32 chr = g_VramFreeOffset >> 5;
    TextRenderer_SetArea0Chr(&self->text2BCC, chr);
    TextRenderer_SetArea1Chr(&self->text2BCC, chr);
    TextRenderer_UseArea0(&self->text2BCC);
    self->text2BCC.SetStyle(g_TextStyle2);
    const char *s = ConsMsg_Get(&self->msg2C00, self->category);
    TextRenderer_Print(&self->text2BCC, self->screen, 5, 1, s);
    dlview::TextRenderer_UseArea1(&self->text2BCC);
    self->text2BCC.SetStyle(g_TextStyle);
    self->unk1FE2 = self->text2BCC.chr;
    DvdList_DrawLines(self, (self->entryScrollY - 8) / 16);
    self->selected = self->entrySelected;
    if (self->selected == -1) {
        return;
    }
    ScreenBuf_SetPalette(&self->window, 4, self->selected * 2 + 1, 0x1b, 2, 1);
    TextWindow_SetFramePalette(&self->window, 4, self->selected * 2 + 1, 0x1b, 2, 1);
}


/* Opens the text of the selected entry: message file per category (some split in parts). */
// 0x0200ff44
void DvdList_OpenEntry(DvdList *self) {
    REG_DB_BG0CNT = (REG_DB_BG0CNT & 0x43) | 0x10;
    REG_DB_BG0CNT = (REG_DB_BG0CNT & ~3) | 1;
    TalkWindow_LoadBackground(0x30, 4, 0);
    self->skipTitle = 0;
    int file;
    int entry = self->entry;
    switch (self->category) {
    case 0:
        file = 0;
        break;
    case 1:
        file = 1;
        self->skipTitle = 1;
        break;
    case 2:
        self->skipTitle = 1;
        file = 2;
        break;
    case 3:
        file = 3;
        break;
    case 4:
        file = 4;
        break;
    case 5:
        if (entry < 0x18) {
            file = 5;
        } else {
            entry -= 0x18;
            file = 6;
        }
        break;
    case 6:
        file = 7;
        break;
    case 7:
        self->skipTitle = 1;
        file = 8;
        break;
    case 8:
        file = 9;
        break;
    case 9:
        file = 10;
        break;
    case 10:
        file = 11;
        break;
    case 11:
        file = 12;
        break;
    case 12:
        file = 13;
        break;
    case 13:
        file = 14;
        break;
    case 14:
        file = 15;
        break;
    case 15:
        if (entry < 0x28) {
            file = 0x10;
        } else if (entry < 0x50) {
            entry -= 0x28;
            file = 0x11;
        } else {
            entry -= 0x50;
            file = 0x12;
        }
        break;
    case 16:
        self->skipTitle = 1;
        if (entry < 0x28) {
            file = 0x13;
        } else if (entry < 0x50) {
            entry -= 0x28;
            file = 0x14;
        } else {
            entry -= 0x50;
            file = 0x15;
        }
        break;
    case 17:
        self->skipTitle = 1;
        if (entry < 0x28) {
            file = 0x16;
        } else if (entry < 0x50) {
            entry -= 0x28;
            file = 0x17;
        } else {
            entry -= 0x50;
            file = 0x18;
        }
        break;
    }
    ConsMsg_LoadBlock(&self->msg2C08, 2, file);
    if (self->skipTitle) {
        entry++;
    }
    self->textIndex = entry;
}

/* Sub BG0: character base 1, priority 3. */
// 0x02010130
void DvdList_ResetSubBg0(DvdList *self) {
    REG_DB_BG0CNT = (REG_DB_BG0CNT & 0x43) | 4;
    REG_DB_BG0CNT = (REG_DB_BG0CNT & ~3) | 3;
}

/* Moves the highlight to row `sel` (-1 = none). */
// 0x0201015c
void DvdList_Highlight(DvdList *self, int sel) {
    if (self->selected != -1) {
        ScreenBuf_SetPalette(&self->window, 4, self->selected * 2 + 1, 0x1b, 2, 0);
        TextWindow_SetFramePalette(&self->window, 4, self->selected * 2 + 1, 0x1b, 2, 0);
    }
    self->selected = sel;
    if (sel == -1) {
        return;
    }
    ScreenBuf_SetPalette(&self->window, 4, sel * 2 + 1, 0x1b, 2, 1);
    TextWindow_SetFramePalette(&self->window, 4, self->selected * 2 + 1, 0x1b, 2, 1);
}

/* Selects row `sel`: a category in the category list, else an entry; remembers the position. */
// 0x02010260
void DvdList_Select(DvdList *self, int sel) {
    DvdList_Highlight(self, sel);
    if (self->mode == 1) {
        u16 id = self->entries[sel].id;
        if (id != self->category) {
            self->category = id;
            self->entryScrollY = 0;
            self->entrySelected = -1;
        }
        self->categoryScrollY = self->window.scrollY;
        self->categorySelected = self->selected;
        return;
    }
    self->entry = self->entries[sel].id;
    self->entryScrollY = self->window.scrollY;
    self->entrySelected = self->selected;
}

// 0x020102fc
void DvdList_DrawLines(DvdList *self, int start) {
    int i;
    int y;
    int n = self->lineCount >= 12 ? 12 : self->lineCount;
    for (i = 0; i < n; i++, start++) {
        y = start * 2 + 1;
        if (start >= 0 && start < self->lineCount) {
            TextRenderer_PrintAt(&self->text2BCC, self->unk1FE2 + (start % 12) * 0x38, &self->window, 4, y,
                          self->lines[start]);
        }
    }
}

/* Scrolled up: draw the row that became visible at the top, re-highlight the selection. */
// 0x020103d4
void DvdList_OnScrollUp(DvdList *self) {
    int row = (self->window.scrollY - 8) / 16;
    if (row >= 0) {
        TextRenderer_PrintAt(&self->text2BCC, self->unk1FE2 + (row % 12) * 0x38, &self->window, 4, row * 2 + 1,
                      self->lines[row]);
    }
    if (self->selected == -1) {
        return;
    }
    ScreenBuf_SetPalette(&self->window, 4, self->selected * 2 + 1, 0x1b, 2, 1);
}

/* Scrolled down: draw the row that became visible at the bottom, re-highlight the selection. */
// 0x020104b4
void DvdList_OnScrollDown(DvdList *self) {
    int row = (self->window.scrollY - 8) / 16 + 10;
    if (row < self->lineCount) {
        TextRenderer_PrintAt(&self->text2BCC, self->unk1FE2 + (row % 12) * 0x38, &self->window, 4, row * 2 + 1,
                      self->lines[row]);
    }
    if (self->selected == -1) {
        return;
    }
    ScreenBuf_SetPalette(&self->window, 4, self->selected * 2 + 1, 0x1b, 2, 1);
}

/* Appends an entry to the list. */
// 0x020105a4
void DvdList_AddEntry(DvdList *self, int id) {
    self->entries[self->count].id = id;
    self->count++;
}

/* Lists the categories with at least one unlocked entry. */
// 0x020105c8
void DvdList_CollectCategories(DvdList *self) {
    self->count = 0;
    for (int i = 0; i < 0x12; i++) {
        int end = s_DvdCategoryRanges[i].end;
        for (int j = s_DvdCategoryRanges[i].start; j < end; j++) {
            if (GameFlag_Test(j + 0x47)) {
                DvdList_AddEntry(self, i);
                break;
            }
        }
    }
}

/* Lists the unlocked entries of the current category. */
// 0x02010638
void DvdList_CollectEntries(DvdList *self) {
    self->title = s_DvdCategoryTitles[self->category];
    self->count = 0;
    int start = s_DvdCategoryRanges[self->category].start;
    int n = s_DvdCategoryRanges[self->category].end - start;
    for (int i = 0; i < n; i++) {
        if (GameFlag_Test(start + i + 0x47)) {
            DvdList_AddEntry(self, i);
        }
    }
}

/* Array<u8, 0xF00> D0 */
// 0x020106c8
void *ArrayU8xF00_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

/* Array<u8, 0xF00>::Offset */
// 0x020106dc
int ArrayU8xF00_Offset(const ByteArrayF00 *self) {
    return 0;
}

/* Array<u8, 0xF00>::At const */
// 0x020106e4
const u8 *ArrayU8xF00_AtConst(const ByteArrayF00 *self, int i) {
    return &self->m[i];
}

/* Array<u8, 0xF00>::At */
// 0x020106f0
u8 *ArrayU8xF00_At(ByteArrayF00 *self, int i) {
    return &self->m[i];
}

/* Array<u8, 0xF00>::Size */
// 0x020106fc
int ArrayU8xF00_Size(const ByteArrayF00 *self) {
    return 0xF00;
}

/* Array<u8, 0xF00>::End const */
// 0x02010704
const u8 *ArrayU8xF00_EndConst(const ByteArrayF00 *self) {
    return self->m + 0xF00;
}

/* Array<u8, 0xF00>::End */
// 0x02010710
u8 *ArrayU8xF00_End(ByteArrayF00 *self) {
    return self->m + 0xF00;
}

/* Array<u8, 0xF00>::Begin const */
// 0x0201071c
const u8 *ArrayU8xF00_BeginConst(const ByteArrayF00 *self) {
    return self->m;
}

/* Array<u8, 0xF00>::Begin */
// 0x02010724
u8 *ArrayU8xF00_Begin(ByteArrayF00 *self) {
    return self->m;
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void DvdList_Dtor(void);
void DvdList_DeletingDtor(void);
void DvdList_Update(void);
void DvdList_Draw(void);
void State_DefaultDrawMain(void);
void DvdList_Load(void);
void DvdList_PostVBlank(void);
void State_DefaultOnNewDay(void);
void State_DefaultVfunc20(void);
void State_DefaultVfunc24(void);
void FieldStateBase_OnMessage(void);
void ArrayU8xF00_Dtor(void);
void ArrayU8xF00_DeletingDtor(void);
void ArrayU8xF00_Begin(void);
void ArrayU8xF00_BeginConst(void);
void ArrayU8xF00_End(void);
void ArrayU8xF00_EndConst(void);
void ArrayU8xF00_Size(void);
void ArrayU8xF00_At(void);
void ArrayU8xF00_AtConst(void);
void ArrayU8xF00_Offset(void);
void State_DeletingDtor(void);
void State_DefaultUpdate(void);
void State_DefaultDrawSub(void);
void State_DefaultVBlank(void);
void State_DefaultPostVBlank(void);
void State_DefaultOnMessage(void);
void StateMsg_Dtor(void);
void StateMsg_DeletingDtor(void);
void BottomWindow_Dtor(void);
void BottomWindow_DeletingDtor(void);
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
void WindowModeMsg_Dtor(void);
void WindowModeMsg_DeletingDtor(void);
void ConsMsg_Dtor(void);
void ConsMsg_DeletingDtor(void);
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
void Vt02174868_Dtor(void);
void Vt02174868_DeletingDtor(void);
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
#pragma explicit_zero_data on
/* Per DVD category (18): text id of its title. */
extern const u16 s_DvdCategoryTitles[] = {
     18,  52,  68,  80, 119, 144, 191, 201, 214, 251, 288, 328, 340, 360, 397, 414,
    414, 414,
};
/* Per DVD category: {first, end} of its DVD numbers (owned flag = 0x47 + number). */
extern const U16Range s_DvdCategoryRanges[] = {
    {   0,  34 },
    {  34,  50 },
    {  50,  62 },
    {  62, 101 },
    { 101, 126 },
    { 126, 173 },
    { 173, 183 },
    { 183, 196 },
    { 196, 233 },
    { 233, 270 },
    { 270, 310 },
    { 310, 322 },
    { 322, 342 },
    { 342, 379 },
    { 379, 396 },
    { 396, 516 },
    { 516, 636 },
    { 636, 756 },
};
/* Per DVD category: value given to MapTv_Load for the TV on the map (18 used). */
extern const U8Table<20> s_DvdCategoryTvIds = { {
     7, 12,  3,  8,  9,  4, 15, 18,  2,  2, 13, 14,  5,  4,  2, 16,
     1, 17,  0,  0,
} };
u32 data_02175e34[] = {
    0xffff0000, 0x00000000, 0x00000002, 0x00000004, 0x00000000, 0x00000000,
};
void *vtbl_DvdList[] = {
    (void *)DvdList_Dtor, (void *)DvdList_DeletingDtor, (void *)DvdList_Update,
    (void *)DvdList_Draw, (void *)State_DefaultDrawMain, (void *)DvdList_Load,
    (void *)DvdList_PostVBlank, (void *)State_DefaultOnNewDay, (void *)State_DefaultVfunc20,
    (void *)State_DefaultVfunc24, (void *)FieldStateBase_OnMessage, NULL,
    NULL,
};
void *vtbl_ArrayU8xF00[] = {
    (void *)ArrayU8xF00_Dtor, (void *)ArrayU8xF00_DeletingDtor, (void *)ArrayU8xF00_Begin,
    (void *)ArrayU8xF00_BeginConst, (void *)ArrayU8xF00_End, (void *)ArrayU8xF00_EndConst,
    (void *)ArrayU8xF00_Size, (void *)ArrayU8xF00_At, (void *)ArrayU8xF00_AtConst,
    (void *)ArrayU8xF00_Offset, NULL, NULL,
    NULL, (void *)State_DeletingDtor, (void *)State_DefaultUpdate,
    (void *)State_DefaultDrawSub, (void *)State_DefaultDrawMain, (void *)State_DefaultVBlank,
    (void *)State_DefaultPostVBlank, (void *)State_DefaultOnNewDay, (void *)State_DefaultVfunc20,
    (void *)State_DefaultVfunc24, (void *)State_DefaultOnMessage, NULL,
    NULL, (void *)StateMsg_Dtor, (void *)StateMsg_DeletingDtor,
    NULL, NULL, (void *)BottomWindow_Dtor,
    (void *)BottomWindow_DeletingDtor, NULL, NULL,
    (void *)_ZN2vt9U16Buf768D1Ev, (void *)_ZN2vt9U16Buf768D0Ev, (void *)_ZN2vt9U16Buf7683PtrEi,
    (void *)_ZNK2vt9U16Buf7683PtrEi, (void *)_ZN2vt9U16Buf7684DataEv, (void *)_ZNK2vt9U16Buf7684DataEv,
    (void *)_ZNK2vt9U16Buf7688ByteSizeEv, NULL, NULL,
    (void *)_ZThn12_N2vt9U16Buf768D1Ev, (void *)_ZThn12_N2vt9U16Buf768D0Ev, (void *)_ZN5ArrayItLi768EE5BeginEv,
    (void *)_ZNK5ArrayItLi768EE5BeginEv, (void *)_ZN5ArrayItLi768EE3EndEv, (void *)_ZNK5ArrayItLi768EE3EndEv,
    (void *)_ZNK5ArrayItLi768EE4SizeEv, (void *)_ZN5ArrayItLi768EE2AtEi, (void *)_ZNK5ArrayItLi768EE2AtEi,
    (void *)_ZNK5ArrayItLi768EE6OffsetEv, NULL, NULL,
    (void *)WindowModeMsg_Dtor, (void *)WindowModeMsg_DeletingDtor, NULL,
    NULL, (void *)ConsMsg_Dtor, (void *)ConsMsg_DeletingDtor,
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
    (void *)Vt02174868_Dtor, (void *)Vt02174868_DeletingDtor, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    (void *)ArrayU16x768_Dtor, (void *)ArrayU16x768_DeletingDtor, (void *)_ZN5ArrayItLi768EE5BeginEv,
    (void *)_ZNK5ArrayItLi768EE5BeginEv, (void *)_ZN5ArrayItLi768EE3EndEv, (void *)_ZNK5ArrayItLi768EE3EndEv,
    (void *)_ZNK5ArrayItLi768EE4SizeEv, (void *)_ZN5ArrayItLi768EE2AtEi, (void *)_ZNK5ArrayItLi768EE2AtEi,
    (void *)_ZNK5ArrayItLi768EE6OffsetEv, NULL, NULL,
    (void *)HeapArrayU16_Dtor, (void *)HeapArrayU16_DeletingDtor, (void *)_ZN9HeapArrayItE5BeginEv,
    (void *)_ZNK9HeapArrayItE5BeginEv, (void *)_ZN9HeapArrayItE3EndEv, (void *)_ZNK9HeapArrayItE3EndEv,
    (void *)_ZNK9HeapArrayItE4SizeEv, (void *)_ZN9HeapArrayItE2AtEi, (void *)_ZNK9HeapArrayItE2AtEi,
    (void *)_ZNK9HeapArrayItE6OffsetEv, NULL, NULL,
    (void *)Vt02174c8c_Dtor, (void *)Vt02174c8c_DeletingDtor, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    (void *)SizeBase_VDtor, (void *)SizeBase_DeletingDtor, NULL,
    NULL,
};
char s_Txt_DvdList_ShowCategories_FR[] = "Liste de DVD             ";
char s_Txt_DvdList_ShowCategories_DE[] = "DVD-Liste     \x81@\x81@\x81@\x81@\x81@ ";
char s_Txt_DvdList_ShowCategories_IT[] = "Elenco DVD \x81@\x81@\x81@\x81@\x81@\x81@\x81@";
char s_Txt_DvdList_ShowCategories_ES[] = "Lista de DVD \x81@\x81@\x81@\x81@\x81@\x81@";
char s_Txt_DvdList_ShowCategories_EN[] = "DVD List\x81@\x81@\x81@\x81@\x81@\x81@\x81@";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
