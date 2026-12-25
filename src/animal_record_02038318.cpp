/* List menu: one farm animal (AnimalRecordMenu) - title, refresh. */

#include "game/ListMenu.h"
#include "game/GameData.h"

extern "C" {

extern const char *const data_0217c65c[4];  /* kind names (French) */
extern const char *const data_0217c66c[4];  /* German */
extern const char *const data_0217c67c[4];  /* Italian */
extern const char *const data_0217c68c[4];  /* Spanish */
extern const char *const data_0217c69c[4];  /* English */
extern const char data_0217c868[];  /* "Liste %s" */
extern const char data_0217c874[];  /* "%s Liste" */
extern const char data_0217c880[];  /* "Elenco %s" */
extern const char data_0217c88c[];  /* "Lista de %s" */
extern const char data_0217c898[];  /* "%s List" */
extern GameData *g_GameData;
void AnimalRecordMenu_BuildPage(AnimalRecordMenu *self);

// 0x02038318
void AnimalRecordMenu_DrawTitle(AnimalRecordMenu *self) {
    u8 lang = g_GameData->language;
    if (lang == 2) {
        TextRenderer_Print(&self->text, &self->screen, 6, 1, data_0217c868, data_0217c65c[self->kind - 1]);
    } else if (lang == 3) {
        TextRenderer_Print(&self->text, &self->screen, 6, 1, data_0217c874, data_0217c66c[self->kind - 1]);
    } else if (lang == 4) {
        TextRenderer_Print(&self->text, &self->screen, 6, 1, data_0217c880, data_0217c67c[self->kind - 1]);
    } else if (lang == 5) {
        TextRenderer_Print(&self->text, &self->screen, 6, 1, data_0217c88c, data_0217c68c[self->kind - 1]);
    } else if (lang == 1) {
        TextRenderer_Print(&self->text, &self->screen, 6, 1, data_0217c898, data_0217c69c[self->kind - 1]);
    }
}

// 0x020384dc
void AnimalRecordMenu_Refresh(AnimalRecordMenu *self) {
    TextListMenu_AttachIcons(self);
    AnimalRecordMenu_BuildPage(self);
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void AnimalRecordMenu_Dtor(void);
void AnimalRecordMenu_DeletingDtor(void);
void AnimalRecordMenu_Update(void);
void ListMenuBase_Draw(void);
void State_DefaultDrawMain(void);
void ListMenuBase_Load(void);
void ListMenuBase_PostVBlank(void);
void State_DefaultOnNewDay(void);
void State_DefaultVfunc20(void);
void State_DefaultVfunc24(void);
void AnimalRecordMenu_OnMessage(void);
void ListMenuBase_InitWindow(void);
void AnimalRecordMenu_InitCommands(void);
void AnimalRecordMenu_DrawTitle(void);
void AnimalRecordMenu_Refresh(void);
void ListMenuBase_Vfunc3C(void);
extern char data_0217c7d0[];
extern char data_0217c7d8[];
extern char data_0217c7e0[];
extern char data_0217c7e8[];
extern char data_0217c7f0[];
extern char data_0217c7f4[];
extern char data_0217c7fc[];
extern char data_0217c804[];
extern char data_0217c80c[];
extern char data_0217c814[];
extern char data_0217c81c[];
extern char data_0217c824[];
extern char data_0217c82c[];
extern char data_0217c834[];
extern char data_0217c83c[];
extern char data_0217c844[];
extern char data_0217c84c[];
extern char data_0217c850[];
extern char data_0217c858[];
extern char data_0217c860[];
extern char data_0217c8a0[];
extern char data_0217c8a4[];
extern char data_0217c8ac[];
extern char data_0217c8b8[];
extern char data_0217c8c0[];
extern char data_0217c8d0[];
extern char data_0217c8e4[];
extern char data_0217c8ec[];
extern char data_0217c8f4[];
extern char data_0217c8fc[];
extern char data_0217c908[];
extern char data_0217c918[];
extern char data_0217c924[];
extern char data_0217c92c[];
extern char data_0217c93c[];
extern char data_0217c950[];
extern char data_0217c958[];
extern char data_0217c960[];
extern char data_0217c968[];
extern char data_0217c974[];
extern char data_0217c980[];
extern char data_0217c990[];
extern char data_0217c99c[];
extern char data_0217c9a8[];
extern char data_0217c9bc[];
extern char data_0217c9c8[];
extern char data_0217c9d4[];
extern char data_0217c9dc[];
extern char data_0217c9e8[];
extern char data_0217ca00[];
extern char data_0217ca14[];
extern char data_0217ca1c[];
extern char data_0217ca24[];
extern char data_0217ca2c[];
extern char data_0217ca40[];
#pragma explicit_zero_data on
u32 data_0217c644[] = {
    0xffff0000, 0x00000037, 0x00000004, 0x00000000, 0x00000002, 0x00000052,
};
void *data_0217c65c[] = {
    (void *)data_0217c7d0, (void *)data_0217c7d8, (void *)data_0217c7e0,
    (void *)data_0217c7e8,
};
void *data_0217c66c[] = {
    (void *)data_0217c7f0, (void *)data_0217c7f4, (void *)data_0217c7fc,
    (void *)data_0217c804,
};
void *data_0217c67c[] = {
    (void *)data_0217c80c, (void *)data_0217c814, (void *)data_0217c81c,
    (void *)data_0217c824,
};
void *data_0217c68c[] = {
    (void *)data_0217c82c, (void *)data_0217c834, (void *)data_0217c83c,
    (void *)data_0217c844,
};
void *data_0217c69c[] = {
    (void *)data_0217c84c, (void *)data_0217c850, (void *)data_0217c858,
    (void *)data_0217c860,
};
void *data_0217c6ac[] = {
    (void *)data_0217c8a0, (void *)data_0217c8a4,
};
void *data_0217c6b4[] = {
    (void *)data_0217c8ac, (void *)data_0217c8b8,
};
void *data_0217c6bc[] = {
    (void *)data_0217c8c0, (void *)data_0217c8d0,
};
void *data_0217c6c4[] = {
    (void *)data_0217c8e4, (void *)data_0217c8ec,
};
void *data_0217c6cc[] = {
    (void *)data_0217c8f4, (void *)data_0217c8fc,
};
void *data_0217c6d4[] = {
    (void *)data_0217c908, (void *)data_0217c918, (void *)data_0217c924,
    (void *)data_0217c92c, (void *)data_0217c93c,
};
void *data_0217c6e8[] = {
    (void *)data_0217c950, (void *)data_0217c958, (void *)data_0217c960,
    (void *)data_0217c968, (void *)data_0217c974,
};
void *data_0217c6fc[] = {
    (void *)data_0217c980, (void *)data_0217c990, (void *)data_0217c99c,
    (void *)data_0217c9a8, (void *)data_0217c9bc,
};
void *data_0217c710[] = {
    (void *)data_0217c9c8, (void *)data_0217c9d4, (void *)data_0217c9dc,
    (void *)data_0217c9e8, (void *)data_0217ca00,
};
void *data_0217c724[] = {
    (void *)data_0217ca14, (void *)data_0217ca1c, (void *)data_0217ca24,
    (void *)data_0217ca2c, (void *)data_0217ca40,
};
void *data_0217c738[] = {
    (void *)data_0217c7d0, (void *)data_0217c7d8, (void *)data_0217c7e0,
    (void *)data_0217c7e8,
};
void *data_0217c748[] = {
    (void *)data_0217c7f0, (void *)data_0217c7f4, (void *)data_0217c7fc,
    (void *)data_0217c804,
};
void *data_0217c758[] = {
    (void *)data_0217c80c, (void *)data_0217c814, (void *)data_0217c81c,
    (void *)data_0217c824,
};
void *data_0217c768[] = {
    (void *)data_0217c82c, (void *)data_0217c834, (void *)data_0217c83c,
    (void *)data_0217c844,
};
void *data_0217c778[] = {
    (void *)data_0217c84c, (void *)data_0217c850, (void *)data_0217c858,
    (void *)data_0217c860, NULL, NULL,
};
void *data_0217c790[] = {
    (void *)AnimalRecordMenu_Dtor, (void *)AnimalRecordMenu_DeletingDtor, (void *)AnimalRecordMenu_Update,
    (void *)ListMenuBase_Draw, (void *)State_DefaultDrawMain, (void *)ListMenuBase_Load,
    (void *)ListMenuBase_PostVBlank, (void *)State_DefaultOnNewDay, (void *)State_DefaultVfunc20,
    (void *)State_DefaultVfunc24, (void *)AnimalRecordMenu_OnMessage, (void *)ListMenuBase_InitWindow,
    (void *)AnimalRecordMenu_InitCommands, (void *)AnimalRecordMenu_DrawTitle, (void *)AnimalRecordMenu_Refresh,
    (void *)ListMenuBase_Vfunc3C,
};
char data_0217c7d0[] = "Vache";
char data_0217c7d8[] = "Brebis";
char data_0217c7e0[] = "Poule";
char data_0217c7e8[] = "Cane";
char data_0217c7f0[] = "Kuh";
char data_0217c7f4[] = "Schaf";
char data_0217c7fc[] = "Huhn";
char data_0217c804[] = "Ente";
char data_0217c80c[] = "Mucca";
char data_0217c814[] = "Pecora";
char data_0217c81c[] = "Pollo";
char data_0217c824[] = "Anatra";
char data_0217c82c[] = "Vaca";
char data_0217c834[] = "Oveja";
char data_0217c83c[] = "Gallina";
char data_0217c844[] = "Pato";
char data_0217c84c[] = "Cow";
char data_0217c850[] = "Sheep";
char data_0217c858[] = "Chicken";
char data_0217c860[] = "Duck";
char data_0217c868[] = "Liste %s";
char data_0217c874[] = "%s Liste";
char data_0217c880[] = "Elenco %s";
char data_0217c88c[] = "Lista de %s";
char data_0217c898[] = "%s List";
char data_0217c8a0[] = "N\xc2" "e";
char data_0217c8a4[] = "Achet\xc2" "e";
char data_0217c8ac[] = "Gez\xd0" "chtet";
char data_0217c8b8[] = "Gekauft";
char data_0217c8c0[] = "Data di nascita";
char data_0217c8d0[] = "Data dell'acquisto";
char data_0217c8e4[] = "Nacido";
char data_0217c8ec[] = "Compr.";
char data_0217c8f4[] = "Born";
char data_0217c8fc[] = "Purchased";
char data_0217c908[] = "En bonne sant\xc2";
char data_0217c918[] = "Pitoyable";
char data_0217c924[] = "Malade";
char data_0217c92c[] = "Morte (Maladie)";
char data_0217c93c[] = "Morte (Vieillesse)";
char data_0217c950[] = "Gesund";
char data_0217c958[] = "Unzufr.";
char data_0217c960[] = "Krank";
char data_0217c968[] = "Tot (Kr.)";
char data_0217c974[] = "Tot (Alt)";
char data_0217c980[] = "Buona salute";
char data_0217c990[] = "Infelice";
char data_0217c99c[] = "Malato/a";
char data_0217c9a8[] = "Morte (malattia)";
char data_0217c9bc[] = "Morte (et\xbc)";
char data_0217c9c8[] = "Saludable";
char data_0217c9d4[] = "Triste";
char data_0217c9dc[] = "Enfermo(a)";
char data_0217c9e8[] = "Muerto(a) (enfermedad)";
char data_0217ca00[] = "Muerto(a) (vejez)";
char data_0217ca14[] = "Healthy";
char data_0217ca1c[] = "Unhappy";
char data_0217ca24[] = "Sick";
char data_0217ca2c[] = "Passed (Illness)";
char data_0217ca40[] = "Passed (Old Age)";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
