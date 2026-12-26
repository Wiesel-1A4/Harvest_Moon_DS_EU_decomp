#include "game/ListMenu.h"
#include "game/GameData.h"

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

extern "C" {

void _ZdlPv(void *p);
DayStampVar AnimalRecordMenu_GetBirthday(AnimalRefView *animal);

extern const char *s_AnimalRecordMenu_BuildPage_0[];
extern const char *s_AnimalRecordMenu_BuildPage_1[];
extern const char *s_AnimalRecordMenu_BuildPage_2[];
extern const char *s_AnimalRecordMenu_BuildPage_3[];
extern const char *s_AnimalRecordMenu_BuildPage_4[];
extern const char *s_AnimalRecordMenu_BuildPage_FR[];
extern const char *s_AnimalRecordMenu_BuildPage_DE[];
extern const char *s_AnimalRecordMenu_BuildPage_IT[];
extern const char *s_AnimalRecordMenu_BuildPage_ES[];
extern const char *s_AnimalRecordMenu_BuildPage_EN[];
extern const char *s_AnimalRecordMenu_BuildPage_1_FR[];
extern const char *s_AnimalRecordMenu_BuildPage_1_DE[];
extern const char *s_AnimalRecordMenu_BuildPage_1_IT[];
extern const char *s_AnimalRecordMenu_BuildPage_1_ES[];
extern const char *s_AnimalRecordMenu_BuildPage_1_EN[];
extern const char s_Txt_AnimalRecordMenu_BuildPage_0[];
extern const char s_Fmt_AnimalRecordMenu_BuildPage_0[];
extern const char s_Txt_AnimalRecordMenu_BuildPage_FR[];
extern const char s_Txt_AnimalRecordMenu_BuildPage_DE[];
extern const char s_Txt_AnimalRecordMenu_BuildPage_1_DE[];
extern const char s_Txt_AnimalRecordMenu_BuildPage_IT[];
extern const char s_Txt_AnimalRecordMenu_BuildPage_1_IT[];
extern const char s_Txt_AnimalRecordMenu_BuildPage_ES[];
extern const char s_Txt_AnimalRecordMenu_BuildPage_1_ES[];
extern const char s_Txt_AnimalRecordMenu_BuildPage_EN[];
extern const char s_Txt_AnimalRecordMenu_BuildPage_1_FR[];
extern const char s_Txt_AnimalRecordMenu_BuildPage_2_DE[];
extern const char s_Txt_AnimalRecordMenu_BuildPage_2_IT[];
extern const char s_Txt_AnimalRecordMenu_BuildPage_2_ES[];
extern const char s_Txt_AnimalRecordMenu_BuildPage_1_EN[];
extern const char s_Txt_AnimalRecordMenu_BuildPage_2_FR[];
extern const char s_Fmt_AnimalRecordMenu_BuildPage_FR[];
extern const char s_Txt_AnimalRecordMenu_BuildPage_3_DE[];
extern const char s_Txt_AnimalRecordMenu_BuildPage_3_IT[];
extern const char s_Txt_AnimalRecordMenu_BuildPage_3_ES[];
extern const char s_Txt_AnimalRecordMenu_BuildPage_2_EN[];
extern const char s_Txt_AnimalRecordMenu_BuildPage_3_FR[];
extern const char s_Txt_AnimalRecordMenu_BuildPage_4_DE[];
extern const char s_Txt_AnimalRecordMenu_BuildPage_4_IT[];
extern const char s_Txt_AnimalRecordMenu_BuildPage_4_ES[];
extern const char s_Txt_AnimalRecordMenu_BuildPage_3_EN[];
extern GameData *g_GameData;
void TextRenderer_PrintTiles(TextRenderer *text, TextWindow *win, int x, int y, const char *fmt, ...);
int Animal_GetKindTextId(AnimalRefView *animal);
char *EntityName_Get(int slot);
void _s32_div_f(void);

/* Slots of the animal data object used here (see AnimalData in game/AnimalRef.h). */
class ArAnimal {
public:
    virtual ~ArAnimal();
    virtual void vfunc08();
    virtual void vfunc0C();
    virtual int vfunc10();       /* age class */
    virtual void vfunc14();
    virtual void vfunc18();
    virtual void vfunc1C();
    virtual void vfunc20();
    virtual int vfunc24();       /* 0..1000 */
    virtual void vfunc28();
    virtual void vfunc2C();
    virtual void vfunc30();
    virtual void vfunc34();
    virtual void vfunc38();
    virtual void vfunc3C();
    virtual void vfunc40();
    virtual void vfunc44();
    virtual void vfunc48();
    virtual int vfunc4C(int i);  /* product count i */
    virtual void vfunc50();
    virtual void vfunc54();
    virtual int vfunc58();       /* product variant */
    virtual void vfunc5C();
    virtual void vfunc60();
    virtual void vfunc64();
    virtual void vfunc68();
    virtual void vfunc6C();
    virtual void vfunc70();
    virtual void vfunc74();
    virtual void vfunc78();
    virtual void vfunc7C();
    virtual void vfunc80();
    virtual void vfunc84();
    virtual void vfunc88();
    virtual void vfunc8C();
    virtual void vfunc90();
    virtual void vfunc94();
    virtual void vfunc98();
    virtual void vfunc9C();
    virtual void vfuncA0();
    virtual void vfuncA4();
    virtual void vfuncA8();
    virtual void vfuncAC();
    virtual void vfuncB0();
    virtual void vfuncB4();
    virtual void vfuncB8();
    virtual void vfuncBC();
    virtual void vfuncC0();
    virtual void vfuncC4();
    virtual void vfuncC8();
    virtual void vfuncCC();
    virtual void vfuncD0();
    virtual void vfuncD4();
    virtual void vfuncD8();
    virtual void vfuncDC();
    virtual void vfuncE0();
    virtual void vfuncE4();
    virtual void vfuncE8();
    virtual void vfuncEC();
    virtual void vfuncF0();
    virtual void vfuncF4();
    virtual void vfuncF8();
    virtual int vfuncFC();
};
#define AR(a) ((ArAnimal *)(a).Data())

/* Record page of one farm animal: products, kind icon, name, value bar, birthday, age, kind, ... (per language). */
// 0x020384f4
void AnimalRecordMenu_BuildPage(AnimalRecordMenu *self) {
    TextListMenu_ClearIcons(self);
    self->lineCount = 0;
    AnimalRefView a;
    AnimalRef_Init(&a, self->animal);
    if (AR(a)->vfunc4C(0)) {
        TextListMenu_AddListIcon(self, 0x28, 8, 0x10, 1, 0, 0);
        TextRenderer_PrintTiles(&self->text, &self->window, 6, 1, s_Txt_AnimalRecordMenu_BuildPage_0, AR(a)->vfunc4C(0));
    }
    if (AR(a)->vfunc4C(1)) {
        TextListMenu_AddListIcon(self, 0x58, 8, 0x11, 1, 0, 0);
        TextRenderer_PrintTiles(&self->text, &self->window, 0xc, 1, s_Txt_AnimalRecordMenu_BuildPage_0, AR(a)->vfunc4C(1));
    }
    if (AR(a)->vfunc4C(2)) {
        TextListMenu_AddListIcon(self, 0x88, 8, 0x12, 1, 0, 0);
        TextRenderer_PrintTiles(&self->text, &self->window, 0x12, 1, s_Txt_AnimalRecordMenu_BuildPage_0, AR(a)->vfunc4C(2));
    }
    TextListMenu_AddListIcon(self, 0x28, 0x18, Animal_GetKindTextId(&a), 1, 0, 0);
    TextListMenu_AddLine(self, 2, 2, s_Fmt_AnimalRecordMenu_BuildPage_0, EntityName_Get(self->animal - 0x30));
    ListMenuBase_DrawBar(self, 6, 4, AR(a)->vfunc24(), 1000);
    u8 lang = g_GameData->language;
    if (lang == 2) {
        TextListMenu_AddLine(self, 0, 5, s_Txt_AnimalRecordMenu_BuildPage_FR, ListMenuBase_GetSeasonName(self, AnimalRecordMenu_GetBirthday(&a).Season()),
                             AnimalRecordMenu_GetBirthday(&a).Day() + 1, AnimalRecordMenu_GetBirthday(&a).Year() + 1);
        TextListMenu_AddLine(self, 1, 7, s_Fmt_AnimalRecordMenu_BuildPage_0, s_AnimalRecordMenu_BuildPage_0[AR(a)->vfuncFC()]);
    } else if (lang == 3) {
        TextListMenu_AddLine(self, 0, 5, AnimalRecordMenu_GetBirthday(&a).Day() + 1 >= 10 ? s_Txt_AnimalRecordMenu_BuildPage_DE : s_Txt_AnimalRecordMenu_BuildPage_1_DE, AnimalRecordMenu_GetBirthday(&a).Day() + 1,
                             ListMenuBase_GetSeasonName(self, AnimalRecordMenu_GetBirthday(&a).Season()), AnimalRecordMenu_GetBirthday(&a).Year() + 1);
        TextListMenu_AddLine(self, 1, 7, s_Fmt_AnimalRecordMenu_BuildPage_0, s_AnimalRecordMenu_BuildPage_1[AR(a)->vfuncFC()]);
    } else if (lang == 4) {
        TextListMenu_AddLine(self, 0, 5, AnimalRecordMenu_GetBirthday(&a).Day() + 1 >= 10 ? s_Txt_AnimalRecordMenu_BuildPage_IT : s_Txt_AnimalRecordMenu_BuildPage_1_IT, AnimalRecordMenu_GetBirthday(&a).Day() + 1,
                             ListMenuBase_GetSeasonName(self, AnimalRecordMenu_GetBirthday(&a).Season()), AnimalRecordMenu_GetBirthday(&a).Year() + 1);
        TextListMenu_AddLine(self, 1, 7, s_Fmt_AnimalRecordMenu_BuildPage_0, s_AnimalRecordMenu_BuildPage_2[AR(a)->vfuncFC()]);
    } else if (lang == 5) {
        TextListMenu_AddLine(self, 0, 5, AnimalRecordMenu_GetBirthday(&a).Day() + 1 >= 10 ? s_Txt_AnimalRecordMenu_BuildPage_ES : s_Txt_AnimalRecordMenu_BuildPage_1_ES, AnimalRecordMenu_GetBirthday(&a).Day() + 1,
                             ListMenuBase_GetSeasonName(self, AnimalRecordMenu_GetBirthday(&a).Season()), AnimalRecordMenu_GetBirthday(&a).Year() + 1);
        TextListMenu_AddLine(self, 1, 7, s_Fmt_AnimalRecordMenu_BuildPage_0, s_AnimalRecordMenu_BuildPage_3[AR(a)->vfuncFC()]);
    } else if (lang == 1) {
        TextListMenu_AddLine(self, 0, 5, s_Txt_AnimalRecordMenu_BuildPage_EN, ListMenuBase_GetSeasonName(self, AnimalRecordMenu_GetBirthday(&a).Season()),
                             AnimalRecordMenu_GetBirthday(&a).Day() + 1, AnimalRecordMenu_GetBirthday(&a).Year() + 1);
        TextListMenu_AddLine(self, 1, 7, s_Fmt_AnimalRecordMenu_BuildPage_0, s_AnimalRecordMenu_BuildPage_4[AR(a)->vfuncFC()]);
    }
    lang = g_GameData->language;
    if (lang == 2) {
        TextListMenu_AddLine(self, 0, 9, s_Txt_AnimalRecordMenu_BuildPage_1_FR);
        TextListMenu_AddLine(self, 1, 0xb, s_Fmt_AnimalRecordMenu_BuildPage_0, s_AnimalRecordMenu_BuildPage_FR[AR(a)->vfunc10()]);
    } else if (lang == 3) {
        TextListMenu_AddLine(self, 0, 9, s_Txt_AnimalRecordMenu_BuildPage_2_DE);
        TextListMenu_AddLine(self, 1, 0xb, s_Fmt_AnimalRecordMenu_BuildPage_0, s_AnimalRecordMenu_BuildPage_DE[AR(a)->vfunc10()]);
    } else if (lang == 4) {
        TextListMenu_AddLine(self, 0, 9, s_Txt_AnimalRecordMenu_BuildPage_2_IT);
        TextListMenu_AddLine(self, 1, 0xb, s_Fmt_AnimalRecordMenu_BuildPage_0, s_AnimalRecordMenu_BuildPage_IT[AR(a)->vfunc10()]);
    } else if (lang == 5) {
        TextListMenu_AddLine(self, 0, 9, s_Txt_AnimalRecordMenu_BuildPage_2_ES);
        TextListMenu_AddLine(self, 1, 0xb, s_Fmt_AnimalRecordMenu_BuildPage_0, s_AnimalRecordMenu_BuildPage_ES[AR(a)->vfunc10()]);
    } else if (lang == 1) {
        TextListMenu_AddLine(self, 0, 9, s_Txt_AnimalRecordMenu_BuildPage_1_EN);
        TextListMenu_AddLine(self, 1, 0xb, s_Fmt_AnimalRecordMenu_BuildPage_0, s_AnimalRecordMenu_BuildPage_EN[AR(a)->vfunc10()]);
    }
    lang = g_GameData->language;
    if (lang == 2) {
        if (self->kind != 4) {
            TextListMenu_AddLine(self, 0, 0xd, s_Txt_AnimalRecordMenu_BuildPage_2_FR, s_AnimalRecordMenu_BuildPage_1_FR[(u32)self->kind - 1]);
            TextListMenu_AddLine(self, 1, 0xf, s_Fmt_AnimalRecordMenu_BuildPage_FR, AR(a)->vfunc4C(0));
        } else {
            TextListMenu_AddLine(self, 0, 0xd, s_Txt_AnimalRecordMenu_BuildPage_2_FR, s_AnimalRecordMenu_BuildPage_1_FR[self->kind - 1]);
            TextListMenu_AddLine(self, 1, 0xf, s_Fmt_AnimalRecordMenu_BuildPage_FR, AR(a)->vfunc4C(0));
        }
    } else if (lang == 3) {
        if (self->kind != 4) {
            TextListMenu_AddLine(self, 0, 0xd, s_Txt_AnimalRecordMenu_BuildPage_3_DE, s_AnimalRecordMenu_BuildPage_1_DE[(u32)self->kind - 1]);
            TextListMenu_AddLine(self, 1, 0xf, s_Fmt_AnimalRecordMenu_BuildPage_FR, AR(a)->vfunc4C(0));
        } else {
            TextListMenu_AddLine(self, 0, 0xd, s_Txt_AnimalRecordMenu_BuildPage_3_DE, s_AnimalRecordMenu_BuildPage_1_DE[self->kind - 1]);
            TextListMenu_AddLine(self, 1, 0xf, s_Fmt_AnimalRecordMenu_BuildPage_FR, AR(a)->vfunc4C(0));
        }
    } else if (lang == 4) {
        if (self->kind != 4) {
            TextListMenu_AddLine(self, 0, 0xd, s_Txt_AnimalRecordMenu_BuildPage_3_IT, s_AnimalRecordMenu_BuildPage_1_IT[(u32)self->kind - 1]);
            TextListMenu_AddLine(self, 1, 0xf, s_Fmt_AnimalRecordMenu_BuildPage_FR, AR(a)->vfunc4C(0));
        } else {
            TextListMenu_AddLine(self, 0, 0xd, s_Txt_AnimalRecordMenu_BuildPage_3_IT, s_AnimalRecordMenu_BuildPage_1_IT[self->kind - 1]);
            TextListMenu_AddLine(self, 1, 0xf, s_Fmt_AnimalRecordMenu_BuildPage_FR, AR(a)->vfunc4C(0));
        }
    } else if (lang == 5) {
        if (self->kind != 4) {
            TextListMenu_AddLine(self, 0, 0xd, s_Txt_AnimalRecordMenu_BuildPage_3_ES, s_AnimalRecordMenu_BuildPage_1_ES[(u32)self->kind - 1]);
            TextListMenu_AddLine(self, 1, 0xf, s_Fmt_AnimalRecordMenu_BuildPage_FR, AR(a)->vfunc4C(0));
        } else {
            TextListMenu_AddLine(self, 0, 0xd, s_Txt_AnimalRecordMenu_BuildPage_3_ES, s_AnimalRecordMenu_BuildPage_1_ES[self->kind - 1]);
            TextListMenu_AddLine(self, 1, 0xf, s_Fmt_AnimalRecordMenu_BuildPage_FR, AR(a)->vfunc4C(0));
        }
    } else if (lang == 1) {
        if (self->kind != 4) {
            TextListMenu_AddLine(self, 0, 0xd, s_Txt_AnimalRecordMenu_BuildPage_2_EN, s_AnimalRecordMenu_BuildPage_1_EN[(u32)self->kind - 1]);
            TextListMenu_AddLine(self, 1, 0xf, s_Fmt_AnimalRecordMenu_BuildPage_FR, AR(a)->vfunc4C(0));
        } else {
            TextListMenu_AddLine(self, 0, 0xd, s_Txt_AnimalRecordMenu_BuildPage_2_EN, s_AnimalRecordMenu_BuildPage_1_EN[self->kind - 1]);
            TextListMenu_AddLine(self, 1, 0xf, s_Fmt_AnimalRecordMenu_BuildPage_FR, AR(a)->vfunc4C(0));
        }
    }
    lang = g_GameData->language;
    if (lang == 2) {
        TextListMenu_AddLine(self, 0, 0x11, s_Txt_AnimalRecordMenu_BuildPage_3_FR, AR(a)->vfunc58() + 1);
    } else if (lang == 3) {
        TextListMenu_AddLine(self, 0, 0x11, s_Txt_AnimalRecordMenu_BuildPage_4_DE, AR(a)->vfunc58() + 1);
    } else if (lang == 4) {
        TextListMenu_AddLine(self, 0, 0x11, s_Txt_AnimalRecordMenu_BuildPage_4_IT, AR(a)->vfunc58() + 1);
    } else if (lang == 5) {
        TextListMenu_AddLine(self, 0, 0x11, s_Txt_AnimalRecordMenu_BuildPage_4_ES, AR(a)->vfunc58() + 1);
    } else if (lang == 1) {
        TextListMenu_AddLine(self, 0, 0x11, s_Txt_AnimalRecordMenu_BuildPage_3_EN, AR(a)->vfunc58() + 1);
    }
    TextListMenu_ShowListIcons(self);
    TextListMenu_DrawLines(self);
    AnimalRef_Destroy(&a);
}

// 0x02039344
/* Inline virtual function (vtable vtbl_AnimalNone) returning -1. */
int AnimalNone_GetProductVariant(void) {
    return -1;
}

// 0x0203934c
/* Birthday of an animal. */
DayStampVar AnimalRecordMenu_GetBirthday(AnimalRefView *animal) {
    return animal->Data()->vfunc1C();
}

// 0x02039360
/* Next (cmd 0x11) or previous animal of the same kind. */
int AnimalRecordMenu_NextAnimal(AnimalRecordMenu *self, int cmd) {
    int i;
    for (i = 0; i < self->count; i++) {
        if (self->animal == self->ids[i]) {
            break;
        }
    }
    if (cmd == 0x11) {
        i = (i + 1) % self->count;
    } else if (i == 0) {
        i = self->count - 1;
    } else {
        i = i - 1;
    }
    return self->ids[i];
}

// 0x020393d8
AnimalRecordMenu *AnimalRecordMenu_Dtor(AnimalRecordMenu *self) {
    ListMenuBase_DtorBody(self);
    return self;
}

// 0x020393ec
AnimalRecordMenu *AnimalRecordMenu_DeletingDtor(AnimalRecordMenu *self) {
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
char s_Txt_AnimalRecordMenu_BuildPage_0[] = "x&d";
char s_Fmt_AnimalRecordMenu_BuildPage_0[] = "%s";
char s_Txt_AnimalRecordMenu_BuildPage_FR[] = "%s %2d,ann\xc2" "e%3d";
char s_Txt_AnimalRecordMenu_BuildPage_DE[] = "%2d %s,Jahr %3d";
char s_Txt_AnimalRecordMenu_BuildPage_1_DE[] = "%d %s,Jahr %3d";
char s_Txt_AnimalRecordMenu_BuildPage_IT[] = "%2d %s,anno %3d";
char s_Txt_AnimalRecordMenu_BuildPage_1_IT[] = "%d %s,anno %3d";
char s_Txt_AnimalRecordMenu_BuildPage_ES[] = "%2d de %s A\xc8o %3d";
char s_Txt_AnimalRecordMenu_BuildPage_1_ES[] = "%d de %s A\xc8o %3d";
char s_Txt_AnimalRecordMenu_BuildPage_EN[] = "%s %2d Year %3d";
char s_Txt_AnimalRecordMenu_BuildPage_1_FR[] = "Etat de sant\xc2";
char s_Txt_AnimalRecordMenu_BuildPage_2_DE[] = "Gesundheitszustand";
char s_Txt_AnimalRecordMenu_BuildPage_2_IT[] = "Stato di salute";
char s_Txt_AnimalRecordMenu_BuildPage_2_ES[] = "Estado de salud:";
char s_Txt_AnimalRecordMenu_BuildPage_1_EN[] = "Health Condition";
char s_Txt_AnimalRecordMenu_BuildPage_2_FR[] = "%s Victoire(s)";
char s_Fmt_AnimalRecordMenu_BuildPage_FR[] = "%3d";
char s_Txt_AnimalRecordMenu_BuildPage_3_DE[] = "%s Sieg(e) auf Festen";
char s_Txt_AnimalRecordMenu_BuildPage_3_IT[] = "Vittorie fiera %s";
char s_Txt_AnimalRecordMenu_BuildPage_3_ES[] = "Victorias fest. %s:";
char s_Txt_AnimalRecordMenu_BuildPage_2_EN[] = "%s Festival Win(s)";
char s_Txt_AnimalRecordMenu_BuildPage_3_FR[] = "Niveau d'exp\xc2" "dition %3d";
char s_Txt_AnimalRecordMenu_BuildPage_4_DE[] = "Versandstufe Lv %3d";
char s_Txt_AnimalRecordMenu_BuildPage_4_IT[] = "Livello spedizioni Liv %3d";
char s_Txt_AnimalRecordMenu_BuildPage_4_ES[] = "Nivel de env\xc5os %3d";
char s_Txt_AnimalRecordMenu_BuildPage_3_EN[] = "Shipping Level  Lv %3d";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
