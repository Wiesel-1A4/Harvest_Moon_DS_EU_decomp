#ifndef GAME_LISTMENU_H
#define GAME_LISTMENU_H

#include "game/MenuState.h"
#include "game/UiScreen.h"
#include "game/GameClock.h"
#include "game/TextPrinter.h"

/*
 * List menus (0x02030AEC..0x0203BDD4 and the record pages, game/RecordPage.h): menu states with
 * up to 7 command buttons on the left of the sub screen that switch to other states, a
 * scrolling text window with icons and touchable icon buttons in it, and (TextListMenu) up to
 * 0x260 printf-style text lines.
 *
 * ListMenuBase (src/list_menu_02030aec.cpp): constructor ListMenuBase_Construct(self, owner, id, screen,
 *   fadeIn, scroll), vtable vtbl_ListMenuBase = {D1 ListMenuBase_Dtor, D0 ListMenuBase_DeletingDtor, Update
 *   ListMenuBase_Update, Draw ListMenuBase_Draw, State default State_DefaultDrawMain, Load ListMenuBase_Load,
 *   ListMenuBase_PostVBlank, State defaults State_DefaultOnNewDay/State_DefaultVfunc20/State_DefaultVfunc24, OnMessage
 *   MenuState_OnMessage, then the list menu slots (ListMenuV): 0x2C InitWindow ListMenuBase_InitWindow,
 *   0x30 InitCommands ListMenuBase_InitCommands (default commands), 0x34 DrawTitle ListMenuBase_DrawTitle,
 *   0x38 Refresh ListMenuBase_Refresh, 0x3C ListMenuBase_Vfunc3C (all three empty)}; the destructor body
 *   (called by the derived destructors) is ListMenuBase_DtorBody. The destructors do not reset the vptr.
 *   Direct derivatives: TextListMenu, the card list Screen02032e24 (game/CollectionList.h), the
 *   player page PlayerRecordMenu (0x0203FAF4) and 0x0204743C.
 * TextListMenu (src/text_list_menu_020319f4.cpp .. unk_0203217c.cpp): constructor TextListMenu_Construct(self,
 *   owner, id, screen, scroll) = the base constructor with fadeIn = true, scroll = false, then
 *   it scrolls itself; vtable s_TextListMenu_Construct_0 = {D1 TextListMenu_Dtor, D0 TextListMenu_DeletingDtor, Update
 *   TextListMenu_Update, the rest as ListMenuBase}.
 *
 * Commands: ListMenuBase_LoadCommandCells(self, cells) loads the button cells (cons_obj entry) and clears the
 * commands, ListMenuBase_AddCommand(self, cell, nextState) adds one (filled from the bottom button).
 * Icons: ListMenuBase_AddIcon / ListMenuBase_AddGraphicIcon load an icon into the next free OBJ tile / palette.
 * Text lines: TextListMenu_AddLine(self, x, y, fmt, ...) adds a line (lineCount++), TextListMenu_DrawLines
 * draws the changed visible ones (row between scrollY / 8 and scrollY / 8 + 22) into the 13
 * line slots of 64 characters from firstChr. Icon list: TextListMenu_AddListIcon adds an entry,
 * TextListMenu_ShowListIcons shows up to 32 of them, TextListMenu_Update follows the scrolling.
 *
 * The real classes are polymorphic: members of derived classes start in the base's tail
 * padding (mwcc reuses it for non-POD bases), e.g. TextListMenu::iconIds at 0x382E.
 */

#define LM_ASSERT_OFFSET(type, field, off) \
    typedef char __check_##type##_##field[((unsigned long)&((type *)0)->field == (off)) ? 1 : -1]

/* Day stamp {vptr vtbl_DayStamp, u16 days} local object; defined in the files that use it (an
   inline destructor in a header is emitted out of line and confuses tools/fmatch.py). */
struct DayStampVar;

/* Command of the command buttons (0xC bytes, ListMenuBase_AddCommand). */
struct ListCmd {
    UiButton *button;  /* 0x0: one of ListMenuBase::cmdButtons */
    int unk4;          /* 0x4 */
    int nextState;     /* 0x8: state to change to when the button is released */
};

struct ListMenuBase : MenuState {
    ConsObj cmdCells;            /* 0x23B4: cells of the command buttons (ListMenuBase_LoadCommandCells) */
    int screenId;                    /* 0x23C0: constructor argument `screen` (window frame, TextWindow_FillFrame) */
    UiButton cmdButtons[7];          /* 0x23C4: x 0x10, y 0x24 + 0x18 * i */
    int cmdCount;                    /* 0x2584 */
    ListCmd cmds[7];                 /* 0x2588 */
    u8 windowEnabled;                /* 0x25DC: window and command buttons are updated / drawn */
    u8 pad25DD[3];
    IconButton buttons[0x20];        /* 0x25E0: touchable icons (TextListMenu: one per list slot) */
    IconSpriteView icons[0x3D];         /* 0x2B60: icon sprites (ListMenuBase_AddIcon / ListMenuBase_AddGraphicIcon) */
    int iconCount;                   /* 0x320C: icons (or icon buttons) in use */
    int nextTile;                    /* 0x3210: next free OBJ tile */
    int nextPalette;                 /* 0x3214: next free OBJ palette (TextListMenu: mod 32) */
    int nextState;                   /* 0x3218: state to change to (ListMenuBase_PostVBlank); initially the own id */
    u16 unk321C;                     /* 0x321C */
    u8 pad321E[2];
    TextWindow window;               /* 0x3220 */
    TextRenderer text;               /* 0x37F8 */
    u8 redraw;                       /* 0x3828: Draw runs InitWindow .. Refresh once */
    u8 pad3829;
    u16 firstChr;                    /* 0x382A: text.chr after the constructor */
    u8 unk382C;                      /* 0x382C: Draw calls vtable slot 15 once */
    /* 0x382D..0x382F: tail padding, used by the derived classes */
};

/* Virtual slots of ListMenuBase (declared for the calls only). */
class ListMenuV {
public:
    virtual ~ListMenuV();
    virtual int Update(int arg);          /* slot 2 (0x08) */
    virtual void Draw(int arg);           /* slot 3 (0x0C) */
    virtual void vfunc10(int);            /* slot 4 (0x10) */
    virtual void Load();                  /* slot 5 (0x14) */
    virtual void vfunc18(int);            /* slot 6 (0x18) */
    virtual void vfunc1C(int);            /* slot 7 (0x1C) */
    virtual int vfunc20();                /* slot 8 (0x20) */
    virtual int vfunc24();                /* slot 9 (0x24) */
    virtual int OnMessage(StateMsg *msg); /* slot 10 (0x28) */
    virtual void InitWindow();            /* slot 11 (0x2C): text window size and frame */
    virtual void InitCommands();          /* slot 12 (0x30): command buttons */
    virtual void DrawTitle();             /* slot 13 (0x34): title (character area 0) */
    virtual void Refresh();               /* slot 14 (0x38): contents (character area 1) */
    virtual void vfunc3C();               /* slot 15 (0x3C) */
};

/* Argument of the list menus' Update (vtable slot 2): an object with a state machine at +0x3680. */
struct ListUpdateArg {
    u8 unk0[0x3680];
    StateMachine sm;  /* 0x3680 */
};

/* One text line of a TextListMenu (0x2C bytes). */
struct ListLine {
    u8 changed;       /* 0x00: text differs from the one drawn before in this slot */
    u8 pad1[3];
    int x;            /* 0x04: column */
    int y;            /* 0x08: row */
    char text[0x20];  /* 0x0C */
};

/* Icon placed in the text of a TextListMenu (0x18 bytes, TextListMenu_AddListIcon). */
struct ListIconEntry {
    int kind;         /* 0x00: 0 = graphic with palette (Icon_LoadGraphic), else icon (Icon_Load256) */
    u8 big;           /* 0x04: touchable 16 x 16 icon (ListMenuBase::buttons) */
    u8 pad5[3];
    int icon;         /* 0x08 */
    int x;            /* 0x0C: pixels */
    int y;            /* 0x10 */
    int format;       /* 0x14: second argument of Icon_LoadGraphic */
};

#define LIST_MAX_LINES 0x260
#define LIST_MAX_ICONS 274

struct TextListMenu : ListMenuBase {
    s16 iconIds[0x20];                         /* 0x382E: icon of list slot i (ShipmentListMenu: item) */
    ListLine lines[LIST_MAX_LINES];            /* 0x3870 */
    int lineCount;                             /* 0xA0F0 */
    int curLine;                               /* 0xA0F4: line drawn last by the scrolling */
    int savedPalette;                          /* 0xA0F8 */
    int listIconCount;                         /* 0xA0FC */
    ListIconEntry listIcons[LIST_MAX_ICONS];   /* 0xA100 */
    int bank;                                  /* 0xBAB0: alternates the icon tiles (0 / 0x40) */
    int firstIcon;                             /* 0xBAB4: first shown entry of listIcons */
    int lastIcon;                              /* 0xBAB8 */
};

LM_ASSERT_OFFSET(ListMenuBase, cmdCells, 0x23B4);
LM_ASSERT_OFFSET(ListMenuBase, cmdButtons, 0x23C4);
LM_ASSERT_OFFSET(ListMenuBase, cmdCount, 0x2584);
LM_ASSERT_OFFSET(ListMenuBase, cmds, 0x2588);
LM_ASSERT_OFFSET(ListMenuBase, buttons, 0x25E0);
LM_ASSERT_OFFSET(ListMenuBase, icons, 0x2B60);
LM_ASSERT_OFFSET(ListMenuBase, iconCount, 0x320C);
LM_ASSERT_OFFSET(ListMenuBase, nextTile, 0x3210);
LM_ASSERT_OFFSET(ListMenuBase, nextState, 0x3218);
LM_ASSERT_OFFSET(ListMenuBase, window, 0x3220);
LM_ASSERT_OFFSET(ListMenuBase, text, 0x37F8);
LM_ASSERT_OFFSET(ListMenuBase, firstChr, 0x382A);
LM_ASSERT_OFFSET(ListMenuBase, unk382C, 0x382C);
typedef char __check_ListMenuBase_size[(sizeof(ListMenuBase) == 0x3830) ? 1 : -1];
LM_ASSERT_OFFSET(TextListMenu, iconIds, 0x382E);
LM_ASSERT_OFFSET(TextListMenu, lines, 0x3870);
LM_ASSERT_OFFSET(TextListMenu, lineCount, 0xA0F0);
LM_ASSERT_OFFSET(TextListMenu, listIconCount, 0xA0FC);
LM_ASSERT_OFFSET(TextListMenu, listIcons, 0xA100);
LM_ASSERT_OFFSET(TextListMenu, bank, 0xBAB0);
LM_ASSERT_OFFSET(TextListMenu, lastIcon, 0xBAB8);
typedef char __check_TextListMenu_size[(sizeof(TextListMenu) == 0xBABC) ? 1 : -1];

/*
 * Player page (constructor PlayerRecordMenu_Construct(self, owner), vtable s_PlayerRecordMenu_Construct_0; game/RecordPage.h):
 * title, birthday, touch-screen high scores ...
 */
struct PlayerRecordMenu : ListMenuBase {
    u8 eventFlag287;  /* 0x382D: event flag 0x287 */
    u8 hasItem7;  /* 0x382E: Inventory_HasItemAnyVariant(7) */
    u8 hasItem6;  /* 0x382F: Inventory_HasItemAnyVariant(6) */
};

LM_ASSERT_OFFSET(PlayerRecordMenu, eventFlag287, 0x382D);

/*
 * Building information (constructor BuildingListMenu_Construct(self, owner, id), vtable vtbl_BuildingListMenu =
 * {D1 BuildingListMenu_Dtor, D0 BuildingListMenu_DeletingDtor, ..., OnMessage BuildingListMenu_OnMessage, InitWindow BuildingListMenu_InitWindow,
 * DrawTitle BuildingListMenu_DrawTitle, Refresh BuildingListMenu_Refresh}): house level, barn / coop animals and the
 * farm buildings.
 */
struct BuildingListMenu : TextListMenu {
};

/*
 * Recipe screen (state 0x1A, recipe g_RecipeShown; constructors RecipeScreen C1 /
 * C2 in src/recipe_screen_02035fcc.cpp,
 * vtable vtbl_RecipeScreen = {D1 RecipeScreen_Dtor, D0 RecipeScreen_DeletingDtor, Update RecipeScreen_Update, Draw
 * RecipeScreen_Draw, State default, RecipeScreen_Load, RecipeScreen_PostVBlank, State defaults, OnMessage
 * MenuState_OnMessage, GetSlotItem RecipeScreen_GetSlotItem, Redraw RecipeScreen_Redraw}; base of the screens with
 * vtables vtbl_CookRecipe / vtbl_CookConfirm): ten item slots (0 dish, 1 cooking tool, 2..
 * ingredients) drawn on BG1 of the sub screen.
 */
struct Screen02035fcc : MenuState {
    void *unk23B4;             /* 0x23B4: vtable vtbl_RecipeChrBase {D1 RecipeChrBase_Dtor, D0 RecipeChrBase_DeletingDtor} */
    int unk23B8;               /* 0x23B8: 1 */
    int unk23BC;               /* 0x23BC: 1 */
    u8 chars[0x3000];          /* 0x23C0: BG1 character data */
    ConsObj res53C0;       /* 0x53C0 */
    UiButton button53CC;       /* 0x53CC */
    UiButton button540C;       /* 0x540C */
    u8 refreshSlots;           /* 0x544C */
    u8 unk544D[3];
    u8 icons[10][0x1C];        /* 0x5450: IconSpriteView */
    U16Buf<768> screen2;       /* 0x5568 */
    u8 unk5B78[0x5C34 - 0x5B78];
    u8 redraw;                 /* 0x5C34: slot 12 (Redraw) is called on the next draw (states 0x7A / 0x7E) */
    u8 unk5C35[3];
    int nextState;             /* 0x5C38 */
    Item ingredients[8];       /* 0x5C3C */
    int ingredientCount;       /* 0x5C5C */
    int recipe;                /* 0x5C60 */
    int tool;                  /* 0x5C64: index into s_RecipeScreen_GetSlotItem_0 */
};

LM_ASSERT_OFFSET(Screen02035fcc, res53C0, 0x53C0);
LM_ASSERT_OFFSET(Screen02035fcc, icons, 0x5450);
LM_ASSERT_OFFSET(Screen02035fcc, screen2, 0x5568);
LM_ASSERT_OFFSET(Screen02035fcc, redraw, 0x5C34);
LM_ASSERT_OFFSET(Screen02035fcc, nextState, 0x5C38);

/*
 * Player status page (constructor FarmAssetsMenu_Construct(self, owner), vtable vtbl_FarmAssetsMenu = {D1
 * FarmAssetsMenu_Dtor, D0 FarmAssetsMenu_DeletingDtor, Update FarmAssetsMenu_Update, Draw FarmAssetsMenu_Draw, State default,
 * FarmAssetsMenu_Load, FarmAssetsMenu_PostVBlank, State defaults, OnMessage FarmAssetsMenu_OnMessage}) over the diary base
 * (constructor MenuTabState_Construct, destructor body MenuTabState_DtorBody, 0x2584 bytes). The sections
 * (FarmAssetsMenu_LayoutMoney..FarmAssetsMenu_LayoutStatFlags, laid out by FarmAssetsMenu_Layout) add a button per item whose state
 * id goes to ids[].
 */
struct FarmAssetsMenu : MenuState {
    u8 diary[0x2584 - 0x23B4]; /* 0x23B4: rest of the diary base */
    int nextState;             /* 0x2584: state to change to (0 = stay) */
    TextWindow window;         /* 0x2588 */
    TextRenderer text;         /* 0x2B60 */
    u16 baseChr;               /* 0x2B90 */
    u16 pad2B92;
    int ids[0x12];             /* 0x2B94: state per button */
    int nextTile;              /* 0x2BDC: next free OBJ tile */
    int nextPalette;           /* 0x2BE0: next free OBJ palette */
    IconButton buttons[0x12];  /* 0x2BE4 */
    IconSpriteView icons[6];      /* 0x2EFC */
    int btnCount;              /* 0x2FA4 */
    int iconCount;             /* 0x2FA8 */
    int unk2FAC;               /* 0x2FAC */
    int unk2FB0;               /* 0x2FB0 */
    int unk2FB4;               /* 0x2FB4 */
    int unk2FB8;               /* 0x2FB8: -1 */
    int unk2FBC;               /* 0x2FBC: -1 */
    int unk2FC0;               /* 0x2FC0: -1 */
};

LM_ASSERT_OFFSET(FarmAssetsMenu, window, 0x2588);
LM_ASSERT_OFFSET(FarmAssetsMenu, baseChr, 0x2B90);
LM_ASSERT_OFFSET(FarmAssetsMenu, buttons, 0x2BE4);
LM_ASSERT_OFFSET(FarmAssetsMenu, btnCount, 0x2FA4);
LM_ASSERT_OFFSET(FarmAssetsMenu, unk2FC0, 0x2FC0);

/*
 * Collection flag list (constructor FlagListMenu_Construct(self, owner, id), vtable data_0217b76c =
 * {D1 FlagListMenu_Dtor, D0 FlagListMenu_DeletingDtor, Update FlagListMenu_Update, Draw FlagListMenu_Draw, ...,
 * InitWindow FlagListMenu_InitWindow, InitCommands FlagListMenu_InitCommands, DrawTitle FlagListMenu_DrawTitle, Refresh
 * FlagListMenu_Refresh, ListMenuBase_Vfunc3C}): 0x260 lines of five GameData::sub6220.bits2 flags under five
 * column headers; touching a line shows the name of its entry (FlagListMenu_ShowEntryName).
 */
struct FlagListMenu : TextListMenu {
    int selected;              /* 0xBABC: -1 */
    int count;                 /* 0xBAC0: number of rows (CardList_CountCollected) */
    StateMachine *sm;          /* 0xBAC4: owner */
    ConsObj headerCells;   /* 0xBAC8: cons_obj entry 0x11 */
    ButtonSpriteView headers[5];    /* 0xBAD4: column headers (ctor UiButtonSprite_ConstructAt2) */
    u8 showing;                /* 0xBBC4: name message shown */
};

LM_ASSERT_OFFSET(FlagListMenu, headerCells, 0xBAC8);
LM_ASSERT_OFFSET(FlagListMenu, showing, 0xBBC4);

/*
 * Child status (constructor ChildRecordMenu_Construct, vtable s_ChildRecordMenu_Construct_0 = {D1 ChildRecordMenu_Dtor,
 * D0 ChildRecordMenu_DeletingDtor, ..., OnMessage ChildRecordMenu_OnMessage, InitCommands ChildRecordMenu_InitCommands, DrawTitle
 * ChildRecordMenu_DrawTitle, Refresh ChildRecordMenu_Refresh}): stage, affection and birthday of entity 1.
 */
struct ChildRecordMenu : TextListMenu {
};

/*
 * Harvest Sprites (constructor SpriteListMenu_Construct, vtable s_SpriteListMenu_Construct_0 = {D1 SpriteListMenu_Dtor,
 * D0 SpriteListMenu_DeletingDtor, ..., InitWindow SpriteListMenu_InitWindow, DrawTitle SpriteListMenu_DrawTitle, Refresh
 * SpriteListMenu_Refresh}).
 */
struct SpriteListMenu : TextListMenu {
    int ids[0x5C];             /* 0xBABC: entity ids 0x53..0xAE with vfunc20 set (HSprite_CollectExisting) */
    int count;                 /* 0xBC2C */
};

/*
 * Recipes of one category (constructor RecipeListMenu_Construct(self, owner, id, category), vtable
 * s_RecipeListMenu_Construct_0 = {D1 RecipeListMenu_Dtor, D0 RecipeListMenu_DeletingDtor, Update RecipeListMenu_Update, ...,
 * RecipeListMenu_PostVBlank, ..., InitWindow RecipeListMenu_InitWindow, InitCommands RecipeListMenu_InitCommands, DrawTitle
 * RecipeListMenu_DrawTitle, Refresh RecipeListMenu_Refresh}). Touching a known recipe opens it (state 0x1A).
 */
struct RecipeListMenu : TextListMenu {
    int count;                 /* 0xBABC: number of recipes in the category (Recipe_CountForUtensil) */
    int unkBAC0;               /* 0xBAC0: -1 */
    int selected;              /* 0xBAC4: touched recipe */
    u32 category;              /* 0xBAC8: 0..5 */
};

LM_ASSERT_OFFSET(RecipeListMenu, category, 0xBAC8);
LM_ASSERT_OFFSET(SpriteListMenu, count, 0xBC2C);

/*
 * Farm animals of one kind (constructor AnimalListMenu_Construct(self, owner, id, kind), vtable
 * vtbl_AnimalListMenu = {D1 AnimalListMenu_Dtor, D0 AnimalListMenu_DeletingDtor, Update AnimalListMenu_Update, ...,
 * OnMessage AnimalListMenu_OnMessage, InitWindow AnimalListMenu_InitWindow, InitCommands AnimalListMenu_InitCommands, DrawTitle
 * AnimalListMenu_DrawTitle, Refresh AnimalListMenu_Refresh}). Touching an animal opens AnimalRecordMenu (state 0x11).
 */
struct AnimalListMenu : TextListMenu {
    int kind;                  /* 0xBABC: 1..4 */
    int ids[0x1C];             /* 0xBAC0: entity ids 0x37..0x52 of that kind */
    int count;                 /* 0xBB30 */
};

LM_ASSERT_OFFSET(AnimalListMenu, count, 0xBB30);

/*
 * One farm animal (constructor AnimalRecordMenu_Construct(self, owner, id), animal id g_AnimalListMenu_Update_0, vtable
 * vtbl_AnimalRecordMenu = {D1 AnimalRecordMenu_Dtor, D0 AnimalRecordMenu_DeletingDtor, Update AnimalRecordMenu_Update, ..., OnMessage
 * AnimalRecordMenu_OnMessage, InitWindow ListMenuBase_InitWindow, InitCommands AnimalRecordMenu_InitCommands, DrawTitle
 * AnimalRecordMenu_DrawTitle, Refresh AnimalRecordMenu_Refresh}); commands 0x11 / 0x12 switch to the next / previous
 * animal of the same kind.
 */
struct AnimalRecordMenu : TextListMenu {
    int kind;                  /* 0xBABC */
    int animal;                /* 0xBAC0: entity id */
    int ids[0x1C];             /* 0xBAC4: animals of the same kind */
    int count;                 /* 0xBB34 */
};

LM_ASSERT_OFFSET(AnimalRecordMenu, count, 0xBB34);

/*
 * Fishing list (constructor FishListMenu_Construct, vtable s_FishListMenu_Construct_0 = {D1 FishListMenu_Dtor,
 * D0 FishListMenu_DeletingDtor, ..., OnMessage FishListMenu_OnMessage, InitWindow FishListMenu_InitWindow, InitCommands
 * ListMenuBase_InitCommands, DrawTitle FishListMenu_DrawTitle, Refresh FishListMenu_Refresh}).
 */
struct FishListMenu : TextListMenu {
};

/*
 * Entity status accessor (src/harvest_sprite_020a0344.cpp), built on the stack by SpriteRef_Init(self,
 * id) and destroyed by SpriteRef_Destroy: outer vtable vtbl_SpriteRef with an inner polymorphic
 * object {vptr, id} whose class depends on HSprite_IsWorkerId(id) (vtables vtbl_HSpriteStatusA /
 * vtbl_HSpriteStatusB, abstract base vtbl_HSpriteStatus; the base's inline slots 2, 4 and 8 returning 0
 * are HSpriteStatus_DefaultGetFriendship, HSpriteStatus_DefaultGetExperience and HSpriteStatus_DefaultIsRescued). Never constructed by the compiler.
 */
class SpriteStatusData {
public:
    virtual ~SpriteStatusData();
    virtual int vfunc08();  /* slot 2: value 0..255 */
    virtual int vfunc0C();
    virtual int vfunc10();  /* slot 4: value 0..255 */
    virtual int vfunc14();
    virtual int vfunc18();
    virtual int vfunc1C();
    virtual int vfunc20();  /* slot 8: nonzero = exists */

    int id;  /* 0x4 */
};

struct SpriteRef {
    void *vtable;      /* 0x0: vtbl_SpriteRef */
    void *dataVtable;  /* 0x4: SpriteStatusData */
    int id;            /* 0x8 */

    SpriteStatusData *Data() { return (SpriteStatusData *)&dataVtable; }
};

/*
 * Farm animal accessor (src/animal_0209e580.cpp), built on the stack by AnimalRef_Init(self,
 * id) for entity ids 0x37..0x52 and destroyed by AnimalRef_Destroy; inner polymorphic object
 * {vptr, id} as in SpriteRef. AnimalRef_GetKind(self) returns the animal kind (1..4).
 */
class AnimalDataView {
public:
    virtual ~AnimalDataView();
    virtual int vfunc08();
    virtual int vfunc0C();      /* slot 3 */
    virtual int vfunc10();      /* slot 4: state, 5 = none */
    virtual int vfunc14();
    virtual int vfunc18();
    virtual DayStampVar vfunc1C(); /* slot 7: birthday */
    virtual int vfunc20();
    virtual int vfunc24();      /* slot 9: value 0..1000 */
    virtual int vfunc28(int value);  /* slot 10: sets the slot 9 value */
    virtual int vfunc2C();
    virtual int vfunc30();
    virtual int vfunc34();
    virtual int vfunc38();
    virtual int vfunc3C();
    virtual int vfunc40();
    virtual int vfunc44();      /* slot 17 */
    virtual int vfunc48();
    virtual int vfunc4C(int i); /* slot 19: i = 0..2 */

    int id;  /* 0x4 */
};

struct AnimalRefView {
    void *vtable;      /* 0x0 */
    void *dataVtable;  /* 0x4: AnimalDataView */
    int id;            /* 0x8 */

    AnimalDataView *Data() { return (AnimalDataView *)&dataVtable; }
};

extern "C" {
AnimalRefView *AnimalRef_Init(AnimalRefView *self, int id);
AnimalRefView *AnimalRef_Destroy(AnimalRefView *self);
int AnimalRef_GetKind(AnimalRefView *self);
SpriteRef *SpriteRef_Init(SpriteRef *self, int id);
SpriteRef *SpriteRef_Destroy(SpriteRef *self);
ListMenuBase *ListMenuBase_Construct(ListMenuBase *self, StateMachine *owner, int id, int screen, bool fadeIn,
                            bool scroll);
ListMenuBase *ListMenuBase_DtorBody(ListMenuBase *self);  /* destructor body */
int ListMenuBase_Update(ListMenuBase *self, int arg);   /* Update: nonzero if handled */
void ListMenuBase_Draw(ListMenuBase *self, int arg);  /* Draw */
void ListMenuBase_LoadCommandCells(ListMenuBase *self, int cells);
void ListMenuBase_AddCommand(ListMenuBase *self, int cell, int nextState);
/* Adds an icon sprite at pixel (x, y) (graphic `index` / `format`, Icon_LoadGraphic). */
void ListMenuBase_AddGraphicIcon(ListMenuBase *self, int x, int y, IconSpriteView *sprite, int index, int format,
                   bool addToWindow);
const char *ListMenuBase_GetSeasonName(ListMenuBase *self, int season);  /* season name in the game language */
void ListMenuBase_DrawBar(ListMenuBase *self, int x, int y, int value, int max);  /* value / max bar */
void ListMenuBase_InitGauge(ListMenuBase *self);
TextListMenu *TextListMenu_Construct(TextListMenu *self, StateMachine *owner, int id, int screen, bool scroll);
int TextListMenu_Update(TextListMenu *self, int arg);   /* Update: nonzero if handled */
void TextListMenu_AddLine(TextListMenu *self, int x, int y, const char *fmt, ...);
void TextListMenu_DrawLines(TextListMenu *self);
void TextListMenu_AttachIcons(TextListMenu *self);
void TextListMenu_ClearIcons(TextListMenu *self);
/* Adds an entry to the icon list (pixel position). */
void TextListMenu_AddListIcon(TextListMenu *self, int x, int y, int icon, int kind, u8 big, int format);
void TextListMenu_ShowListIcons(TextListMenu *self);
int MenuState_OnMessage(MenuState *self, StateMsg *msg);
void MenuState_PostVBlank(MenuState *self, int arg);
/* Draws a printf-style line into a text window row. */
void TextRenderer_PrintAt(TextRenderer *text, u16 chr, TextWindow *win, int x, int y, const char *fmt, ...);
void TextRenderer_Print(void *text, void *screen, int x, int y, const char *fmt, ...);
void TextWindow_Setup(TextWindow *window, int x, int y, int w, int h, int rows);
void TextWindow_FillFrame(TextWindow *window, u16 *screen, int screenId);
/* Status page: adds a touch button / an icon at pixel (x, y). */
void FarmAssetsMenu_AddButton(FarmAssetsMenu *self, int x, int y, IconButton *button, int index);
void FarmAssetsMenu_AddIcon(FarmAssetsMenu *self, int x, int y, IconSpriteView *icon, int index);
}

/* Deprecated aliases of the types above (older headers game/Unk02030aec.h, game/Unk02031a8c.h,
   game/CollectionList.h). */
typedef ListMenuBase ButtonMenu;        // deprecated alias, see game/ListMenu.h
typedef TextListMenu ButtonMenu2;       // deprecated alias, see game/ListMenu.h
typedef ListMenuV ButtonMenuV;          // deprecated alias, see game/ListMenu.h
typedef ListCmd ButtonMenuItem;         // deprecated alias, see game/ListMenu.h
typedef ListLine ButtonMenu2Elem;       // deprecated alias, see game/ListMenu.h
typedef IconButton IconButton2C;        // deprecated alias, see game/UiScreen.h
typedef ListMenuBase Screen02030b54;    // deprecated alias, see game/ListMenu.h
typedef TextListMenu Screen020319f4;    // deprecated alias, see game/ListMenu.h
typedef BuildingListMenu Screen02032650;  // deprecated alias, see game/ListMenu.h
typedef FlagListMenu Screen02033fb0;    // deprecated alias, see game/ListMenu.h
typedef UiPos ScrPos;                   // deprecated alias, see game/UiScreen.h
typedef IconSpriteView ScrSprite;          // deprecated alias, see game/UiScreen.h
typedef UiTouchArea ScrTouch;           // deprecated alias, see game/UiScreen.h
typedef IconButton ScrIconButton;       // deprecated alias, see game/UiScreen.h
typedef UiButtonY ScrButton;            // deprecated alias, see game/UiScreen.h
typedef ListCmd ScrButtonEntry;         // deprecated alias, see game/ListMenu.h
typedef ListLine ScrLine;               // deprecated alias, see game/ListMenu.h
typedef ListIconEntry ScrIcon;          // deprecated alias, see game/ListMenu.h
typedef ListUpdateArg ScrUpdateArg;     // deprecated alias, see game/ListMenu.h
typedef TextWindow ListWindow;          // deprecated alias, see game/TextPrinter.h
typedef TextRenderer ListTextLayer;     // deprecated alias, see game/TextPrinter.h
typedef IconButton ListButton;          // deprecated alias, see game/UiScreen.h
typedef IconSpriteView ListIcon;           // deprecated alias, see game/UiScreen.h
#define SCR_MAX_LINES LIST_MAX_LINES    /* deprecated */
#define SCR_MAX_ICONS LIST_MAX_ICONS    /* deprecated */

#endif
