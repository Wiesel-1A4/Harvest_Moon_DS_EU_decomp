#include "game/ListState.h"
#include "game/TextPrinter.h"
#include "game/UiScreen.h"
#include "game/ConsObj.h"
#include "game/MenuState.h"

/* Layout of the list state as its constructor sees it (game/ListState.h ReadingList). */
struct RLView {
    void *vtable;            /* 0x0000 */
    int id;                  /* 0x0004 */
    StateMachine *owner;     /* 0x0008 */
    u8 unkC[0x23B4 - 0xC];   /* 0x000C */
    ConsObj res23B4;     /* 0x23B4 */
    UiButton button23C0;     /* 0x23C0 */
    u8 unk2400;              /* 0x2400 */
    u8 unk2401[3];
    UiButton button2404;     /* 0x2404 */
    UiButton button2444;     /* 0x2444 */
    int selectedId;          /* 0x2484 */
    int selected;            /* 0x2488 */
    u8 entries[0x2A68 - 0x248C];
    u16 count;               /* 0x2A68 */
    u16 unk2A6A;             /* 0x2A6A */
    u8 window2A6C[0x3044 - 0x2A6C];  /* 0x2A6C */
    u8 text3044[0x30];       /* 0x3044 */
    u16 mode;                /* 0x3074 */
    s16 unk3076;             /* 0x3076 */
    ConsMsgObj titles;       /* 0x3078 */
    ConsMsgObj texts;        /* 0x3080 */
    char title[0x20];        /* 0x3088 */
    u8 text30A8[0x6568 - 0x30A8];  /* 0x30A8 */
    int lineCount;           /* 0x6568 */
    u8 unk656C;              /* 0x656C */
    u8 unk656D;
    u16 unk656E;             /* 0x656E */
    int savedScrollY;        /* 0x6570 */
    int savedSelected;       /* 0x6574 */
};

class ReadingListObjV {
public:
    virtual ~ReadingListObjV();
    virtual void vfunc08();
};

extern "C" {

extern char vtbl_HeapArrayU8[];
extern char vtbl_ConsObj[];
extern char vtbl_ReadingList[];
extern char vtbl_ArrayU8x12000[];
extern char g_TouchFlags[];
extern char g_KeysPressed[];
extern char g_TouchY[];
extern char g_KeysRepeated[];
extern char g_TouchX[];
int StateMachine_ChangeState(StateMachine *self, int id, StateArg *arg, int arg4);
void SizeBase_Dtor(void *self);
void ReadingList_RebuildPage(RLView *self);
void ReadingList_OpenEntry(RLView *self);
void ReadingList_Highlight(RLView *self, int row);
void ReadingList_Select(RLView *self, int row);
void ReadingList_RowsToPrevHeading(RLView *self);
void ReadingList_RowsToNextHeading(RLView *self);
void ReadingList_ScrollUp(RLView *self);
void ReadingList_ScrollDown(RLView *self);
void ReadingList_CollectBooks(RLView *self);
void ReadingList_CollectLetters(RLView *self);
void ReadingList_CollectNewspapers(RLView *self);
void HeapArrayU16_Dtor2(void *self);
BOOL TouchArea_IsPressedRepeat(void *area);
int State_GetReturnState(int);
MenuState *MenuState_Construct(MenuState *self, StateMachine *owner, int id, int screen);
void MenuState_DtorBody(void *self);
int MenuState_Update(void *self, void *scene);
void MenuState_Draw(void *self, int a);
void MenuState_Load(void *self);
void MenuState_PostVBlank(void *self, void *ctx);
void TextRenderer_Construct(void *self, int main);
void TextWindow_Construct(void *self, int main);
void TextWindow_ScrollTo(TextWindow *win, int y);
void TextWindow_Update(TextWindow *win, int a1);
void TextWindow_Draw(void *self, int);
void TextWindow_LoadVram(void *self);
void Fade_Start(int a0, int a1, int a2);
int Fade_IsActive(int);
int Sound_PlaySeq(int se, int a1);
void Map_PutPatch(void *, int, int, int);
int Letter_CountNew(void);
int Newspaper_CountNew(void);
void *FieldScene_GetMap(void *ctx, int);
void Player_LiftItemInFront(void *ctx, int, int, int);

// 0x02007070
/* Constructor of the list states 0x6E..0x73: three touch buttons, text window and renderer, entries. */
RLView *ReadingList_Construct(RLView *self, StateMachine *owner, int id) {
    MenuState_Construct((MenuState *)self, owner, id, 1);
    self->vtable = vtbl_ReadingList;
    ConsObj_Construct(&self->res23B4);
    UI_BUTTON_CONSTRUCT(b0, self->button23C0, (_ZTV13UiTouchButton + 0x8), (_ZTV13UiTouchButton + 0x24));
    UI_BUTTON_CONSTRUCT(b1, self->button2404, (_ZTV13UiTouchButton + 0x8), (_ZTV13UiTouchButton + 0x24));
    UI_BUTTON_CONSTRUCT(b2, self->button2444, (_ZTV13UiTouchButton + 0x8), (_ZTV13UiTouchButton + 0x24));
    TextWindow_Construct(self->window2A6C, 0);
    TextRenderer_Construct(self->text3044, 0);
    ConsMsg_Init(&self->titles);
    ConsMsg_Init(&self->texts);
    *(void **)&self->text30A8 = vtbl_ArrayU8x12000;
    self->count = 0;
    switch (self->id) {
    case 0x6e:
        ReadingList_CollectBooks(self);
        break;
    case 0x6f:
    case 0x72:
        ReadingList_CollectLetters(self);
        break;
    case 0x70:
    case 0x73:
        ReadingList_CollectNewspapers(self);
        break;
    }
    ConsObj_Load(&self->res23B4, 0x12, 0x20, 4, 0);
    CellSprite_LoadCells(&self->button23C0, &self->res23B4, 2);
    self->button23C0.pos.x = 0x1000;
    self->button23C0.pos.y = 0xb400;
    self->button23C0.touch.x = -0x10;
    self->button23C0.touch.y = -0xc;
    self->button23C0.touch.w = 0x20;
    self->button23C0.touch.h = 0x18;
    CellSprite_LoadCells(&self->button2404, &self->res23B4, 0);
    self->button2404.pos.x = 0x1000;
    self->button2404.pos.y = 0x8400;
    self->button2404.touch.x = -0x10;
    self->button2404.touch.y = -0xc;
    self->button2404.touch.w = 0x20;
    self->button2404.touch.h = 0x18;
    CellSprite_LoadCells(&self->button2444, &self->res23B4, 1);
    self->button2444.pos.x = 0x1000;
    self->button2444.pos.y = 0x9c00;
    self->button2444.touch.x = -0x10;
    self->button2444.touch.y = -0xc;
    self->button2444.touch.w = 0x20;
    self->button2444.touch.h = 0x18;
    self->selected = -1;
    self->selectedId = -1;
    self->mode = 0;
    self->unk656C = 0;
    self->unk2400 = 0;
    self->savedScrollY = 0;
    self->savedSelected = -1;
    return self;
}

// 0x02007384
void *ArrayU8x12000_Dtor(void *self) {
    return self;
}

// 0x02007388
void *ConsMsg_Dtor(void *self) {
    *(void **)self = vtbl_ConsMsg;
    ConsMsg_Free((ConsMsgObj *)self);
    return self;
}

#define RL_AT(self, off) ((u8 *)(self) + (off))

/* Destructor body (inlined into D1 and D0): messages, text buffer, window screens, cells, base. */
static inline void ReadingList_Destroy(RLView *self) {
    self->texts.vtable = vtbl_ConsMsg;
    ConsMsg_Free(&self->texts);
    self->titles.vtable = vtbl_ConsMsg;
    ConsMsg_Free(&self->titles);
    *(void **)self->text3044 = vtbl_HeapArrayU8;
    if (((IArray<u8> *)self->text3044)->Offset() == 0) {
        _ZdaPv(*(void **)RL_AT(self, 0x304C));
        *(u32 *)RL_AT(self, 0x3048) = 0;
    }
    HeapArrayU16_Dtor2(RL_AT(self, 0x3038));
    SizeBase_Dtor(RL_AT(self, 0x302C));
    HeapArrayU16_Dtor2(RL_AT(self, 0x2A78));
    SizeBase_Dtor(RL_AT(self, 0x2A6C));
    self->res23B4.vtable = vtbl_ConsObj;
    ConsObj_Free(&self->res23B4);
    MenuState_DtorBody(self);
}

/* D1 */
// 0x020073a8
RLView *ReadingList_Dtor(RLView *self) {
    ReadingList_Destroy(self);
    return self;
}

/* D0 */
// 0x02007480
RLView *ReadingList_DeletingDtor(RLView *self) {
    ReadingList_Destroy(self);
    _ZdlPv(self);
    return self;
}
#define RL_WINDOW(self) ((TextWindow *)(self)->window2A6C)
#define RL_TOUCH_FLAGS (*(u8 *)g_TouchFlags)
#define RL_TOUCH_X (*(u16 *)g_TouchX)
#define RL_TOUCH_Y (*(u16 *)g_TouchY)
#define RL_KEYS_TRG (*(u16 *)g_KeysPressed)
#define RL_KEYS_REP (*(u16 *)g_KeysRepeated)

// 0x02007560
/* Update: back/heading buttons, then the list (touch / keys) or the opened entry (scrolling). */
int ReadingList_Update(RLView *self, void *scene) {
    if (Fade_IsActive(0)) {
        return 1;
    }
    self->button23C0.VCall3();
    if (self->button23C0.touch.state == 1 || (RL_KEYS_TRG & 2)) {
        Sound_PlaySeq(0x6d, 2);
        switch (self->mode) {
        case 1:
            self->unk2400 = 1;
            Fade_Start(6, 0, 0);
            return 1;
        case 3:
        case 4:
        case 5:
            self->mode = 0;
            Fade_Start(6, 0, 0);
            return 1;
        }
    }
    self->button2404.VCall3();
    if (self->mode == 3 && self->button2404.touch.state == 1) {
        Sound_PlaySeq(0x6d, 2);
        ReadingList_RowsToPrevHeading(self);
        self->mode = 4;
    }
    self->button2444.VCall3();
    if (self->mode == 3 && self->button2444.touch.state == 1) {
        Sound_PlaySeq(0x6d, 2);
        ReadingList_RowsToNextHeading(self);
        self->mode = 5;
    }
    if (MenuState_Update(self, scene)) {
        return 1;
    }
    u16 mode = self->mode;
    switch (mode) {
    case 0:
        ReadingList_RebuildPage(self);
        Fade_Start(1, 0, 0);
        self->unk656C = 1;
        self->mode++;
        return 1;
    case 1: {
        u16 scroll = RL_WINDOW(self)->scrollY;
        int top = scroll >> 4;
        if (RL_TOUCH_FLAGS & 8) {
            int tx = RL_TOUCH_X >> 3;
            if (tx >= 4 && tx < 0x1c) {
                u32 row = ((RL_TOUCH_Y >> 3) - 5) >> 1;
                if (row < 9 && row < self->count) {
                    ReadingList_Select(self, top + row);
                    Fade_Start(6, 0, 0);
                    self->mode++;
                    return 1;
                }
            }
        } else {
            u16 keys = RL_KEYS_TRG | RL_KEYS_REP;
            if (keys & 0x40) {
                int sel = self->selected;
                if (sel == -1) {
                    ReadingList_Highlight(self, top);
                } else if (sel > 0) {
                    if (sel <= top) {
                        TextWindow_ScrollTo(RL_WINDOW(self), scroll - 0x10);
                        ReadingList_ScrollUp(self);
                    }
                    ReadingList_Highlight(self, self->selected - 1);
                }
                return 1;
            }
            if (keys & 0x80) {
                int sel = self->selected;
                if (sel == -1) {
                    ReadingList_Highlight(self, top);
                } else if (sel < self->count - 1) {
                    if (top + 7 < sel) {
                        TextWindow_ScrollTo(RL_WINDOW(self), scroll + 0x10);
                        ReadingList_ScrollDown(self);
                    }
                    ReadingList_Highlight(self, self->selected + 1);
                }
                return 1;
            }
            if ((RL_KEYS_TRG & 1) && self->selected != -1) {
                ReadingList_Select(self, self->selected);
                Fade_Start(6, 0, 0);
                self->mode++;
                return 1;
            }
        }
        break;
    }
    case 2:
        ReadingList_OpenEntry(self);
        Fade_Start(1, 0, 0);
        self->unk656C = 0;
        self->mode++;
        return 1;
    case 3: {
        u16 scroll = RL_WINDOW(self)->scrollY;
        int top = scroll >> 4;
        if ((RL_KEYS_TRG | RL_KEYS_REP) & 0x40) {
            if (top > 0) {
                TextWindow_ScrollTo(RL_WINDOW(self), scroll - 0x10);
                ReadingList_ScrollUp(self);
            }
            return 1;
        }
        if ((RL_KEYS_TRG | RL_KEYS_REP) & 0x80) {
            if (top < self->lineCount - 9) {
                TextWindow_ScrollTo(RL_WINDOW(self), scroll + 0x10);
                ReadingList_ScrollDown(self);
            }
            return 1;
        }
        break;
    }
    case 4:
        if (--self->unk3076 < 0) {
            self->mode = 3;
            return 1;
        }
        TextWindow_ScrollTo(RL_WINDOW(self), RL_WINDOW(self)->scrollY - 0x10);
        ReadingList_ScrollUp(self);
        return 1;
    case 5:
        if (--self->unk3076 < 0) {
            self->mode = 3;
            return 1;
        }
        TextWindow_ScrollTo(RL_WINDOW(self), RL_WINDOW(self)->scrollY + 0x10);
        ReadingList_ScrollDown(self);
        return 1;
    }
    if (mode == 1 || mode == 3) {
        TextWindow_Update(RL_WINDOW(self), 1);
    }
    if (TouchArea_IsPressedRepeat(self->window2A6C + 0x5c)) {
        ReadingList_ScrollUp(self);
    }
    if (TouchArea_IsPressedRepeat(self->window2A6C + 0xa0)) {
        ReadingList_ScrollDown(self);
    }
    return 1;
}

/* Draw: base, the back button, the heading buttons (list mode only) and the text window. */
// 0x02007af0
void ReadingList_Draw(RLView *self, int a) {
    MenuState_Draw(self, a);
    self->button23C0.VCall2();
    if (!self->unk656C) {
        self->button2404.VCall2();
        self->button2444.VCall2();
    }
    TextWindow_Draw(self->window2A6C, 1);
}
// 0x02007b58
void ReadingList_Load(ReadingList *self) {
    MenuState_Load(self);
    TextWindow_LoadVram(self->textWindow);
}

// 0x02007b74
void ReadingList_PostVBlank(ReadingList *self, void *ctx) {
    if (Fade_IsActive(0) != 0) {
        return;
    }
    if (self->unk2400) {
        if ((u32)(self->id - 0x72) <= 1 && !Newspaper_CountNew() && !Letter_CountNew()) {
            Map_PutPatch(FieldScene_GetMap(ctx, 1), 0x2b, 0x40, 0x1305);
        }
        if (self->id == 0x72 && self->flaggedLetters != 0) {
            Player_LiftItemInFront(ctx, 0x17b, 0, self->flaggedLetters);
        }
        int next = State_GetReturnState(self->owner->prevState);
        StateArg arg;
        arg.unk0 = 0;
        StateMachine_ChangeState(self->owner, next, &arg, 0);
        return;
    }
    MenuState_PostVBlank(self, ctx);
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void ReadingList_Dtor(void);
void ReadingList_DeletingDtor(void);
void ReadingList_Update(void);
void ReadingList_Draw(void);
void State_DefaultDrawMain(void);
void ReadingList_Load(void);
void ReadingList_PostVBlank(void);
void State_DefaultOnNewDay(void);
void State_DefaultVfunc20(void);
void State_DefaultVfunc24(void);
void MenuState_OnMessage(void);
void ArrayU8x12000_Dtor(void);
void ArrayU8x12000_DeletingDtor(void);
void ArrayU8x12000_Begin(void);
void ArrayU8x12000_BeginConst(void);
void ArrayU8x12000_End(void);
void ArrayU8x12000_EndConst(void);
void ArrayU8x12000_Size(void);
void ArrayU8x12000_At(void);
void ArrayU8x12000_AtConst(void);
void ArrayU8x12000_Offset(void);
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
u32 data_02174ef0[] = {
    0xffff0000, 0x00000000, 0x00000002, 0x00000004, 0x00000000, 0x00000000,
};
void *vtbl_ReadingList[] = {
    (void *)ReadingList_Dtor, (void *)ReadingList_DeletingDtor, (void *)ReadingList_Update,
    (void *)ReadingList_Draw, (void *)State_DefaultDrawMain, (void *)ReadingList_Load,
    (void *)ReadingList_PostVBlank, (void *)State_DefaultOnNewDay, (void *)State_DefaultVfunc20,
    (void *)State_DefaultVfunc24, (void *)MenuState_OnMessage, NULL,
    NULL,
};
void *vtbl_ArrayU8x12000[] = {
    (void *)ArrayU8x12000_Dtor, (void *)ArrayU8x12000_DeletingDtor, (void *)ArrayU8x12000_Begin,
    (void *)ArrayU8x12000_BeginConst, (void *)ArrayU8x12000_End, (void *)ArrayU8x12000_EndConst,
    (void *)ArrayU8x12000_Size, (void *)ArrayU8x12000_At, (void *)ArrayU8x12000_AtConst,
    (void *)ArrayU8x12000_Offset, NULL, NULL,
};
void *vtbl_ConsMsg[] = {
    (void *)ConsMsg_Dtor, (void *)ConsMsg_DeletingDtor, NULL,
    NULL, (void *)ConsObj_Dtor, (void *)ConsObj_DeletingDtor,
    NULL, NULL, (void *)_ZN12UiButtonBaseD1Ev,
    (void *)_ZN12UiButtonBaseD0Ev, (void *)_ZN12UiButtonBase4DrawEv, (void *)_ZN12UiButtonBase6UpdateEv,
    (void *)_ZN12UiButtonBase7VFunc10Ev, NULL, NULL,
    (void *)_ZThn48_N12UiButtonBaseD1Ev, (void *)_ZThn48_N12UiButtonBaseD0Ev, NULL,
    NULL, (void *)_ZN11UiTouchBaseD1Ev, (void *)_ZN11UiTouchBaseD0Ev,
    NULL, NULL, (void *)HeapArrayU8_Dtor,
    (void *)HeapArrayU8_DeletingDtor, (void *)HeapArrayU8_Begin, (void *)HeapArrayU8_BeginConst,
    (void *)HeapArrayU8_End, (void *)HeapArrayU8_EndConst, (void *)HeapArrayU8_Size,
    (void *)HeapArrayU8_At, (void *)HeapArrayU8_AtConst, (void *)HeapArrayU8_Offset,
    NULL, NULL, (void *)Vt02174868_Dtor,
    (void *)Vt02174868_DeletingDtor, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL,
};
void *vtbl_HeapArrayU16[] = {
    (void *)HeapArrayU16_Dtor, (void *)HeapArrayU16_DeletingDtor, (void *)_ZN9HeapArrayItE5BeginEv,
    (void *)_ZNK9HeapArrayItE5BeginEv, (void *)_ZN9HeapArrayItE3EndEv, (void *)_ZNK9HeapArrayItE3EndEv,
    (void *)_ZNK9HeapArrayItE4SizeEv, (void *)_ZN9HeapArrayItE2AtEi, (void *)_ZNK9HeapArrayItE2AtEi,
    (void *)_ZNK9HeapArrayItE6OffsetEv,
};
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
