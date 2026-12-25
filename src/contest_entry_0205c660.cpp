// Animal contest entry screen (ContestEntry.h): Update (asm), the text message constructor and
// the screen's virtual functions.

#include "game/ContestEntry.h"
#include "game/GameData.h"
#include "game/ScriptVM.h"
#include "game/WindowModeMsg.h"

extern "C" {

extern const WindowMode3Data s_StateMachine_PostMenu2_0;
extern const u32 g_VramFreeOffset;
extern char s_Txt_ContestEntry_Update_FR[];
extern char s_Txt_ContestEntry_Update_1_FR[];
extern char s_Txt_ContestEntry_Update_DE[];
extern char s_Txt_ContestEntry_Update_1_DE[];
extern char s_Txt_ContestEntry_Update_IT[];
extern char s_Txt_ContestEntry_Update_1_IT[];
extern char s_Txt_ContestEntry_Update_ES[];
extern char s_Txt_ContestEntry_Update_EN[];
extern char s_Txt_ContestEntry_Update_2_FR[];
extern char s_Txt_ContestEntry_Update_0[];
extern char s_Txt_ContestEntry_Update_1[];
extern char s_Txt_ContestEntry_Update_2[];
extern char s_Txt_ContestEntry_Update_2_DE[];
extern char s_Txt_ContestEntry_Update_3[];
extern char s_Txt_ContestEntry_Update_4[];
extern char s_Txt_ContestEntry_Update_5[];
extern char s_Txt_ContestEntry_Update_2_IT[];
extern char s_Txt_ContestEntry_Update_6[];
extern char s_Txt_ContestEntry_Update_7[];
extern char s_Txt_ContestEntry_Update_8[];
extern char s_Txt_ContestEntry_Update_1_ES[];
extern char s_Txt_ContestEntry_Update_9[];
extern char s_Txt_ContestEntry_Update_10[];
extern char s_Txt_ContestEntry_Update_11[];
extern char s_Txt_ContestEntry_Update_1_EN[];
extern char s_Txt_ContestEntry_Update_12[];
extern char s_Txt_ContestEntry_Update_13[];
extern char s_Txt_ContestEntry_Update_14[];
extern char s_Txt_ContestEntry_Update_3_FR[];
extern char s_Txt_ContestEntry_Update_15[];
extern char s_Txt_ContestEntry_Update_16[];
extern char s_Txt_ContestEntry_Update_17[];
extern char s_Txt_ContestEntry_Update_3_DE[];
extern char s_Txt_ContestEntry_Update_18[];
extern char s_Txt_ContestEntry_Update_19[];
extern char s_Txt_ContestEntry_Update_20[];
extern char s_Txt_ContestEntry_Update_3_IT[];
extern char s_Txt_ContestEntry_Update_21[];
extern char s_Txt_ContestEntry_Update_22[];
extern char s_Txt_ContestEntry_Update_23[];
extern char s_Txt_ContestEntry_Update_2_ES[];
extern char s_Txt_ContestEntry_Update_24[];
extern char s_Txt_ContestEntry_Update_25[];
extern char s_Txt_ContestEntry_Update_26[];
extern char s_Txt_ContestEntry_Update_2_EN[];
extern char s_Txt_ContestEntry_Update_27[];
extern char s_Txt_ContestEntry_Update_28[];
extern char s_Txt_ContestEntry_Update_29[];
extern char s_Txt_ContestEntry_Update_4_FR[];
extern char s_Txt_ContestEntry_Update_4_DE[];
extern char s_Txt_ContestEntry_Update_4_IT[];
extern char s_Txt_ContestEntry_Update_3_ES[];
extern char s_Txt_ContestEntry_Update_3_EN[];
extern char s_Txt_ContestEntry_Update_5_DE[];
extern char s_Txt_ContestEntry_Update_30[];
extern char s_Txt_ContestEntry_Update_31[];
extern char s_Txt_ContestEntry_Update_32[];
extern char s_Txt_ContestEntry_Update_5_FR[];
extern char s_Txt_ContestEntry_Update_6_DE[];
extern char s_Txt_ContestEntry_Update_5_IT[];
extern char s_Txt_ContestEntry_Update_4_ES[];
extern char s_Txt_ContestEntry_Update_4_EN[];
extern char s_Txt_ContestEntry_Update_6_FR[];
extern char s_Txt_ContestEntry_Update_7_DE[];
extern char s_Txt_ContestEntry_Update_6_IT[];
extern char s_Txt_ContestEntry_Update_5_ES[];
extern char s_Txt_ContestEntry_Update_5_EN[];
extern char s_Txt_ContestEntry_Update_7_FR[];
extern char s_Txt_ContestEntry_Update_8_DE[];
extern char s_Txt_ContestEntry_Update_7_IT[];
extern char s_Txt_ContestEntry_Update_6_ES[];
extern char s_Txt_ContestEntry_Update_6_EN[];
extern char s_Txt_ContestEntry_Update_8_FR[];
extern char s_Txt_ContestEntry_Update_9_DE[];
extern char s_Txt_ContestEntry_Update_8_IT[];
extern char s_Txt_ContestEntry_Update_7_ES[];
extern char s_Txt_ContestEntry_Update_7_EN[];
extern char s_Txt_ContestEntry_Update_9_FR[];
extern char s_Txt_ContestEntry_Update_10_DE[];
extern char s_Txt_ContestEntry_Update_9_IT[];
extern char s_Txt_ContestEntry_Update_8_ES[];
extern char s_Txt_ContestEntry_Update_8_EN[];
extern char s_Txt_ContestEntry_Update_10_FR[];
extern char s_Txt_ContestEntry_Update_11_DE[];
extern char s_Txt_ContestEntry_Update_10_IT[];
extern char s_Txt_ContestEntry_Update_9_ES[];
extern char s_Txt_ContestEntry_Update_9_EN[];
extern char s_Txt_ContestEntry_Update_11_FR[];
extern char s_Txt_ContestEntry_Update_12_DE[];
extern char s_Txt_ContestEntry_Update_11_IT[];
extern char s_Txt_ContestEntry_Update_10_ES[];
extern char s_Txt_ContestEntry_Update_10_EN[];
extern char s_Txt_ContestEntry_Update_11_EN[];
extern char s_Txt_ContestEntry_Update_12_FR[];
extern char s_Txt_ContestEntry_Update_13_DE[];
extern char s_Txt_ContestEntry_Update_12_IT[];
extern char s_Txt_ContestEntry_Update_11_ES[];
extern char s_Txt_ContestEntry_Update_12_EN[];
extern char s_Txt_ContestEntry_Update_13_FR[];
extern char s_Txt_ContestEntry_Update_14_DE[];
extern char s_Txt_ContestEntry_Update_13_IT[];
extern char s_Txt_ContestEntry_Update_12_ES[];
extern char s_Txt_ContestEntry_Update_13_EN[];
extern char s_Txt_ContestEntry_Update_14_EN[];
extern char s_Txt_ContestEntry_Update_14_FR[];
extern char s_Txt_ContestEntry_Update_15_DE[];
extern char s_Txt_ContestEntry_Update_14_IT[];
extern char s_Txt_ContestEntry_Update_13_ES[];
extern char s_Txt_ContestEntry_Update_15_EN[];
extern char s_Txt_ContestEntry_Update_16_EN[];
extern char s_Txt_ContestEntry_Update_15_FR[];
extern char s_Txt_ContestEntry_Update_33[];
extern char s_Txt_ContestEntry_Update_34[];
extern char s_Txt_ContestEntry_Update_16_DE[];
extern char s_Txt_ContestEntry_Update_35[];
extern char s_Txt_ContestEntry_Update_36[];
extern char s_Txt_ContestEntry_Update_15_IT[];
extern char s_Txt_ContestEntry_Update_37[];
extern char s_Txt_ContestEntry_Update_38[];
extern char s_Txt_ContestEntry_Update_14_ES[];
extern char s_Txt_ContestEntry_Update_39[];
extern char s_Txt_ContestEntry_Update_40[];
extern char s_Txt_ContestEntry_Update_17_EN[];
extern char s_Txt_ContestEntry_Update_41[];
extern char s_Txt_ContestEntry_Update_42[];
extern char s_Txt_ContestEntry_Update_43[];
extern char s_Txt_ContestEntry_Update_44[];
extern char s_Txt_ContestEntry_Update_45[];
extern char s_Txt_ContestEntry_Update_18_EN[];
extern char s_Txt_ContestEntry_Update_16_FR[];
extern char s_Txt_ContestEntry_Update_17_DE[];
extern char s_Txt_ContestEntry_Update_16_IT[];
extern char s_Txt_ContestEntry_Update_15_ES[];
extern char s_Txt_ContestEntry_Update_19_EN[];
extern char s_Txt_ContestEntry_Update_17_FR[];
extern char s_Txt_ContestEntry_Update_18_DE[];
extern char s_Txt_ContestEntry_Update_17_IT[];
extern char s_Txt_ContestEntry_Update_16_ES[];
extern char s_Txt_ContestEntry_Update_20_EN[];
extern char s_Txt_ContestEntry_Update_18_FR[];
extern char s_Txt_ContestEntry_Update_19_DE[];
extern char s_Txt_ContestEntry_Update_18_IT[];
extern char s_Txt_ContestEntry_Update_17_ES[];
extern GameData *g_GameData;
void StateMsg_Dtor(StateMsg *self);
struct ContestScene;
int TalkScreenMain_Update(TalkScreenState *self, ContestScene *scene);
void TalkScreenMain_DrawMain(TalkScreenState *self);
void TalkScreenMain_VBlank(TalkScreenState *self);
void TalkScreenMain_PostVBlank(TalkScreenState *self, int arg);
void TextRenderer_SetArea1Chr(TextRenderer *self, u16 chr);
void TextRenderer_UseArea1(TextRenderer *self);
void TextWindow_SetScrollSpeed(TextWindow *self, int a1, int a2);
void TextWindow_ScrollTo(TextWindow *self, int y);
void TextWindow_Draw(TextWindow *self, int a1);
void TextWindow_LoadVram(TextWindow *self);
StateMsg *StateMsg_InitText(StateMsg *self, u32 text, s8 a, u8 b, u8 c);
void ContestEntry_BuildList(ContestEntryState *self);
void GameVar_Set(int id, int value);
void Fade_Start(int a0, int a1, int a2);
void ScriptMgr_RunScript(ScriptRunner *self, int index, int a0, int a1, int a2, int a3, int a4,
                         int a5, int a6);
BOOL ScriptRunner_IsRunning(ScriptRunner *self);

}  // extern "C"

/* [FB] status: MATCH (all 4131 lines). The last two 2-way text pairs (0x3480 / 0x35E4) needed the
   text post's twice-assigned u32 text local (CE_PostText below); the [GY] dead-double split
   helper CE_PostTextS is no longer needed. */
/*
 * Draft of ContestEntry_Update (Update, 0x408C bytes) [BE, GI]. fmatch 72.0 %; aligned (build/
 * scratch-style difflib with all branch targets normalised) 98 of 4131 lines differ (97.6 %).
 * Matches: the frame (0x1C30) and every stack slot group (23 AnimalVar temporaries at the top in
 * source order, depth-1 menu messages / type-2 queries, depth-2 WindowMode3Data copies, the 151
 * text messages at inline depth 3: CE_PostText1 -> 2 -> CE_PostText; the text message's
 * constructor / destructor are called explicitly as mwcc left them out of line here), the menu
 * messages ([N2] early-created late-stored t2), the block structure ([GI]: waitScript with a
 * `return 0` in both arms - one shared `mov r0, #0`; the cancel test `!= 0x42 && != 0x43` with the
 * done/fade code after the texts; `if (sel != -1) { if (shop) {...} else { switch } }` with the
 * plain `return 0` at the end; every animal test keeps the vfunc result in a named int that is
 * compared after the AnimalVar temporary's destructor: `else { int k = AnimalVar(..).Data()->
 * vfunc10(); if (k == 2) ... }`).
 * Price block solved [FC]: the id read into a volatile named local before the sum (back-end vregs
 * are numbered per block backwards in selection order, regalloc.md [FC]). 82 of 4131 lines differ.
 * Still different: (2) in the text-language chains with a final `else` (kind 2/3) mwcc hoists the common head
 * `ldr r5, [r4, #8]; mov r3, #1; add r0, sp, #0x400` of both successors, and ours also `mov r2, #2`
 * (ROM: after the text literal load in each branch); the a/b/c argument types and spellings of the
 * InitText call change nothing; (3) two literal pools placed elsewhere (follow from the sizes).
 * [CE2]: (2) is the post-RA head merge (one leading + one movable instruction per call, two
 * calls); the ROM needs the pass-1 leaf order `ldr owner; add sp (msg); ...; mov r3 ... mov r2`,
 * ours picks `mov r3, #1` right after the owner load (scheduling.md [CE2], unsolved.md).
 * To use it, switch the file to typed declarations (these:
 * s_StateMachine_PostMenu2_0 = const WindowMode3Data, g_VramFreeOffset = const u32, g_GameData = GameData *,
 * StateMsg_Dtor(StateMsg *), TalkScreenMain_Update(TalkScreenState *, ContestScene *),
 * TextRenderer_SetArea1Chr/UseArea1, TextWindow_SetScrollSpeed/ScrollTo, ContestEntry_BuildList,
 * GameVar_Set(int, int), Fade_Start(int, int, int), ScriptMgr_RunScript(ScriptRunner *, 8 x int),
 * BOOL ScriptRunner_IsRunning(ScriptRunner *), C++ u32 GetMoney(); includes game/GameData.h,
 * ScriptVM.h, WindowModeMsg.h; helper types outside the extern "C", the function inside).
 */

/* The argument of the state's Update (vfunc08): the game scene, with its script runner at +8. */
struct ContestScene {
    u8 unk0[8];
    ScriptRunner runner;  /* 0x8 */
};

u32 GetMoney();

/* Farm animal accessor (AnimalRefView, game/ListMenu.h) with its constructor and destructor. */
struct AnimalVar : AnimalRefView {
    AnimalVar(int id) { AnimalRef_Init(this, id); }
    ~AnimalVar() { AnimalRef_Destroy(this); }
};

/* Message 9 with two row texts (StateMenuMsg in game/UiScreenMsg.h fills three). */
struct CEMenuMsg {
    void *vtable;
    int type;
    u32 unk0;
    U32x6 unk4;
    u32 unk1C;

    CEMenuMsg(const WindowMode3Data &tmpl, const char *t2, const char *t1) {
        WindowMode3Data d = tmpl;
        u32 w1 = (u32)t2;
        d.unk4.w[0] = (u32)t1;
        vtable = vtbl_StateMsg;
        type = 9;
        d.unk4.w[1] = w1;
        d.unk4.w[1] = (int)w1;
        d.unk1C = 0;
        unk0 = d.unk0;
        unk4 = d.unk4;
        unk1C = 0;
    }
};

inline int StateMachine_PostMenu2(StateMachine *sm, const WindowMode3Data &tmpl, const char *t2,
                                  const char *t1) {
    CEMenuMsg msg(tmpl, t2, t1);
    return StateMachine_Message(sm, (StateMsg *)&msg);
}

#define CE_MENU(sm, t1, t2) StateMachine_PostMenu2(sm, s_StateMachine_PostMenu2_0, t2, t1)

/*
 * Message 8 {text, 2, 1, 1}. This 16 KB function is too big for mwcc to inline everything: the
 * text message's constructor and destructor stayed out of line (StateMsg_InitText emitted after it,
 * the empty StateMsg destructor StateMsg_Dtor).
 */
struct CEMsgBuf {
    u32 w[10];
};

/*
 * [FB] The text is copied into a u32 local that is assigned a second time (`t = (int)t`, same code):
 * the local stays a back-end value whose copy into r1 is deleted by the allocator, so in pass 1 the
 * text load is one step longer than the message address and is scheduled before it (leaf order
 * owner, `mov r3, #1`, text, message address, `mov r2, #2`, stack store). The post-RA head merge then
 * hoists the owner load and `mov r3, #1`, then `add r0, sp, #N` and leaves `mov r2, #2` in both
 * leaves of every text pair - the ROM (scheduling.md [GX] / [JX] / [FB]).
 */
static inline void CE_PostText(StateMachine *sm, const char *text) {
    u32 t = (u32)text;
    CEMsgBuf msg;
    t = (int)t;
    StateMsg_InitText((StateMsg *)&msg, t, 2, 1, 1);
    StateMachine_Message(sm, (StateMsg *)&msg);
    StateMsg_Dtor((StateMsg *)&msg);
}

static inline void CE_PostText2(StateMachine *sm, const char *text) {
    CE_PostText(sm, text);
}
static inline void CE_PostText1(StateMachine *sm, const char *text) {
    CE_PostText2(sm, text);
}

#define CE_TEXT(sm, t) CE_PostText1(sm, t)


/* The variant field of an animal's record, through a reference (keeps the id load separate). */
static inline u32 CE_VarR(const int &id) { return g_GameData->animals[id - 0x37].productVariant; }


extern "C" {


// 0x0205c660
int ContestEntry_Update(ContestEntryState *self, ContestScene *scene) {
    s8 sel;
    u32 price;
    if (TalkScreenMain_Update(self, scene)) {
        return 1;
    }
    if (Fade_IsActive(0)) {
        return 0;
    }
    if (self->runScript) {
        if (ScriptRunner_IsRunning(&scene->runner)) {
            return 0;
        }
        self->runScript = 0;
        switch (self->kind) {
        case 0:
            break;
        case 1:
            ScriptMgr_RunScript(&scene->runner, 0x4ef, 0, 0, 0, 0, 0, 0, 0);
            self->waitScript = 1;
            return 0;
        case 2:
            ScriptMgr_RunScript(&scene->runner, 0x4f5, 0, 0, 0, 0, 0, 0, 0);
            self->waitScript = 1;
            return 0;
        case 3:
            ScriptMgr_RunScript(&scene->runner, 0x4ec, 0, 0, 0, 0, 0, 0, 0);
            self->waitScript = 1;
            return 0;
        case 4:
            ScriptMgr_RunScript(&scene->runner, 0x4e4, 0, 0, 0, 0, 0, 0, 0);
            self->waitScript = 1;
            return 0;
        }
    }
    if (self->waitScript) {
        if (!ScriptRunner_IsRunning(&scene->runner)) {
            self->waitScript = 0;
            return 0;
        }
        return 0;
    }
    if (self->fadeOut) {
        if (ScriptRunner_IsRunning(&scene->runner)) {
            return 0;
        }
        Fade_Start(6, 1, 1);
        Fade_Start(6, 1, 0);
        self->fadeOut = 0;
        self->runScript = 1;
        return 0;
    }
    if (self->buying) {
        if (ScriptRunner_IsRunning(&scene->runner)) {
            return 0;
        }
        if (self->checkMoney) {
            if (self->money != GetMoney()) {
                TextWindow_Setup(&self->window, 4, 4, 0x1c, 0x14, 0xa4);
                TextWindow_FillFrame(&self->window, &self->screen.arr.At(0), 3);
                TextWindow_SetScrollSpeed(&self->window, 0x30, 0);
                TextRenderer_SetArea1Chr(&self->text, g_VramFreeOffset >> 5);
                TextRenderer_UseArea1(&self->text);
                self->iconTile = 0x20;
                self->iconPalette = 5;
                self->entryCount = 0;
                ContestEntry_BuildList(self);
                TextWindow_ScrollTo(&self->window, 0);
                ListCursor_Init(&self->cursor, &self->button2570, 2, 7, self->entryCount);
                self->cursor.step = 6;
            }
            self->checkMoney = 0;
        }
    }
    if (self->askEnter) {
        if (g_GameData->language == 2) {
            CE_MENU(self->owner, s_Txt_ContestEntry_Update_1_FR, s_Txt_ContestEntry_Update_FR);
        } else if (g_GameData->language == 3) {
            CE_MENU(self->owner, s_Txt_ContestEntry_Update_1_DE, s_Txt_ContestEntry_Update_DE);
        } else if (g_GameData->language == 4) {
            CE_MENU(self->owner, s_Txt_ContestEntry_Update_1_IT, s_Txt_ContestEntry_Update_IT);
        } else if (g_GameData->language == 5) {
            CE_MENU(self->owner, s_Txt_ContestEntry_Update_ES, s_Txt_ContestEntry_Update_IT);
        } else if (g_GameData->language == 1) {
            CE_MENU(self->owner, s_Txt_ContestEntry_Update_EN, s_Txt_ContestEntry_Update_IT);
        }
        if (StateMachine_Post(self->owner, 2) == 0) {
            GameVar_Set(0x9a, self->chosen);
            self->askEnter = 0;
            self->fadeOut = 1;
            if (g_GameData->language == 2) {
                switch (self->kind) {
                case 0:
                    break;
                case 1:
                    CE_TEXT(self->owner, s_Txt_ContestEntry_Update_2_FR);
                    break;
                case 2:
                    CE_TEXT(self->owner, s_Txt_ContestEntry_Update_0);
                    break;
                case 3:
                    CE_TEXT(self->owner, s_Txt_ContestEntry_Update_1);
                    break;
                case 4:
                    CE_TEXT(self->owner, s_Txt_ContestEntry_Update_2);
                    break;
                }
            } else if (g_GameData->language == 3) {
                switch (self->kind) {
                case 0:
                    break;
                case 1:
                    CE_TEXT(self->owner, s_Txt_ContestEntry_Update_2_DE);
                    break;
                case 2:
                    CE_TEXT(self->owner, s_Txt_ContestEntry_Update_3);
                    break;
                case 3:
                    CE_TEXT(self->owner, s_Txt_ContestEntry_Update_4);
                    break;
                case 4:
                    CE_TEXT(self->owner, s_Txt_ContestEntry_Update_5);
                    break;
                }
            } else if (g_GameData->language == 4) {
                switch (self->kind) {
                case 0:
                    break;
                case 1:
                    CE_TEXT(self->owner, s_Txt_ContestEntry_Update_2_IT);
                    break;
                case 2:
                    CE_TEXT(self->owner, s_Txt_ContestEntry_Update_6);
                    break;
                case 3:
                    CE_TEXT(self->owner, s_Txt_ContestEntry_Update_7);
                    break;
                case 4:
                    CE_TEXT(self->owner, s_Txt_ContestEntry_Update_8);
                    break;
                }
            } else if (g_GameData->language == 5) {
                switch (self->kind) {
                case 0:
                    break;
                case 1:
                    CE_TEXT(self->owner, s_Txt_ContestEntry_Update_1_ES);
                    break;
                case 2:
                    CE_TEXT(self->owner, s_Txt_ContestEntry_Update_9);
                    break;
                case 3:
                    CE_TEXT(self->owner, s_Txt_ContestEntry_Update_10);
                    break;
                case 4:
                    CE_TEXT(self->owner, s_Txt_ContestEntry_Update_11);
                    break;
                }
            } else if (g_GameData->language == 1) {
                switch (self->kind) {
                case 0:
                    break;
                case 1:
                    CE_TEXT(self->owner, s_Txt_ContestEntry_Update_1_EN);
                    break;
                case 2:
                    CE_TEXT(self->owner, s_Txt_ContestEntry_Update_12);
                    break;
                case 3:
                    CE_TEXT(self->owner, s_Txt_ContestEntry_Update_13);
                    break;
                case 4:
                    CE_TEXT(self->owner, s_Txt_ContestEntry_Update_14);
                    break;
                }
            }
            return 0;
        } else if (StateMachine_Post(self->owner, 2) == 1) {
            if (g_GameData->language == 2) {
                switch (self->kind) {
                case 0:
                    break;
                case 1:
                    CE_TEXT(self->owner, s_Txt_ContestEntry_Update_3_FR);
                    break;
                case 2:
                    CE_TEXT(self->owner, s_Txt_ContestEntry_Update_15);
                    break;
                case 3:
                    CE_TEXT(self->owner, s_Txt_ContestEntry_Update_16);
                    break;
                case 4:
                    CE_TEXT(self->owner, s_Txt_ContestEntry_Update_17);
                    break;
                }
            } else if (g_GameData->language == 3) {
                switch (self->kind) {
                case 0:
                    break;
                case 1:
                    CE_TEXT(self->owner, s_Txt_ContestEntry_Update_3_DE);
                    break;
                case 2:
                    CE_TEXT(self->owner, s_Txt_ContestEntry_Update_18);
                    break;
                case 3:
                    CE_TEXT(self->owner, s_Txt_ContestEntry_Update_19);
                    break;
                case 4:
                    CE_TEXT(self->owner, s_Txt_ContestEntry_Update_20);
                    break;
                }
            } else if (g_GameData->language == 4) {
                switch (self->kind) {
                case 0:
                    break;
                case 1:
                    CE_TEXT(self->owner, s_Txt_ContestEntry_Update_3_IT);
                    break;
                case 2:
                    CE_TEXT(self->owner, s_Txt_ContestEntry_Update_21);
                    break;
                case 3:
                    CE_TEXT(self->owner, s_Txt_ContestEntry_Update_22);
                    break;
                case 4:
                    CE_TEXT(self->owner, s_Txt_ContestEntry_Update_23);
                    break;
                }
            } else if (g_GameData->language == 5) {
                switch (self->kind) {
                case 0:
                    break;
                case 1:
                    CE_TEXT(self->owner, s_Txt_ContestEntry_Update_2_ES);
                    break;
                case 2:
                    CE_TEXT(self->owner, s_Txt_ContestEntry_Update_24);
                    break;
                case 3:
                    CE_TEXT(self->owner, s_Txt_ContestEntry_Update_25);
                    break;
                case 4:
                    CE_TEXT(self->owner, s_Txt_ContestEntry_Update_26);
                    break;
                }
            } else if (g_GameData->language == 1) {
                switch (self->kind) {
                case 0:
                    break;
                case 1:
                    CE_TEXT(self->owner, s_Txt_ContestEntry_Update_2_EN);
                    break;
                case 2:
                    CE_TEXT(self->owner, s_Txt_ContestEntry_Update_27);
                    break;
                case 3:
                    CE_TEXT(self->owner, s_Txt_ContestEntry_Update_28);
                    break;
                case 4:
                    CE_TEXT(self->owner, s_Txt_ContestEntry_Update_29);
                    break;
                }
            }
            self->askEnter = 0;
        }
        return 0;
    }
    if (self->askQuit) {
        if (g_GameData->language == 2) {
            CE_MENU(self->owner, s_Txt_ContestEntry_Update_1_FR, s_Txt_ContestEntry_Update_FR);
        } else if (g_GameData->language == 3) {
            CE_MENU(self->owner, s_Txt_ContestEntry_Update_1_DE, s_Txt_ContestEntry_Update_DE);
        } else if (g_GameData->language == 4) {
            CE_MENU(self->owner, s_Txt_ContestEntry_Update_1_IT, s_Txt_ContestEntry_Update_IT);
        } else if (g_GameData->language == 5) {
            CE_MENU(self->owner, s_Txt_ContestEntry_Update_ES, s_Txt_ContestEntry_Update_IT);
        } else if (g_GameData->language == 1) {
            CE_MENU(self->owner, s_Txt_ContestEntry_Update_EN, s_Txt_ContestEntry_Update_IT);
        }
        if (StateMachine_Post(self->owner, 2) == 0) {
            if (g_GameData->language == 2) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_4_FR);
            } else if (g_GameData->language == 3) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_4_DE);
            } else if (g_GameData->language == 4) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_4_IT);
            } else if (g_GameData->language == 5) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_3_ES);
            } else if (g_GameData->language == 1) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_3_EN);
            }
            self->askQuit = 0;
            self->fadeOut = 1;
            return 0;
        } else if (StateMachine_Post(self->owner, 2) == 1) {
            if (g_GameData->language == 2) {
                switch (self->kind) {
                case 0:
                    break;
                case 1:
                    CE_TEXT(self->owner, s_Txt_ContestEntry_Update_3_FR);
                    break;
                case 2:
                    CE_TEXT(self->owner, s_Txt_ContestEntry_Update_15);
                    break;
                case 3:
                    CE_TEXT(self->owner, s_Txt_ContestEntry_Update_16);
                    break;
                case 4:
                    CE_TEXT(self->owner, s_Txt_ContestEntry_Update_17);
                    break;
                }
            } else if (g_GameData->language == 3) {
                switch (self->kind) {
                case 0:
                    break;
                case 1:
                    CE_TEXT(self->owner, s_Txt_ContestEntry_Update_5_DE);
                    break;
                case 2:
                    CE_TEXT(self->owner, s_Txt_ContestEntry_Update_30);
                    break;
                case 3:
                    CE_TEXT(self->owner, s_Txt_ContestEntry_Update_31);
                    break;
                case 4:
                    CE_TEXT(self->owner, s_Txt_ContestEntry_Update_32);
                    break;
                }
            } else if (g_GameData->language == 4) {
                switch (self->kind) {
                case 0:
                    break;
                case 1:
                    CE_TEXT(self->owner, s_Txt_ContestEntry_Update_3_IT);
                    break;
                case 2:
                    CE_TEXT(self->owner, s_Txt_ContestEntry_Update_21);
                    break;
                case 3:
                    CE_TEXT(self->owner, s_Txt_ContestEntry_Update_22);
                    break;
                case 4:
                    CE_TEXT(self->owner, s_Txt_ContestEntry_Update_23);
                    break;
                }
            } else if (g_GameData->language == 5) {
                switch (self->kind) {
                case 0:
                    break;
                case 1:
                    CE_TEXT(self->owner, s_Txt_ContestEntry_Update_2_ES);
                    break;
                case 2:
                    CE_TEXT(self->owner, s_Txt_ContestEntry_Update_24);
                    break;
                case 3:
                    CE_TEXT(self->owner, s_Txt_ContestEntry_Update_25);
                    break;
                case 4:
                    CE_TEXT(self->owner, s_Txt_ContestEntry_Update_26);
                    break;
                }
            } else if (g_GameData->language == 1) {
                switch (self->kind) {
                case 0:
                    break;
                case 1:
                    CE_TEXT(self->owner, s_Txt_ContestEntry_Update_2_EN);
                    break;
                case 2:
                    CE_TEXT(self->owner, s_Txt_ContestEntry_Update_27);
                    break;
                case 3:
                    CE_TEXT(self->owner, s_Txt_ContestEntry_Update_28);
                    break;
                case 4:
                    CE_TEXT(self->owner, s_Txt_ContestEntry_Update_29);
                    break;
                }
            }
            self->askQuit = 0;
        }
        return 0;
    }
    sel = self->cursor.selected;
    if (ListCursor_Update(&self->cursor, &self->window, 1) == -1) {
        if (self->prevState != 0x42 && self->prevState != 0x43) {
            if (g_GameData->language == 2) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_5_FR);
            } else if (g_GameData->language == 3) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_6_DE);
            } else if (g_GameData->language == 4) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_5_IT);
            } else if (g_GameData->language == 5) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_4_ES);
            } else if (g_GameData->language == 1) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_4_EN);
            }
            self->askQuit = 1;
            return 0;
        }
        self->done = 1;
        Fade_Start(6, 1, 1);
        Fade_Start(6, 1, 0);
        return 0;
    }
    if (sel != -1) {
    if ((u32)(self->prevState - 0x42) <= 1) {
        switch (self->kind) {
        case 0:
            break;
        case 1:
            price = 0x9c4;
            break;
        case 2:
            price = 0x7d0;
            break;
        case 3:
            price = 0x1f4;
            break;
        case 4:
            price = 0x3e8;
            break;
        }
        { int id = *(volatile int *)&self->ids[sel]; price += price / 10 * CE_VarR(id); }
        if (self->prevState == 0x42) {
            ScriptMgr_RunScript(&scene->runner, 0x3bd, price, self->ids[sel], 0, 0, 0, 0, 0);
        } else if (self->prevState == 0x43) {
            ScriptMgr_RunScript(&scene->runner, 0x43d, price, self->ids[sel], 0, 0, 0, 0, 0);
        }
        self->money = GetMoney();
        self->bought = self->ids[sel];
        self->checkMoney = 1;
        self->buying = 1;
        self->cursor.selected = -1;
    } else {
    switch (self->kind) {
    case 0:
        break;
    case 1:
        if (AnimalVar(self->ids[sel]).Data()->vfunc0C() == 2 || AnimalVar(self->ids[sel]).Data()->vfunc0C() == 1) {
            if (g_GameData->language == 2) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_6_FR);
            } else if (g_GameData->language == 3) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_7_DE);
            } else if (g_GameData->language == 4) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_6_IT);
            } else if (g_GameData->language == 5) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_5_ES);
            } else if (g_GameData->language == 1) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_5_EN);
            }
        } else {
            int k1 = AnimalVar(self->ids[sel]).Data()->vfunc0C();
            if (k1 == 3) {
            if (g_GameData->language == 2) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_7_FR);
            } else if (g_GameData->language == 3) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_8_DE);
            } else if (g_GameData->language == 4) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_7_IT);
            } else if (g_GameData->language == 5) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_6_ES);
            } else if (g_GameData->language == 1) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_6_EN);
            }
        } else {
            int k2 = AnimalVar(self->ids[sel]).Data()->vfunc10();
            if (k2 == 2) {
            if (g_GameData->language == 2) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_8_FR);
            } else if (g_GameData->language == 3) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_9_DE);
            } else if (g_GameData->language == 4) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_8_IT);
            } else if (g_GameData->language == 5) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_7_ES);
            } else if (g_GameData->language == 1) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_7_EN);
            }
        } else {
            if (g_GameData->language == 2) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_9_FR);
            } else if (g_GameData->language == 3) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_10_DE);
            } else if (g_GameData->language == 4) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_9_IT);
            } else if (g_GameData->language == 5) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_8_ES);
            } else if (g_GameData->language == 1) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_8_EN);
            }
            self->chosen = self->ids[sel];
            self->askEnter = 1;
        }
        }
        }
        break;
    case 2:
        if (AnimalVar(self->ids[sel]).Data()->vfunc0C() == 2 || AnimalVar(self->ids[sel]).Data()->vfunc0C() == 1) {
            if (g_GameData->language == 2) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_10_FR);
            } else if (g_GameData->language == 3) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_11_DE);
            } else if (g_GameData->language == 4) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_10_IT);
            } else if (g_GameData->language == 5) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_9_ES);
            } else if (g_GameData->language == 1) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_9_EN);
            }
        } else {
            int k3 = AnimalVar(self->ids[sel]).Data()->vfunc0C();
            if (k3 == 3) {
            if (g_GameData->language == 2) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_11_FR);
            } else if (g_GameData->language == 3) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_12_DE);
            } else if (g_GameData->language == 4) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_11_IT);
            } else if (g_GameData->language == 5) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_10_ES);
            } else if (g_GameData->language == 1) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_10_EN);
            } else {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_11_EN);
            }
        } else {
            int k4 = AnimalVar(self->ids[sel]).Data()->vfunc34();
            if (k4 == 0) {
            if (g_GameData->language == 2) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_12_FR);
            } else if (g_GameData->language == 3) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_13_DE);
            } else if (g_GameData->language == 4) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_12_IT);
            } else if (g_GameData->language == 5) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_11_ES);
            } else if (g_GameData->language == 1) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_12_EN);
            }
        } else {
            int k5 = AnimalVar(self->ids[sel]).Data()->vfunc10();
            if (k5 == 2) {
            if (g_GameData->language == 2) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_13_FR);
            } else if (g_GameData->language == 3) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_14_DE);
            } else if (g_GameData->language == 4) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_13_IT);
            } else if (g_GameData->language == 5) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_12_ES);
            } else if (g_GameData->language == 1) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_13_EN);
            } else {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_14_EN);
            }
        } else {
            if (g_GameData->language == 2) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_14_FR);
            } else if (g_GameData->language == 3) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_15_DE);
            } else if (g_GameData->language == 4) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_14_IT);
            } else if (g_GameData->language == 5) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_13_ES);
            } else if (g_GameData->language == 1) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_15_EN);
            } else {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_16_EN);
            }
            self->chosen = self->ids[sel];
            self->askEnter = 1;
        }
        }
        }
        }
        break;
    case 3:
        if (g_GameData->language == 2) {
            {
                int k6 = AnimalVar(self->ids[sel]).Data()->vfunc0C();
                if (k6 == 2) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_15_FR);
            } else {
                int k7 = AnimalVar(self->ids[sel]).Data()->vfunc10();
                if (k7 == 2) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_33);
            } else {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_34);
                self->chosen = self->ids[sel];
                self->askEnter = 1;
            }
            }
            }
        } else if (g_GameData->language == 3) {
            {
                int k8 = AnimalVar(self->ids[sel]).Data()->vfunc0C();
                if (k8 == 2) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_16_DE);
            } else {
                int k9 = AnimalVar(self->ids[sel]).Data()->vfunc10();
                if (k9 == 2) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_35);
            } else {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_36);
                self->chosen = self->ids[sel];
                self->askEnter = 1;
            }
            }
            }
        } else if (g_GameData->language == 4) {
            {
                int k10 = AnimalVar(self->ids[sel]).Data()->vfunc0C();
                if (k10 == 2) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_15_IT);
            } else {
                int k11 = AnimalVar(self->ids[sel]).Data()->vfunc10();
                if (k11 == 2) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_37);
            } else {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_38);
                self->chosen = self->ids[sel];
                self->askEnter = 1;
            }
            }
            }
        } else if (g_GameData->language == 5) {
            {
                int k12 = AnimalVar(self->ids[sel]).Data()->vfunc0C();
                if (k12 == 2) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_14_ES);
            } else {
                int k13 = AnimalVar(self->ids[sel]).Data()->vfunc10();
                if (k13 == 2) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_39);
            } else {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_40);
                self->chosen = self->ids[sel];
                self->askEnter = 1;
            }
            }
            }
        } else if (g_GameData->language == 1) {
            {
                int k14 = AnimalVar(self->ids[sel]).Data()->vfunc0C();
                if (k14 == 2) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_17_EN);
            } else {
                int k15 = AnimalVar(self->ids[sel]).Data()->vfunc10();
                if (k15 == 2) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_41);
            } else {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_42);
                self->chosen = self->ids[sel];
                self->askEnter = 1;
            }
            }
            }
        } else {
            {
                int k16 = AnimalVar(self->ids[sel]).Data()->vfunc0C();
                if (k16 == 2) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_43);
            } else {
                int k17 = AnimalVar(self->ids[sel]).Data()->vfunc10();
                if (k17 == 2) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_44);
            } else {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_45);
                self->chosen = self->ids[sel];
                self->askEnter = 1;
            }
            }
            }
        }
        break;
    case 4:
        {
            int k18 = AnimalVar(self->ids[sel]).Data()->vfunc0C();
            if (k18 == 2) {
            if (g_GameData->language == 1) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_18_EN);
            } else if (g_GameData->language == 2) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_16_FR);
            } else if (g_GameData->language == 3) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_17_DE);
            } else if (g_GameData->language == 4) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_16_IT);
            } else if (g_GameData->language == 5) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_15_ES);
            }
        } else {
            int k19 = AnimalVar(self->ids[sel]).Data()->vfunc10();
            if (k19 == 2) {
            if (g_GameData->language == 1) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_19_EN);
            } else if (g_GameData->language == 2) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_17_FR);
            } else if (g_GameData->language == 3) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_18_DE);
            } else if (g_GameData->language == 4) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_17_IT);
            } else if (g_GameData->language == 5) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_16_ES);
            }
        } else {
            if (g_GameData->language == 1) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_20_EN);
            } else if (g_GameData->language == 2) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_18_FR);
            } else if (g_GameData->language == 3) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_19_DE);
            } else if (g_GameData->language == 4) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_18_IT);
            } else if (g_GameData->language == 5) {
                CE_TEXT(self->owner, s_Txt_ContestEntry_Update_17_ES);
            }
            self->chosen = self->ids[sel];
            self->askEnter = 1;
        }
        }
        }
        break;
    }
    self->cursor.selected = -1;
    }
    return 0;
    }
    return 0;
}

// 0x020606ec
int AnimalCommon_SheepIsUnshorn(void) {
    return 0;
}

// 0x020606f4
StateMsg *StateMsg_InitText(StateMsg *self, u32 text, s8 a, u8 b, u8 c) {
    self->vtable = vtbl_StateMsg;
    self->type = 8;
    self->arg = StateMsgArg(text, a, b, c);
    return self;
}

// 0x02060760
void ContestEntry_DrawMain(ContestEntryState *self) {
    TalkScreenMain_DrawMain(self);
    ListCursor_DrawSprite(&self->cursor, &self->button2570);
    TextWindow_Draw(&self->window, 1);
    ((UiDrawable *)&self->button251C)->VCall2();
}

// 0x020607a8
void ContestEntry_VBlank(ContestEntryState *self) {
    TalkScreenMain_VBlank(self);
    TextWindow_LoadVram(&self->window);
}

// 0x020607c4
void ContestEntry_PostVBlank(ContestEntryState *self, int arg) {
    if (Fade_IsActive(0)) {
        return;
    }
    if (self->done) {
        if ((u32)(self->prevState - 0x42) <= 1) {
            StateArg sa;
            sa.unk0 = 0;
            StateMachine_ChangeState(self->owner, self->prevState, &sa, 0);
        }
        return;
    }
    TalkScreenMain_PostVBlank(self, arg);
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
#pragma explicit_zero_data on
extern const WindowMode3Data s_StateMachine_PostMenu2_0[] = {
    { 2, { { 0, 0, 0, 0, 0, 0 } }, 0 },
    { 4, { { 0, 0, 0, 0, 0, 0 } }, 0 },
    { 3, { { 0, 0, 0, 0, 0, 0 } }, 0 },
};
char s_Txt_ContestEntry_Update_FR[] = "Non";
char s_Txt_ContestEntry_Update_1_FR[] = "Oui";
char s_Txt_ContestEntry_Update_DE[] = "Nein";
char s_Txt_ContestEntry_Update_1_DE[] = "Ja";
char s_Txt_ContestEntry_Update_IT[] = "No";
char s_Txt_ContestEntry_Update_1_IT[] = "S\xc4";
char s_Txt_ContestEntry_Update_ES[] = "S\xc5";
char s_Txt_ContestEntry_Update_EN[] = "Yes";
char s_Txt_ContestEntry_Update_2_FR[] = "OK.\nJ'emm\xc1ne la vache avec moi.\x05";
char s_Txt_ContestEntry_Update_0[] = "OK.\nJ'emm\xc1ne la brebis avec moi.\x05";
char s_Txt_ContestEntry_Update_1[] = "OK.\nJ'emm\xc1ne la poule avec moi.\x05";
char s_Txt_ContestEntry_Update_2[] = "OK.\nJ'emm\xc1ne la cane avec moi.\x05";
char s_Txt_ContestEntry_Update_2_DE[] = "Gut.\nIch nehme die Kuh mit.\x05";
char s_Txt_ContestEntry_Update_3[] = "Gut.\nIch nehme das Schaf mit.\x05";
char s_Txt_ContestEntry_Update_4[] = "Gut.\nIch nehme das Huhn mit.\x05";
char s_Txt_ContestEntry_Update_5[] = "Gut.\nIch nehme die Ente mit.\x05";
char s_Txt_ContestEntry_Update_2_IT[] = "Allora va bene.\nPorter\xc9 con me la mucca.\x05";
char s_Txt_ContestEntry_Update_6[] = "Allora va bene.\nPorter\xc9 con me la pecora.\x05";
char s_Txt_ContestEntry_Update_7[] = "Allora va bene.\nPorter\xc9 con me il pollo.\x05";
char s_Txt_ContestEntry_Update_8[] = "Allora va bene.\nPorter\xc9 con me l'anatra.\x05";
char s_Txt_ContestEntry_Update_1_ES[] = "Vale.\nMe llevo la vaca.\x05";
char s_Txt_ContestEntry_Update_9[] = "Vale.\nMe llevo la oveja.\x05";
char s_Txt_ContestEntry_Update_10[] = "Vale.\nMe llevo la gallina.\x05";
char s_Txt_ContestEntry_Update_11[] = "Vale.\nMe llevo el pato.\x05";
char s_Txt_ContestEntry_Update_1_EN[] = "Okay, then.\nI'll take the cow with me.\x05";
char s_Txt_ContestEntry_Update_12[] = "Okay, then.\nI'll take the sheep with me.\x05";
char s_Txt_ContestEntry_Update_13[] = "Okay, then.\nI'll take the chicken with me.\x05";
char s_Txt_ContestEntry_Update_14[] = "Okay, then.\nI'll take the duck with me.\x05";
char s_Txt_ContestEntry_Update_3_FR[] = "Choisis une vache pour\nparticiper.\x05";
char s_Txt_ContestEntry_Update_15[] = "Choisis une brebis pour\nparticiper.\x05";
char s_Txt_ContestEntry_Update_16[] = "Choisis une poule pour\nparticiper.\x05";
char s_Txt_ContestEntry_Update_17[] = "Choisis une cane pour\nparticiper.\x05";
char s_Txt_ContestEntry_Update_3_DE[] = "Kuh zur Teilnahme\naussuchen.\x05";
char s_Txt_ContestEntry_Update_18[] = "Schaf zur Teilnahme\naussuchen.\x05";
char s_Txt_ContestEntry_Update_19[] = "Huhn zur Teilnahme\naussuchen.\x05";
char s_Txt_ContestEntry_Update_20[] = "Ente zur Teilnahme\naussuchen.\x05";
char s_Txt_ContestEntry_Update_3_IT[] = "Scegli una mucca da iscrivere.\x05";
char s_Txt_ContestEntry_Update_21[] = "Scegli una pecora\nda iscrivere.\x05";
char s_Txt_ContestEntry_Update_22[] = "Scegli un pollo da iscrivere.\x05";
char s_Txt_ContestEntry_Update_23[] = "Scegli un'anatra da iscrivere.\x05";
char s_Txt_ContestEntry_Update_2_ES[] = "Elige una vaca.\x05";
char s_Txt_ContestEntry_Update_24[] = "Elige una oveja.\x05";
char s_Txt_ContestEntry_Update_25[] = "Elige una gallina.\x05";
char s_Txt_ContestEntry_Update_26[] = "Elige un pato.\x05";
char s_Txt_ContestEntry_Update_2_EN[] = "Pick a cow to enter.\x05";
char s_Txt_ContestEntry_Update_27[] = "Pick a sheep to enter.\x05";
char s_Txt_ContestEntry_Update_28[] = "Pick a chicken to enter.\x05";
char s_Txt_ContestEntry_Update_29[] = "Pick a duck to enter.\x05";
char s_Txt_ContestEntry_Update_4_FR[] = "OK. Tu ne participes\npas cette fois-ci.\x05";
char s_Txt_ContestEntry_Update_4_DE[] = "Gut. Du willst also\ndieses Mal nicht teilnehmen?\n\x05";
char s_Txt_ContestEntry_Update_4_IT[] = "Va bene. Questa volta non\npartecipi, eh?\x05";
char s_Txt_ContestEntry_Update_3_ES[] = "De acuerdo. \xd3No participas\nesta vez?\x05";
char s_Txt_ContestEntry_Update_3_EN[] = "Alright. You're not entering\nthis time, huh?\x05";
char s_Txt_ContestEntry_Update_5_DE[] = "Kuh zur Teilnahme aussuchen!\x05";
char s_Txt_ContestEntry_Update_30[] = "Schaf zur Teilnahme aussuchen!\x05";
char s_Txt_ContestEntry_Update_31[] = "Huhn zur Teilnahme aussuchen!\x05";
char s_Txt_ContestEntry_Update_32[] = "Ente zur Teilnahme aussuchen!\x05";
char s_Txt_ContestEntry_Update_5_FR[] = "Veux-tu annuler ?\x05";
char s_Txt_ContestEntry_Update_6_DE[] = "Du machst nicht mit?\x05";
char s_Txt_ContestEntry_Update_5_IT[] = "Non partecipi?\x05";
char s_Txt_ContestEntry_Update_4_ES[] = "\xd3No participas?\x05";
char s_Txt_ContestEntry_Update_4_EN[] = "You're not participating?\x05";
char s_Txt_ContestEntry_Update_6_FR[] = "Seule une vache adulte\npeut participer. \nChoisis en une autre.\x05";
char s_Txt_ContestEntry_Update_7_DE[] = "Nur ausgewachsene K\xd0he\nsind erlaubt.\nSuch dir eine andere aus!\x05";
char s_Txt_ContestEntry_Update_6_IT[] = "Possono partecipare\nsolo le mucche adulte.\nScegline un'altra.\x05";
char s_Txt_ContestEntry_Update_5_ES[] = "S\xcalo puede participar una \nvaca adulta.\nElige otra.\x05";
char s_Txt_ContestEntry_Update_5_EN[] = "Only an adult cow can\nenter.\nPick out another one.\x05";
char s_Txt_ContestEntry_Update_7_FR[] = "Une vache enceinte ne peut\npas participer.\nChoisis en une autre.\x05";
char s_Txt_ContestEntry_Update_8_DE[] = "Die Kuh ist tr\xbf" "chtig.\nSuch dir eine andere aus!\x05";
char s_Txt_ContestEntry_Update_7_IT[] = "Le mucche gravide non possono\npartecipare.\nScegline un'altra.\x05";
char s_Txt_ContestEntry_Update_6_ES[] = "Una vaca pre\xc8" "ada no puede\nparticipar.\nElige otra.\x05";
char s_Txt_ContestEntry_Update_6_EN[] = "A pregnant cow cannot enter.\nPick out another one.\x05";
char s_Txt_ContestEntry_Update_8_FR[] = "Une vache malade ne peut\npas participer.\nChoisis en une autre.\x05";
char s_Txt_ContestEntry_Update_9_DE[] = "Die Kuh ist krank.\nSuch dir eine andere aus!\x05";
char s_Txt_ContestEntry_Update_8_IT[] = "Le mucche malate non possono\npartecipare.\nScegline un'altra.\x05";
char s_Txt_ContestEntry_Update_7_ES[] = "Una vaca enferma no puede\nparticipar.\nElige otra.\x05";
char s_Txt_ContestEntry_Update_7_EN[] = "A sick cow cannot enter.\nPick out another one.\x05";
char s_Txt_ContestEntry_Update_9_FR[] = "Veux-tu que cette vache\nparticipe ?\x05";
char s_Txt_ContestEntry_Update_10_DE[] = "Willst du mit dieser Kuh\nteilnehmen?\x05";
char s_Txt_ContestEntry_Update_9_IT[] = "Vuoi iscrivere quella\nmucca?\x05";
char s_Txt_ContestEntry_Update_8_ES[] = "\xd3Quieres que esa vaca\nparticipe?\x05";
char s_Txt_ContestEntry_Update_8_EN[] = "Do you want to enter that\ncow?\x05";
char s_Txt_ContestEntry_Update_10_FR[] = "Seule une brebis adulte\npeut participer.\nChoisis en une autre.\x05";
char s_Txt_ContestEntry_Update_11_DE[] = "Nur ausgewachsene Schafe\nsind erlaubt.\nSuch dir ein anderes aus!\x05";
char s_Txt_ContestEntry_Update_10_IT[] = "Possono partecipare\nsolo le pecore adulte.\nScegline un'altra.\x05";
char s_Txt_ContestEntry_Update_9_ES[] = "S\xcalo puede participar una \noveja adulta.\nElige otra.\x05";
char s_Txt_ContestEntry_Update_9_EN[] = "Only an adult sheep can\nenter.\nPick out another one.\x05";
char s_Txt_ContestEntry_Update_11_FR[] = "Une brebis enceinte ne peut\npas participer.\nChoisis en une autre.\x05";
char s_Txt_ContestEntry_Update_12_DE[] = "Das Schaf ist tr\xbf" "chtig.\nSuch dir ein anderes aus!\x05";
char s_Txt_ContestEntry_Update_11_IT[] = "Le pecore gravide non possono\npartecipare.\nScegline un'altra.\x05";
char s_Txt_ContestEntry_Update_10_ES[] = "Una oveja pre\xc8" "ada no puede\nparticipar.\nElige otra.\x05";
char s_Txt_ContestEntry_Update_10_EN[] = "A pregnant sheep cannot enter.\nPick out another one.\x05";
char s_Txt_ContestEntry_Update_11_EN[] = "\x94" "D\x90P\x82\xb5\x82\xc4\x82\xa2\x82\xe9\x97r\x82\xcd\n\x8fo\x82\xe7\x82\xea\x82\xc8\x82\xa2\x82\xe6\x81" "B\n\x91\xbc\x82\xcc\x97r\x82\xf0\x91I\x82\xf1\x82\xc5\x82\xad\x82\xea\x81" "B\x05";
char s_Txt_ContestEntry_Update_12_FR[] = "Une brebis tondue ne peut\npas participer.\nChoisis en une autre.\x05";
char s_Txt_ContestEntry_Update_13_DE[] = "Das Schaf ist geschoren.\nSuch dir ein anderes aus!\x05";
char s_Txt_ContestEntry_Update_12_IT[] = "Le pecore tosate non possono\npartecipare.\nScegline un'altra.\x05";
char s_Txt_ContestEntry_Update_11_ES[] = "Una oveja esquilada no puede\nparticipar.\nElige otra.\x05";
char s_Txt_ContestEntry_Update_12_EN[] = "A shorn sheep cannot enter.\nPick out another one.\x05";
char s_Txt_ContestEntry_Update_13_FR[] = "Une brebis malade ne peut\npas participer.\nChoisis en une autre.\x05";
char s_Txt_ContestEntry_Update_14_DE[] = "Das Schaf ist krank.\nSuch dir ein anderes aus!\x05";
char s_Txt_ContestEntry_Update_13_IT[] = "Le pecore malate non possono\npartecipare.\nScegline un'altra.\x05";
char s_Txt_ContestEntry_Update_12_ES[] = "Una oveja enferma no puede\nparticipar.\nElige otra.\x05";
char s_Txt_ContestEntry_Update_13_EN[] = "A sick sheep cannot enter.\nPick out another one.\x05";
char s_Txt_ContestEntry_Update_14_EN[] = "\x95" "a\x8b" "C\x82\xcc\x97r\x82\xcd\x8fo\x82\xe7\x82\xea\x82\xc8\x82\xa2\x82\xbc\x81" "B\n\x91\xbc\x82\xcc\x97r\x82\xf0\x91I\x82\xf1\x82\xc5\x82\xad\x82\xea\x81" "B\x05";
char s_Txt_ContestEntry_Update_14_FR[] = "Veux-tu que cette brebis\nparticipe ?\x05";
char s_Txt_ContestEntry_Update_15_DE[] = "Willst du mit diesem Schaf\nteilnehmen?\x05";
char s_Txt_ContestEntry_Update_14_IT[] = "Vuoi iscrivere quella\npecora?\x05";
char s_Txt_ContestEntry_Update_13_ES[] = "\xd3Quieres que esa oveja\nparticipe?\x05";
char s_Txt_ContestEntry_Update_15_EN[] = "Do you want to enter that\nsheep?\x05";
char s_Txt_ContestEntry_Update_16_EN[] = "\x8eQ\x89\xc1\x82\xb7\x82\xe9\x82\xcc\x82\xcd\x81" "A\n\x82\xbb\x82\xcc\x97r\x82\xc5\x82\xa2\x82\xa2\x82\xcc\x82\xa9\x82\xa2\x81H\x05";
char s_Txt_ContestEntry_Update_15_FR[] = "Seule une poule adulte\npeut participer.\nChoisis en une autre.\x05";
char s_Txt_ContestEntry_Update_33[] = "Une poule malade ne peut\npas participer.\nChoisis en une autre.\x05";
char s_Txt_ContestEntry_Update_34[] = "Veux-tu que cette poule\nparticipe ?\x05";
char s_Txt_ContestEntry_Update_16_DE[] = "Nur ausgewachsene H\xd0hner\nsind erlaubt.\nSuch dir ein anderes aus!\x05";
char s_Txt_ContestEntry_Update_35[] = "Das Huhn ist krank.\nSuch dir ein anderes aus!\x05";
char s_Txt_ContestEntry_Update_36[] = "Willst du mit diesem Huhn\nteilnehmen?\x05";
char s_Txt_ContestEntry_Update_15_IT[] = "Possono partecipare\nsolo i polli adulti.\nScegline un altro.\x05";
char s_Txt_ContestEntry_Update_37[] = "I polli malati non possono\npartecipare.\nScegline un altro.\x05";
char s_Txt_ContestEntry_Update_38[] = "Vuoi iscrivere quel pollo?\x05";
char s_Txt_ContestEntry_Update_14_ES[] = "S\xcalo puede participar una \ngallina adulta.\nElige otra.\x05";
char s_Txt_ContestEntry_Update_39[] = "Una gallina enferma no puede participar.\nElige otra.\x05";
char s_Txt_ContestEntry_Update_40[] = "\xd3Quieres que esa gallina\nparticipe?\x05";
char s_Txt_ContestEntry_Update_17_EN[] = "Only an adult chicken can\nenter.\nPick out another one.\x05";
char s_Txt_ContestEntry_Update_41[] = "A sick chicken cannot enter.\nPick out another one.\x05";
char s_Txt_ContestEntry_Update_42[] = "Do you want to enter that\nchicken?\x05";
char s_Txt_ContestEntry_Update_43[] = "\x91\xe5\x82\xab\x82\xc8\x8c{\x82\xb5\x82\xa9\n\x8fo\x82\xe7\x82\xea\x82\xc8\x82\xa2\x82\xe6\x81`\x81" "B\n\x82\xe0\x82\xa4\x88\xea\x89\xf1\x81" "A\x91I\x82\xf1\x82\xc5\x82\xcb\x81" "B\x05";
char s_Txt_ContestEntry_Update_44[] = "\x95" "a\x8b" "C\x82\xcc\x8c{\x82\xcd\x8fo\x82\xe7\x82\xea\x82\xc8\x82\xa2\x82\xe6\x81`\x81" "B\n\x91\xbc\x82\xcc\x8c{\x82\xf0\x91I\x82\xf1\x82\xc5\x82\xcb\x81" "B\x05";
char s_Txt_ContestEntry_Update_45[] = "\x8eQ\x89\xc1\x82\xb7\x82\xe9\x82\xcc\x82\xcd\x81" "A\n\x82\xbb\x82\xcc\x8c{\x82\xc5\x82\xa2\x82\xa2\x82\xcc\x81H\x05";
char s_Txt_ContestEntry_Update_18_EN[] = "Only an adult duck can\nenter.\nPick out another one.\x05";
char s_Txt_ContestEntry_Update_16_FR[] = "Seule une cane adulte\npeut participer.\nChoisis en une autre.\x05";
char s_Txt_ContestEntry_Update_17_DE[] = "Nur ausgewachsene Enten\nsind erlaubt.\nSuch dir eine andere aus!\x05";
char s_Txt_ContestEntry_Update_16_IT[] = "Possono partecipare\nsolo le anatre adulte.\nScegline un'altra.\x05";
char s_Txt_ContestEntry_Update_15_ES[] = "S\xcalo puede participar un pato\nadulto.\nElige otro.\x05";
char s_Txt_ContestEntry_Update_19_EN[] = "A sick duck cannot enter.\nPick out another one.\x05";
char s_Txt_ContestEntry_Update_17_FR[] = "Une cane malade ne peut\npas participer.\nChoisis en une autre.\x05";
char s_Txt_ContestEntry_Update_18_DE[] = "Die Ente ist krank.\nSuch dir eine andere aus!\x05";
char s_Txt_ContestEntry_Update_17_IT[] = "Le anatre malate non possono\npartecipare.\nScegline un'altra.\x05";
char s_Txt_ContestEntry_Update_16_ES[] = "Un pato enfermo no puede\nparticipar.\nElige otro.\x05";
char s_Txt_ContestEntry_Update_20_EN[] = "Do you want to enter that\nduck?\x05";
char s_Txt_ContestEntry_Update_18_FR[] = "Veux-tu que cette cane\nparticipe ?\x05";
char s_Txt_ContestEntry_Update_19_DE[] = "Willst du mit dieser Ente\nteilnehmen?\x05";
char s_Txt_ContestEntry_Update_18_IT[] = "Vuoi iscrivere quella\nanatra?\x05";
char s_Txt_ContestEntry_Update_17_ES[] = "\xd3Quieres que ese pato\nparticipe?\x05";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
