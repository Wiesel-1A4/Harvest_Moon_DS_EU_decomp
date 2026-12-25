#ifndef GAME_UISCREEN_H
#define GAME_UISCREEN_H

#include "types.h"
#include "game/StateMachine.h"
#include "game/ConsObj.h"
#include "game/cons_msg.h"

/*
 * Harvest Sprite Station screens (states 0x32..0x40, 0x0204B2E0..0x0205226C and the program base class at 0x02053218).
 * Names are the constructor addresses; layouts are only verified where code uses them.
 * The classes are polymorphic, but the original vtables are still data_XXXXXXXX objects, so
 * constructors/destructors are written as free functions with explicit vptr stores
 * ("explicit-vptr" model, see include/game/GameClock.h) and virtual calls go through
 * the vtable by hand.
 */

#define UI_GD_ASSERT_OFFSET(type, field, off) \
    typedef char __check_##type##_##field[((unsigned long)&((type *)0)->field == (off)) ? 1 : -1]

typedef void (*UiVFunc)(void *self);

/* OBJ graphics holder ConsObj: game/ConsObj.h; message block ConsMsgObj: game/cons_msg.h. */

/* Position/state block at +4 of the drawable objects (passed to UiPos_SetShown / UiPos_SetVisible). */
struct UiPos {
    s32 x;         /* 0x0 */
    s32 y;         /* 0x4 */
    int unk8;      /* 0x8 */
    u8 unkC;       /* 0xC */
    u8 unkD;       /* 0xD */
    u8 flagsE;     /* 0xE: bit 0 */
    u8 unkF;       /* 0xF */
};

/* Shows (show != 0) or hides a drawable by its position block. */
extern "C" void UiPos_SetVisible(UiPos *pos, int show);

/*
 * Drawable UI object base (virtual slots 2/3). Declared polymorphic for the virtual calls
 * only: never constructed/destroyed by the compiler.
 */
class UiDrawable {
public:
    virtual ~UiDrawable();
    virtual void VCall2();  /* slot 2 (0x08): draw? */
    virtual void VCall3();  /* slot 3 (0x0C) */

    UiPos pos;              /* 0x04 */

    void SetPos(s32 x, s32 y) {
        pos.x = x;
        pos.y = y;
    }
    void SetVisible(int show) { UiPos_SetVisible(&pos, show); }
};

/* Cell-animation sprite (0x30 bytes, vtable _ZTV14UiButtonSprite+0x8; ctors 0x02018D34, 0x02018D08 and
   UiButtonSprite_ConstructAt / UiButtonSprite_ConstructAt2(self, cell, a2, a3, x, y); destroyed without code). */
class ButtonSpriteView : public UiDrawable {
public:
    u8 unk14[0x1C];    /* 0x14: text/cell state (SpriteAnim_Play) */
};

/* Touch area (second base of UiButton at +0x30; vptr chain 021749f4 -> 021749e4 -> ...). */
struct UiTouchArea {
    void *vtable;  /* 0x0 */
    s16 x;         /* 0x4 */
    s16 y;         /* 0x6 */
    s16 w;         /* 0x8 */
    s16 h;         /* 0xA */
    int state;     /* 0xC: 2 = released/activated? */
};

extern "C" char _ZTV12UiButtonBase[];
extern "C" char _ZTV11UiTouchBase[];
extern "C" char _ZTV13UiTouchButton[];
extern "C" ButtonSpriteView *UiButtonSprite_Construct(ButtonSpriteView *self);

/* Touch button (0x40 bytes): ButtonSpriteView + UiTouchArea; constructed inline (UI_BUTTON_CONSTRUCT). */
class UiButton : public ButtonSpriteView {
public:
    UiTouchArea touch; /* 0x30 */

    /* Inline base constructors (ButtonSpriteView out of line, UiTouchArea inline). */
    void InitBases() {
        UiButtonSprite_Construct(this);
        touch.vtable = (_ZTV11UiTouchBase + 0x8);
        touch.x = 0;
        touch.y = 0;
        touch.w = 0;
        touch.h = 0;
        touch.state = 0;
    }
};

/* Touch button with a base y position (0x44 bytes): moves 3 pixels up (vtables _ZTV15UiTouchButtonUp
   +0x8 / +0x24) or down (_ZTV17UiTouchButtonDown +0x8 / +0x24) while pressed (game/UiSprite.h). */
class UiButtonY : public UiButton {
public:
    int baseY;  /* 0x40 */
};

/*
 * Inline constructor of a button member: the base parts go through a pointer to the member,
 * the vptr stores through the owner (that is how the original compiler addressed them).
 * Intermediate class vtables _ZTV12UiButtonBase+0x8/_ZTV12UiButtonBase+0x24, final ones vt0/vt30.
 */
#define UI_BUTTON_CONSTRUCT(ptr, member, vt0, vt30)     do {         UiButton *ptr = &(member);         ptr->InitBases();         *(void **)&(member) = (_ZTV12UiButtonBase + 0x8);         ptr->touch.vtable = (_ZTV12UiButtonBase + 0x24);         *(void **)&(member) = (vt0);         ptr->touch.vtable = (vt30);     } while (0)

/* OAM attributes 0..2 of a sprite (copied by UiIconSprite_SetOam). */
struct OamAttrs {
    union {
        u32 attr01;
        struct {
            u16 attr0;
            u16 attr1;
        };
    };
    u16 attr2;
};

/* Sprite with its own OAM attributes (0x1C bytes, ctor 0x02018960 / 0x02018914, vtable
   (_ZTV12UiIconSprite + 0x8); destroyed without code). */
class IconSpriteView : public UiDrawable {
public:
    u8 unk14[2];       /* 0x14 */
    u16 attr0;         /* 0x16 */
    u16 attr1;         /* 0x18 */
    u16 attr2;         /* 0x1A */
};

/*
 * Icon button (0x2C bytes): an IconSpriteView sprite with a UiTouchArea at +0x1C (constructor
 * IconButton_Construct: vtables _ZTV12UiIconButton+0x8 / _ZTV12UiIconButton+0x24, intermediate _ZTV16UiIconButtonBase+0x8 /
 * +0x24 (UiIconButtonBase); destructor _ZN12UiIconButtonD1Ev; Update _ZN16UiIconButtonBase6UpdateEv, Draw _ZN16UiIconButtonBase4DrawEv in
 * src/ui_sprite_02018c90.cpp). The list menus place them in their text window (ListMenu.h).
 */
class IconButton : public IconSpriteView {
public:
    UiTouchArea touch;  /* 0x1C */
};

UI_GD_ASSERT_OFFSET(IconButton, touch, 0x1C);
typedef char __check_IconButton_size[(sizeof(IconButton) == 0x2C) ? 1 : -1];

/*
 * Base class of the station programs (states 0x33..0x40, 0x1E38 bytes), a State of the StateMachine (State::id, owner):
 * ctor 0x02053218(self, owner, id, unk, unk),
 * dtor body 0x0205361C. Vtable slots (derived): 0 D1, 1 D0, 2 Update (base 0x020536CC),
 * 3 Draw (base 0x020537EC), 4 State_DefaultDrawMain, 5 (base 0x02053844), 6 (base 0x02053854),
 * 7 OnNewDay (base 0x020538EC: closes the program and returns to 0x32).
 */
struct BottomWindow;

struct StationProgram {
    void *vtable;           /* 0x0000: vtbl_StationProgram (base vtables vtbl_State, vtbl_FieldStateBase) */
    int id;                 /* 0x0004: State::id */
    StateMachine *owner;    /* 0x0008: State::owner */
    u8 window[0x1D98];      /* 0x000C: BottomWindow (FieldStateBase::window, game/BottomWindow.h) */
    u16 stateArg;            /* 0x1DA4: ctor argument; passed on in the StateArg when closing */
    u16 nextState;          /* 0x1DA6: state entered when closing (0x32, 0x33 at night, the return state for 0x40) */
    u8 closing;             /* 0x1DA8: set by the close button (StationProgram_PostVBlank changes the state) */
    u8 pad1DA9[3];
    ConsObj res1DAC;    /* 0x1DAC */
    UiButton button1DB8;    /* 0x1DB8: close button (vtables _ZTV13UiTouchButton+0x8 / _ZTV13UiTouchButton+0x24) */
    ConsObj res1DF8;    /* 0x1DF8 */
    ButtonSpriteView obj1E04;    /* 0x1E04 */
    u8 noCloseButton;             /* 0x1E34: ctor argument: 1 = no close button and no switch to 0x33 at night */
    u8 unk1E35[3];          /* 0x1E35 */

    BottomWindow *Window() { return (BottomWindow *)window; }
};

UI_GD_ASSERT_OFFSET(StationProgram, stateArg, 0x1DA4);
UI_GD_ASSERT_OFFSET(StationProgram, button1DB8, 0x1DB8);
UI_GD_ASSERT_OFFSET(StationProgram, res1DF8, 0x1DF8);
typedef char __check_Obj02053218_size[(sizeof(StationProgram) == 0x1E38) ? 1 : -1];

extern "C" {
int StateMachine_Message(StateMachine *self, StateMsg *msg);
int StateMachine_ChangeState(StateMachine *self, int id, StateArg *arg, int arg4);
void UiPos_SetShown(UiPos *pos, int show);
IconSpriteView *UiIconSprite_Construct(IconSpriteView *self);
/* Loads icon `index` of /console/icon.bin into OBJ tile `tile` / palette `palette` for the
   sprite (src/icon_020189c8.cpp). */
void Icon_Load256(IconSpriteView *self, int index, int tile, int palette, int mainScreen);
/* The same for a graphic loaded by ItemIcon_Load(index, format, tile, palette, mainScreen). */
void Icon_LoadGraphic(IconSpriteView *self, int index, int format, int tile, int palette, int mainScreen);
ButtonSpriteView *UiButtonSprite_Construct2(ButtonSpriteView *self);
void CellSprite_LoadCells(UiDrawable *self, ConsObj *res, int a2);
void TextSlot_Set(int a0, const char *text);
BOOL Fade_IsActive(int a0);
int Rand_UpTo(int n);
void SpriteAnim_Play(void *self, int value, int a2);
void _ZdlPv(void *p);
}

extern "C" StationProgram *StationProgram_Construct(StationProgram *self, StateMachine *owner, int id, int a3, u8 a4);
extern "C" StationProgram *StationProgram_DtorBody(StationProgram *self);
extern "C" BOOL StationProgram_Update(StationProgram *self, int arg);
extern "C" void StationProgram_Draw(StationProgram *self);
extern "C" void StationProgram_Load(StationProgram *self);
extern "C" void StationProgram_PostVBlank(StationProgram *self, int arg);

#define NUM_EVENT_ITEMS 0x54

/* Screen 0x0204C7B4 (vtable vtbl_SpriteInfoChannel). */
struct SpriteInfoChannel : StationProgram {
    ConsObj res1E38;          /* 0x1E38 */
    ButtonSpriteView obj1E44;          /* 0x1E44 */
    ConsObj res1E74;          /* 0x1E74 */
    UiButton button1E80;          /* 0x1E80 */
    UiButton button1EC0;          /* 0x1EC0 */
    u8 flags[NUM_EVENT_ITEMS];    /* 0x1F00: event flag (SpriteInfoChannel_IsSpriteBack) per index */
    int count;                    /* 0x1F54: number of set flags */
    int state;                    /* 0x1F58 */
    ConsMsgObj text1F5C;         /* 0x1F5C */
    u16 unk1F64;                  /* 0x1F64 */
    u16 nameId;                  /* 0x1F66 */
    u16 unk1F68;                  /* 0x1F68 */
    u16 rank;                  /* 0x1F6A */
    u16 unk1F6C;                  /* 0x1F6C */
    u16 unk1F6E;                  /* 0x1F6E */
};

UI_GD_ASSERT_OFFSET(SpriteInfoChannel, text1F5C, 0x1F5C);

/* Screen 0x0204D460 (vtable vtbl_FarmKingChannel). */
struct FarmKingChannel : StationProgram {
    ConsObj res1E38;  /* 0x1E38 */
    ButtonSpriteView obj1E44;  /* 0x1E44 */
    int state;            /* 0x1E74 */
    ConsMsgObj text1E78; /* 0x1E78 */
};

UI_GD_ASSERT_OFFSET(FarmKingChannel, text1E78, 0x1E78);

/* Element of the 25-entry array at +0x248C of MusicPlayer (0x20 bytes). */
struct MusicPlayerEntry {
    u8 enabled;        /* 0x00 */
    u8 unk1[3];        /* 0x01 */
    IconSpriteView obj;   /* 0x04 */
};

/*
 * Screen 0x0204E20C (vtable vtbl_MusicPlayer); base class with ctor 0x020185C0, dtor body
 * 0x02018808, update 0x0201889C, draw 0x020188AC.
 */
struct MusicPlayer {
    void *vtable;               /* 0x0000 */
    int id;                     /* 0x0004: State::id */
    StateMachine *owner;        /* 0x0008: State::owner */
    u8 unkC[0x23B4 - 0xC];      /* 0x000C */
    ConsObj res23B4;        /* 0x23B4 */
    UiButton button23C0;        /* 0x23C0 */
    UiButton button2400;        /* 0x2400 */
    u8 closing;                 /* 0x2440 */
    u8 unk2441[3];              /* 0x2441 */
    ConsObj res2444;        /* 0x2444 */
    ButtonSpriteView obj2450;        /* 0x2450 */
    s16 unk2480;                /* 0x2480 */
    s16 unk2482;                /* 0x2482 */
    int selected;               /* 0x2484: 0x1A = none */
    u16 savedBgm;                /* 0x2488 */
    u8 unk248A[2];              /* 0x248A */
    MusicPlayerEntry elems[25];     /* 0x248C */
    u8 obj27AC[0xC];            /* 0x27AC: dtor 0x0200538C */
    u8 obj27B8[0x5B4];          /* 0x27B8: dtor 0x02008BC8 */
    u8 obj2D6C[0xC];            /* 0x2D6C: dtor 0x0200538C */
    u8 obj2D78[0xC];            /* 0x2D78: dtor 0x02008BC8 */
    HeapArray<u8> obj2D84;        /* 0x2D84 */
    u8 unk2D90[0x24];           /* 0x2D90 */
    u16 state;                  /* 0x2DB4 */
    u8 unk2DB6[2];              /* 0x2DB6 */
    ConsMsgObj text2DB8;       /* 0x2DB8 */
};

UI_GD_ASSERT_OFFSET(MusicPlayer, elems, 0x248C);
UI_GD_ASSERT_OFFSET(MusicPlayer, obj27AC, 0x27AC);
UI_GD_ASSERT_OFFSET(MusicPlayer, obj2D84, 0x2D84);
UI_GD_ASSERT_OFFSET(MusicPlayer, text2DB8, 0x2DB8);

/* Screen 0x0204F090 (vtable vtbl_ValleyNews): three text lines. */
struct ValleyNewsChannel : StationProgram {
    ConsObj res1E38;  /* 0x1E38 */
    ButtonSpriteView obj1E44;  /* 0x1E44 */
    int state;            /* 0x1E74 */
    ConsMsgObj text1E78; /* 0x1E78 */
    u16 text1;            /* 0x1E80 */
    u16 text2;            /* 0x1E82 */
    u16 text3;            /* 0x1E84: 0x41 = none */
};

UI_GD_ASSERT_OFFSET(ValleyNewsChannel, text3, 0x1E84);

/*
 * Screen 0x02050E10 (base class with ctor 0x020185C0 / dtor body 0x02018808, like
 * MusicPlayer).
 */
struct TutorialMenu {
    void *vtable;               /* 0x0000 */
    int id;                     /* 0x0004: State::id */
    StateMachine *owner;        /* 0x0008: State::owner */
    u8 unkC[0x23B4 - 0xC];      /* 0x000C */
    ConsObj res23B4;        /* 0x23B4 */
    UiButton button23C0;        /* 0x23C0 */
    u8 closing;                 /* 0x2400 */
    u8 unk2401[3];              /* 0x2401 */
    int selected;               /* 0x2404: -1 = none */
    u16 scriptCount;                /* 0x2408 */
    u8 unk240A[2];              /* 0x240A */
    u8 obj240C[0xC];            /* 0x240C: dtor 0x0200538C */
    u8 obj2418[0x5B4];          /* 0x2418: dtor 0x02008BC8 */
    u8 obj29CC[0xC];            /* 0x29CC: dtor 0x0200538C */
    u8 obj29D8[0xC];            /* 0x29D8: dtor 0x02008BC8 */
    HeapArray<u8> obj29E4;        /* 0x29E4 */
};

UI_GD_ASSERT_OFFSET(TutorialMenu, obj2418, 0x2418);
UI_GD_ASSERT_OFFSET(TutorialMenu, obj29E4, 0x29E4);

extern "C" char vtbl_HeapArrayU8[];
extern "C" void _ZdaPv(void *p);

/* Inline destructor of HeapArray<u8> (as in StateMachine's destructor). */
static inline void HeapArrayU8_Destroy(HeapArray<u8> *o) {
    *(void **)o = vtbl_HeapArrayU8;
    if (!o->Offset()) {
        _ZdaPv(o->data);
        o->count = 0;
    }
}

#endif
