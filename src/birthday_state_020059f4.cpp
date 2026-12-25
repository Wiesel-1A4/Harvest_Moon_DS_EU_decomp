#include "game/StateMachine.h"
#include "game/UiScreenMsg.h"
#include "game/GameData.h"
#include "game/U16Buf.h"
#include "game/MenuState.h"
#include "game/TextPrinter.h"

/*
 * The file owns its data [T2]. Vtable shadow of the 32 x 24 BG screen buffer (U16BUF_SHADOW,
 * game/U16Buf.h): the compiler emits _ZTVN2vt9U16Buf768E (0x02174B44, the original copy that
 * the whole game uses) and its thunks 0x02006F0C / 0x02006F1C; key function Ptr(int) 0x02006B20.
 * The compiler vtable is the last object of the shared .data (s_ScreenBuf_CopyFrom_0..vtbl_StateMsg
 * before it); the vtable copies after it (0x02174B98..0x02174CFC: HeapArray, UiButtonBase,
 * ScreenBuf, BufRect, Array<u16, 768>, the {1, 0, 0} words, ...) are a second .data section
 * (s59_data2), then the strings.
 */
#pragma define_section s59_data2 ".data" ".bss" abs32 RW
typedef Array<u16, 768> ShadowU16Buf768Base;
namespace vt {
U16BUF_SHADOW(U16Buf768, ShadowU16Buf768Base)
}  // namespace vt


/* State 0x6D (constructor BirthdayState_Construct, vtable vtbl_BirthdayState); only used fields are named. */
struct BirthdayStateRaw {
    void *vtable;            /* 0x0000 */
    int id;                  /* 0x0004: 0x6D */
    StateMachine *owner;     /* 0x0008 */
    u8 unkC[8];              /* 0x000C */
    int unk14;               /* 0x0014 */
    u8 unk18[0x1D8C];        /* 0x0018 */
    u8 screen[0xC];          /* 0x1DA4: u16 buffer (ScreenBuf part) */
    u8 unk1DB0[0x604];       /* 0x1DB0 */
    u8 closed;               /* 0x23B4 */
    u8 pad23B5[3];
    int step;                /* 0x23B8: 0 = choosing, 1 = confirm menu open */
    int season;              /* 0x23BC */
    int day;                 /* 0x23C0: 1-based */
    u8 unk23C4[4];           /* 0x23C4 */
    u8 unk23C8;              /* 0x23C8 */
    u8 unk23C9[3];           /* 0x23C9 */
    u8 text[0x64C];          /* 0x23CC: text renderer (starts with a HeapArray<u8>) */
    void *buttonVt;          /* 0x2A18: touch button (sprite + touch area at +0x30) */
    u8 unk2A1C[0x2C];        /* 0x2A1C: its sprite */
    u8 unk2A48[0xC];         /* 0x2A48: its touch area */
    int touchState;          /* 0x2A54 */
};

/* Virtual slots of the touch button (sprite + touch area). */
class BirthdayButtonV {
public:
    virtual ~BirthdayButtonV();
    virtual void Draw();    /* slot 2 (0x08) */
    virtual void Update();  /* slot 3 (0x0C) */
};

void SetPlayerBirthday(int season, int day);

/* Screen buffer object, vtable _ZTVN2vt9U16Buf768E + 8 = {D1 _ZN2vt9U16Buf768D1Ev, D0 _ZN2vt9U16Buf768D0Ev,
   _ZN2vt9U16Buf7683PtrEi, _ZNK2vt9U16Buf7683PtrEi, _ZN2vt9U16Buf7684DataEv, _ZNK2vt9U16Buf7684DataEv, _ZNK2vt9U16Buf7688ByteSizeEv}. */
struct ScreenBuf768View {
    void *vtable;            /* 0x00 */
    u8 unk4[8];              /* 0x04 */
    Array<u16, 768> m0c;     /* 0x0C: 32 x 24 screen entries */
};

/* Rectangle (vtable vtbl_RectObj; copy constructor RectObj_Copy). */
struct BufRectObj {
    void *vtable;            /* 0x00 */
    int unk4;                /* 0x04: x */
    int unk8;                /* 0x08: y */
    u32 unkC;                /* 0x0C: width */
    int unk10;               /* 0x10 */
    u32 unk14;               /* 0x14: cell index (derived classes) */
};

extern "C" void *vtbl_RectObj[];

/* Rectangle temporary {vptr, x, y, w, h} (vtable vtbl_RectObj). */
struct RectTmp {
    void *vtable;
    int x;
    int y;
    int w;
    int h;
    RectTmp(int x_, int y_, int w_, int h_) : vtable(vtbl_RectObj), x(x_), y(y_), w(w_), h(h_) {}
};

/* Rectangle of a u16 buffer (copy ctor BufRect_Copy, then vtable vtbl_BufRectDst and the buffer). */
struct BufRectVar {
    void *vtable;  /* 0x00 */
    int x;         /* 0x04 */
    int y;         /* 0x08 */
    int w;         /* 0x0C */
    int h;         /* 0x10 */
    u32 index;     /* 0x14 */
    void *buf;     /* 0x18 */
};

/* View of s_ScreenBuf_CopyFrom_0 for the {x, y} at 0x19C (declared size 2 * offset + 4, see the
   "Cleanup W" idiom in docs/idioms/globals_data.md). */
struct BirthdayStaticsView19C {
    u8 pre[0x19C];
    int x;
    int y;
    u8 post[0x19C - 4];
};
namespace view19c { extern "C" BirthdayStaticsView19C s_ScreenBuf_CopyFrom_0; }

/* Per-language, per-season value with an 8-byte stride (two interleaved tables, x at
   s_BirthdayState_Construct_1 and width at s_BirthdayState_HandleTouch_0). */
struct SeasonVal {
    int v;
    int pad;
};

class BufRectIndexV {
public:
    virtual ~BufRectIndexV();
    virtual int Index(const int *x, const int *y);  /* slot 2 */
};

struct SizeBaseObj {
    void *vtable;
    int unk4;
    int unk8;
};

extern "C" {

extern char s_BirthdayState_Construct_0[];
extern WindowMode4Data s_BirthdayState_Update_0;
extern const char *s_BirthdayState_Update_1[];
extern const SeasonVal s_BirthdayState_Construct_1[][4];
extern const SeasonVal s_BirthdayState_HandleTouch_0[][4];
extern const SeasonVal s_BirthdayState_HandleTouch_1[][4];
extern const SeasonVal s_BirthdayState_HandleTouch_2[][4];
extern const SeasonVal s_BirthdayState_HandleTouch_3[][4];
extern const SeasonVal s_BirthdayState_HandleTouch_4[][4];
extern const SeasonVal s_BirthdayState_HandleTouch_5[][4];
extern const SeasonVal s_BirthdayState_HandleTouch_6[][4];
extern char vtbl_HeapArrayU8[];
extern char vtbl_ConsObj[];
extern char _ZTV12UiButtonBase[];
extern char _ZTV11UiTouchBase[];
extern char s_ScreenBuf_CopyFrom_0[];
extern char s_BirthdayState_Construct_2[];
extern const char *s_BirthdayState_SelectSeason_0[];
extern char vtbl_BirthdayState[];
extern char vtbl_StateMsg[];
extern char _ZTVN2vt9U16Buf768E[];
extern char vtbl_LocalU16Buffer[];
extern char vtbl_BufRectDst[];
extern void *vtbl_ArrayU16x768[];
extern void *vtbl_SizeBase[];
extern void *vtbl_RectObj[];
extern char s_BufRect_CopyFrom_0[];
extern void *vtbl_BufRect[];
extern char s_Fmt_BirthdayState_Construct_0[];
extern char _ZTV13UiTouchButton[];
extern char g_VramFreeOffset[];
extern char g_TextStyle[];
extern char g_TextStyle2[];
extern GameData *g_GameData;
extern u8 g_TouchFlags;
extern char g_TouchY[];
extern char g_TouchX[];
extern u8 g_SpriteMgr[];
void IArrayU16_DtorBody(void *self);
void SizeBase_Dtor(void *self);
ScreenBuf768View *_ZN2vt9U16Buf768D1Ev(ScreenBuf768View *self);
BOOL BirthdayState_HandleTouch(BirthdayStateRaw *self);
void BirthdayState_SetIconTiles(BirthdayStateRaw *self, int x);
void BirthdayState_SelectSeason(BirthdayStateRaw *self, int season);
void BirthdayState_SelectDay(BirthdayStateRaw *self, int day);
void SubBg_FillRect(void *self, int x, int y, int w, int h, u16 value);
void *_ZN2vt9U16Buf768D0Ev(void *self);
void ScreenBuf_CopyFrom(SizeBaseObj *self, const u16 *src);
SizeBaseObj *SizeBase_Construct(SizeBaseObj *self, int a, int b);
void *ArrayU16x768_Construct(void *self);
void BufRect_DtorBody(void *self);
BufRectObj *BufRect_Copy(BufRectObj *self, const BufRectObj *src);
void BufRect_CopyFrom(void *self, const u16 *src);
BOOL InRange_U32(const u32 *v, const u32 *min, const u32 *max);
void BufRect_InitCursor(BufRectObj *self, BufRectObj *src, const int *step);
BufRectObj *RectObj_Copy(BufRectObj *self, const BufRectObj *src);
void MenuState_Construct(void *self, StateMachine *owner, int id, int screen);
void MenuState_DtorBody(void *self);
int MenuState_Update(void *self, int arg);
void MenuState_Draw(void *self);
void MenuState_Load(void *self);
void ConsBg_Load(int index, void *tileDst, void *mapDst, int palSlot, u8 mainScreen);
void TextRenderer_Construct(TextRenderer *self, int main);
void TextRenderer_SetArea0Chr(TextRenderer *self, u16 chr);
void TextRenderer_SetArea1Chr(TextRenderer *self, u16 chr);
void TextRenderer_UseArea0(TextRenderer *self);
void TextRenderer_UseArea1(TextRenderer *self);
int TextRenderer_Print(TextRenderer *self, void *screen, int x, int y, const char *fmt, ...);
void TextRenderer_PrintAt(void *self, u16 chr, void *win, int x, int y, const char *text, ...);
void ScreenBuf_Load(void *buf, void *loader, int offset);
void TextSlot_SetDate(int a0, int season, int day);
void Fade_Start(int a0, int a1, int a2);
int Fade_IsActive(int);
void _ZdlPv(void *p);
void Sound_PlaySeq(int se, int a1);
void SpriteMgr_Add(void *, int, int, void *, int);
void G2x_SetBlendAlpha_(vu16 *ptr, int plane1, int plane2, int ev1, int ev2);
void GXS_LoadBG1Scr(void);
void MIi_CpuClear16(u16 value, void *dst, u32 size);
void _u32_div_f(void);

/*
 * BirthdayState_Construct [NU]/[KX]: the season-name tiles are byte-offset stores `(u8 *)Data() + w * 10
 * + x * 2` (mla #10/#12) with the width and the language read before each Data() call (lang reassigned,
 * second width its own local); three member constructors seen as returning their object put the 100-pcode
 * split before TextRenderer_SetArea1Chr ([SH2]). The ConsBg_Load tile address reads the next free BG
 * character through a *const* view, so its load does not alias the outgoing stack-argument store and is
 * issued before it (ROM `ldr r1, =g_VramFreeOffset; mov r3, #4; ldr r1, [r1]; str r2, [sp]`); the later read
 * casts the const away (same object = one literal-pool word; a second, non-const view adds a second pool
 * word, a plain const read is CSE'd across the calls) [KX].
 */
/* State 0x6D with its members' real types (the shared struct BirthdayStateRaw keeps byte arrays). */
struct BirthdayState : MenuState {
    u8 closed;            /* 0x23B4 */
    int step;             /* 0x23B8 */
    int season;           /* 0x23BC */
    int day;              /* 0x23C0 */
    u16 chr23C4;          /* 0x23C4 */
    u16 chr23C6;          /* 0x23C6 */
    u8 unk23C8;           /* 0x23C8 */
    TextRenderer text;    /* 0x23CC */
    U16Buf<768> cal;      /* 0x23FC: calendar screen */
    ConsObj res;      /* 0x2A0C */
    UiButton button;      /* 0x2A18 */
};
MS_ASSERT_OFFSET(BirthdayState, text, 0x23CC);
MS_ASSERT_OFFSET(BirthdayState, res, 0x2A0C);
MS_ASSERT_OFFSET(BirthdayState, button, 0x2A18);

/* x / width (tiles) of each season name per language. */
struct U059SeasonXW {
    int x;
    int w;
};
namespace u059v {
extern "C" const u32 g_VramFreeOffset;
extern "C" const U059SeasonXW s_BirthdayState_Construct_1[][4];
extern "C" const char *const s_BirthdayState_Construct_0[];
extern "C" TextStyle g_TextStyle;
extern "C" TextStyle g_TextStyle2;
}

#define U059_REG_DB_BG1CNT (*(vu16 *)0x0400100a)
#define U059_REG_DB_BG2CNT (*(vu16 *)0x0400100c)

/* Calls seen as returning their object (+3 result-copy pcodes): the 100-pcode block split then falls
   before TextRenderer_SetArea1Chr as in the ROM (scheduling.md [SH2]). */
namespace u059r {
extern "C" MenuState *MenuState_Construct(MenuState *self, StateMachine *owner, int id, int screen);
extern "C" TextRenderer *TextRenderer_Construct(TextRenderer *self, int main);
extern "C" ConsObj *ConsObj_Construct(ConsObj *self);
}
// 0x020059f4
BirthdayState *BirthdayState_Construct(BirthdayState *self, StateMachine *owner) {
    u059r::MenuState_Construct(self, owner, 0x6d, 5);
    self->vtable = vtbl_BirthdayState;
    u059r::TextRenderer_Construct(&self->text, 0);
    {
        U16Buf<768> *p_ = &self->cal;
        SizeBase_Construct((SizeBaseObj *)p_, 0x20, 0x18);
        p_->vtable = vtbl_LocalU16Buffer;
        ArrayU16x768_Construct(&p_->arr);
        p_->vtable = (_ZTVN2vt9U16Buf768E + 0x8);
        *(void **)&p_->arr = (_ZTVN2vt9U16Buf768E + 0x2c);
    }
    u059r::ConsObj_Construct(&self->res);
    UI_BUTTON_CONSTRUCT(b, self->button, (_ZTV13UiTouchButton + 0x8), (_ZTV13UiTouchButton + 0x24));
    ConsBg_Load(0x1d, (void *)((u059v::g_VramFreeOffset & ~0x1f) + 0x6204000), 0, 4, 0);
    U059_REG_DB_BG1CNT = (u16)((U059_REG_DB_BG1CNT & ~3) | 2);
    ScreenBuf_CopyFrom((SizeBaseObj *)&self->cal, (const u16 *)s_BirthdayState_Construct_2);
    int tile = *(u32 *)&u059v::g_VramFreeOffset >> 5;
    int chr = tile + 0x40;
    TextRenderer_SetArea0Chr(&self->text, chr);
    TextRenderer_SetArea1Chr(&self->text, chr);
    TextRenderer_UseArea0(&self->text);
    int end = TextRenderer_Print(&self->text, &self->screen, 5, 1, u059v::s_BirthdayState_Construct_0[g_GameData->language - 1]);
    self->chr23C4 = end + 0xe;
    self->chr23C6 = end + 0x1e;
    int base = tile + 8;
    for (int s = 0; s < 4; s++) {
        int lang = g_GameData->language;
        int i;
        for (i = 0; i < u059v::s_BirthdayState_Construct_1[lang][s].w; i++) {
            int w2;  /* second width read: its own named local; lang reassigned (registers r8 / r10) */
            int w = self->screen.width;
            int c = base + i;
            *(u16 *)((u8 *)self->screen.Buf()->Data() + w * 10 + (i + u059v::s_BirthdayState_Construct_1[lang][s].x) * 2) = c + 0x5000;
            lang = g_GameData->language;
            w2 = self->screen.width;
            *(u16 *)((u8 *)self->screen.Buf()->Data() + w2 * 12 + (i + u059v::s_BirthdayState_Construct_1[lang][s].x) * 2) =
                c + u059v::s_BirthdayState_Construct_1[lang][s].w + 0x5000;
            lang = g_GameData->language;
        }
        base += u059v::s_BirthdayState_Construct_1[lang][s].w * 2;
    }
    TextRenderer_UseArea1(&self->text);
    self->text.SetStyle(u059v::g_TextStyle);
    int day = 1;
    for (int y = 9; y < 0x16; y += 3) {
        for (int x = 4; x < 0x1f; x += 4) {
            TextRenderer_Print(&self->text, &self->cal, x + 1, y, s_Fmt_BirthdayState_Construct_0, day);
            day++;
            if (day > 30) {
                break;
            }
        }
    }
    ScreenBuf_Load(&self->cal, (void *)GXS_LoadBG1Scr, 0);
    TextRenderer_UseArea0(&self->text);
    self->text.SetStyle(u059v::g_TextStyle2);
    BirthdayState_SetIconTiles((BirthdayStateRaw *)self, 0x12);
    BirthdayState_SetIconTiles((BirthdayStateRaw *)self, 0x14);
    BirthdayState_SetIconTiles((BirthdayStateRaw *)self, 0x16);
    BirthdayState_SetIconTiles((BirthdayStateRaw *)self, 0x18);
    BirthdayState_SetIconTiles((BirthdayStateRaw *)self, 0x1c);
    U059_REG_DB_BG2CNT = (u16)((U059_REG_DB_BG2CNT & ~3) | 1);
    U059_REG_DB_BG2CNT = (u16)((U059_REG_DB_BG2CNT & 0x43) | (1 << 2) | (4 << 8));
    G2x_SetBlendAlpha_((vu16 *)0x04001050, 4, 3, 8, 0xb);
    ConsObj_Load(&self->res, 6, 0x20, 4, 0);
    CellSprite_LoadCells(&self->button, &self->res, 5);
    self->button.pos.x = 0x1000;
    self->button.pos.y = 0xb400;
    self->button.touch.x = -0x10;
    self->button.touch.y = -0xc;
    self->button.touch.w = 0x20;
    self->button.touch.h = 0x18;
    self->step = 0;
    self->season = 0xff;
    self->day = 0xff;
    self->unk23C8 = 0;
    self->closed = 0;
    Fade_Start(1, 1, 0);
    return self;
}


// 0x02005fa4
ScreenBuf768View *_ZN2vt9U16Buf768D1Ev(ScreenBuf768View *self) {
    IArrayU16_DtorBody(&self->m0c);
    SizeBase_Dtor(self);
    return self;
}

/* Inline destructor body of state 0x6D: the cons_obj entry at 0x2A0C, the u16 buffer at
   0x23FC (array part at 0x2408), the HeapArray<u8> at 0x23CC, then the menu-state base. */
#define U059_AT(self, off) ((u8 *)(self) + (off))
/* BG screen buffer of the state (ScreenBuf at 0x1DA4). */
#define U059_SCREEN(self) ((ScreenBuf *)(self)->screen)
#define U059_SCREEN_W(self) (*(int *)((self)->screen + 4))
/* ScreenBuf::SetTile on the state's screen, the width read through the state. */
#define U059_SET_TILE(self, x, y, pal, chr)                                       \
    do {                                                                          \
        int w_ = U059_SCREEN_W(self);                                             \
        (U059_SCREEN(self)->Data() + (y) * w_)[x] = (chr) + ((pal) << 12);        \
    } while (0)
/* Touch column tx (tiles) inside the name of season s. */
/* (dsd split the table per season: x of season s at s_BirthdayState_Construct_1 + 8 * s, width 4 bytes later.) */
#define U059_IN_SEASON0(lang, xs, ws, tx) (xs[lang][0].v <= (tx) && (tx) < xs[lang][0].v + ws[lang][0].v)
#define U059_IN_SEASON(lang, xs, ws, tx) \
    ((tx) >= xs[lang][0].v && (tx) < xs[lang][0].v + *(const int *)((const u8 *)ws + (lang) * 32))

/* const view of the next free BG character (g_VramFreeOffset): its load is CSE-d across the calls. */
namespace u059c { extern "C" const u32 g_VramFreeOffset; }

// 0x02005fc4
BirthdayStateRaw *BirthdayState_Dtor(BirthdayStateRaw *self) {
    *(void **)U059_AT(self, 0x2A0C) = vtbl_ConsObj;
    ConsObj_Free((ConsObj *)U059_AT(self, 0x2A0C));
    IArrayU16_DtorBody(U059_AT(self, 0x2408));
    SizeBase_Dtor(U059_AT(self, 0x23FC));
    *(void **)(self->text) = vtbl_HeapArrayU8;
    if (((IArray<u8> *)(self->text))->Offset() == 0) {
        _ZdaPv(*(void **)U059_AT(self, 0x23D4));
        *(u32 *)U059_AT(self, 0x23D0) = 0;
    }
    MenuState_DtorBody(self);
    return self;
}

// 0x02006054
BirthdayStateRaw *BirthdayState_DeletingDtor(BirthdayStateRaw *self) {
    *(void **)U059_AT(self, 0x2A0C) = vtbl_ConsObj;
    ConsObj_Free((ConsObj *)U059_AT(self, 0x2A0C));
    IArrayU16_DtorBody(U059_AT(self, 0x2408));
    SizeBase_Dtor(U059_AT(self, 0x23FC));
    *(void **)(self->text) = vtbl_HeapArrayU8;
    if (((IArray<u8> *)(self->text))->Offset() == 0) {
        _ZdaPv(*(void **)U059_AT(self, 0x23D4));
        *(u32 *)U059_AT(self, 0x23D0) = 0;
    }
    MenuState_DtorBody(self);
    _ZdlPv(self);
    return self;
}

/* vfunc08: the touch button opens the confirm menu / confirms the birthday. */
// 0x020060ec
int BirthdayState_Update(BirthdayStateRaw *self, int arg) {
    if (self->closed) {
        return 0;
    }
    if (Fade_IsActive(0) != 0) {
        return 1;
    }
    ((BirthdayButtonV *)&self->buttonVt)->Update();
    if (self->unk23C8 && self->touchState == 1) {
        Sound_PlaySeq(0x6d, 2);
        switch (self->step) {
        case 0: {
            TextSlot_SetDate(0, self->season, self->day);
            int lang = g_GameData->language;
            StateMachine_PostMenu4(self->owner, s_BirthdayState_Update_0, s_BirthdayState_Update_1[lang * 3],
                                   s_BirthdayState_Update_1[lang * 3 + 1], s_BirthdayState_Update_1[lang * 3 + 2], 1);
            self->step = 1;
            break;
        }
        case 1:
            if (self->unk14 == 0) {
                SetPlayerBirthday(self->season, self->day - 1);
                StateMachine_Post(self->owner, 0);
                self->closed = 1;
                return 0;
            }
            StateMachine_Post(self->owner, 0);
            self->step = 0;
            return 1;
        }
        return 1;
    }
    if (MenuState_Update(self, arg) != 0) {
        return 1;
    }
    switch (self->step) {
    case 0:
        if (g_TouchFlags & 8) {
            BirthdayState_HandleTouch(self);
            return 1;
        }
        break;
    case 1:
        if (StateMachine_Post(self->owner, 2) == 0) {
            SetPlayerBirthday(self->season, self->day - 1);
            self->closed = 1;
            return 0;
        }
        StateMachine_Post(self->owner, 0);
        self->step = 0;
        return 1;
    }
    return 1;
}

// 0x020063c8
void *StateMsg_Dtor(void *self) {
    return self;
}

// 0x020063cc
void BirthdayState_Draw(BirthdayStateRaw *self, int a) {
    MenuState_Draw(self);
    if (self->unk23C8 == 0) {
        return;
    }
    SpriteMgr_Add(g_SpriteMgr, 0, 0, self->unk2A1C, 0);
}

// 0x02006418
void BirthdayState_Load(BirthdayStateRaw *self) {
    MenuState_Load(self);
}

// 0x02006424
BOOL BirthdayState_HandleTouch(BirthdayStateRaw *self) {
    int ty = *(u16 *)g_TouchY;
    if (ty < 0x40) {
        if (ty >= 0x20) {
            int lang = g_GameData->language;
            int tx = *(u16 *)g_TouchX >> 3;
            u32 season = 4;
            if (U059_IN_SEASON0(lang, s_BirthdayState_Construct_1, s_BirthdayState_HandleTouch_0, tx)) {
                season = 0;
            } else if (U059_IN_SEASON(lang, s_BirthdayState_HandleTouch_1, s_BirthdayState_HandleTouch_2, tx)) {
                season = 1;
            } else if (U059_IN_SEASON(lang, s_BirthdayState_HandleTouch_3, s_BirthdayState_HandleTouch_4, tx)) {
                season = 2;
            } else if (U059_IN_SEASON(lang, s_BirthdayState_HandleTouch_5, s_BirthdayState_HandleTouch_6, tx)) {
                season = 3;
            }
            if (season < 4) {
                BirthdayState_SelectSeason(self, season);
                self->unk23C8 = self->day != 0xFF;
                return TRUE;
            }
        }
    } else {
        u32 col = ((*(u16 *)g_TouchX >> 3) - 4) >> 2;
        if (col < 7) {
            int row = ((ty >> 3) - 8) / 3;
            if ((u32)row < 5) {
                int day = col + row * 7;
                if (day >= 0 && day < 30) {
                    BirthdayState_SelectDay(self, day + 1);
                    self->unk23C8 = self->season != 0xFF;
                    return TRUE;
                }
            }
        }
    }
    return FALSE;
}

// 0x020065f0
void BirthdayState_SetIconTiles(BirthdayStateRaw *self, int x) {
    U059_SET_TILE(self, x, 1, 1, (u059c::g_VramFreeOffset >> 5));
    U059_SET_TILE(self, x + 1, 1, 1, (u059c::g_VramFreeOffset >> 5) + 1);
    U059_SET_TILE(self, x, 2, 1, (u059c::g_VramFreeOffset >> 5) + 2);
    U059_SET_TILE(self, x + 1, 2, 1, (u059c::g_VramFreeOffset >> 5) + 3);
}

// 0x020066d0
void BirthdayState_SelectSeason(BirthdayStateRaw *self, int season) {
    if (self->season != 0xFF) {
        int lang = g_GameData->language;
        SubBg_FillRect(self, s_BirthdayState_Construct_1[lang][self->season].v, 5, s_BirthdayState_HandleTouch_0[lang][self->season].v, 2, 0);
    }
    self->season = season;
    int lang = g_GameData->language;
    SubBg_FillRect(self, s_BirthdayState_Construct_1[lang][self->season].v, 5, s_BirthdayState_HandleTouch_0[lang][self->season].v, 2,
                  (u059c::g_VramFreeOffset >> 5) + 4 + 0x4000);
    TextRenderer_PrintAt(self->text, *(u16 *)self->unk23C4 + 0xC, U059_SCREEN(self), 0x12, 1,
                  s_BirthdayState_SelectSeason_0[season + (g_GameData->language * 4 - 4)]);
}

// 0x02006808
void BirthdayState_SelectDay(BirthdayStateRaw *self, int day) {
    int d = self->day - 1;
    SubBg_FillRect(self, (d % 7) * 4 + 4, (d / 7) * 3 + 8, 4, 3, 0);
    d = day - 1;
    self->day = day;
    SubBg_FillRect(self, (d % 7) * 4 + 4, (d / 7) * 3 + 8, 4, 3, (u059c::g_VramFreeOffset >> 5) + 4 + 0x4000);
    TextRenderer_PrintAt(self->text, *(u16 *)(self->unk23C4 + 2) + 0x10, U059_SCREEN(self), 0x1C, 1, s_Fmt_BirthdayState_Construct_0, day);
}

// 0x02006944
void SubBg_FillRect(void *self, int x, int y, int w, int h, u16 value) {
    u16 *dst = (u16 *)(0x06200000 + (y * 64 + x * 2 + 0x2000));
    for (int i = 0; i < h; i++) {
        MIi_CpuClear16(value, dst, w * 2);
        dst += 32;
    }
}

// 0x02006994
void *_ZN2vt9U16Buf768D0Ev(void *self) {
    _ZdlPv(self);
    return self;
}

// 0x020069a8
void *ScreenBuf_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

// 0x020069bc
void *ScreenBuf_Dtor(void *self) {
    return self;
}

// 0x020069c0
void ScreenBuf_CopyFrom(SizeBaseObj *self, const u16 *src) {
    BufRectVar r;
    BufRect_Copy((BufRectObj *)&r,
                  (const BufRectObj *)&RectTmp(view19c::s_ScreenBuf_CopyFrom_0.x, view19c::s_ScreenBuf_CopyFrom_0.y, self->unk4, self->unk8));
    r.vtable = vtbl_BufRectDst;
    r.buf = self;
    BufRect_CopyFrom(&r, src);
    BufRect_DtorBody(&r);
}

// 0x02006a38
void *BufRectDst_Dtor(void *self) {
    BufRect_DtorBody(self);
    return self;
}

// 0x02006a4c
void RectObj_Dtor(void *self) {
}

// 0x02006a50
SizeBaseObj *SizeBase_Construct(SizeBaseObj *self, int a, int b) {
    self->vtable = vtbl_SizeBase;
    self->unk4 = a;
    self->unk8 = b;
    return self;
}

}  // extern "C"

// 0x02006a64
template <> int Array<u16, 768>::Offset() const { return 0; }

// 0x02006a6c
template <> const u16 &Array<u16, 768>::At(int i) const { return m[i]; }

// 0x02006a78
template <> u16 &Array<u16, 768>::At(int i) { return m[i]; }

// 0x02006a84
template <> int Array<u16, 768>::Size() const { return 768; }

// 0x02006a8c
template <> const u16 *Array<u16, 768>::End() const { return m + 768; }

// 0x02006a98
template <> u16 *Array<u16, 768>::End() { return m + 768; }

// 0x02006aa4
template <> const u16 *Array<u16, 768>::Begin() const { return m; }

// 0x02006aac
template <> u16 *Array<u16, 768>::Begin() { return m; }

extern "C" {

// 0x02006ab4
void *ArrayU16x768_Construct(void *self) {
    *(void **)self = vtbl_ArrayU16x768;
    return self;
}

// 0x02006ac4
int _ZNK2vt9U16Buf7688ByteSizeEv(ScreenBuf768View *self) {
    return self->m0c.Size() * 2;
}

// 0x02006adc
const u16 *_ZNK2vt9U16Buf7684DataEv(const ScreenBuf768View *self) {
    return &self->m0c.At(0);
}

// 0x02006af4
u16 *_ZN2vt9U16Buf7684DataEv(ScreenBuf768View *self) {
    return &self->m0c.At(0);
}

// 0x02006b0c
const u16 *_ZNK2vt9U16Buf7683PtrEi(const ScreenBuf768View *self, int i) {
    return &self->m0c.At(i);
}

}  // extern "C"

/* Key function: emits the vtable and the thunks [T2]. */
// 0x02006b20
u16 *vt::U16Buf768::Ptr(int i) {
    ScreenBuf768View *self = (ScreenBuf768View *)this;
    return &self->m0c.At(i);
}

extern "C" {

// 0x02006b34
void *StateMsg_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

// 0x02006b48
void *BufRectDst_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

// 0x02006b5c
void *ArrayU16x768_Dtor(void *self) {
    return self;
}

// 0x02006b60
void *ArrayU16x768_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

// 0x02006b74
void BufRect_DtorBody(void *self) {
}

// 0x02006b78
int BufRect_Index(BufRectObj *self, const int *x, const int *y) {
    return (self->unk4 - *x) + self->unkC * (self->unk8 - *y);
}

// 0x02006ba0
BufRectObj *BufRect_Copy(BufRectObj *self, const BufRectObj *src) {
    RectObj_Copy(self, src);
    self->vtable = vtbl_BufRect;
    self->unk14 = 0;
    return self;
}

// 0x02006bc8
}  // extern "C"

/* The u16 buffer as the BufRect iterators see it (ScreenBuf slots 2 / 3). */
class BbBuf {
public:
    virtual ~BbBuf();
    virtual u16 &At(int i);
    virtual const u16 &At(int i) const;
    int width;   /* 0x4 */
    int height;  /* 0x8 */
    u16 &At(int x, int y) { return At(x + y * width); }
    const u16 &At(int x, int y) const { return At(x + y * width); }
};

namespace cfref { extern "C" BOOL InRange_U32(const u32 &v, const u32 &min, const u32 &max); }
/* Rectangle iterator over a u16 buffer (BufRect in game/TalkState.h). */
struct BbIter {
    void *vtable;  /* 0x00 */
    int x;         /* 0x04 */
    int y;         /* 0x08 */
    u32 w;         /* 0x0C */
    u32 h;         /* 0x10 */
    u32 index;     /* 0x14 */
    void *buf;     /* 0x18 */
};

struct BbPoint {
    int x;
    int y;
};
/* View of s_ScreenBuf_CopyFrom_0 for the buffer origin {x, y} at 0x244, declared 2 * 0x244 + 4 bytes long
   (globals_data.md "declared size": x loaded early, y after the rectangle's first stores). */
struct BirthdayStaticsView244 {
    u8 pre[0x244];
    BbPoint origin;
    u8 tail[0x240];
};
namespace view244 { extern "C" BirthdayStaticsView244 s_ScreenBuf_CopyFrom_0; }

/* Bounds of a buffer at the origin (RectObj, vtable vtbl_RectObj), built as a temporary. */
struct BbRect {
    void *vtable;
    int x;
    int y;
    u32 w;
    u32 h;
    BbRect(const BbPoint &p, const BbBuf &s) : vtable(vtbl_RectObj), x(p.x), y(p.y), w(s.width), h(s.height) {}
    BOOL Contains(const u32 &px, const u32 &py) const {
        BOOL in = FALSE;
        u32 maxY;
        u32 maxX = x + w - 1;
        if (cfref::InRange_U32(px, (const u32 &)x, maxX)) {
            maxY = y + h - 1;
            if (cfref::InRange_U32(py, (const u32 &)y, maxY)) {
                in = TRUE;
            }
        }
        return in;
    }
};

static inline BOOL BbContains(const BbIter *r, const u32 &px, const u32 &py) {
    BOOL in = FALSE;
    u32 maxY;
    u32 maxX = r->x + r->w - 1;
    if (cfref::InRange_U32(px, (const u32 &)r->x, maxX)) {
        maxY = r->y + r->h - 1;
        if (cfref::InRange_U32(py, (const u32 &)r->y, maxY)) {
            in = TRUE;
        }
    }
    return in;
}

static inline BOOL BbInBufAt(BbIter *it, const u32 &px, const u32 &py) {
    return BbRect(view244::s_ScreenBuf_CopyFrom_0.origin, *(BbBuf *)it->buf).Contains(px, py);
}

/* End test of a rectangle iterator: the cell at `index` lies outside the rectangle or outside its
   buffer. Stack slots: `y`, `x` declared first (later = higher address inside an inline), maxY
   before maxX; x is kept in a register until y is computed (`cx`). */
static inline BOOL BbAtEnd(BbIter *it) {
    u32 y;
    u32 x;
    u32 px = it->x + it->index % it->w;
    u32 py = it->y + it->index / it->w;
    BOOL end = !BbContains(it, px, py);
    if (!end) {
        u32 w = it->w;
        u32 idx = it->index;
        u32 cx = it->x + idx % w;
        y = it->y + idx / w;
        x = cx;
        end = !BbInBufAt(it, x, y);
    }
    return end;
}

static inline u16 &BbCellE(BbIter *it) {
    return ((BbBuf *)it->buf)->At(it->x + it->index % it->w, it->y + it->index / it->w);
}
static inline const u16 &BbCellC(const BbIter *it) {
    return ((const BbBuf *)it->buf)->At(it->x + it->index % it->w, it->y + it->index / it->w);
}
static inline u16 &BbCell(BbIter *it) {
    u32 idx = it->index;
    u32 w = it->w;
    BbBuf *b = (BbBuf *)it->buf;
    return b->At(it->x + idx % w, it->y + idx / w);
}

extern "C" {
/* Fills the rectangle of a u16 buffer with *src, cell by cell, until the iterator leaves the
   rectangle or the buffer. */
// 0x02006bc8
void BufRect_CopyFrom(void *self, const u16 *src) {
    BbIter *it = (BbIter *)self;
    while (!BbAtEnd(it)) {
        BbCellE(it) = *src;
        BufRectObj t;
        BufRect_InitCursor(&t, (BufRectObj *)it, (const int *)s_BufRect_CopyFrom_0);
    }
}

// 0x02006dd0
BOOL InRange_U32(const u32 *v, const u32 *min, const u32 *max) {
    BOOL r = FALSE;
    if (*min <= *v && *v <= *max) {
        r = TRUE;
    }
    return r;
}

// 0x02006df0
void BufRect_Dtor(void *self) {
}

// 0x02006df4
void BufRect_InitCursor(BufRectObj *self, BufRectObj *src, const int *step) {
    RectObj_Copy(self, src);
    self->vtable = vtbl_BufRect;
    self->unk14 = 0;
    int y = src->unk8 + src->unk14 / src->unkC;
    int x = src->unk4 + src->unk14 % src->unkC;
    self->unk14 = ((BufRectIndexV *)self)->Index(&x, &y);
    src->unk14 += *step;
}

// 0x02006e84
void SizeBase_VDtor(void *self) {
}

// 0x02006e88
void *Vt02174c8c_Dtor(void *self) {
    return self;
}

// 0x02006e8c
void *RectObj_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

// 0x02006ea0
void *SizeBase_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

// 0x02006eb4
void *Vt02174c8c_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

// 0x02006ec8
BufRectObj *RectObj_Copy(BufRectObj *self, const BufRectObj *src) {
    self->vtable = vtbl_RectObj;
    self->unk4 = src->unk4;
    self->unk8 = src->unk8;
    self->unkC = src->unkC;
    self->unk10 = src->unk10;
    return self;
}

// 0x02006ef8
void *BufRect_DeletingDtor(void *self) {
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
void BirthdayState_Dtor(void);
void BirthdayState_DeletingDtor(void);
void BirthdayState_Update(void);
void BirthdayState_Draw(void);
void State_DefaultDrawMain(void);
void BirthdayState_Load(void);
void MenuState_PostVBlank(void);
void State_DefaultOnNewDay(void);
void State_DefaultVfunc20(void);
void State_DefaultVfunc24(void);
void MenuState_OnMessage(void);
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
void ConsObj_Dtor(void);
void ConsObj_DeletingDtor(void);
void ScreenBuf_Dtor(void);
void ScreenBuf_DeletingDtor(void);
void BufRectDst_Dtor(void);
void BufRectDst_DeletingDtor(void);
void BufRect_Index(void);
void ArrayU16x768_Dtor(void);
void ArrayU16x768_DeletingDtor(void);
void Vt02174c8c_Dtor(void);
void Vt02174c8c_DeletingDtor(void);
void SizeBase_VDtor(void);
void SizeBase_DeletingDtor(void);
void RectObj_Dtor(void);
void RectObj_DeletingDtor(void);
void BufRect_Dtor(void);
void BufRect_DeletingDtor(void);
extern char s_Txt_BufRect_DeletingDtor_0[];
extern char s_Txt_BufRect_DeletingDtor_1[];
extern char s_Txt_BufRect_DeletingDtor_2[];
extern char s_Txt_BufRect_DeletingDtor_3[];
extern char s_Txt_BufRect_DeletingDtor_4[];
extern char s_Txt_BufRect_DeletingDtor_5[];
extern char s_Txt_BufRect_DeletingDtor_6[];
extern char s_Txt_BufRect_DeletingDtor_7[];
extern char s_Txt_BufRect_DeletingDtor_8[];
extern char s_Txt_BufRect_DeletingDtor_9[];
extern char s_Txt_BufRect_DeletingDtor_10[];
extern char s_Txt_BufRect_DeletingDtor_11[];
extern char s_Txt_BufRect_DeletingDtor_12[];
extern char s_Txt_BufRect_DeletingDtor_13[];
extern char s_Txt_BufRect_DeletingDtor_14[];
extern char s_Txt_BufRect_DeletingDtor_15[];
extern char s_Txt_BufRect_DeletingDtor_16[];
extern char s_Txt_BufRect_DeletingDtor_17[];
extern char s_Txt_BufRect_DeletingDtor_18[];
extern char s_Txt_BufRect_DeletingDtor_19[];
extern char s_Txt_BufRect_DeletingDtor_20[];
extern char s_Txt_BufRect_DeletingDtor_21[];
extern char s_Txt_BufRect_DeletingDtor_22[];
extern char s_Txt_BufRect_DeletingDtor_23[];
extern char s_Txt_BufRect_DeletingDtor_24[];
extern char s_Txt_BufRect_DeletingDtor_25[];
extern char s_Txt_BufRect_DeletingDtor_26[];
extern char s_Txt_BufRect_DeletingDtor_27[];
extern char s_Txt_BufRect_DeletingDtor_28[];
extern char s_Txt_BufRect_DeletingDtor_29[];
extern char s_Txt_BufRect_DeletingDtor_30[];
extern char s_Txt_BufRect_DeletingDtor_31[];
extern char s_Txt_BufRect_DeletingDtor_32[];
extern char s_Txt_BufRect_DeletingDtor_33[];
extern char s_Txt_BufRect_DeletingDtor_34[];
extern char s_Txt_BufRect_DeletingDtor_35[];
extern char s_Txt_BufRect_DeletingDtor_36[];
extern char s_Txt_BufRect_DeletingDtor_37[];
extern char s_Txt_BufRect_DeletingDtor_38[];
extern char s_Txt_BufRect_DeletingDtor_39[];
#pragma explicit_zero_data on
extern void *const s_BirthdayState_Construct_0[] = {
    (void *)s_Txt_BufRect_DeletingDtor_11, (void *)s_Txt_BufRect_DeletingDtor_17, (void *)s_Txt_BufRect_DeletingDtor_12,
    (void *)s_Txt_BufRect_DeletingDtor_13, (void *)s_Txt_BufRect_DeletingDtor_14, NULL,
    (void *)0x4, NULL, NULL,
    NULL, NULL, NULL,
    NULL, (void *)0x3, NULL,
    NULL, NULL, NULL,
    NULL,
};
extern const u32 s_BirthdayState_Update_0[] = {
    0x00000000, 0x00000002, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000003,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000002,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000006,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000005,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000004,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
};
extern void *const s_BirthdayState_Update_1[] = {
    (void *)s_Txt_BufRect_DeletingDtor_21, (void *)s_Txt_BufRect_DeletingDtor_8, (void *)s_Txt_BufRect_DeletingDtor_10,
    (void *)s_Txt_BufRect_DeletingDtor_16, (void *)s_Txt_BufRect_DeletingDtor_7, (void *)s_Txt_BufRect_DeletingDtor_2,
    (void *)s_Txt_BufRect_DeletingDtor_19, (void *)s_Txt_BufRect_DeletingDtor_3, (void *)s_Txt_BufRect_DeletingDtor_4,
    (void *)s_Txt_BufRect_DeletingDtor_18, (void *)s_Txt_BufRect_DeletingDtor_0, (void *)s_Txt_BufRect_DeletingDtor_9,
    (void *)s_Txt_BufRect_DeletingDtor_15, (void *)s_Txt_BufRect_DeletingDtor_1, (void *)s_Txt_BufRect_DeletingDtor_2,
    (void *)s_Txt_BufRect_DeletingDtor_20, (void *)s_Txt_BufRect_DeletingDtor_5, (void *)s_Txt_BufRect_DeletingDtor_6,
};
extern const u32 s_BirthdayState_Construct_1[] = {
    0x00000008,
};
extern const u32 s_BirthdayState_HandleTouch_0[] = {
    0x00000002,
};
extern const u32 s_BirthdayState_HandleTouch_1[] = {
    0x0000000e,
};
extern const u32 s_BirthdayState_HandleTouch_2[] = {
    0x00000002,
};
extern const u32 s_BirthdayState_HandleTouch_3[] = {
    0x00000014,
};
extern const u32 s_BirthdayState_HandleTouch_4[] = {
    0x00000002,
};
extern const u32 s_BirthdayState_HandleTouch_5[] = {
    0x00000018,
};
extern const u32 s_BirthdayState_HandleTouch_6[] = {
    0x00000002, 0x00000008, 0x00000004, 0x0000000d, 0x00000006, 0x00000014, 0x00000003, 0x00000018,
    0x00000005, 0x00000007, 0x00000007, 0x0000000f, 0x00000003, 0x00000013, 0x00000006, 0x0000001a,
    0x00000004, 0x00000005, 0x00000006, 0x0000000c, 0x00000006, 0x00000013, 0x00000005, 0x00000019,
    0x00000005, 0x00000005, 0x00000007, 0x0000000d, 0x00000005, 0x00000013, 0x00000006, 0x0000001a,
    0x00000005, 0x00000006, 0x00000007, 0x0000000e, 0x00000005, 0x00000014, 0x00000004, 0x00000019,
    0x00000006, 0x00000000, 0x00000004, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000003, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000002, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000004, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000003, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000002, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000006, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000005, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
};
u32 s_ScreenBuf_CopyFrom_0[] = {
    0xffff0000,
};
u32 s_BirthdayState_Construct_2[] = {
    0x00000000, 0x00000004, 0x00000000, 0x00000002,
};
void *s_BirthdayState_SelectSeason_0[] = {
    (void *)s_Txt_BufRect_DeletingDtor_22, (void *)s_Txt_BufRect_DeletingDtor_23, (void *)s_Txt_BufRect_DeletingDtor_24,
    (void *)s_Txt_BufRect_DeletingDtor_25, (void *)s_Txt_BufRect_DeletingDtor_26, (void *)s_Txt_BufRect_DeletingDtor_27,
    (void *)s_Txt_BufRect_DeletingDtor_28, (void *)s_Txt_BufRect_DeletingDtor_29, (void *)s_Txt_BufRect_DeletingDtor_30,
    (void *)s_Txt_BufRect_DeletingDtor_31, (void *)s_Txt_BufRect_DeletingDtor_32, (void *)s_Txt_BufRect_DeletingDtor_25,
    (void *)s_Txt_BufRect_DeletingDtor_33, (void *)s_Txt_BufRect_DeletingDtor_34, (void *)s_Txt_BufRect_DeletingDtor_35,
    (void *)s_Txt_BufRect_DeletingDtor_36, (void *)s_Txt_BufRect_DeletingDtor_33, (void *)s_Txt_BufRect_DeletingDtor_37,
    (void *)s_Txt_BufRect_DeletingDtor_38, (void *)s_Txt_BufRect_DeletingDtor_39, NULL,
    NULL,
};
void *vtbl_BirthdayState[] = {
    (void *)BirthdayState_Dtor, (void *)BirthdayState_DeletingDtor, (void *)BirthdayState_Update,
    (void *)BirthdayState_Draw, (void *)State_DefaultDrawMain, (void *)BirthdayState_Load,
    (void *)MenuState_PostVBlank, (void *)State_DefaultOnNewDay, (void *)State_DefaultVfunc20,
    (void *)State_DefaultVfunc24, (void *)MenuState_OnMessage, NULL,
    NULL,
};
void *vtbl_StateMsg[] = {
    (void *)StateMsg_Dtor, (void *)StateMsg_DeletingDtor,
};
/* (compiler-emitted vtable here) */
#pragma section s59_data2 begin
void *data_02174b98[] = {
    NULL, NULL, (void *)HeapArrayU8_Dtor,
    (void *)HeapArrayU8_DeletingDtor, (void *)HeapArrayU8_Begin, (void *)HeapArrayU8_BeginConst,
    (void *)HeapArrayU8_End, (void *)HeapArrayU8_EndConst, (void *)HeapArrayU8_Size,
    (void *)HeapArrayU8_At, (void *)HeapArrayU8_AtConst, (void *)HeapArrayU8_Offset,
    NULL, NULL, (void *)_ZN12UiButtonBaseD1Ev,
    (void *)_ZN12UiButtonBaseD0Ev, (void *)_ZN12UiButtonBase4DrawEv, (void *)_ZN12UiButtonBase6UpdateEv,
    (void *)_ZN12UiButtonBase7VFunc10Ev, NULL, NULL,
    (void *)_ZThn48_N12UiButtonBaseD1Ev, (void *)_ZThn48_N12UiButtonBaseD0Ev, NULL,
    NULL, (void *)_ZN11UiTouchBaseD1Ev, (void *)_ZN11UiTouchBaseD0Ev,
    NULL, NULL, (void *)ConsObj_Dtor,
    (void *)ConsObj_DeletingDtor, NULL, NULL,
};
void *vtbl_LocalU16Buffer[] = {
    (void *)ScreenBuf_Dtor, (void *)ScreenBuf_DeletingDtor, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL,
};
void *vtbl_BufRectDst[] = {
    (void *)BufRectDst_Dtor, (void *)BufRectDst_DeletingDtor, (void *)BufRect_Index,
    NULL, NULL,
};
void *vtbl_ArrayU16x768[] = {
    (void *)ArrayU16x768_Dtor, (void *)ArrayU16x768_DeletingDtor, (void *)_ZN5ArrayItLi768EE5BeginEv,
    (void *)_ZNK5ArrayItLi768EE5BeginEv, (void *)_ZN5ArrayItLi768EE3EndEv, (void *)_ZNK5ArrayItLi768EE3EndEv,
    (void *)_ZNK5ArrayItLi768EE4SizeEv, (void *)_ZN5ArrayItLi768EE2AtEi, (void *)_ZNK5ArrayItLi768EE2AtEi,
    (void *)_ZNK5ArrayItLi768EE6OffsetEv, NULL, NULL,
    (void *)Vt02174c8c_Dtor, (void *)Vt02174c8c_DeletingDtor, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
};
void *vtbl_SizeBase[] = {
    (void *)SizeBase_VDtor, (void *)SizeBase_DeletingDtor, NULL,
    NULL, NULL, NULL,
};
void *vtbl_RectObj[] = {
    (void *)RectObj_Dtor, (void *)RectObj_DeletingDtor,
};
u32 s_BufRect_CopyFrom_0[] = {
    0x00000001, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
};
void *vtbl_BufRect[] = {
    (void *)BufRect_Dtor, (void *)BufRect_DeletingDtor, (void *)BufRect_Index,
};
#pragma section s59_data2 end
char s_Txt_BufRect_DeletingDtor_0[] = "Ja";
char s_Txt_BufRect_DeletingDtor_1[] = "S\xc4";
char s_Txt_BufRect_DeletingDtor_2[] = "No";
char s_Txt_BufRect_DeletingDtor_3[] = "Oui";
char s_Txt_BufRect_DeletingDtor_4[] = "Non";
char s_Txt_BufRect_DeletingDtor_5[] = "S\xc5.";
char s_Txt_BufRect_DeletingDtor_6[] = "No.";
char s_Txt_BufRect_DeletingDtor_7[] = "Yes";
char s_Txt_BufRect_DeletingDtor_8[] = "\x82\xcd\x82\xa2";
char s_Txt_BufRect_DeletingDtor_9[] = "Nein";
char s_Txt_BufRect_DeletingDtor_10[] = "\x82\xa2\x82\xa2\x82\xa6";
char s_Txt_BufRect_DeletingDtor_11[] = "Birthday";
char s_Txt_BufRect_DeletingDtor_12[] = "Geburtstag";
char s_Txt_BufRect_DeletingDtor_13[] = "Compleanno";
char s_Txt_BufRect_DeletingDtor_14[] = "Cumplea\xc8os";
char s_Txt_BufRect_DeletingDtor_15[] = "\xff  va bene?";
char s_Txt_BufRect_DeletingDtor_16[] = "Is \xff  okay?";
char s_Txt_BufRect_DeletingDtor_17[] = "Anniversaire";
char s_Txt_BufRect_DeletingDtor_18[] = "Ist \xff  O.K.?";
char s_Txt_BufRect_DeletingDtor_19[] = "\xff , \xc0" "a te va ?";
char s_Txt_BufRect_DeletingDtor_20[] = "\xd3" "Est\xbd bien el \xff ?";
char s_Txt_BufRect_DeletingDtor_21[] = "\xff \x93\xfa\x82\xc5\x82\xa2\x82\xa2\x82\xc5\x82\xb7\x82\xa9\x81H";
char s_Fmt_BirthdayState_Construct_0[] = "%2d";
char s_Txt_BufRect_DeletingDtor_22[] = "Spring   ";
char s_Txt_BufRect_DeletingDtor_23[] = "Summer   ";
char s_Txt_BufRect_DeletingDtor_24[] = "Fall     ";
char s_Txt_BufRect_DeletingDtor_25[] = "Winter   ";
char s_Txt_BufRect_DeletingDtor_26[] = "Printemps";
char s_Txt_BufRect_DeletingDtor_27[] = "Et\xc2      ";
char s_Txt_BufRect_DeletingDtor_28[] = "Automne  ";
char s_Txt_BufRect_DeletingDtor_29[] = "Hiver    ";
char s_Txt_BufRect_DeletingDtor_30[] = "Fr\xd0hling ";
char s_Txt_BufRect_DeletingDtor_31[] = "Sommer   ";
char s_Txt_BufRect_DeletingDtor_32[] = "Herbst   ";
char s_Txt_BufRect_DeletingDtor_33[] = "Primavera";
char s_Txt_BufRect_DeletingDtor_34[] = "Estate   ";
char s_Txt_BufRect_DeletingDtor_35[] = "Autunno  ";
char s_Txt_BufRect_DeletingDtor_36[] = "Inverno  ";
char s_Txt_BufRect_DeletingDtor_37[] = "Verano   ";
char s_Txt_BufRect_DeletingDtor_38[] = "Oto\xc8o    ";
char s_Txt_BufRect_DeletingDtor_39[] = "Invierno ";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
