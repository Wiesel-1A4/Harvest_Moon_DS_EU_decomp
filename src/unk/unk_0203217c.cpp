/*
 * TextListMenu (include/game/ListMenu.h): icon list and destructors; the building
 * information screen BuildingListMenu (vtable vtbl_BuildingListMenu): house level and building lines.
 */

#include "game/ListMenu.h"
#include "game/GameData.h"

extern "C" {

extern char vtbl_BuildingListMenu[];
extern char s_Txt_BuildingListMenu_DrawTitle_FR[];
extern char s_Txt_BuildingListMenu_DrawTitle_DE[];
extern char s_Txt_BuildingListMenu_DrawTitle_IT[];
extern char s_Txt_BuildingListMenu_DrawTitle_ES[];
extern char s_Txt_BuildingListMenu_DrawTitle_EN[];
extern char s_Txt_BuildingListMenu_AddHouseLine_FR[];
extern char s_Txt_BuildingListMenu_AddHouseLine_DE[];
extern char s_Txt_BuildingListMenu_AddHouseLine_IT[];
extern char s_Txt_BuildingListMenu_AddHouseLine_ES[];
extern char s_Txt_BuildingListMenu_AddHouseLine_EN[];
extern GameData *g_GameData;
void TextWindow_AddItem(TextWindow *self, IconSpriteView *sprite);
void TextWindow_AddTouchItem(TextWindow *self, IconButton *button);
void TextWindow_SetItemPos(TextWindow *self, void *sprite, int x, int y);
void TextListMenu_AddIcon256(TextListMenu *self, int x, int y, IconSpriteView *sprite, int tile, int icon);
void TextListMenu_AddIconGraphic(TextListMenu *self, int x, int y, IconSpriteView *sprite, int tile, int icon, int format);
void TextListMenu_AddIconButton(TextListMenu *self, int x, int y, IconButton *button, int tile, int icon, int format);
void BuildingListMenu_BuildLines(BuildingListMenu *self);
void BuildingListMenu_AddHouseLine(BuildingListMenu *self, int x, int y);
void BuildingListMenu_DrawAnimals(BuildingListMenu *self, int x, int y);
void BuildingListMenu_AddBuildingLines(BuildingListMenu *self, int x, int y);
void _ZdlPv(void *p);

/* Removes all icon sprites from the window and resets the icon list. */
// 0x0203217c
void TextListMenu_AttachIcons(TextListMenu *self) {
    for (int i = 0; i < 61; i++) {
        TextWindow_AddItem(&self->window, &self->icons[i]);
    }
    for (int i = 0; i < 32; i++) {
        TextWindow_AddTouchItem(&self->window, &self->buttons[i]);
    }
    self->savedPalette = self->nextPalette;
    TextListMenu_ClearIcons(self);
}

/* Clears the icon list and hides all icon sprites (switching the tile bank). */
// 0x020321f8
void TextListMenu_ClearIcons(TextListMenu *self) {
    self->bank ^= 1;
    self->listIconCount = 0;
    for (int i = 0; i < 61; i++) {
        self->icons[i].SetVisible(0);
    }
    for (int i = 0; i < 32; i++) {
        self->buttons[i].SetVisible(0);
    }
    self->nextPalette = self->savedPalette;
}

// 0x02032284
void TextListMenu_AddIcon256(TextListMenu *self, int x, int y, IconSpriteView *sprite, int tile, int icon) {
    Icon_Load256(sprite, icon, tile, self->nextPalette, 0);
    sprite->pos.x = x << 8;
    sprite->pos.y = y << 8;
    sprite->pos.unkC = 3;
    TextWindow_SetItemPos(&self->window, sprite, x, y);
    self->nextPalette++;
}

// 0x020322fc
void TextListMenu_AddIconGraphic(TextListMenu *self, int x, int y, IconSpriteView *sprite, int tile, int icon, int format) {
    Icon_LoadGraphic(sprite, icon, 1, tile, self->nextPalette, 0);
    sprite->pos.x = x << 8;
    sprite->pos.y = y << 8;
    sprite->pos.unkC = 3;
    TextWindow_SetItemPos(&self->window, sprite, x, y);
    self->nextPalette++;
}

// 0x02032384
void TextListMenu_AddIconButton(TextListMenu *self, int x, int y, IconButton *button, int tile, int icon, int format) {
    Icon_LoadGraphic(button, icon, format, tile, self->nextPalette, 0);
    button->pos.x = x << 8;
    button->pos.y = y << 8;
    button->pos.unkC = 3;
    button->touch.x = -8;
    button->touch.y = -8;
    button->touch.w = 16;
    button->touch.h = 16;
    TextWindow_SetItemPos(&self->window, button, x, y);
    self->nextPalette++;
}

/* Adds an icon at pixel position (x, y). */
// 0x02032424
void TextListMenu_AddListIcon(TextListMenu *self, int x, int y, int icon, int kind, u8 big, int format) {
    ListIconEntry *e = &self->listIcons[self->listIconCount++];
    e->kind = kind;
    e->big = big;
    e->icon = icon;
    e->x = x;
    e->y = y;
    e->format = format;
}

/* Shows up to 32 icons starting at firstIcon. */
// 0x02032470
void TextListMenu_ShowListIcons(TextListMenu *self) {
    int count = self->listIconCount;
    int n = count < 32 ? count : 32;
    int first;
    if (count > 32) {
        first = self->firstIcon;
        if (first + 32 >= count) {
            first = count - 32;
        }
    } else {
        first = self->firstIcon;
    }
    self->nextPalette = (self->nextPalette + first) & 0x1F;
    for (int i = 0; i < n; i++) {
        int idx = first + i;
        int slot = idx % 32;
        int tile = slot * 2 + 200;
        tile += self->bank ? 0x40 : 0;
        ListIconEntry *e = &self->listIcons[idx];
        if (e->kind == 0) {
            if (e->big) {
                self->iconIds[slot] = e->icon;
                IconButton *b = &self->buttons[slot];
                TextListMenu_AddIconButton(self, e->x, e->y, b, tile, e->icon, e->format);
                UiPos_SetVisible(&b->pos, 1);
            } else {
                IconSpriteView *s = &self->icons[slot];
                TextListMenu_AddIconGraphic(self, e->x, e->y, s, tile, e->icon, e->format);
                UiPos_SetVisible(&s->pos, 1);
            }
        } else {
            IconSpriteView *s = &self->icons[slot];
            TextListMenu_AddIcon256(self, e->x, e->y, s, tile, e->icon);
            UiPos_SetVisible(&s->pos, 1);
        }
    }
    self->iconCount = n;
}

// 0x02032620
TextListMenu *TextListMenu_Dtor(TextListMenu *self) {
    ListMenuBase_DtorBody(self);
    return self;
}

// 0x02032634
TextListMenu *TextListMenu_DeletingDtor(TextListMenu *self) {
    ListMenuBase_DtorBody(self);
    _ZdlPv(self);
    return self;
}

// 0x02032650
BuildingListMenu *BuildingListMenu_Construct(BuildingListMenu *self, StateMachine *owner, int id) {
    TextListMenu_Construct(self, owner, id, 1, 1);
    self->vtable = vtbl_BuildingListMenu;
    return self;
}

// 0x02032680
int BuildingListMenu_OnMessage(BuildingListMenu *self, StateMsg *msg) {
    if (msg->type == 0x13) {
        BuildingListMenu_BuildLines(self);
        return 0;
    }
    return MenuState_OnMessage(self, msg);
}

// 0x020326a4
void BuildingListMenu_InitWindow(BuildingListMenu *self) {
    TextWindow_Setup(&self->window, 4, 4, 0x1C, 0x14, 0x24);
    TextWindow_FillFrame(&self->window, &self->screen.arr.At(0), self->screenId);
}

/* Title ("Building"). */
// 0x02032710
void BuildingListMenu_DrawTitle(BuildingListMenu *self) {
    GameData *gd = g_GameData;
    if (gd->language == 2) {
        TextRenderer_Print(&self->text, &self->screen, 6, 1, s_Txt_BuildingListMenu_DrawTitle_FR);
    } else if (gd->language == 3) {
        TextRenderer_Print(&self->text, &self->screen, 6, 1, s_Txt_BuildingListMenu_DrawTitle_DE);
    } else if (gd->language == 4) {
        TextRenderer_Print(&self->text, &self->screen, 6, 1, s_Txt_BuildingListMenu_DrawTitle_IT);
    } else if (gd->language == 5) {
        TextRenderer_Print(&self->text, &self->screen, 6, 1, s_Txt_BuildingListMenu_DrawTitle_ES);
    } else if (gd->language == 1) {
        TextRenderer_Print(&self->text, &self->screen, 6, 1, s_Txt_BuildingListMenu_DrawTitle_EN);
    }
}

// 0x0203282c
void BuildingListMenu_Refresh(BuildingListMenu *self) {
    TextListMenu_AttachIcons(self);
    BuildingListMenu_BuildLines(self);
}

/* Builds the lines and icons. */
// 0x02032844
void BuildingListMenu_BuildLines(BuildingListMenu *self) {
    TextListMenu_ClearIcons(self);
    self->lineCount = 0;
    BuildingListMenu_AddHouseLine(self, 2, 0);
    BuildingListMenu_DrawAnimals(self, 2, 2);
    BuildingListMenu_AddBuildingLines(self, 2, 6);
    TextListMenu_ShowListIcons(self);
    TextListMenu_DrawLines(self);
}

/* House level line ("House Lv %d"). */
// 0x0203289c
void BuildingListMenu_AddHouseLine(BuildingListMenu *self, int x, int y) {
    GameData *gd = g_GameData;
    if (gd->language == 2) {
        TextListMenu_AddLine(self, x - 2, y, s_Txt_BuildingListMenu_AddHouseLine_FR, gd->sub7808.unk0 + 1);
    } else if (gd->language == 3) {
        TextListMenu_AddLine(self, x - 2, y, s_Txt_BuildingListMenu_AddHouseLine_DE, gd->sub7808.unk0 + 1);
    } else if (gd->language == 4) {
        TextListMenu_AddLine(self, x - 2, y, s_Txt_BuildingListMenu_AddHouseLine_IT, gd->sub7808.unk0 + 1);
    } else if (gd->language == 5) {
        TextListMenu_AddLine(self, x - 2, y, s_Txt_BuildingListMenu_AddHouseLine_ES, gd->sub7808.unk0 + 1);
    } else if (gd->language == 1) {
        TextListMenu_AddLine(self, x - 2, y, s_Txt_BuildingListMenu_AddHouseLine_EN, gd->sub7808.unk0 + 1);
    }
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void BuildingListMenu_Dtor(void);
void BuildingListMenu_DeletingDtor(void);
void TextListMenu_Update(void);
void ListMenuBase_Draw(void);
void State_DefaultDrawMain(void);
void ListMenuBase_Load(void);
void ListMenuBase_PostVBlank(void);
void State_DefaultOnNewDay(void);
void State_DefaultVfunc20(void);
void State_DefaultVfunc24(void);
void BuildingListMenu_OnMessage(void);
void BuildingListMenu_InitWindow(void);
void ListMenuBase_InitCommands(void);
void BuildingListMenu_DrawTitle(void);
void BuildingListMenu_Refresh(void);
void ListMenuBase_Vfunc3C(void);
extern char s_Txt_BuildingListMenu_AddHouseLine_0[];
extern char s_Txt_BuildingListMenu_AddHouseLine_1[];
extern char s_Txt_BuildingListMenu_AddHouseLine_2[];
extern char s_Txt_BuildingListMenu_AddHouseLine_3[];
extern char s_Txt_BuildingListMenu_AddHouseLine_4[];
extern char s_Txt_BuildingListMenu_AddHouseLine_5[];
extern char s_Txt_BuildingListMenu_AddHouseLine_6[];
extern char s_Txt_BuildingListMenu_AddHouseLine_7[];
extern char s_Txt_BuildingListMenu_AddHouseLine_8[];
#pragma explicit_zero_data on
extern const int s_MaterialIcons[] = {
     15, 397, 398, 399,
};
extern const char *const data_0214a87c[] = {
    s_Txt_BuildingListMenu_AddHouseLine_6, s_Txt_BuildingListMenu_AddHouseLine_8,
};
u32 data_0217b1a0[] = {
    0xffff0000, 0x00000002, 0x00000000, 0x00000004,
};
const char *data_0217b1b0[] = {
    s_Txt_BuildingListMenu_AddHouseLine_0, s_Txt_BuildingListMenu_AddHouseLine_1,
};
const char *data_0217b1b8[] = {
    s_Txt_BuildingListMenu_AddHouseLine_2, s_Txt_BuildingListMenu_AddHouseLine_3,
    s_Txt_BuildingListMenu_AddHouseLine_4, s_Txt_BuildingListMenu_AddHouseLine_5,
};
const char *data_0217b1c8[] = {
    s_Txt_BuildingListMenu_AddHouseLine_6, s_Txt_BuildingListMenu_AddHouseLine_7,
                                     NULL,                                  NULL,
};
void *vtbl_BuildingListMenu[] = {
    (void *)BuildingListMenu_Dtor, (void *)BuildingListMenu_DeletingDtor, (void *)TextListMenu_Update,
    (void *)ListMenuBase_Draw, (void *)State_DefaultDrawMain, (void *)ListMenuBase_Load,
    (void *)ListMenuBase_PostVBlank, (void *)State_DefaultOnNewDay, (void *)State_DefaultVfunc20,
    (void *)State_DefaultVfunc24, (void *)BuildingListMenu_OnMessage, (void *)BuildingListMenu_InitWindow,
    (void *)ListMenuBase_InitCommands, (void *)BuildingListMenu_DrawTitle, (void *)BuildingListMenu_Refresh,
    (void *)ListMenuBase_Vfunc3C,
};
char s_Txt_BuildingListMenu_DrawTitle_FR[] = "B\xbetiment";
char s_Txt_BuildingListMenu_DrawTitle_DE[] = "Geb\xbfude";
char s_Txt_BuildingListMenu_DrawTitle_IT[] = "Edifici";
char s_Txt_BuildingListMenu_DrawTitle_ES[] = "Edificios";
char s_Txt_BuildingListMenu_DrawTitle_EN[] = "Building";
char s_Txt_BuildingListMenu_AddHouseLine_FR[] = "Maison n. %d";
char s_Txt_BuildingListMenu_AddHouseLine_DE[] = "Haus Lv %d";
char s_Txt_BuildingListMenu_AddHouseLine_IT[] = "Casa Liv %d";
char s_Txt_BuildingListMenu_AddHouseLine_ES[] = "Casa nv %d";
char s_Txt_BuildingListMenu_AddHouseLine_EN[] = "House Lv %d";
char s_Txt_BuildingListMenu_AddHouseLine_0[] = "Etable";
char s_Txt_BuildingListMenu_AddHouseLine_1[] = "Poulailler";
char s_Txt_BuildingListMenu_AddHouseLine_2[] = "Tierstall";
char s_Txt_BuildingListMenu_AddHouseLine_3[] = "Gefl\xd0gelschuppen";
char s_Txt_BuildingListMenu_AddHouseLine_4[] = "Anim.";
char s_Txt_BuildingListMenu_AddHouseLine_5[] = "Pollo";
char s_Txt_BuildingListMenu_AddHouseLine_6[] = "Animal";
char s_Txt_BuildingListMenu_AddHouseLine_7[] = "Ave";
char s_Txt_BuildingListMenu_AddHouseLine_8[] = "Bird";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
