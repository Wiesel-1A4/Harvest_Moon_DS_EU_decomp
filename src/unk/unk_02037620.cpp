/*
 * Debug menus: farm animals of one kind (AnimalListMenu, vtable vtbl_AnimalListMenu) and the
 * start of the single-animal menu (AnimalRecordMenu, vtable vtbl_AnimalRecordMenu).
 */

#include "game/ListMenu.h"
#include "game/GameData.h"
#include "game/data_table.h"

/* Four ints copied to the stack. */
struct Int4 {
    int v[4];
};

/* (slot, text id) of a command. */
struct ListCmdDef {
    int slot;
    int textId;
};

extern "C" {

extern Int4 s_AnimalListKindIcons;         /* list icon per animal kind - 1 */
extern const int s_CowStageTextIds[];               /* text id per stage, kind 1 */
extern const int s_SheepStageTextIds[];               /* text id per stage, kind 2 */
extern const char *const s_AnimalListKindNames_FR[4];      /* kind names (French) */
extern const char *const s_AnimalListKindNames_DE[4];      /* German */
extern const char *const s_AnimalListKindNames_IT[4];      /* Italian */
extern const char *const s_AnimalListKindNames_ES[4];      /* Spanish */
extern const char *const s_AnimalListKindNames_EN[4];      /* English */
extern const char *const s_AnimalListHealthTexts_FR[];       /* state names (French) */
extern const char *const s_AnimalListHealthTexts_DE[];       /* German */
extern const char *const s_AnimalListHealthTexts_IT[];       /* Italian */
extern const char *const s_AnimalListHealthTexts_ES[];       /* Spanish */
extern const char *const s_AnimalListHealthTexts_EN[];       /* English */
extern char vtbl_AnimalListMenu[];
extern const char s_Txt_AnimalListMenu_DrawTitle_FR[];  /* "Liste %s" */
extern const char s_Fmt_AnimalListMenu_DrawTitle_DE[];  /* "%s" */
extern const char s_Txt_AnimalListMenu_DrawTitle_IT[];  /* "Elenco %s" */
extern const char s_Txt_AnimalListMenu_DrawTitle_ES[];  /* "Lista de %s" */
extern const char s_Txt_AnimalListMenu_DrawTitle_EN[];  /* "%s List" */
extern const char s_Txt_AnimalListMenu_BuildLines_0[];  /* "x%d" */
extern char vtbl_AnimalRecordMenu[];
extern int g_AnimalListMenu_Update_0;  /* animal shown by AnimalRecordMenu */
extern GameData *g_GameData;
extern volatile u8 g_TouchFlags;
extern volatile u16 g_TouchY;
extern volatile u16 g_TouchX;
int MenuState_Update(MenuState *self);
void TextRenderer_PrintTiles(void *layer, TextWindow *window, int x, int y, const char *fmt, ...);
void TextWindow_Update(TextWindow *window, int a1);
void AnimalListMenu_BuildLines(AnimalListMenu *self);
int Animal_CollectKind(int kind, int *ids, int *count);
int Animal_GetKindTextId(AnimalRefView *animal);
int AnimalRecordMenu_NextAnimal(AnimalRecordMenu *self, int cmd);
void AnimalRecordMenu_BuildPage(AnimalRecordMenu *self);
char *EntityName_Get(int slot);
void Fade_Start(int, int, int);
BOOL Fade_IsActive(int);
void Sound_PlaySeq(int, int);
void _ZdlPv(void *p);
void *memset(void *p, int c, u32 n);
u32 strlen(const char *s);
char *strcpy(char *dst, const char *src);
char *strncpy(char *dst, const char *src, u32 n);

// 0x02037620
AnimalListMenu *AnimalListMenu_Construct(AnimalListMenu *self, StateMachine *owner, int id, int kind) {
    TextListMenu_Construct(self, owner, id, 1, 0);
    self->vtable = vtbl_AnimalListMenu;
    self->kind = kind;
    self->count = 0;
    return self;
}

// 0x02037660
int AnimalListMenu_Update(AnimalListMenu *self, int arg) {
    if (Fade_IsActive(0)) {
        return 0;
    }
    if (TextListMenu_Update(self, arg)) {
        return 1;
    }
    if (g_TouchFlags & 8) {
        int tx = g_TouchX >> 3;
        if (tx >= 6 && tx < 0x1c) {
            u32 row = ((g_TouchY >> 3) - 4) / 5;
            if (row < self->count) {
                StateArg a;
                g_AnimalListMenu_Update_0 = self->ids[(self->window.scrollY >> 3) / 5 + row];
                a.unk0 = 0;
                StateMachine_ChangeState(self->owner, 0x11, &a, 0);
                return 1;
            }
        }
    }
    return 0;
}

// 0x02037774
int AnimalListMenu_OnMessage(AnimalListMenu *self, StateMsg *msg) {
    if (msg->type == 0x11) {
        AnimalListMenu_BuildLines(self);
        return 0;
    }
    return MenuState_OnMessage(self, msg);
}

// 0x02037798
void AnimalListMenu_InitWindow(AnimalListMenu *self) {
    int h = Animal_CollectKind(self->kind, self->ids, &self->count) * 5 + 1;
    if (h < 0x14) {
        h = 0x14;
    }
    TextWindow_Setup(&self->window, 4, 4, 0x1c, 0x14, h);
    TextWindow_FillFrame(&self->window, &self->screen.arr.At(0), self->screenId);
}

/* One command per animal kind that is on the farm. */
// 0x0203782c
void AnimalListMenu_InitCommands(AnimalListMenu *self) {
    ListMenuBase_LoadCommandCells(self, 9);
    ListMenuBase_AddCommand(self, 4, 5);
    if (Animal_CollectKind(2, 0, 0) > 0) {
        ListMenuBase_AddCommand(self, 3, 0x10);
    }
    if (Animal_CollectKind(1, 0, 0) > 0) {
        ListMenuBase_AddCommand(self, 2, 0xf);
    }
    if (Animal_CollectKind(4, 0, 0) > 0) {
        ListMenuBase_AddCommand(self, 1, 0xe);
    }
    if (Animal_CollectKind(3, 0, 0) > 0) {
        ListMenuBase_AddCommand(self, 0, 0xd);
    }
}

// 0x020378f0
void AnimalListMenu_DrawTitle(AnimalListMenu *self) {
    u8 lang = g_GameData->language;
    if (lang == 2) {
        TextRenderer_Print(&self->text, &self->screen, 6, 1, s_Txt_AnimalListMenu_DrawTitle_FR, s_AnimalListKindNames_FR[self->kind - 1]);
    } else if (lang == 3) {
        TextRenderer_Print(&self->text, &self->screen, 6, 1, s_Fmt_AnimalListMenu_DrawTitle_DE, s_AnimalListKindNames_DE[self->kind - 1]);
    } else if (lang == 4) {
        TextRenderer_Print(&self->text, &self->screen, 6, 1, s_Txt_AnimalListMenu_DrawTitle_IT, s_AnimalListKindNames_IT[self->kind - 1]);
    } else if (lang == 5) {
        TextRenderer_Print(&self->text, &self->screen, 6, 1, s_Txt_AnimalListMenu_DrawTitle_ES, s_AnimalListKindNames_ES[self->kind - 1]);
    } else if (lang == 1) {
        TextRenderer_Print(&self->text, &self->screen, 6, 1, s_Txt_AnimalListMenu_DrawTitle_EN, s_AnimalListKindNames_EN[self->kind - 1]);
    }
}

// 0x02037ab4
void AnimalListMenu_Refresh(AnimalListMenu *self) {
    TextListMenu_AttachIcons(self);
    AnimalListMenu_BuildLines(self);
}

// 0x02037acc
void AnimalListMenu_BuildLines(AnimalListMenu *self) {
    int y = 0;
    TextListMenu_ClearIcons(self);
    self->lineCount = 0;
    for (int i = 0; i < self->count; i++) {
        int id = self->ids[i];
        AnimalRefView a;
        AnimalRef_Init(&a, id);
        if (a.Data()->vfunc10() == 5) {
            AnimalRef_Destroy(&a);
            continue;
        }
        if (a.Data()->vfunc4C(0)) {
            TextListMenu_AddListIcon(self, 0x38, y * 8 + 8, 0x10, 1, 0, 0);
            TextRenderer_PrintTiles(&self->text, &self->window, 8, y + 1, s_Txt_AnimalListMenu_BuildLines_0, a.Data()->vfunc4C(0));
        }
        if (a.Data()->vfunc4C(1)) {
            TextListMenu_AddListIcon(self, 0x68, y * 8 + 8, 0x11, 1, 0, 0);
            TextRenderer_PrintTiles(&self->text, &self->window, 0xe, y + 1, s_Txt_AnimalListMenu_BuildLines_0, a.Data()->vfunc4C(1));
        }
        if (a.Data()->vfunc4C(2)) {
            TextListMenu_AddListIcon(self, 0x98, y * 8 + 8, 0x12, 1, 0, 0);
            TextRenderer_PrintTiles(&self->text, &self->window, 0x14, y + 1, s_Txt_AnimalListMenu_BuildLines_0, a.Data()->vfunc4C(2));
        }
        int py = (y + 2) * 8;
        TextListMenu_AddListIcon(self, 0x38, py + 8, Animal_GetKindTextId(&a), 1, 0, 0);
        char buf[0x1d];
        memset(buf, ' ', 0x1c);
        buf[0x1c] = 0;
        const char *name = EntityName_Get(id - 0x30);
        strncpy(buf, name, strlen(name));
        u8 lang = g_GameData->language;
        if (lang == 2) {
            strcpy(buf + 7, s_AnimalListHealthTexts_FR[a.Data()->vfunc10()]);
        } else if (lang == 3) {
            strcpy(buf + 7, s_AnimalListHealthTexts_DE[a.Data()->vfunc10()]);
        } else if (lang == 4) {
            strcpy(buf + 7, s_AnimalListHealthTexts_IT[a.Data()->vfunc10()]);
        } else if (lang == 5) {
            strcpy(buf + 7, s_AnimalListHealthTexts_ES[a.Data()->vfunc10()]);
        } else if (lang == 1) {
            strcpy(buf + 7, s_AnimalListHealthTexts_EN[a.Data()->vfunc10()]);
        }
        TextListMenu_AddLine(self, 4, y + 2, s_Fmt_AnimalListMenu_DrawTitle_DE, buf);
        if (a.Data()->vfunc44()) {
            Int4 ids = s_AnimalListKindIcons;
            TextListMenu_AddListIcon(self, 0xf8, py + 8, ids.v[self->kind - 1], 1, 0, 0);
        }
        ListMenuBase_DrawBar(self, 8, y + 4, a.Data()->vfunc24(), 1000);
        y += 5;
        AnimalRef_Destroy(&a);
    }
    TextListMenu_ShowListIcons(self);
    TextListMenu_DrawLines(self);
}

/* Inline virtual function (vtable vtbl_AnimalNone) returning 0. */
// 0x02037f1c
int AnimalNone_IsFed(void) {
    return 0;
}

/* Number of animals of a kind (0x37..0x52 that exist); their ids go to `ids` if given. */
// 0x02037f24
int Animal_CollectKind(int kind, int *ids, int *count) {
    int n = 0;
    for (int id = 0x37; id < 0x53; id++) {
        AnimalRefView a;
        AnimalRef_Init(&a, id);
        if (a.Data()->vfunc10() == 5) {
            AnimalRef_Destroy(&a);
        } else {
            if (kind == AnimalRef_GetKind(&a)) {
                if (ids) {
                    ids[n] = id;
                }
                n++;
            }
            AnimalRef_Destroy(&a);
        }
    }
    if (count) {
        *count = n;
    }
    return n;
}

/* Text id of an animal's kind and stage. */
// 0x02037fb8
int Animal_GetKindTextId(AnimalRefView *animal) {
    int stage = animal->Data()->vfunc0C();
    switch (AnimalRef_GetKind(animal)) {
    case 3:
        return stage == 2 ? 0x24 : 0x23;
    case 4:
        return stage == 2 ? 0x15 : 0x14;
    case 1:
        return s_CowStageTextIds[stage];
    case 2:
        return s_SheepStageTextIds[stage];
    case 0:
        break;
    }
    return 0x23;
}

// 0x02038044
AnimalListMenu *AnimalListMenu_Dtor(AnimalListMenu *self) {
    ListMenuBase_DtorBody(self);
    return self;
}

// 0x02038058
AnimalListMenu *AnimalListMenu_DeletingDtor(AnimalListMenu *self) {
    ListMenuBase_DtorBody(self);
    _ZdlPv(self);
    return self;
}

// 0x02038074
AnimalRecordMenu *AnimalRecordMenu_Construct(AnimalRecordMenu *self, StateMachine *owner, int id) {
    TextListMenu_Construct(self, owner, id, 1, 0);
    self->vtable = vtbl_AnimalRecordMenu;
    self->animal = g_AnimalListMenu_Update_0;
    AnimalRefView a;
    AnimalRef_Init(&a, self->animal);
    self->kind = AnimalRef_GetKind(&a);
    Animal_CollectKind(self->kind, self->ids, &self->count);
    AnimalRef_Destroy(&a);
    return self;
}

// 0x020380f0
int AnimalRecordMenu_Update(AnimalRecordMenu *self, int arg) {
    if (MenuState_Update(self)) {
        return 1;
    }
    if (Fade_IsActive(0)) {
        return 0;
    }
    TextWindow_Update(&self->window, 1);
    StateArg a;
    for (int i = 0; i < self->cmdCount; i++) {
        self->cmds[i].button->VCall3();
        if (self->cmds[i].button->touch.state == 1 && self->nextState == self->id) {
            /* byte-offset pointer: the ROM keeps (self + 0x2590) + i * 12 */
            int *pn = &self->cmds[0].nextState;
            pn = (int *)((u8 *)pn + i * 12);
            int next = *pn;
            if (next == 0x11) {
                g_AnimalListMenu_Update_0 = AnimalRecordMenu_NextAnimal(self, 0x11);
                a.unk0 = 0;
                StateMachine_ChangeState(self->owner, 0x12, &a, 0);
            } else if (next == 0x12) {
                g_AnimalListMenu_Update_0 = AnimalRecordMenu_NextAnimal(self, 0x12);
                a.unk0 = 0;
                StateMachine_ChangeState(self->owner, 0x11, &a, 0);
            } else {
                self->nextState = next;
                Sound_PlaySeq(0x6d, 2);
                if (self->nextState != self->id) {
                    Fade_Start(6, 1, 0);
                }
            }
            return 1;
        }
    }
    return 0;
}

// 0x02038274
int AnimalRecordMenu_OnMessage(AnimalRecordMenu *self, StateMsg *msg) {
    if (msg->type == 0x11) {
        AnimalRecordMenu_BuildPage(self);
        return 0;
    }
    return MenuState_OnMessage(self, msg);
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void AnimalListMenu_Dtor(void);
void AnimalListMenu_DeletingDtor(void);
void AnimalListMenu_Update(void);
void ListMenuBase_Draw(void);
void State_DefaultDrawMain(void);
void ListMenuBase_Load(void);
void ListMenuBase_PostVBlank(void);
void State_DefaultOnNewDay(void);
void State_DefaultVfunc20(void);
void State_DefaultVfunc24(void);
void AnimalListMenu_OnMessage(void);
void AnimalListMenu_InitWindow(void);
void AnimalListMenu_InitCommands(void);
void AnimalListMenu_DrawTitle(void);
void AnimalListMenu_Refresh(void);
void ListMenuBase_Vfunc3C(void);
extern char s_Txt_AnimalListMenu_DrawTitle_FR_0[];
extern char s_Txt_AnimalListMenu_DrawTitle_FR_1[];
extern char s_Txt_AnimalListMenu_DrawTitle_FR_2[];
extern char s_Txt_AnimalListMenu_DrawTitle_FR_3[];
extern char s_Txt_AnimalListMenu_DrawTitle_DE_0[];
extern char s_Txt_AnimalListMenu_DrawTitle_DE_1[];
extern char s_Txt_AnimalListMenu_DrawTitle_DE_2[];
extern char s_Txt_AnimalListMenu_DrawTitle_DE_3[];
extern char s_Txt_AnimalListMenu_DrawTitle_IT_0[];
extern char s_Txt_AnimalListMenu_DrawTitle_IT_1[];
extern char s_Txt_AnimalListMenu_DrawTitle_IT_2[];
extern char s_Txt_AnimalListMenu_DrawTitle_IT_3[];
extern char s_Txt_AnimalListMenu_DrawTitle_ES_0[];
extern char s_Txt_AnimalListMenu_DrawTitle_ES_1[];
extern char s_Txt_AnimalListMenu_DrawTitle_ES_2[];
extern char s_Txt_AnimalListMenu_DrawTitle_ES_3[];
extern char s_Txt_AnimalListMenu_DrawTitle_EN_0[];
extern char s_Txt_AnimalListMenu_DrawTitle_EN_1[];
extern char s_Txt_AnimalListMenu_DrawTitle_EN_2[];
extern char s_Txt_AnimalListMenu_DrawTitle_EN_3[];
extern char s_Txt_AnimalListMenu_BuildLines_FR_0[];
extern char s_Txt_AnimalListMenu_BuildLines_FR_1[];
extern char s_Txt_AnimalListMenu_BuildLines_FR_2[];
extern char s_Txt_AnimalListMenu_BuildLines_FR_3[];
extern char s_Txt_AnimalListMenu_BuildLines_FR_4[];
extern char s_Txt_AnimalListMenu_BuildLines_DE_0[];
extern char s_Txt_AnimalListMenu_BuildLines_DE_1[];
extern char s_Txt_AnimalListMenu_BuildLines_DE_2[];
extern char s_Txt_AnimalListMenu_BuildLines_DE_3[];
extern char s_Txt_AnimalListMenu_BuildLines_DE_4[];
extern char s_Txt_AnimalListMenu_BuildLines_IT_0[];
extern char s_Txt_AnimalListMenu_BuildLines_IT_1[];
extern char s_Txt_AnimalListMenu_BuildLines_IT_2[];
extern char s_Txt_AnimalListMenu_BuildLines_IT_3[];
extern char s_Txt_AnimalListMenu_BuildLines_IT_4[];
extern char s_Txt_AnimalListMenu_BuildLines_ES_0[];
extern char s_Txt_AnimalListMenu_BuildLines_ES_1[];
extern char s_Txt_AnimalListMenu_BuildLines_ES_2[];
extern char s_Txt_AnimalListMenu_BuildLines_ES_3[];
extern char s_Txt_AnimalListMenu_BuildLines_ES_4[];
extern char s_Txt_AnimalListMenu_BuildLines_1_EN_0[];
extern char s_Txt_AnimalListMenu_BuildLines_1_EN_1[];
extern char s_Txt_AnimalListMenu_BuildLines_1_EN_2[];
extern char s_Txt_AnimalListMenu_BuildLines_1_EN_3[];
extern char s_Txt_AnimalListMenu_BuildLines_1_EN_4[];
#pragma explicit_zero_data on
/* List icon per animal kind - 1 (cow, sheep, chicken, duck). */
extern const Int4 s_AnimalListKindIcons = {
    { 34, 34, 37, 37 },
};
/* Text id per growth stage. */
extern const int s_CowStageTextIds[] = {
    12, 13, 14, 15,
};
/* Text id per growth stage; -1 = none. */
extern const int s_SheepStageTextIds[] = {
    44, -1, 47, 46,
};
extern const MenuTemplates s_MenuTemplates_0214b1c0 = { { { 0, 4 }, { 0, 3 }, { 0, 2 } }, { { 3 }, { 2 }, { 6 }, { 5 }, { 4 } } };
u32 data_0217c304[] = {
    0xffff0000, 0x00000052, 0x00000004, 0x00000037, 0x00000002, 0x00000000,
};
/* Per language: the kind names (cow, sheep, chicken, duck), then the five health states. */
const char *s_AnimalListKindNames_FR[] = {
    s_Txt_AnimalListMenu_DrawTitle_FR_0, s_Txt_AnimalListMenu_DrawTitle_FR_1,
    s_Txt_AnimalListMenu_DrawTitle_FR_2, s_Txt_AnimalListMenu_DrawTitle_FR_3,
};
const char *s_AnimalListKindNames_DE[] = {
    s_Txt_AnimalListMenu_DrawTitle_DE_0, s_Txt_AnimalListMenu_DrawTitle_DE_1,
    s_Txt_AnimalListMenu_DrawTitle_DE_2, s_Txt_AnimalListMenu_DrawTitle_DE_3,
};
const char *s_AnimalListKindNames_IT[] = {
    s_Txt_AnimalListMenu_DrawTitle_IT_0, s_Txt_AnimalListMenu_DrawTitle_IT_1,
    s_Txt_AnimalListMenu_DrawTitle_IT_2, s_Txt_AnimalListMenu_DrawTitle_IT_3,
};
const char *s_AnimalListKindNames_ES[] = {
    s_Txt_AnimalListMenu_DrawTitle_ES_0, s_Txt_AnimalListMenu_DrawTitle_ES_1,
    s_Txt_AnimalListMenu_DrawTitle_ES_2, s_Txt_AnimalListMenu_DrawTitle_ES_3,
};
const char *s_AnimalListKindNames_EN[] = {
    s_Txt_AnimalListMenu_DrawTitle_EN_0, s_Txt_AnimalListMenu_DrawTitle_EN_1,
    s_Txt_AnimalListMenu_DrawTitle_EN_2, s_Txt_AnimalListMenu_DrawTitle_EN_3,
};
const char *s_AnimalListHealthTexts_FR[] = {
    s_Txt_AnimalListMenu_BuildLines_FR_0, s_Txt_AnimalListMenu_BuildLines_FR_1,
    s_Txt_AnimalListMenu_BuildLines_FR_2, s_Txt_AnimalListMenu_BuildLines_FR_3,
    s_Txt_AnimalListMenu_BuildLines_FR_4,
};
const char *s_AnimalListHealthTexts_DE[] = {
    s_Txt_AnimalListMenu_BuildLines_DE_0, s_Txt_AnimalListMenu_BuildLines_DE_1,
    s_Txt_AnimalListMenu_BuildLines_DE_2, s_Txt_AnimalListMenu_BuildLines_DE_3,
    s_Txt_AnimalListMenu_BuildLines_DE_4,
};
const char *s_AnimalListHealthTexts_IT[] = {
    s_Txt_AnimalListMenu_BuildLines_IT_0, s_Txt_AnimalListMenu_BuildLines_IT_1,
    s_Txt_AnimalListMenu_BuildLines_IT_2, s_Txt_AnimalListMenu_BuildLines_IT_3,
    s_Txt_AnimalListMenu_BuildLines_IT_4,
};
const char *s_AnimalListHealthTexts_ES[] = {
    s_Txt_AnimalListMenu_BuildLines_ES_0, s_Txt_AnimalListMenu_BuildLines_ES_1,
    s_Txt_AnimalListMenu_BuildLines_ES_2, s_Txt_AnimalListMenu_BuildLines_ES_3,
    s_Txt_AnimalListMenu_BuildLines_ES_4,
};
const char *s_AnimalListHealthTexts_EN[] = {
    s_Txt_AnimalListMenu_BuildLines_1_EN_0, s_Txt_AnimalListMenu_BuildLines_1_EN_1,
    s_Txt_AnimalListMenu_BuildLines_1_EN_2, s_Txt_AnimalListMenu_BuildLines_1_EN_3,
    s_Txt_AnimalListMenu_BuildLines_1_EN_4,                                   NULL,
                                      NULL,
};
void *vtbl_AnimalListMenu[] = {
    (void *)AnimalListMenu_Dtor, (void *)AnimalListMenu_DeletingDtor, (void *)AnimalListMenu_Update,
    (void *)ListMenuBase_Draw, (void *)State_DefaultDrawMain, (void *)ListMenuBase_Load,
    (void *)ListMenuBase_PostVBlank, (void *)State_DefaultOnNewDay, (void *)State_DefaultVfunc20,
    (void *)State_DefaultVfunc24, (void *)AnimalListMenu_OnMessage, (void *)AnimalListMenu_InitWindow,
    (void *)AnimalListMenu_InitCommands, (void *)AnimalListMenu_DrawTitle, (void *)AnimalListMenu_Refresh,
    (void *)ListMenuBase_Vfunc3C,
};
char s_Txt_AnimalListMenu_DrawTitle_FR_0[] = "Vache";
char s_Txt_AnimalListMenu_DrawTitle_FR_1[] = "Brebis";
char s_Txt_AnimalListMenu_DrawTitle_FR_2[] = "Poule";
char s_Txt_AnimalListMenu_DrawTitle_FR_3[] = "Cane";
char s_Txt_AnimalListMenu_DrawTitle_DE_0[] = "Kuhliste";
char s_Txt_AnimalListMenu_DrawTitle_DE_1[] = "Schafliste";
char s_Txt_AnimalListMenu_DrawTitle_DE_2[] = "H\xd0hnerliste";
char s_Txt_AnimalListMenu_DrawTitle_DE_3[] = "Entenliste";
char s_Txt_AnimalListMenu_DrawTitle_IT_0[] = "Mucca";
char s_Txt_AnimalListMenu_DrawTitle_IT_1[] = "Pecora";
char s_Txt_AnimalListMenu_DrawTitle_IT_2[] = "Pollo";
char s_Txt_AnimalListMenu_DrawTitle_IT_3[] = "Anatra";
char s_Txt_AnimalListMenu_DrawTitle_ES_0[] = "Vaca";
char s_Txt_AnimalListMenu_DrawTitle_ES_1[] = "Oveja";
char s_Txt_AnimalListMenu_DrawTitle_ES_2[] = "Gallina";
char s_Txt_AnimalListMenu_DrawTitle_ES_3[] = "Pato";
char s_Txt_AnimalListMenu_DrawTitle_EN_0[] = "Cow";
char s_Txt_AnimalListMenu_DrawTitle_EN_1[] = "Sheep";
char s_Txt_AnimalListMenu_DrawTitle_EN_2[] = "Chicken";
char s_Txt_AnimalListMenu_DrawTitle_EN_3[] = "Duck";
char s_Txt_AnimalListMenu_DrawTitle_FR[] = "Liste %s";
char s_Fmt_AnimalListMenu_DrawTitle_DE[] = "%s";
char s_Txt_AnimalListMenu_DrawTitle_IT[] = "Elenco %s";
char s_Txt_AnimalListMenu_DrawTitle_ES[] = "Lista de %s";
char s_Txt_AnimalListMenu_DrawTitle_EN[] = "%s List";
char s_Txt_AnimalListMenu_BuildLines_FR_0[] = "En bonne sant\xc2";
char s_Txt_AnimalListMenu_BuildLines_FR_1[] = "Pitoyable";
char s_Txt_AnimalListMenu_BuildLines_FR_2[] = "Malade";
char s_Txt_AnimalListMenu_BuildLines_FR_3[] = "Morte (Maladie)";
char s_Txt_AnimalListMenu_BuildLines_FR_4[] = "Morte (Vieillesse)";
char s_Txt_AnimalListMenu_BuildLines_DE_0[] = "Gesund";
char s_Txt_AnimalListMenu_BuildLines_DE_1[] = "Unzufr.";
char s_Txt_AnimalListMenu_BuildLines_DE_2[] = "Krank";
char s_Txt_AnimalListMenu_BuildLines_DE_3[] = "Tot (Kr.)";
char s_Txt_AnimalListMenu_BuildLines_DE_4[] = "Tot (Alt)";
char s_Txt_AnimalListMenu_BuildLines_IT_0[] = "Buona salute";
char s_Txt_AnimalListMenu_BuildLines_IT_1[] = "Infelice";
char s_Txt_AnimalListMenu_BuildLines_IT_2[] = "Malato/a";
char s_Txt_AnimalListMenu_BuildLines_IT_3[] = "Morte (malattia)";
char s_Txt_AnimalListMenu_BuildLines_IT_4[] = "Morte (et\xbc)";
char s_Txt_AnimalListMenu_BuildLines_ES_0[] = "Saludable";
char s_Txt_AnimalListMenu_BuildLines_ES_1[] = "Triste";
char s_Txt_AnimalListMenu_BuildLines_ES_2[] = "Enfermo(a)";
char s_Txt_AnimalListMenu_BuildLines_ES_3[] = "Muerto(a) (enfermedad)";
char s_Txt_AnimalListMenu_BuildLines_ES_4[] = "Muerto(a) (vejez)";
char s_Txt_AnimalListMenu_BuildLines_1_EN_0[] = "Healthy";
char s_Txt_AnimalListMenu_BuildLines_1_EN_1[] = "Unhappy";
char s_Txt_AnimalListMenu_BuildLines_1_EN_2[] = "Sick";
char s_Txt_AnimalListMenu_BuildLines_1_EN_3[] = "Passed (Illness)";
char s_Txt_AnimalListMenu_BuildLines_1_EN_4[] = "Passed (Old Age)";
char s_Txt_AnimalListMenu_BuildLines_0[] = "x&d";
u32 g_AnimalListMenu_Update_0[1];
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
