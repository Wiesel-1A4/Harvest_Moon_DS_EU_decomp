// Animal contest entry screen (ContestEntry.h): Update (asm), the text message constructor and
// the screen's virtual functions.

#include "game/ContestEntry.h"
#include "game/GameData.h"
#include "game/ScriptVM.h"
#include "game/WindowModeMsg.h"

extern "C" {

extern const WindowMode3Data data_0214d7e0;
extern const u32 g_VramFreeOffset;
extern char data_02183530[];
extern char data_02183534[];
extern char data_02183538[];
extern char data_02183540[];
extern char data_02183544[];
extern char data_02183548[];
extern char data_0218354c[];
extern char data_02183550[];
extern char data_02183554[];
extern char data_02183578[];
extern char data_0218359c[];
extern char data_021835c0[];
extern char data_021835e0[];
extern char data_02183600[];
extern char data_02183620[];
extern char data_02183640[];
extern char data_02183660[];
extern char data_0218368c[];
extern char data_021836b8[];
extern char data_021836e4[];
extern char data_02183710[];
extern char data_0218372c[];
extern char data_02183748[];
extern char data_02183764[];
extern char data_02183780[];
extern char data_021837a8[];
extern char data_021837d4[];
extern char data_02183800[];
extern char data_0218382c[];
extern char data_02183850[];
extern char data_02183878[];
extern char data_0218389c[];
extern char data_021838c0[];
extern char data_021838e0[];
extern char data_02183900[];
extern char data_02183920[];
extern char data_02183940[];
extern char data_02183960[];
extern char data_02183984[];
extern char data_021839a4[];
extern char data_021839c4[];
extern char data_021839d8[];
extern char data_021839ec[];
extern char data_02183a00[];
extern char data_02183a10[];
extern char data_02183a28[];
extern char data_02183a40[];
extern char data_02183a5c[];
extern char data_02183a74[];
extern char data_02183aa0[];
extern char data_02183ad4[];
extern char data_02183b00[];
extern char data_02183b28[];
extern char data_02183b58[];
extern char data_02183b78[];
extern char data_02183b98[];
extern char data_02183bb8[];
extern char data_02183bd8[];
extern char data_02183bec[];
extern char data_02183c04[];
extern char data_02183c14[];
extern char data_02183c28[];
extern char data_02183c44[];
extern char data_02183c84[];
extern char data_02183cc4[];
extern char data_02183d04[];
extern char data_02183d3c[];
extern char data_02183d70[];
extern char data_02183db4[];
extern char data_02183de8[];
extern char data_02183e28[];
extern char data_02183e5c[];
extern char data_02183e90[];
extern char data_02183ed0[];
extern char data_02183f00[];
extern char data_02183f40[];
extern char data_02183f74[];
extern char data_02183fa4[];
extern char data_02183fcc[];
extern char data_02183ff4[];
extern char data_02184014[];
extern char data_02184038[];
extern char data_02184058[];
extern char data_02184098[];
extern char data_021840dc[];
extern char data_0218411c[];
extern char data_02184154[];
extern char data_0218418c[];
extern char data_021841d0[];
extern char data_02184204[];
extern char data_02184244[];
extern char data_02184278[];
extern char data_021842b0[];
extern char data_021842e8[];
extern char data_0218432c[];
extern char data_02184360[];
extern char data_021843a0[];
extern char data_021843d8[];
extern char data_0218440c[];
extern char data_02184450[];
extern char data_02184480[];
extern char data_021844c0[];
extern char data_021844f4[];
extern char data_02184528[];
extern char data_02184558[];
extern char data_02184580[];
extern char data_021845a8[];
extern char data_021845c8[];
extern char data_021845ec[];
extern char data_02184610[];
extern char data_02184638[];
extern char data_02184678[];
extern char data_021846b8[];
extern char data_021846e0[];
extern char data_02184724[];
extern char data_02184754[];
extern char data_0218477c[];
extern char data_021847bc[];
extern char data_021847f8[];
extern char data_02184814[];
extern char data_0218484c[];
extern char data_02184884[];
extern char data_021848ac[];
extern char data_021848e4[];
extern char data_02184918[];
extern char data_0218493c[];
extern char data_02184970[];
extern char data_021849a0[];
extern char data_021849c4[];
extern char data_021849fc[];
extern char data_02184a3c[];
extern char data_02184a80[];
extern char data_02184ac0[];
extern char data_02184af4[];
extern char data_02184b28[];
extern char data_02184b68[];
extern char data_02184b98[];
extern char data_02184bd8[];
extern char data_02184c0c[];
extern char data_02184c30[];
extern char data_02184c54[];
extern char data_02184c7c[];
extern char data_02184c9c[];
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
 * data_0214d7e0 = const WindowMode3Data, g_VramFreeOffset = const u32, g_GameData = GameData *,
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

#define CE_MENU(sm, t1, t2) StateMachine_PostMenu2(sm, data_0214d7e0, t2, t1)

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
            CE_MENU(self->owner, data_02183534, data_02183530);
        } else if (g_GameData->language == 3) {
            CE_MENU(self->owner, data_02183540, data_02183538);
        } else if (g_GameData->language == 4) {
            CE_MENU(self->owner, data_02183548, data_02183544);
        } else if (g_GameData->language == 5) {
            CE_MENU(self->owner, data_0218354c, data_02183544);
        } else if (g_GameData->language == 1) {
            CE_MENU(self->owner, data_02183550, data_02183544);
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
                    CE_TEXT(self->owner, data_02183554);
                    break;
                case 2:
                    CE_TEXT(self->owner, data_02183578);
                    break;
                case 3:
                    CE_TEXT(self->owner, data_0218359c);
                    break;
                case 4:
                    CE_TEXT(self->owner, data_021835c0);
                    break;
                }
            } else if (g_GameData->language == 3) {
                switch (self->kind) {
                case 0:
                    break;
                case 1:
                    CE_TEXT(self->owner, data_021835e0);
                    break;
                case 2:
                    CE_TEXT(self->owner, data_02183600);
                    break;
                case 3:
                    CE_TEXT(self->owner, data_02183620);
                    break;
                case 4:
                    CE_TEXT(self->owner, data_02183640);
                    break;
                }
            } else if (g_GameData->language == 4) {
                switch (self->kind) {
                case 0:
                    break;
                case 1:
                    CE_TEXT(self->owner, data_02183660);
                    break;
                case 2:
                    CE_TEXT(self->owner, data_0218368c);
                    break;
                case 3:
                    CE_TEXT(self->owner, data_021836b8);
                    break;
                case 4:
                    CE_TEXT(self->owner, data_021836e4);
                    break;
                }
            } else if (g_GameData->language == 5) {
                switch (self->kind) {
                case 0:
                    break;
                case 1:
                    CE_TEXT(self->owner, data_02183710);
                    break;
                case 2:
                    CE_TEXT(self->owner, data_0218372c);
                    break;
                case 3:
                    CE_TEXT(self->owner, data_02183748);
                    break;
                case 4:
                    CE_TEXT(self->owner, data_02183764);
                    break;
                }
            } else if (g_GameData->language == 1) {
                switch (self->kind) {
                case 0:
                    break;
                case 1:
                    CE_TEXT(self->owner, data_02183780);
                    break;
                case 2:
                    CE_TEXT(self->owner, data_021837a8);
                    break;
                case 3:
                    CE_TEXT(self->owner, data_021837d4);
                    break;
                case 4:
                    CE_TEXT(self->owner, data_02183800);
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
                    CE_TEXT(self->owner, data_0218382c);
                    break;
                case 2:
                    CE_TEXT(self->owner, data_02183850);
                    break;
                case 3:
                    CE_TEXT(self->owner, data_02183878);
                    break;
                case 4:
                    CE_TEXT(self->owner, data_0218389c);
                    break;
                }
            } else if (g_GameData->language == 3) {
                switch (self->kind) {
                case 0:
                    break;
                case 1:
                    CE_TEXT(self->owner, data_021838c0);
                    break;
                case 2:
                    CE_TEXT(self->owner, data_021838e0);
                    break;
                case 3:
                    CE_TEXT(self->owner, data_02183900);
                    break;
                case 4:
                    CE_TEXT(self->owner, data_02183920);
                    break;
                }
            } else if (g_GameData->language == 4) {
                switch (self->kind) {
                case 0:
                    break;
                case 1:
                    CE_TEXT(self->owner, data_02183940);
                    break;
                case 2:
                    CE_TEXT(self->owner, data_02183960);
                    break;
                case 3:
                    CE_TEXT(self->owner, data_02183984);
                    break;
                case 4:
                    CE_TEXT(self->owner, data_021839a4);
                    break;
                }
            } else if (g_GameData->language == 5) {
                switch (self->kind) {
                case 0:
                    break;
                case 1:
                    CE_TEXT(self->owner, data_021839c4);
                    break;
                case 2:
                    CE_TEXT(self->owner, data_021839d8);
                    break;
                case 3:
                    CE_TEXT(self->owner, data_021839ec);
                    break;
                case 4:
                    CE_TEXT(self->owner, data_02183a00);
                    break;
                }
            } else if (g_GameData->language == 1) {
                switch (self->kind) {
                case 0:
                    break;
                case 1:
                    CE_TEXT(self->owner, data_02183a10);
                    break;
                case 2:
                    CE_TEXT(self->owner, data_02183a28);
                    break;
                case 3:
                    CE_TEXT(self->owner, data_02183a40);
                    break;
                case 4:
                    CE_TEXT(self->owner, data_02183a5c);
                    break;
                }
            }
            self->askEnter = 0;
        }
        return 0;
    }
    if (self->askQuit) {
        if (g_GameData->language == 2) {
            CE_MENU(self->owner, data_02183534, data_02183530);
        } else if (g_GameData->language == 3) {
            CE_MENU(self->owner, data_02183540, data_02183538);
        } else if (g_GameData->language == 4) {
            CE_MENU(self->owner, data_02183548, data_02183544);
        } else if (g_GameData->language == 5) {
            CE_MENU(self->owner, data_0218354c, data_02183544);
        } else if (g_GameData->language == 1) {
            CE_MENU(self->owner, data_02183550, data_02183544);
        }
        if (StateMachine_Post(self->owner, 2) == 0) {
            if (g_GameData->language == 2) {
                CE_TEXT(self->owner, data_02183a74);
            } else if (g_GameData->language == 3) {
                CE_TEXT(self->owner, data_02183aa0);
            } else if (g_GameData->language == 4) {
                CE_TEXT(self->owner, data_02183ad4);
            } else if (g_GameData->language == 5) {
                CE_TEXT(self->owner, data_02183b00);
            } else if (g_GameData->language == 1) {
                CE_TEXT(self->owner, data_02183b28);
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
                    CE_TEXT(self->owner, data_0218382c);
                    break;
                case 2:
                    CE_TEXT(self->owner, data_02183850);
                    break;
                case 3:
                    CE_TEXT(self->owner, data_02183878);
                    break;
                case 4:
                    CE_TEXT(self->owner, data_0218389c);
                    break;
                }
            } else if (g_GameData->language == 3) {
                switch (self->kind) {
                case 0:
                    break;
                case 1:
                    CE_TEXT(self->owner, data_02183b58);
                    break;
                case 2:
                    CE_TEXT(self->owner, data_02183b78);
                    break;
                case 3:
                    CE_TEXT(self->owner, data_02183b98);
                    break;
                case 4:
                    CE_TEXT(self->owner, data_02183bb8);
                    break;
                }
            } else if (g_GameData->language == 4) {
                switch (self->kind) {
                case 0:
                    break;
                case 1:
                    CE_TEXT(self->owner, data_02183940);
                    break;
                case 2:
                    CE_TEXT(self->owner, data_02183960);
                    break;
                case 3:
                    CE_TEXT(self->owner, data_02183984);
                    break;
                case 4:
                    CE_TEXT(self->owner, data_021839a4);
                    break;
                }
            } else if (g_GameData->language == 5) {
                switch (self->kind) {
                case 0:
                    break;
                case 1:
                    CE_TEXT(self->owner, data_021839c4);
                    break;
                case 2:
                    CE_TEXT(self->owner, data_021839d8);
                    break;
                case 3:
                    CE_TEXT(self->owner, data_021839ec);
                    break;
                case 4:
                    CE_TEXT(self->owner, data_02183a00);
                    break;
                }
            } else if (g_GameData->language == 1) {
                switch (self->kind) {
                case 0:
                    break;
                case 1:
                    CE_TEXT(self->owner, data_02183a10);
                    break;
                case 2:
                    CE_TEXT(self->owner, data_02183a28);
                    break;
                case 3:
                    CE_TEXT(self->owner, data_02183a40);
                    break;
                case 4:
                    CE_TEXT(self->owner, data_02183a5c);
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
                CE_TEXT(self->owner, data_02183bd8);
            } else if (g_GameData->language == 3) {
                CE_TEXT(self->owner, data_02183bec);
            } else if (g_GameData->language == 4) {
                CE_TEXT(self->owner, data_02183c04);
            } else if (g_GameData->language == 5) {
                CE_TEXT(self->owner, data_02183c14);
            } else if (g_GameData->language == 1) {
                CE_TEXT(self->owner, data_02183c28);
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
                CE_TEXT(self->owner, data_02183c44);
            } else if (g_GameData->language == 3) {
                CE_TEXT(self->owner, data_02183c84);
            } else if (g_GameData->language == 4) {
                CE_TEXT(self->owner, data_02183cc4);
            } else if (g_GameData->language == 5) {
                CE_TEXT(self->owner, data_02183d04);
            } else if (g_GameData->language == 1) {
                CE_TEXT(self->owner, data_02183d3c);
            }
        } else {
            int k1 = AnimalVar(self->ids[sel]).Data()->vfunc0C();
            if (k1 == 3) {
            if (g_GameData->language == 2) {
                CE_TEXT(self->owner, data_02183d70);
            } else if (g_GameData->language == 3) {
                CE_TEXT(self->owner, data_02183db4);
            } else if (g_GameData->language == 4) {
                CE_TEXT(self->owner, data_02183de8);
            } else if (g_GameData->language == 5) {
                CE_TEXT(self->owner, data_02183e28);
            } else if (g_GameData->language == 1) {
                CE_TEXT(self->owner, data_02183e5c);
            }
        } else {
            int k2 = AnimalVar(self->ids[sel]).Data()->vfunc10();
            if (k2 == 2) {
            if (g_GameData->language == 2) {
                CE_TEXT(self->owner, data_02183e90);
            } else if (g_GameData->language == 3) {
                CE_TEXT(self->owner, data_02183ed0);
            } else if (g_GameData->language == 4) {
                CE_TEXT(self->owner, data_02183f00);
            } else if (g_GameData->language == 5) {
                CE_TEXT(self->owner, data_02183f40);
            } else if (g_GameData->language == 1) {
                CE_TEXT(self->owner, data_02183f74);
            }
        } else {
            if (g_GameData->language == 2) {
                CE_TEXT(self->owner, data_02183fa4);
            } else if (g_GameData->language == 3) {
                CE_TEXT(self->owner, data_02183fcc);
            } else if (g_GameData->language == 4) {
                CE_TEXT(self->owner, data_02183ff4);
            } else if (g_GameData->language == 5) {
                CE_TEXT(self->owner, data_02184014);
            } else if (g_GameData->language == 1) {
                CE_TEXT(self->owner, data_02184038);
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
                CE_TEXT(self->owner, data_02184058);
            } else if (g_GameData->language == 3) {
                CE_TEXT(self->owner, data_02184098);
            } else if (g_GameData->language == 4) {
                CE_TEXT(self->owner, data_021840dc);
            } else if (g_GameData->language == 5) {
                CE_TEXT(self->owner, data_0218411c);
            } else if (g_GameData->language == 1) {
                CE_TEXT(self->owner, data_02184154);
            }
        } else {
            int k3 = AnimalVar(self->ids[sel]).Data()->vfunc0C();
            if (k3 == 3) {
            if (g_GameData->language == 2) {
                CE_TEXT(self->owner, data_0218418c);
            } else if (g_GameData->language == 3) {
                CE_TEXT(self->owner, data_021841d0);
            } else if (g_GameData->language == 4) {
                CE_TEXT(self->owner, data_02184204);
            } else if (g_GameData->language == 5) {
                CE_TEXT(self->owner, data_02184244);
            } else if (g_GameData->language == 1) {
                CE_TEXT(self->owner, data_02184278);
            } else {
                CE_TEXT(self->owner, data_021842b0);
            }
        } else {
            int k4 = AnimalVar(self->ids[sel]).Data()->vfunc34();
            if (k4 == 0) {
            if (g_GameData->language == 2) {
                CE_TEXT(self->owner, data_021842e8);
            } else if (g_GameData->language == 3) {
                CE_TEXT(self->owner, data_0218432c);
            } else if (g_GameData->language == 4) {
                CE_TEXT(self->owner, data_02184360);
            } else if (g_GameData->language == 5) {
                CE_TEXT(self->owner, data_021843a0);
            } else if (g_GameData->language == 1) {
                CE_TEXT(self->owner, data_021843d8);
            }
        } else {
            int k5 = AnimalVar(self->ids[sel]).Data()->vfunc10();
            if (k5 == 2) {
            if (g_GameData->language == 2) {
                CE_TEXT(self->owner, data_0218440c);
            } else if (g_GameData->language == 3) {
                CE_TEXT(self->owner, data_02184450);
            } else if (g_GameData->language == 4) {
                CE_TEXT(self->owner, data_02184480);
            } else if (g_GameData->language == 5) {
                CE_TEXT(self->owner, data_021844c0);
            } else if (g_GameData->language == 1) {
                CE_TEXT(self->owner, data_021844f4);
            } else {
                CE_TEXT(self->owner, data_02184528);
            }
        } else {
            if (g_GameData->language == 2) {
                CE_TEXT(self->owner, data_02184558);
            } else if (g_GameData->language == 3) {
                CE_TEXT(self->owner, data_02184580);
            } else if (g_GameData->language == 4) {
                CE_TEXT(self->owner, data_021845a8);
            } else if (g_GameData->language == 5) {
                CE_TEXT(self->owner, data_021845c8);
            } else if (g_GameData->language == 1) {
                CE_TEXT(self->owner, data_021845ec);
            } else {
                CE_TEXT(self->owner, data_02184610);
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
                CE_TEXT(self->owner, data_02184638);
            } else {
                int k7 = AnimalVar(self->ids[sel]).Data()->vfunc10();
                if (k7 == 2) {
                CE_TEXT(self->owner, data_02184678);
            } else {
                CE_TEXT(self->owner, data_021846b8);
                self->chosen = self->ids[sel];
                self->askEnter = 1;
            }
            }
            }
        } else if (g_GameData->language == 3) {
            {
                int k8 = AnimalVar(self->ids[sel]).Data()->vfunc0C();
                if (k8 == 2) {
                CE_TEXT(self->owner, data_021846e0);
            } else {
                int k9 = AnimalVar(self->ids[sel]).Data()->vfunc10();
                if (k9 == 2) {
                CE_TEXT(self->owner, data_02184724);
            } else {
                CE_TEXT(self->owner, data_02184754);
                self->chosen = self->ids[sel];
                self->askEnter = 1;
            }
            }
            }
        } else if (g_GameData->language == 4) {
            {
                int k10 = AnimalVar(self->ids[sel]).Data()->vfunc0C();
                if (k10 == 2) {
                CE_TEXT(self->owner, data_0218477c);
            } else {
                int k11 = AnimalVar(self->ids[sel]).Data()->vfunc10();
                if (k11 == 2) {
                CE_TEXT(self->owner, data_021847bc);
            } else {
                CE_TEXT(self->owner, data_021847f8);
                self->chosen = self->ids[sel];
                self->askEnter = 1;
            }
            }
            }
        } else if (g_GameData->language == 5) {
            {
                int k12 = AnimalVar(self->ids[sel]).Data()->vfunc0C();
                if (k12 == 2) {
                CE_TEXT(self->owner, data_02184814);
            } else {
                int k13 = AnimalVar(self->ids[sel]).Data()->vfunc10();
                if (k13 == 2) {
                CE_TEXT(self->owner, data_0218484c);
            } else {
                CE_TEXT(self->owner, data_02184884);
                self->chosen = self->ids[sel];
                self->askEnter = 1;
            }
            }
            }
        } else if (g_GameData->language == 1) {
            {
                int k14 = AnimalVar(self->ids[sel]).Data()->vfunc0C();
                if (k14 == 2) {
                CE_TEXT(self->owner, data_021848ac);
            } else {
                int k15 = AnimalVar(self->ids[sel]).Data()->vfunc10();
                if (k15 == 2) {
                CE_TEXT(self->owner, data_021848e4);
            } else {
                CE_TEXT(self->owner, data_02184918);
                self->chosen = self->ids[sel];
                self->askEnter = 1;
            }
            }
            }
        } else {
            {
                int k16 = AnimalVar(self->ids[sel]).Data()->vfunc0C();
                if (k16 == 2) {
                CE_TEXT(self->owner, data_0218493c);
            } else {
                int k17 = AnimalVar(self->ids[sel]).Data()->vfunc10();
                if (k17 == 2) {
                CE_TEXT(self->owner, data_02184970);
            } else {
                CE_TEXT(self->owner, data_021849a0);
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
                CE_TEXT(self->owner, data_021849c4);
            } else if (g_GameData->language == 2) {
                CE_TEXT(self->owner, data_021849fc);
            } else if (g_GameData->language == 3) {
                CE_TEXT(self->owner, data_02184a3c);
            } else if (g_GameData->language == 4) {
                CE_TEXT(self->owner, data_02184a80);
            } else if (g_GameData->language == 5) {
                CE_TEXT(self->owner, data_02184ac0);
            }
        } else {
            int k19 = AnimalVar(self->ids[sel]).Data()->vfunc10();
            if (k19 == 2) {
            if (g_GameData->language == 1) {
                CE_TEXT(self->owner, data_02184af4);
            } else if (g_GameData->language == 2) {
                CE_TEXT(self->owner, data_02184b28);
            } else if (g_GameData->language == 3) {
                CE_TEXT(self->owner, data_02184b68);
            } else if (g_GameData->language == 4) {
                CE_TEXT(self->owner, data_02184b98);
            } else if (g_GameData->language == 5) {
                CE_TEXT(self->owner, data_02184bd8);
            }
        } else {
            if (g_GameData->language == 1) {
                CE_TEXT(self->owner, data_02184c0c);
            } else if (g_GameData->language == 2) {
                CE_TEXT(self->owner, data_02184c30);
            } else if (g_GameData->language == 3) {
                CE_TEXT(self->owner, data_02184c54);
            } else if (g_GameData->language == 4) {
                CE_TEXT(self->owner, data_02184c7c);
            } else if (g_GameData->language == 5) {
                CE_TEXT(self->owner, data_02184c9c);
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
