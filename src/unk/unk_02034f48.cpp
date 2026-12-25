/* List menu: Harvest Sprites (SpriteListMenu) - list, helpers and destructors. */

#include "game/ListMenu.h"
#include "game/GameData.h"
#include "game/npc.h"

extern "C" {

extern const char *const s_SpriteListMenu_BuildLines_FR[9];  /* planet names (event flags 0xAD..0xB5), French */
extern const char *const s_SpriteListMenu_BuildLines_DE[9];  /* German */
extern const char *const s_SpriteListMenu_BuildLines_IT[9];  /* Italian */
extern const char *const s_SpriteListMenu_BuildLines_ES[9];  /* Spanish */
extern const char *const s_SpriteListMenu_BuildLines_EN[9];  /* English */
extern const char s_FmtString[];  /* "%s" */
extern const char s_Txt_SpriteListMenu_BuildLines_FR[];  /* "%djour(s) de plus" */
extern const char s_Txt_SpriteListMenu_BuildLines_DE[];  /* "noch %d Tag(e)" */
extern const char s_Txt_SpriteListMenu_BuildLines_IT[];  /* "Giorni rim: %d" */
extern const char s_Txt_SpriteListMenu_BuildLines_ES[];  /* "%ddía(s) más" */
extern const char s_Txt_SpriteListMenu_BuildLines_EN[];  /* "%dmore day(s)" */
extern GameData *g_GameData;
void TextRenderer_DrawGauge(void *layer, void *window, int x, int y, int a4, int a5, int a6);
void SpriteListMenu_BuildLines(SpriteListMenu *self, int x, int y);
int HSprite_GetGroupTextId(int id);
void HSprite_GetCurrentGroupRange(int *lo, int *hi);
void _ZdlPv(void *p);
void *memset(void *p, int c, u32 n);
int sprintf(char *buf, const char *fmt, ...);
u32 strlen(const char *s);
char *strcpy(char *dst, const char *src);
char *strncpy(char *dst, const char *src, u32 n);

}  // extern "C"

BOOL GetEventFlag(u32 flag);

extern "C" {

// 0x02034f48
void SpriteListMenu_Refresh(SpriteListMenu *self) {
    ListMenuBase_InitGauge(self);
    TextListMenu_AttachIcons(self);
    SpriteListMenu_BuildLines(self, 0, 1);
}

// 0x02034f70
void SpriteListMenu_BuildLines(SpriteListMenu *self, int x, int y) {
    TextListMenu_ClearIcons(self);
    self->lineCount = 0;
    int lo;
    int hi;
    HSprite_GetCurrentGroupRange(&lo, &hi);
    int py;
    for (int i = 0; i < self->count; i++) {
        int id = self->ids[i];
        py = y * 8;
        TextListMenu_AddListIcon(self, x * 8 + 0x28, py + 8, HSprite_GetGroupTextId(id), 1, 0, 0);
        char buf[0x1d];
        memset(buf, ' ', 0x1c);
        buf[0x1c] = 0;
        const char *name = Entity_GetName(id);
        if (id >= 0xa7) {
            strcpy(buf, name);
            TextListMenu_AddLine(self, x + 2, y, s_FmtString, buf);
            if (id != 0xae) {
                y += 4;
            } else {
                SpriteRef e;
                SpriteRef_Init(&e, id);
                ListMenuBase_DrawBar(self, x + 6, y + 2, e.Data()->vfunc08(), 0xff);
                SpriteRef_Destroy(&e);
                y += 4;
            }
        } else {
            strncpy(buf, name, strlen(name));
            if (lo <= id && id < hi) {
                s8 *rec = (s8 *)g_GameData->unk5A34;
                u8 lang = g_GameData->language;
                if (lang == 2) {
                    TextListMenu_AddListIcon(self, (x + 9) * 8 + 0x28, py + 8, 0x27, 1, 0, 0);
                    sprintf(buf + 9, s_Txt_SpriteListMenu_BuildLines_FR, rec[3]);
                } else if (lang == 3) {
                    TextListMenu_AddListIcon(self, (x + 0xc) * 8 + 0x28, py + 8, 0x27, 1, 0, 0);
                    sprintf(buf + 0xc, s_Txt_SpriteListMenu_BuildLines_DE, rec[3]);
                } else if (lang == 4) {
                    TextListMenu_AddListIcon(self, (x + 0xc) * 8 + 0x28, py + 8, 0x27, 1, 0, 0);
                    sprintf(buf + 0xc, s_Txt_SpriteListMenu_BuildLines_IT, rec[3]);
                } else if (lang == 5) {
                    TextListMenu_AddListIcon(self, (x + 0xe) * 8 + 0x28, py + 8, 0x27, 1, 0, 0);
                    sprintf(buf + 0xe, s_Txt_SpriteListMenu_BuildLines_ES, rec[3]);
                } else if (lang == 1) {
                    TextListMenu_AddListIcon(self, (x + 0xd) * 8 + 0x28, py + 8, 0x27, 1, 0, 0);
                    sprintf(buf + 0xd, s_Txt_SpriteListMenu_BuildLines_EN, rec[3]);
                }
            } else {
                buf[0x10] = 0;
            }
            TextListMenu_AddLine(self, x + 2, y, s_FmtString, buf);
            {
                SpriteRef e;
                SpriteRef_Init(&e, id);
                ListMenuBase_DrawBar(self, x + 6, y + 2, e.Data()->vfunc08(), 0xff);
                SpriteRef_Destroy(&e);
            }
            int w;
            {
                SpriteRef e;
                SpriteRef_Init(&e, id);
                w = 80.0f * (e.Data()->vfunc10() / 255.0f);
                SpriteRef_Destroy(&e);
            }
            TextRenderer_DrawGauge(&self->text, &self->window, x + 5, y + 3, 10, w, 0);
            y += 4;
        }
    }
    int f;
    int py2 = y * 8 + 8;
    for (f = 0xad; f <= 0xb5; f++) {
        if (GetEventFlag(f)) {
            TextListMenu_AddListIcon(self, x * 8 + 0x28, py2, 0x58, 1, 0, 0);
            u8 lang = g_GameData->language;
            if (lang == 2) {
                TextListMenu_AddLine(self, x + 2, y, s_FmtString, s_SpriteListMenu_BuildLines_FR[f - 0xad]);
            } else if (lang == 3) {
                TextListMenu_AddLine(self, x + 2, y, s_FmtString, s_SpriteListMenu_BuildLines_DE[f - 0xad]);
            } else if (lang == 4) {
                TextListMenu_AddLine(self, x + 2, y, s_FmtString, s_SpriteListMenu_BuildLines_IT[f - 0xad]);
            } else if (lang == 5) {
                TextListMenu_AddLine(self, x + 2, y, s_FmtString, s_SpriteListMenu_BuildLines_ES[f - 0xad]);
            } else if (lang == 1) {
                TextListMenu_AddLine(self, x + 2, y, s_FmtString, s_SpriteListMenu_BuildLines_EN[f - 0xad]);
            }
            py2 += 0x20;
            y += 4;
        }
    }
    TextListMenu_ShowListIcons(self);
    TextListMenu_DrawLines(self);
}

/* Inline virtual functions of the entity status classes (SpriteStatusData). */
// 0x02035534
int HSpriteStatus_DefaultGetExperience(void) {
    return 0;
}

// 0x0203553c
int HSpriteStatus_DefaultGetFriendship(void) {
    return 0;
}

/* Text id of a sprite entity's group. */
// 0x02035544
int HSprite_GetGroupTextId(int id) {
    if (id == 0x53) {
        return 0x49;
    }
    if (id == 0x5f) {
        return 0x4a;
    }
    if (id == 0x6b) {
        return 0x4b;
    }
    if (id == 0x77) {
        return 0x4c;
    }
    if (id == 0x83) {
        return 0x4d;
    }
    if (id == 0x8f) {
        return 0x4e;
    }
    if (id == 0x9b) {
        return 0x4f;
    }
    if (id < 0x5f) {
        return 0x50;
    }
    if (id < 0x6b) {
        return 0x51;
    }
    if (id < 0x77) {
        return 0x52;
    }
    if (id < 0x83) {
        return 0x53;
    }
    if (id < 0x8f) {
        return 0x54;
    }
    if (id < 0x9b) {
        return 0x55;
    }
    if (id < 0xa7) {
        return 0x56;
    }
    return id == 0xae ? 0x59 : 0x57;
}

/* Entity ids 0x53..0xAE whose status exists, and the number of event flags 0xAD..0xB5 set. */
// 0x020355fc
void HSprite_CollectExisting(int *ids, int *count, int *flagCount) {
    int id;
    int n = 0;
    for (id = 0x53; id < 0xaf; id++) {
        SpriteRef e;
        SpriteRef_Init(&e, id);
        int exists = e.Data()->vfunc20();
        SpriteRef_Destroy(&e);
        if (exists) {
            ids[n] = id;
            n++;
        }
    }
    *count = n;
    int f;
    int m = 0;
    for (f = 0xad; f <= 0xb5; f++) {
        if (GetEventFlag(f)) {
            m++;
        }
    }
    *flagCount = m;
}

// 0x02035694
int HSpriteStatus_DefaultIsRescued(void) {
    return 0;
}

/* Entity id range [lo, hi) of the current sprite group (GameData+0x5A36), -1 if none. */
// 0x0203569c
void HSprite_GetCurrentGroupRange(int *lo, int *hi) {
    s8 *rec = (s8 *)g_GameData->unk5A34;
    *lo = -1;
    *hi = -1;
    if (rec[2] == -1) {
        return;
    }
    switch (rec[2]) {
    case 0:
        *lo = 0x53;
        *hi = 0x5f;
        return;
    case 1:
        *lo = 0x5f;
        *hi = 0x6b;
        return;
    case 2:
        *lo = 0x6b;
        *hi = 0x77;
        return;
    case 3:
        *lo = 0x77;
        *hi = 0x83;
        return;
    case 4:
        *lo = 0x83;
        *hi = 0x8f;
        return;
    case 5:
        *lo = 0x8f;
        *hi = 0x9b;
        return;
    case 6:
        *lo = 0x9b;
        *hi = 0xa7;
        return;
    }
}

// 0x0203577c
SpriteListMenu *SpriteListMenu_Dtor(SpriteListMenu *self) {
    ListMenuBase_DtorBody(self);
    return self;
}

// 0x02035790
SpriteListMenu *SpriteListMenu_DeletingDtor(SpriteListMenu *self) {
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
extern char s_Txt_SpriteListMenu_DeletingDtor_0[];
extern char s_Txt_SpriteListMenu_DeletingDtor_1[];
extern char s_Txt_SpriteListMenu_DeletingDtor_2[];
extern char s_Txt_SpriteListMenu_DeletingDtor_3[];
extern char s_Txt_SpriteListMenu_DeletingDtor_4[];
extern char s_Txt_SpriteListMenu_DeletingDtor_5[];
extern char s_Txt_SpriteListMenu_DeletingDtor_6[];
extern char s_Txt_SpriteListMenu_DeletingDtor_7[];
extern char s_Txt_SpriteListMenu_DeletingDtor_8[];
extern char s_Txt_SpriteListMenu_DeletingDtor_9[];
extern char s_Txt_SpriteListMenu_DeletingDtor_10[];
extern char s_Txt_SpriteListMenu_DeletingDtor_11[];
extern char s_Txt_SpriteListMenu_DeletingDtor_12[];
extern char s_Txt_SpriteListMenu_DeletingDtor_13[];
extern char s_Txt_SpriteListMenu_DeletingDtor_14[];
extern char s_Txt_SpriteListMenu_DeletingDtor_15[];
extern char s_Txt_SpriteListMenu_DeletingDtor_16[];
extern char s_Txt_SpriteListMenu_DeletingDtor_17[];
extern char s_Txt_SpriteListMenu_DeletingDtor_18[];
extern char s_Txt_SpriteListMenu_DeletingDtor_19[];
extern char s_Txt_SpriteListMenu_DeletingDtor_20[];
extern char s_Txt_SpriteListMenu_DeletingDtor_21[];
extern char s_Txt_SpriteListMenu_DeletingDtor_22[];
extern char s_Txt_SpriteListMenu_DeletingDtor_23[];
extern char s_Txt_SpriteListMenu_DeletingDtor_24[];
extern char s_Txt_SpriteListMenu_DeletingDtor_25[];
extern char s_Txt_SpriteListMenu_DeletingDtor_26[];
extern char s_Txt_SpriteListMenu_DeletingDtor_27[];
extern char s_Txt_SpriteListMenu_DeletingDtor_28[];
extern char s_Txt_SpriteListMenu_DeletingDtor_29[];
#pragma explicit_zero_data on
extern void *const s_SpriteListMenu_BuildLines_FR[] = {
    (void *)s_Txt_SpriteListMenu_DeletingDtor_0, (void *)s_Txt_SpriteListMenu_DeletingDtor_1, (void *)s_Txt_SpriteListMenu_DeletingDtor_2,
    (void *)s_Txt_SpriteListMenu_DeletingDtor_3, (void *)s_Txt_SpriteListMenu_DeletingDtor_4, (void *)s_Txt_SpriteListMenu_DeletingDtor_5,
    (void *)s_Txt_SpriteListMenu_DeletingDtor_6, (void *)s_Txt_SpriteListMenu_DeletingDtor_7, (void *)s_Txt_SpriteListMenu_DeletingDtor_8,
};
extern void *const s_SpriteListMenu_BuildLines_DE[] = {
    (void *)s_Txt_SpriteListMenu_DeletingDtor_9, (void *)s_Txt_SpriteListMenu_DeletingDtor_10, (void *)s_Txt_SpriteListMenu_DeletingDtor_11,
    (void *)s_Txt_SpriteListMenu_DeletingDtor_3, (void *)s_Txt_SpriteListMenu_DeletingDtor_4, (void *)s_Txt_SpriteListMenu_DeletingDtor_12,
    (void *)s_Txt_SpriteListMenu_DeletingDtor_6, (void *)s_Txt_SpriteListMenu_DeletingDtor_13, (void *)s_Txt_SpriteListMenu_DeletingDtor_14,
};
extern void *const s_SpriteListMenu_BuildLines_IT[] = {
    (void *)s_Txt_SpriteListMenu_DeletingDtor_15, (void *)s_Txt_SpriteListMenu_DeletingDtor_16, (void *)s_Txt_SpriteListMenu_DeletingDtor_17,
    (void *)s_Txt_SpriteListMenu_DeletingDtor_18, (void *)s_Txt_SpriteListMenu_DeletingDtor_19, (void *)s_Txt_SpriteListMenu_DeletingDtor_20,
    (void *)s_Txt_SpriteListMenu_DeletingDtor_21, (void *)s_Txt_SpriteListMenu_DeletingDtor_22, (void *)s_Txt_SpriteListMenu_DeletingDtor_23,
};
extern void *const s_SpriteListMenu_BuildLines_ES[] = {
    (void *)s_Txt_SpriteListMenu_DeletingDtor_15, (void *)s_Txt_SpriteListMenu_DeletingDtor_10, (void *)s_Txt_SpriteListMenu_DeletingDtor_24,
    (void *)s_Txt_SpriteListMenu_DeletingDtor_18, (void *)s_Txt_SpriteListMenu_DeletingDtor_25, (void *)s_Txt_SpriteListMenu_DeletingDtor_20,
    (void *)s_Txt_SpriteListMenu_DeletingDtor_21, (void *)s_Txt_SpriteListMenu_DeletingDtor_26, (void *)s_Txt_SpriteListMenu_DeletingDtor_27,
};
extern void *const s_SpriteListMenu_BuildLines_EN[] = {
    (void *)s_Txt_SpriteListMenu_DeletingDtor_28, (void *)s_Txt_SpriteListMenu_DeletingDtor_10, (void *)s_Txt_SpriteListMenu_DeletingDtor_29,
    (void *)s_Txt_SpriteListMenu_DeletingDtor_3, (void *)s_Txt_SpriteListMenu_DeletingDtor_4, (void *)s_Txt_SpriteListMenu_DeletingDtor_12,
    (void *)s_Txt_SpriteListMenu_DeletingDtor_6, (void *)s_Txt_SpriteListMenu_DeletingDtor_7, (void *)s_Txt_SpriteListMenu_DeletingDtor_14,
    (void *)0x42a00000, (void *)0xa, NULL,
    (void *)0x4, NULL, NULL,
    NULL, NULL, NULL,
    NULL, (void *)0x3, NULL,
    NULL, NULL, NULL,
    NULL, NULL, (void *)0x2,
    NULL, NULL, NULL,
    NULL, NULL, (void *)0x5,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, (void *)0x4, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    (void *)0x3, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL, (void *)0x6,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, (void *)0x2, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
};
char s_Txt_SpriteListMenu_DeletingDtor_0[] = "Mercure";
char s_Txt_SpriteListMenu_DeletingDtor_1[] = "V\xc2nus";
char s_Txt_SpriteListMenu_DeletingDtor_2[] = "Terre";
char s_Txt_SpriteListMenu_DeletingDtor_3[] = "Mars";
char s_Txt_SpriteListMenu_DeletingDtor_4[] = "Jupiter";
char s_Txt_SpriteListMenu_DeletingDtor_5[] = "Saturne";
char s_Txt_SpriteListMenu_DeletingDtor_6[] = "Uranus";
char s_Txt_SpriteListMenu_DeletingDtor_7[] = "Neptune";
char s_Txt_SpriteListMenu_DeletingDtor_8[] = "Pluton";
char s_Txt_SpriteListMenu_DeletingDtor_9[] = "Merkur";
char s_Txt_SpriteListMenu_DeletingDtor_10[] = "Venus";
char s_Txt_SpriteListMenu_DeletingDtor_11[] = "Erde";
char s_Txt_SpriteListMenu_DeletingDtor_12[] = "Saturn";
char s_Txt_SpriteListMenu_DeletingDtor_13[] = "Neptun";
char s_Txt_SpriteListMenu_DeletingDtor_14[] = "Pluto";
char s_Txt_SpriteListMenu_DeletingDtor_15[] = "Mercurio";
char s_Txt_SpriteListMenu_DeletingDtor_16[] = "Venere";
char s_Txt_SpriteListMenu_DeletingDtor_17[] = "Terra";
char s_Txt_SpriteListMenu_DeletingDtor_18[] = "Marte";
char s_Txt_SpriteListMenu_DeletingDtor_19[] = "Giove";
char s_Txt_SpriteListMenu_DeletingDtor_20[] = "Saturno";
char s_Txt_SpriteListMenu_DeletingDtor_21[] = "Urano";
char s_Txt_SpriteListMenu_DeletingDtor_22[] = "Nettuno";
char s_Txt_SpriteListMenu_DeletingDtor_23[] = "Plutone";
char s_Txt_SpriteListMenu_DeletingDtor_24[] = "Tierra";
char s_Txt_SpriteListMenu_DeletingDtor_25[] = "J\xcepiter";
char s_Txt_SpriteListMenu_DeletingDtor_26[] = "Neptuno";
char s_Txt_SpriteListMenu_DeletingDtor_27[] = "Plut\xcan";
char s_Txt_SpriteListMenu_DeletingDtor_28[] = "Mercury";
char s_Txt_SpriteListMenu_DeletingDtor_29[] = "Earth";
char s_FmtString[] = "%s";
char s_Txt_SpriteListMenu_BuildLines_FR[] = "%djour(s) de plus";
char s_Txt_SpriteListMenu_BuildLines_DE[] = "noch %d Tag(e)";
char s_Txt_SpriteListMenu_BuildLines_IT[] = "Giorni rim: %d";
char s_Txt_SpriteListMenu_BuildLines_ES[] = "%dd\xc5" "a(s) m\xbds";
char s_Txt_SpriteListMenu_BuildLines_EN[] = "%dmore day(s)";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
