/* List menu: child status (ChildRecordMenu, vtable s_ChildRecordMenu_Construct_0) - methods. */

#include "game/ListMenu.h"

/*
 * Day stamp {vptr vtbl_DayStamp, u16 days} as a local object or a return value (see DayStampObj
 * in GameClock.h); the user-declared destructor keeps it on the stack.
 */
struct DayStampVar {
    void *vtable;
    u16 days;

    DayStampVar(u16 d) : vtable(vtbl_DayStamp), days(d) {}
    ~DayStampVar() {}
    /* 0-based */
    u32 Year() const { return (u32)days / 120; }
    u32 Day() const { return (u32)days % 30; }
    u32 Season() const { return (u32)days % 120 / 30; }
};
#include "game/npc.h"

extern "C" {

extern GameData *g_GameData;
void ChildRecordMenu_BuildLines(ChildRecordMenu *self);
int Child_GetStageTextId(void);
int Marriage_GetSpouse(void);
BOOL Child_Exists(void);
u16 Child_GetBirthDate(void);
char *EntityName_Get(int slot);

// 0x02034788
int ChildRecordMenu_OnMessage(ChildRecordMenu *self, StateMsg *msg) {
    if (msg->type == 0xf) {
        ChildRecordMenu_BuildLines(self);
        return 0;
    }
    return MenuState_OnMessage(self, msg);
}

// 0x020347ac
void ChildRecordMenu_InitCommands(ChildRecordMenu *self) {
    ListMenuBase_LoadCommandCells(self, 8);
    ListMenuBase_AddCommand(self, 3, 5);
    if (Child_Exists()) {
        ListMenuBase_AddCommand(self, 2, 0xb);
    }
    if (Marriage_GetSpouse() != -1) {
        ListMenuBase_AddCommand(self, 1, 10);
    }
    ListMenuBase_AddCommand(self, 0, 9);
}

// 0x0203481c
void ChildRecordMenu_DrawTitle(ChildRecordMenu *self) {
    TextRenderer_Print(&self->text, &self->screen, 6, 1, "%s", EntityName_Get(3));
}

// 0x02034864
void ChildRecordMenu_Refresh(ChildRecordMenu *self) {
    TextListMenu_AttachIcons(self);
    ChildRecordMenu_BuildLines(self);
}

// 0x0203487c
void ChildRecordMenu_BuildLines(ChildRecordMenu *self) {
    TextListMenu_ClearIcons(self);
    self->lineCount = 0;
    TextListMenu_AddListIcon(self, 0x38, 0x10, Child_GetStageTextId(), 1, 0, 0);
    TextListMenu_AddLine(self, 5, 1, "%s", EntityName_Get(3));
    NpcRef ref(1);
    ListMenuBase_DrawBar(self, 8, 3, ref.GetAffection(), 0xffff);
    u8 lang = g_GameData->language;
    if (lang == 2) {
        TextListMenu_AddLine(self, 2, 6, "Anniversaire");
    } else if (lang == 3) {
        TextListMenu_AddLine(self, 2, 6, "Geburtstag");
    } else if (lang == 4) {
        TextListMenu_AddLine(self, 2, 6, "Compleanno");
    } else if (lang == 5) {
        TextListMenu_AddLine(self, 2, 6, "Cumplea\xc8os");
    } else if (lang == 1) {
        TextListMenu_AddLine(self, 2, 6, "Birthday");
    }
    DayStampVar birthday(Child_GetBirthDate());
    lang = g_GameData->language;
    if (lang == 2) {
        TextListMenu_AddLine(self, 2, 8, "%s %2d, ann\xc2" "e %3d", ListMenuBase_GetSeasonName(self, birthday.Season()),
                      birthday.Day() + 1, birthday.Year() + 1);
    } else if (lang == 3) {
        u32 year = birthday.Year();
        int season = birthday.Season();
        u32 day = birthday.Day();
        TextListMenu_AddLine(self, 2, 8, day + 1 >= 10 ? "%2d %s, Jahr %3d" : "%d %s, Jahr %3d", day + 1, ListMenuBase_GetSeasonName(self, season), year + 1);
    } else if (lang == 4) {
        u32 year = birthday.Year();
        int season = birthday.Season();
        u32 day = birthday.Day();
        TextListMenu_AddLine(self, 2, 8, day + 1 >= 10 ? "%2d %s, anno %3d" : "%d %s, anno %3d", day + 1, ListMenuBase_GetSeasonName(self, season), year + 1);
    } else if (lang == 5) {
        u32 year = birthday.Year();
        int season = birthday.Season();
        u32 day = birthday.Day();
        TextListMenu_AddLine(self, 2, 8, day + 1 >= 10 ? "%2d de %s a\xc8o %3d" : "%d de %s a\xc8o %3d", day + 1, ListMenuBase_GetSeasonName(self, season), year + 1);
    } else if (lang == 1) {
        TextListMenu_AddLine(self, 2, 8, "%s %2d Year %3d", ListMenuBase_GetSeasonName(self, birthday.Season()),
                      birthday.Day() + 1, birthday.Year() + 1);
    }
    TextListMenu_ShowListIcons(self);
    TextListMenu_DrawLines(self);
}

}  // extern "C"
