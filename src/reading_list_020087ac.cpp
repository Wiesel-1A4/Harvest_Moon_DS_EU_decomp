#include "game/ListState.h"
#include "game/CalendarState.h"

#include "game/UiScreen.h"
#include "game/GameClock.h"
#include "game/GameData.h"
#include "game/MenuState.h"

typedef Array<u8, 12000> ByteArray12000;

/* Members of CalendarState with their real types. */
#define CAL_TEXT(self) ((TextRenderer *)&(self)->buf)
#define CAL_SCREEN(self) (((MenuState *)(self))->screen)
#define CAL_SPR(p) ((UiDrawable *)(p))
#define CAL_BTN(self) ((UiButton *)&(self)->button)
#define CAL_AT(self, off) ((CalendarState *)((u8 *)(self) + (off)))
#define REG_DB_BG1CNT (*(vu16 *)0x0400100a)

/* Day stamp temporary (vtable vtbl_DayStamp) with an empty destructor: keeps its stack slot. */
extern "C" char vtbl_DayStamp[];
class CalDayStampV {
public:
    CalDayStampV(u16 d) : days(d) {}
    virtual ~CalDayStampV() {}
    u16 days;
};
struct CalStamp {
    void *vtable;
    u16 days;

    CalStamp(u16 d) : vtable(vtbl_DayStamp), days(d) {}
    ~CalStamp() {}
    u32 Day() const { return (u32)days % 30; }
    friend BOOL CalStampValid(const CalStamp &s) { return s.days != 0xffff; }
    u32 Season() const { return (u32)days % 120 / 30; }
};

extern "C" {
extern const FestivalDay s_FestivalDays[];
extern GameData *g_GameData;
extern const u32 g_VramFreeOffset;  /* const: the load is not ordered after the firstWeekday store */
extern const char *const s_CalendarState_Construct_IT[];
extern const char *const s_CalendarState_Construct_DE[];
extern const char *const s_CalendarState_Construct_FR[];
extern const char *const s_CalendarState_Construct_ES[];
extern const char *const s_CalendarState_Construct_EN[];
void UiPos_SetShown(UiPos *pos, int show);
void CalendarState_PlaceOnDay(CalendarState *self, SpritePos *spr, int day);
BOOL Marriage_FindPendingWedding(int *season, int *day, void *a2);
void MenuState_Construct(void *self, StateMachine *owner, int id, int screen);
ButtonSpriteView *UiButtonSprite_Construct2(ButtonSpriteView *self);
void ConsBg_Load(int index, void *tileDst, void *mapDst, int palSlot, u8 mainScreen);
TextRenderer *TextRenderer_Construct(TextRenderer *self, int main);
void TextRenderer_SetArea0Chr(TextRenderer *self, u16 chr);
void TextRenderer_UseArea0(TextRenderer *self);
int TextRenderer_Print(TextRenderer *self, void *screen, int x, int y, const char *fmt, ...);
u16 Spouse_GetDate(void);
void Fade_Start(int a0, int a1, int a2);
void *__cxa_vec_ctor(void *array, u32 count, u32 size, void *ctor, void *dtor);
}

extern "C" {

extern char vtbl_HeapArrayU8[];
extern char vtbl_ConsObj[];
extern char _ZTV12UiButtonBase[];
extern char _ZTV12UiButtonBase[];
extern char _ZTV11UiTouchBase[];
extern char vtbl_HeapArrayU16[];
extern char vtbl_CalendarState[];
extern char s_Txt_CalendarState_Construct_FR[];
extern char s_Txt_CalendarState_Construct_DE[];
extern char s_Txt_CalendarState_Construct_IT[];
extern char s_Txt_CalendarState_Construct_ES[];
extern char s_Txt_CalendarState_Construct_EN[];
extern char _ZTV13UiTouchButton[];
extern char _ZTV13UiTouchButton[];
extern char vtbl_ClockVar[];
void _ZN14UiButtonSpriteD1Ev(void *self);
void IArrayU16_DtorBody(void *self);
void ReadingList_AddEntry(ReadingList *self, int id);
void MenuState_DtorBody(void *self);

void TextRenderer_PrintAt(void *self, u16 chr, void *win, int x, int y, const char *text);
void ScreenBuf_SetPalette(void *win, int x, int y, int w, int h, int pal);
BOOL GameFlag_Test(int flag);
void GameFlag_Set(int flag);
void GameFlag_Clear(int flag);
void _ZdlPv(void *p);
void _ZdaPv(void *p);
int Letter_Receive(int letter);
void __cxa_vec_cleanup(void *array, u32 count, u32 size, void (*dtor)(void *));

/* Inlined destructor chain of CalendarState (members, then the menu-state base). */
static inline void CalendarState_Destroy(CalendarState *self) {
    *(void **)&self->buf = vtbl_HeapArrayU8;
    if (!self->buf.Offset()) {
        _ZdaPv(self->buf.data);
        self->buf.count = 0;
    }
    __cxa_vec_cleanup(self->marks, 4, sizeof(ButtonSpriteRaw), _ZN14UiButtonSpriteD1Ev);
    self->cells2DAC.vtable = vtbl_ConsObj;
    ConsObj_Free(&self->cells2DAC);
    __cxa_vec_cleanup(self->days, 42, sizeof(ButtonSpriteRaw), _ZN14UiButtonSpriteD1Ev);
    __cxa_vec_cleanup(self->labels, 9, sizeof(ButtonSpriteRaw), _ZN14UiButtonSpriteD1Ev);
    self->cells2410.vtable = vtbl_ConsObj;
    ConsObj_Free(&self->cells2410);
    self->cells23C4.vtable = vtbl_ConsObj;
    ConsObj_Free(&self->cells23C4);
    self->msg.vtable = vtbl_ConsMsg;
    ConsMsg_Free(&self->msg);
    MenuState_DtorBody(self);
}

/* Scrolled up: draw the row that became visible at the top, re-highlight the selection. */
// 0x020087ac
void ReadingList_ScrollUp(ReadingList *self) {
    int row = (self->scrollY - 8) / 16;
    if (row >= 0) {
        TextRenderer_PrintAt(self->textRenderer, self->firstChr + (row % 12) * 64, self->textWindow, 4, row * 2 + 1,
                      self->lines[row]);
    }
    if (self->selected == -1) {
        return;
    }
    ScreenBuf_SetPalette(self->textWindow, 4, self->selected * 2 + 1, 0x1a, 2, 1);
}

/* Scrolled down: draw the row that became visible at the bottom, re-highlight the selection. */
// 0x02008884
void ReadingList_ScrollDown(ReadingList *self) {
    int row = (self->scrollY - 8) / 16 + 10;
    if (row < self->lineCount) {
        TextRenderer_PrintAt(self->textRenderer, self->firstChr + (row % 12) * 64, self->textWindow, 4, row * 2 + 1,
                      self->lines[row]);
    }
    if (self->selected == -1) {
        return;
    }
    ScreenBuf_SetPalette(self->textWindow, 4, self->selected * 2 + 1, 0x1a, 2, 1);
}

/* Appends an entry to the list. */
// 0x0200896c
void ReadingList_AddEntry(ReadingList *self, int id) {
    self->entries[self->count].id = id;
    self->count++;
}

/* Books (states 0x6E/0x71): every book whose flag 0x33B + i is set. */
// 0x02008990
void ReadingList_CollectBooks(ReadingList *self) {
    int i;
    ConsMsg_LoadBlock(&self->titles, 0, 5);
    for (i = 0; i < 0x29; i++) {
        if (GameFlag_Test(i + 0x33B)) {
            ReadingList_AddEntry(self, i);
        }
    }
}

/* Letters: state 0x6F lists all received letters (flags 0x4DB + i), 0x72 the new ones
   (flags 0x364 + i, cleared here). */
// 0x020089e0
void ReadingList_CollectLetters(ReadingList *self) {
    int i;
    ConsMsg_LoadBlock(&self->titles, 0, 1);
    if (self->id == 0x6f) {
        for (i = 0; i < LIST_MAX_ENTRIES; i++) {
            if (GameFlag_Test(i + 0x4DB)) {
                ReadingList_AddEntry(self, i);
            }
        }
        return;
    }
    self->flaggedLetters = 0;
    for (i = 0; i < LIST_MAX_ENTRIES; i++) {
        if (GameFlag_Test(i + 0x364)) {
            ReadingList_AddEntry(self, i);
            int r = Letter_Receive(i);
            GameFlag_Clear(i + 0x364);
            if (r & 1) {
                self->flaggedLetters++;
            }
        }
    }
}

/* Newspapers: state 0x70 lists all (flags 0x689 + i), 0x73 the new ones (flags 0x654 + i,
   moved to 0x689 + i). */
// 0x02008aac
void ReadingList_CollectNewspapers(ReadingList *self) {
    ConsMsg_LoadBlock(&self->titles, 0, 6);
    ConsMsg_LoadBlock(&self->texts, 0, 7);
    if (self->id == 0x70) {
        for (int i = 0; i < 0x35; i++) {
            if (GameFlag_Test(i + 0x689)) {
                ReadingList_AddEntry(self, i);
            }
        }
        return;
    }
    for (int i = 0; i < 0x35; i++) {
        int f = i + 0x654;
        if (GameFlag_Test(f)) {
            ReadingList_AddEntry(self, i);
            GameFlag_Set(i + 0x689);
            GameFlag_Clear(f);
        }
    }
}

/* Array<u8, 12000> D0 (vtable vtbl_ArrayU8x12000) */
// 0x02008b60
void *ArrayU8x12000_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

/* Array<u8, 12000>::Offset */
// 0x02008b74
int ArrayU8x12000_Offset(const ByteArray12000 *self) {
    return 0;
}

/* Array<u8, 12000>::At const */
// 0x02008b7c
const u8 *ArrayU8x12000_AtConst(const ByteArray12000 *self, int i) {
    return &self->m[i];
}

/* Array<u8, 12000>::At */
// 0x02008b88
u8 *ArrayU8x12000_At(ByteArray12000 *self, int i) {
    return &self->m[i];
}

/* Array<u8, 12000>::Size */
// 0x02008b94
int ArrayU8x12000_Size(const ByteArray12000 *self) {
    return 12000;
}

/* Array<u8, 12000>::End const */
// 0x02008ba0
const u8 *ArrayU8x12000_EndConst(const ByteArray12000 *self) {
    return self->m + 12000;
}

/* Array<u8, 12000>::End */
// 0x02008bac
u8 *ArrayU8x12000_End(ByteArray12000 *self) {
    return self->m + 12000;
}

/* Array<u8, 12000>::Begin const */
// 0x02008bb8
const u8 *ArrayU8x12000_BeginConst(const ByteArray12000 *self) {
    return self->m;
}

/* Array<u8, 12000>::Begin */
// 0x02008bc0
u8 *ArrayU8x12000_Begin(ByteArray12000 *self) {
    return self->m;
}

/* HeapArray<u16> D1 (second copy) */
// 0x02008bc8
HeapArray<u16> *HeapArrayU16_Dtor2(HeapArray<u16> *self) {
    *(void **)self = vtbl_HeapArrayU16;
    if (!self->Offset()) {
        _ZdaPv(self->data);
        self->count = 0;
    }
    IArrayU16_DtorBody(self);
    return self;
}

/* HeapArray<u16>: data == NULL */
// 0x02008c10
BOOL _ZNK9HeapArrayItE6OffsetEv(const HeapArray<u16> *self) {
    return self->data == NULL;
}

/* D0 of the class with vtable vtbl_ConsMsg */
// 0x02008c24
void *ConsMsg_DeletingDtor(void *self) {
    *(void **)self = vtbl_ConsMsg;
    ConsMsg_Free((ConsMsgObj *)self);
    _ZdlPv(self);
    return self;
}

/* HeapArray<u16> D1 */
// 0x02008c4c
HeapArray<u16> *HeapArrayU16_Dtor(HeapArray<u16> *self) {
    *(void **)self = vtbl_HeapArrayU16;
    if (!self->Offset()) {
        _ZdaPv(self->data);
        self->count = 0;
    }
    IArrayU16_DtorBody(self);
    return self;
}

/* HeapArray<u16>::Begin */
// 0x02008c94
u16 *_ZN9HeapArrayItE5BeginEv(HeapArray<u16> *self) {
    return self->data;
}

/* HeapArray<u16>::Begin const */
// 0x02008c9c
const u16 *_ZNK9HeapArrayItE5BeginEv(const HeapArray<u16> *self) {
    return self->data;
}

/* HeapArray<u16>::End */
// 0x02008ca4
u16 *_ZN9HeapArrayItE3EndEv(HeapArray<u16> *self) {
    return self->data + self->count;
}

/* HeapArray<u16>::End const */
// 0x02008cb4
const u16 *_ZNK9HeapArrayItE3EndEv(const HeapArray<u16> *self) {
    return self->data + self->count;
}

/* HeapArray<u16>::Size */
// 0x02008cc4
int _ZNK9HeapArrayItE4SizeEv(const HeapArray<u16> *self) {
    return self->count;
}

/* HeapArray<u16> D0 */
// 0x02008ccc
HeapArray<u16> *HeapArrayU16_DeletingDtor(HeapArray<u16> *self) {
    *(void **)self = vtbl_HeapArrayU16;
    if (!self->Offset()) {
        _ZdaPv(self->data);
        self->count = 0;
    }
    _ZdlPv(self);
    return self;
}

/* HeapArray<u16>::At const */
// 0x02008d14
const u16 *_ZNK9HeapArrayItE2AtEi(const HeapArray<u16> *self, int i) {
    return &self->data[i];
}

/* HeapArray<u16>::At */
// 0x02008d20
u16 *_ZN9HeapArrayItE2AtEi(HeapArray<u16> *self, int i) {
    return &self->data[i];
}

#pragma opt_common_subs off
#pragma opt_strength_reduction off
/* Draft [UX]: 95.2 %, adiff 32 of 598, size right. Fixed this round: `UiPos_SetShown((UiPos *)((u8 *)self
   + 0x2eac), 0)` (no CSE with the cursor2 base: -4 bytes), loop 1 initialised `i = 0; off = 0; py8 =
   0x3800;` before the `for` (off's split-lifetime temp older than py8's: loop 2's off r8 / py8 sb).
   [VXB] 96.8 %, adiff 23: g_VramFreeOffset declared const (firstWeekday strh), the weekday clock `t` a
   temporary bound to the helper's const & parameter and the day clock `d` a local of the helper, the
   cursor's clock a local of CalToday (slots t 0x20 / d 0x24 / today 0x1c, d's vptr stored first).
   [MXB] MATCH: each sprite's three pos stores go through a block-local element base `e = CAL_AT(self,
   off)` assigned before the value, so `self + off` is selected before the value (loop 1: its vreg is
   numbered first -> the ROM's registers; loop 2: in pass-1 pressure mode ties keep the input order, so
   the add and then the d % 10 chain come before the stores, as in the ROM). */
static inline int CalFirstCol(const GameClockObj &t) {
    GameClockObj d;
    return ((GameClockObj &)t)->GetTime() / 36000 % 7 - (u32)d->GetDay() % 7;
}
static inline int CalToday() {
    GameClockObj c;
    return c->GetDay() + 1;
}
// 0x02008d2c
CalendarState *CalendarState_Construct(CalendarState *self, StateMachine *owner) {
    MenuState_Construct(self, owner, 0x6c, 1);
    self->vtable = vtbl_CalendarState;
    ConsMsg_Init(&self->msg);
    ConsObj_Construct(&self->cells23C4);
    UI_BUTTON_CONSTRUCT(p, *(UiButton *)&self->button, (_ZTV13UiTouchButton + 0x8), (_ZTV13UiTouchButton + 0x24));
    ConsObj_Construct(&self->cells2410);
    __cxa_vec_ctor(self->labels, 9, sizeof(ButtonSpriteRaw), (void *)UiButtonSprite_Construct2, (void *)_ZN14UiButtonSpriteD1Ev);
    __cxa_vec_ctor(self->days, 42, sizeof(ButtonSpriteRaw), (void *)UiButtonSprite_Construct2, (void *)_ZN14UiButtonSpriteD1Ev);
    ConsObj_Construct(&self->cells2DAC);
    __cxa_vec_ctor(self->marks, 4, sizeof(ButtonSpriteRaw), (void *)UiButtonSprite_Construct2, (void *)_ZN14UiButtonSpriteD1Ev);
    UiButtonSprite_Construct2((ButtonSpriteView *)&self->cursor);
    UiButtonSprite_Construct2((ButtonSpriteView *)&self->cursor2);
    TextRenderer_Construct(CAL_TEXT(self), 0);
    ConsMsg_LoadBlock(&self->msg, 0, 0);
    ConsBg_Load(0x16, (void *)0x6218000, (void *)0x6201000, 4, 0);
    REG_DB_BG1CNT = (u16)((REG_DB_BG1CNT & ~3) | 2);
    self->mark1.shown = Marriage_FindPendingWedding(&self->mark1.season, &self->mark1.day, self->mark1.unkC);
    //{
        CalStamp stamp(Spouse_GetDate());
        self->mark2.shown = stamp.days != 0xffff;
        self->mark2.season = (u32)stamp.days % 120 / 30;
        self->mark2.day = (u32)stamp.days % 30 + 1;
    //}
    self->season = GameClockObj()->GetSeason();
    int year = GameClockObj()->GetYear() + 1;
    if (year > 0xff) {
        year = 0xff;
    }
    int col = CalFirstCol(GameClockObj());
    if (col < 0) {
        col += 7;
    }
    self->firstWeekday = col;
    TextRenderer_SetArea0Chr(CAL_TEXT(self), g_VramFreeOffset >> 5);
    TextRenderer_UseArea0(CAL_TEXT(self));
    int x = 11;
    if (year >= 10) {
        x--;
    }
    if (year >= 100) {
        x--;
    }
    if (g_GameData->language == 2) {
        TextRenderer_Print(CAL_TEXT(self), &CAL_SCREEN(self), x, 1, s_Txt_CalendarState_Construct_FR, s_CalendarState_Construct_FR[self->season], year);
    } else if (g_GameData->language == 3) {
        TextRenderer_Print(CAL_TEXT(self), &CAL_SCREEN(self), x, 1, s_Txt_CalendarState_Construct_DE, s_CalendarState_Construct_DE[self->season], year);
    } else if (g_GameData->language == 4) {
        TextRenderer_Print(CAL_TEXT(self), &CAL_SCREEN(self), x, 1, s_Txt_CalendarState_Construct_IT, s_CalendarState_Construct_IT[self->season], year);
    } else if (g_GameData->language == 5) {
        TextRenderer_Print(CAL_TEXT(self), &CAL_SCREEN(self), x, 1, s_Txt_CalendarState_Construct_ES, s_CalendarState_Construct_ES[self->season], year);
    } else if (g_GameData->language == 1) {
        TextRenderer_Print(CAL_TEXT(self), &CAL_SCREEN(self), x, 1, s_Txt_CalendarState_Construct_EN, s_CalendarState_Construct_EN[self->season], year);
    }
    ConsObj_Load(&self->cells23C4, 0x12, 0x20, 4, 0);
    CellSprite_LoadCells(CAL_SPR(&self->button), &self->cells23C4, 2);
    CAL_BTN(self)->pos.x = 0x1000;
    CAL_BTN(self)->pos.y = 0xb400;
    CAL_BTN(self)->touch.x = -0x10;
    CAL_BTN(self)->touch.y = -0xc;
    CAL_BTN(self)->touch.w = 0x20;
    CAL_BTN(self)->touch.h = 0x18;
    ConsObj_Load(&self->cells2410, 0x29, self->cells23C4.NextTileSlot(), 6, 0);
    int px = col * 32 + 0x2e;
    int py = 0x38;
    int i;
    int off;
    int py8;
    i = 0;
    off = 0;
    py8 = 0x3800;
    for (; i < 9; off += sizeof(ButtonSpriteRaw), i++) {
        CellSprite_LoadCells(CAL_SPR((u8 *)self->labels + off), &self->cells2410, i + 1);
        {
            CalendarState *e = CAL_AT(self, off);
            CAL_SPR(&e->labels[0])->pos.x = px << 8;
            CAL_SPR(&e->labels[0])->pos.y = py8;
            CAL_SPR(&e->labels[0])->pos.unkC = 2;
        }
        col++;
        px += 0x20;
        if (col == 7) {
            col = 0;
            px = 0x2e;
            py8 += 0x1800;
            py += 0x18;
        }
    }
    py8 = py << 8;
    for (i = 0, off = 0; i < 21; off += sizeof(CalendarCell), i++) {
        int d = i + 10;
        CellSprite_LoadCells(CAL_SPR((u8 *)&self->days[0].a + off), &self->cells2410, d / 10);
        {
            CalendarState *e = CAL_AT(self, off);
            CAL_SPR(&e->days[0].a)->pos.x = (px - 12) << 8;
            CAL_SPR(&e->days[0].a)->pos.y = py8;
            CAL_SPR(&e->days[0].a)->pos.unkC = 2;
        }
        CellSprite_LoadCells(CAL_SPR((u8 *)&self->days[0].b + off), &self->cells2410, d % 10);
        {
            CalendarState *e = CAL_AT(self, off);
            CAL_SPR(&e->days[0].b)->pos.x = px << 8;
            CAL_SPR(&e->days[0].b)->pos.y = py8;
            CAL_SPR(&e->days[0].b)->pos.unkC = 2;
        }
        col++;
        px += 0x20;
        if (col == 7) {
            col = 0;
            px = 0x2e;
            py8 += 0x1800;
            py += 0x18;
        }
    }
    ConsObj_Load(&self->cells2DAC, 0x2a, self->cells2410.NextTileSlot(), 7, 0);
    CellSprite_LoadCells(CAL_SPR(&self->cursor), &self->cells2DAC, 0);
    CalendarState_PlaceOnDay(self, (SpritePos *)&self->cursor, CalToday());
    CAL_SPR(&self->cursor)->pos.unkC = 2;
    self->markCount = 0;
    for (int i = 0; i < 14; i++) {
        if (self->season == s_FestivalDays[i].season) {
            ButtonSpriteRaw *m = &self->marks[self->markCount];
            CellSprite_LoadCells(CAL_SPR(m), &self->cells2DAC, 1);
            CalendarState_PlaceOnDay(self, (SpritePos *)m, s_FestivalDays[i].day);
            CAL_SPR(m)->pos.unkC = 2;
            self->markCount++;
        }
    }
    if (self->mark1.shown && self->mark1.season == self->season) {
        CellSprite_LoadCells(CAL_SPR(&self->cursor2), &self->cells2DAC, 2);
        CalendarState_PlaceOnDay(self, (SpritePos *)&self->cursor2, self->mark1.day);
    } else if (self->mark2.shown && self->mark2.season == self->season) {
        CellSprite_LoadCells(CAL_SPR(&self->cursor2), &self->cells2DAC, 3);
        CalendarState_PlaceOnDay(self, (SpritePos *)&self->cursor2, self->mark2.day);
    } else {
        UiPos_SetShown((UiPos *)((u8 *)self + 0x2eac), 0);
    }
    CAL_SPR(&self->cursor2)->pos.unkC = 2;
    self->unk23B4 = 0;
    self->done = 0;
    Fade_Start(1, 1, 0);
    return self;
}
#pragma opt_common_subs reset
#pragma opt_strength_reduction reset

/* Clock D1 (empty) */
// 0x02009684
void *_ZN5ClockD1Ev(void *self) {
    return self;
}

// 0x02009688
void *ReadingList_ReturnSelf(void *self) {
    return self;
}

/* DayStamp D1 (empty) */
// 0x0200968c
void *DayStamp_Dtor(void *self) {
    return self;
}

/* CalendarState D1 */
// 0x02009690
CalendarState *CalendarState_Dtor(CalendarState *self) {
    CalendarState_Destroy(self);
    return self;
}

/* CalendarState D0 */
// 0x020097a0
CalendarState *CalendarState_DeletingDtor(CalendarState *self) {
    CalendarState_Destroy(self);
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
void DayStamp_Dtor(void);
void DayStamp_DeletingDtor(void);
void _ZN2vt15PureVirtualBaseD1Ev(void);
void _ZN2vt15PureVirtualBaseD0Ev(void);
void CalendarState_Dtor(void);
void CalendarState_DeletingDtor(void);
void CalendarState_Update(void);
void CalendarState_Draw(void);
void State_DefaultDrawMain(void);
void CalendarState_Load(void);
void CalendarState_PostVBlank(void);
void CalendarState_OnNewDay(void);
void State_DefaultVfunc20(void);
void State_DefaultVfunc24(void);
void MenuState_OnMessage(void);
void StateMsg_Dtor(void);
void StateMsg_DeletingDtor(void);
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
void _ZN12UiButtonBaseD1Ev(void);
void _ZN12UiButtonBaseD0Ev(void);
void _ZN12UiButtonBase4DrawEv(void);
void _ZN12UiButtonBase6UpdateEv(void);
void _ZN12UiButtonBase7VFunc10Ev(void);
void _ZThn48_N12UiButtonBaseD1Ev(void);
void _ZThn48_N12UiButtonBaseD0Ev(void);
void _ZN11UiTouchBaseD1Ev(void);
void _ZN11UiTouchBaseD0Ev(void);
void ConsMsg_Dtor(void);
void ConsMsg_DeletingDtor(void);
void ConsObj_Dtor(void);
void ConsObj_DeletingDtor(void);
extern char s_Txt_CalendarState_Construct_FR_1[];
extern char s_Txt_CalendarState_Construct_FR_3[];
extern char s_Txt_CalendarState_Construct_ES_2[];
extern char s_Txt_CalendarState_Construct_DE_3[];
extern char s_Txt_CalendarState_Construct_DE_1[];
extern char s_Txt_CalendarState_Construct_DE_2[];
extern char s_Txt_CalendarState_Construct_IT_1[];
extern char s_Txt_CalendarState_Construct_ES_1[];
extern char s_Txt_CalendarState_Construct_EN_2[];
extern char s_Txt_CalendarState_Construct_EN_1[];
extern char s_Txt_CalendarState_Construct_EN_0[];
extern char s_Txt_CalendarState_Construct_FR_2[];
extern char s_Txt_CalendarState_Construct_IT_2[];
extern char s_Txt_CalendarState_Construct_IT_3[];
extern char s_Txt_CalendarState_Construct_DE_0[];
extern char s_Txt_CalendarState_Construct_ES_3[];
extern char s_Txt_CalendarState_Construct_IT_0[];
extern char s_Txt_CalendarState_Construct_FR_0[];
#pragma explicit_zero_data on
u32 data_02175210[] = {
    0xffff0000, 0x00000004, 0x00000033, 0x00000002, 0x00000001, 0x00000000,
};
const char *s_CalendarState_Construct_IT[] = {
    s_Txt_CalendarState_Construct_IT_0, s_Txt_CalendarState_Construct_IT_1,
    s_Txt_CalendarState_Construct_IT_2, s_Txt_CalendarState_Construct_IT_3,
};
const char *s_CalendarState_Construct_DE[] = {
    s_Txt_CalendarState_Construct_DE_0, s_Txt_CalendarState_Construct_DE_1,
    s_Txt_CalendarState_Construct_DE_2, s_Txt_CalendarState_Construct_DE_3,
};
const char *s_CalendarState_Construct_FR[] = {
    s_Txt_CalendarState_Construct_FR_0, s_Txt_CalendarState_Construct_FR_1,
    s_Txt_CalendarState_Construct_FR_2, s_Txt_CalendarState_Construct_FR_3,
};
const char *s_CalendarState_Construct_ES[] = {
    s_Txt_CalendarState_Construct_IT_0, s_Txt_CalendarState_Construct_ES_1,
    s_Txt_CalendarState_Construct_ES_2, s_Txt_CalendarState_Construct_ES_3,
};
const char *s_CalendarState_Construct_EN[] = {
    s_Txt_CalendarState_Construct_EN_0, s_Txt_CalendarState_Construct_EN_1,
    s_Txt_CalendarState_Construct_EN_2, s_Txt_CalendarState_Construct_DE_3,
                                  NULL,                               NULL,
};
void *vtbl_DayStamp[] = {
    (void *)DayStamp_Dtor, (void *)DayStamp_DeletingDtor, NULL,
    NULL,
};
void *vtbl_PureVirtualBase[] = {
    (void *)_ZN2vt15PureVirtualBaseD1Ev, (void *)_ZN2vt15PureVirtualBaseD0Ev, NULL,
    NULL, NULL, NULL,
};
void *vtbl_CalendarState[] = {
    (void *)CalendarState_Dtor, (void *)CalendarState_DeletingDtor, (void *)CalendarState_Update,
    (void *)CalendarState_Draw, (void *)State_DefaultDrawMain, (void *)CalendarState_Load,
    (void *)CalendarState_PostVBlank, (void *)CalendarState_OnNewDay, (void *)State_DefaultVfunc20,
    (void *)State_DefaultVfunc24, (void *)MenuState_OnMessage, NULL,
    NULL, (void *)StateMsg_Dtor, (void *)StateMsg_DeletingDtor,
    NULL, NULL, (void *)HeapArrayU8_Dtor,
    (void *)HeapArrayU8_DeletingDtor, (void *)HeapArrayU8_Begin, (void *)HeapArrayU8_BeginConst,
    (void *)HeapArrayU8_End, (void *)HeapArrayU8_EndConst, (void *)HeapArrayU8_Size,
    (void *)HeapArrayU8_At, (void *)HeapArrayU8_AtConst, (void *)HeapArrayU8_Offset,
    NULL, NULL, (void *)_ZN12UiButtonBaseD1Ev,
    (void *)_ZN12UiButtonBaseD0Ev, (void *)_ZN12UiButtonBase4DrawEv, (void *)_ZN12UiButtonBase6UpdateEv,
    (void *)_ZN12UiButtonBase7VFunc10Ev, NULL, NULL,
    (void *)_ZThn48_N12UiButtonBaseD1Ev, (void *)_ZThn48_N12UiButtonBaseD0Ev, NULL,
    NULL, (void *)_ZN11UiTouchBaseD1Ev, (void *)_ZN11UiTouchBaseD0Ev,
    NULL, NULL, (void *)ConsMsg_Dtor,
    (void *)ConsMsg_DeletingDtor, NULL, NULL,
    (void *)ConsObj_Dtor, (void *)ConsObj_DeletingDtor,
};
char s_Txt_CalendarState_Construct_FR_1[] = "Et\xc2";
char s_Txt_CalendarState_Construct_FR_3[] = "Hiver";
char s_Txt_CalendarState_Construct_ES_2[] = "Oto\xc8o";
char s_Txt_CalendarState_Construct_DE_3[] = "Winter";
char s_Txt_CalendarState_Construct_DE_1[] = "Sommer";
char s_Txt_CalendarState_Construct_DE_2[] = "Herbst";
char s_Txt_CalendarState_Construct_IT_1[] = "Estate";
char s_Txt_CalendarState_Construct_ES_1[] = "Verano";
char s_Txt_CalendarState_Construct_EN_2[] = "Autumn";
char s_Txt_CalendarState_Construct_EN_1[] = "Summer";
char s_Txt_CalendarState_Construct_EN_0[] = "Spring";
char s_Txt_CalendarState_Construct_FR_2[] = "Automne";
char s_Txt_CalendarState_Construct_IT_2[] = "Autunno";
char s_Txt_CalendarState_Construct_IT_3[] = "Inverno";
char s_Txt_CalendarState_Construct_DE_0[] = "Fr\xd0hling";
char s_Txt_CalendarState_Construct_ES_3[] = "Invierno";
char s_Txt_CalendarState_Construct_IT_0[] = "Primavera";
char s_Txt_CalendarState_Construct_FR_0[] = "Printemps";
char s_Txt_CalendarState_Construct_FR[] = "%s, ann\xc2" "e %d";
char s_Txt_CalendarState_Construct_DE[] = "%s, Jahr %d";
char s_Txt_CalendarState_Construct_IT[] = "%s, anno %d";
char s_Txt_CalendarState_Construct_ES[] = "%s, a\xc8o %d";
char s_Txt_CalendarState_Construct_EN[] = "%s Year %d";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
