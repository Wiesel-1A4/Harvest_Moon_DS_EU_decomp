#include "game/RecordPage.h"
#include "game/GameClock.h"
#include "game/npc.h"
#include "game/data_table.h"

extern "C" {

extern const int s_SpouseIconIds[];
extern char s_Fmt_SpouseRecordMenu_DrawTitle_0[];
extern char s_Txt_SpouseRecordMenu_DrawRecord_EN[];
extern char s_Txt_SpouseRecordMenu_DrawRecord_FR[];
extern char s_Txt_SpouseRecordMenu_DrawRecord_DE[];
extern char s_Txt_SpouseRecordMenu_DrawRecord_1_DE[];
extern char s_Txt_SpouseRecordMenu_DrawRecord_IT[];
extern char s_Txt_SpouseRecordMenu_DrawRecord_1_IT[];
extern char s_Txt_SpouseRecordMenu_DrawRecord_ES[];
extern char s_Txt_SpouseRecordMenu_DrawRecord_1_ES[];
extern char s_Txt_SpouseRecordMenu_DrawRecord_1_EN[];
extern char s_Txt_SpouseRecordMenu_DrawRecord_1_FR[];
extern char s_Txt_SpouseRecordMenu_DrawRecord_2_DE[];
extern char s_Txt_SpouseRecordMenu_DrawRecord_2_IT[];
extern char s_Txt_SpouseRecordMenu_DrawRecord_2_ES[];
extern char s_Txt_SpouseRecordMenu_DrawRecord_2_EN[];
extern char s_Txt_SpouseRecordMenu_DrawRecord_2_FR[];
extern char s_Txt_SpouseRecordMenu_DrawRecord_3_DE[];
extern char s_Txt_SpouseRecordMenu_DrawRecord_4_DE[];
extern char s_Txt_SpouseRecordMenu_DrawRecord_3_IT[];
extern char s_Txt_SpouseRecordMenu_DrawRecord_4_IT[];
extern char s_Txt_SpouseRecordMenu_DrawRecord_3_ES[];
extern char s_Txt_SpouseRecordMenu_DrawRecord_4_ES[];
extern GameData *g_GameData;
void SpouseRecordMenu_DrawRecord(TextListMenu *self);
int Marriage_GetCandidateIndex(int entity);
int Marriage_GetSpouse(void);
BOOL Child_Exists(void);
u16 Spouse_GetDate(void);

// 0x0204255c
int SpouseRecordMenu_OnMessage(TextListMenu *self, StateMsg *msg) {
    if (msg->type == 0xf) {
        SpouseRecordMenu_DrawRecord(self);
        return 0;
    }
    return MenuState_OnMessage(self, msg);
}

// 0x02042580
void SpouseRecordMenu_InitCommands(TextListMenu *self) {
    ListMenuBase_LoadCommandCells(self, 8);
    ListMenuBase_AddCommand(self, 3, 5);
    if (Child_Exists()) {
        ListMenuBase_AddCommand(self, 2, 0xb);
    }
    if (Marriage_GetSpouse() != -1) {
        ListMenuBase_AddCommand(self, 1, 0xa);
    }
    ListMenuBase_AddCommand(self, 0, 9);
}

/* Title: the spouse's name. */
// 0x020425f0
void SpouseRecordMenu_DrawTitle(TextListMenu *self) {
    TextRenderer_Print(&self->text, &self->screen, 6, 1, s_Fmt_SpouseRecordMenu_DrawTitle_0, Entity_GetName(Marriage_GetSpouse()));
}

// 0x02042638
void SpouseRecordMenu_Refresh(TextListMenu *self) {
    TextListMenu_AttachIcons(self);
    SpouseRecordMenu_DrawRecord(self);
}

/* Day stamp object kept on the stack (vtable vtbl_DayStamp, see DayStampObj in GameClock.h). */
struct DayStampLocal {
    void *vtable;
    u16 days;

    DayStampLocal(u16 d) : vtable(vtbl_DayStamp), days(d) {}
    ~DayStampLocal() {}
};

/* The spouse: portrait, name, affection, birthday and wedding anniversary. */
// 0x02042650
void SpouseRecordMenu_DrawRecord(TextListMenu *self) {
    TextListMenu_ClearIcons(self);
    self->lineCount = 0;
    NpcRef ref(Marriage_GetSpouse());
    TextListMenu_AddListIcon(self, 0x30, 0x10, s_SpouseIconIds[Marriage_GetCandidateIndex(Marriage_GetSpouse())], 1, 0, 0);
    TextListMenu_AddLine(self, 4, 1, s_Fmt_SpouseRecordMenu_DrawTitle_0, Entity_GetName(Marriage_GetSpouse()));
    ListMenuBase_DrawBar(self, 7, 3, ref.GetAffection(), 0xffff);
    u32 birthday = ref.GetBirthday();
    if (g_GameData->language == 1) {
        TextListMenu_AddLine(self, 1, 5, s_Txt_SpouseRecordMenu_DrawRecord_EN, ListMenuBase_GetSeasonName(self, birthday / 30), birthday % 30 + 1);
    } else if (g_GameData->language == 2) {
        TextListMenu_AddLine(self, 1, 5, s_Txt_SpouseRecordMenu_DrawRecord_FR, ListMenuBase_GetSeasonName(self, birthday / 30), birthday % 30 + 1);
    } else if (g_GameData->language == 3) {
        u32 season = birthday / 30;
        u32 day = birthday % 30;
        TextListMenu_AddLine(self, 1, 5, day + 1 >= 10 ? s_Txt_SpouseRecordMenu_DrawRecord_DE : s_Txt_SpouseRecordMenu_DrawRecord_1_DE, day + 1, ListMenuBase_GetSeasonName(self, season));
    } else if (g_GameData->language == 4) {
        u32 season = birthday / 30;
        u32 day = birthday % 30;
        TextListMenu_AddLine(self, 1, 5, day + 1 >= 10 ? s_Txt_SpouseRecordMenu_DrawRecord_IT : s_Txt_SpouseRecordMenu_DrawRecord_1_IT, day + 1, ListMenuBase_GetSeasonName(self, season));
    } else if (g_GameData->language == 5) {
        u32 season = birthday / 30;
        u32 day = birthday % 30;
        TextListMenu_AddLine(self, 1, 5, day + 1 >= 10 ? s_Txt_SpouseRecordMenu_DrawRecord_ES : s_Txt_SpouseRecordMenu_DrawRecord_1_ES, day + 1, ListMenuBase_GetSeasonName(self, season));
    }
    if (g_GameData->language == 1) {
        TextListMenu_AddLine(self, 1, 9, s_Txt_SpouseRecordMenu_DrawRecord_1_EN);
    } else if (g_GameData->language == 2) {
        TextListMenu_AddLine(self, 1, 9, s_Txt_SpouseRecordMenu_DrawRecord_1_FR);
    } else if (g_GameData->language == 3) {
        TextListMenu_AddLine(self, 1, 9, s_Txt_SpouseRecordMenu_DrawRecord_2_DE);
    } else if (g_GameData->language == 4) {
        TextListMenu_AddLine(self, 1, 9, s_Txt_SpouseRecordMenu_DrawRecord_2_IT);
    } else if (g_GameData->language == 5) {
        TextListMenu_AddLine(self, 1, 9, s_Txt_SpouseRecordMenu_DrawRecord_2_ES);
    }
    DayStampLocal date(Spouse_GetDate());
    if (g_GameData->language == 1) {
        TextListMenu_AddLine(self, 1, 0xb, s_Txt_SpouseRecordMenu_DrawRecord_2_EN, ListMenuBase_GetSeasonName(self, (u32)date.days % 120 / 30), (u32)date.days % 30 + 1, (u32)date.days / 120 + 1);
    } else if (g_GameData->language == 2) {
        TextListMenu_AddLine(self, 1, 0xb, s_Txt_SpouseRecordMenu_DrawRecord_2_FR, ListMenuBase_GetSeasonName(self, (u32)date.days % 120 / 30), (u32)date.days % 30 + 1, (u32)date.days / 120 + 1);
    } else if (g_GameData->language == 3) {
        u32 year = (u32)date.days / 120;
        u32 season = (u32)date.days % 120 / 30;
        u32 day = (u32)date.days % 30;
        const char *fmt = day + 1 >= 10 ? s_Txt_SpouseRecordMenu_DrawRecord_3_DE : s_Txt_SpouseRecordMenu_DrawRecord_4_DE;
        TextListMenu_AddLine(self, 1, 0xb, fmt, day + 1, ListMenuBase_GetSeasonName(self, season), year + 1);
    } else if (g_GameData->language == 4) {
        u32 year = (u32)date.days / 120;
        u32 season = (u32)date.days % 120 / 30;
        u32 day = (u32)date.days % 30;
        TextListMenu_AddLine(self, 1, 0xb, day + 1 >= 10 ? s_Txt_SpouseRecordMenu_DrawRecord_3_IT : s_Txt_SpouseRecordMenu_DrawRecord_4_IT, day + 1, ListMenuBase_GetSeasonName(self, season), year + 1);
    } else if (g_GameData->language == 5) {
        u32 year = (u32)date.days / 120;
        u32 season = (u32)date.days % 120 / 30;
        u32 day = (u32)date.days % 30;
        TextListMenu_AddLine(self, 1, 0xb, day + 1 >= 10 ? s_Txt_SpouseRecordMenu_DrawRecord_3_ES : s_Txt_SpouseRecordMenu_DrawRecord_4_ES, day + 1, ListMenuBase_GetSeasonName(self, season), year + 1);
    }
    TextListMenu_ShowListIcons(self);
    TextListMenu_DrawLines(self);
}

// 0x02042cdc
TextListMenu *SpouseRecordMenu_Dtor(TextListMenu *self) {
    ListMenuBase_DtorBody(self);
    return self;
}

// 0x02042cf0
TextListMenu *SpouseRecordMenu_DeletingDtor(TextListMenu *self) {
    ListMenuBase_DtorBody(self);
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
#pragma explicit_zero_data on
/* List icon id per marriage candidate (Marriage_GetCandidateIndex). */
extern const int s_SpouseIconIds[] = {
    56, 54, 55, 53, 49, 50, 52, 51, 57,
};
extern const MenuTemplates s_MenuTemplates_0214ca34 = { { { 0, 4 }, { 0, 3 }, { 0, 2 } }, { { 5 }, { 4 }, { 3 }, { 6 }, { 2 } } };
char s_Fmt_SpouseRecordMenu_DrawTitle_0[] = "%s";
char s_Txt_SpouseRecordMenu_DrawRecord_EN[] = "Birthday %s %2d";
char s_Txt_SpouseRecordMenu_DrawRecord_FR[] = "Anniversaire %s %2d";
char s_Txt_SpouseRecordMenu_DrawRecord_DE[] = "Geburtstag %2d. %s";
char s_Txt_SpouseRecordMenu_DrawRecord_1_DE[] = "Geburtstag %d. %s";
char s_Txt_SpouseRecordMenu_DrawRecord_IT[] = "Compleanno %2d %s";
char s_Txt_SpouseRecordMenu_DrawRecord_1_IT[] = "Compleanno %d %s";
char s_Txt_SpouseRecordMenu_DrawRecord_ES[] = "Cumplea\xc8os %2d de %s";
char s_Txt_SpouseRecordMenu_DrawRecord_1_ES[] = "Cumplea\xc8os %d de %s";
char s_Txt_SpouseRecordMenu_DrawRecord_1_EN[] = "Wedding Anniversary";
char s_Txt_SpouseRecordMenu_DrawRecord_1_FR[] = "Anniversaire de mariage";
char s_Txt_SpouseRecordMenu_DrawRecord_2_DE[] = "Hochzeitstag";
char s_Txt_SpouseRecordMenu_DrawRecord_2_IT[] = "Giorno delle nozze";
char s_Txt_SpouseRecordMenu_DrawRecord_2_ES[] = "Aniversario de boda";
char s_Txt_SpouseRecordMenu_DrawRecord_2_EN[] = "%s %2d Year %3d";
char s_Txt_SpouseRecordMenu_DrawRecord_2_FR[] = "%s %2d, ann\xc2" "e %3d";
char s_Txt_SpouseRecordMenu_DrawRecord_3_DE[] = "%2d. %s, Jahr %3d";
char s_Txt_SpouseRecordMenu_DrawRecord_4_DE[] = "%d %s, Jahr %3d";
char s_Txt_SpouseRecordMenu_DrawRecord_3_IT[] = "%2d %s, anno %3d";
char s_Txt_SpouseRecordMenu_DrawRecord_4_IT[] = "%d %s, anno %3d";
char s_Txt_SpouseRecordMenu_DrawRecord_3_ES[] = "%2d de %s a\xc8o %3d";
char s_Txt_SpouseRecordMenu_DrawRecord_4_ES[] = "%d de %s a\xc8o %3d";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
