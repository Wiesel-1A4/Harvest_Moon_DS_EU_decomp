/* List menu: Harvest Sprites (SpriteListMenu) - list, helpers and destructors. */

#include "game/ListMenu.h"
#include "game/GameData.h"
#include "game/npc.h"

extern "C" {

extern const char *const data_0214ad00[9];  /* planet names (event flags 0xAD..0xB5), French */
extern const char *const data_0214ad24[9];  /* German */
extern const char *const data_0214ad48[9];  /* Italian */
extern const char *const data_0214ad6c[9];  /* Spanish */
extern const char *const data_0214ad90[9];  /* English */
extern const char s_FmtString[];  /* "%s" */
extern const char data_0217bafc[];  /* "%djour(s) de plus" */
extern const char data_0217bb10[];  /* "noch %d Tag(e)" */
extern const char data_0217bb20[];  /* "Giorni rim: %d" */
extern const char data_0217bb30[];  /* "%ddía(s) más" */
extern const char data_0217bb40[];  /* "%dmore day(s)" */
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
                    sprintf(buf + 9, data_0217bafc, rec[3]);
                } else if (lang == 3) {
                    TextListMenu_AddListIcon(self, (x + 0xc) * 8 + 0x28, py + 8, 0x27, 1, 0, 0);
                    sprintf(buf + 0xc, data_0217bb10, rec[3]);
                } else if (lang == 4) {
                    TextListMenu_AddListIcon(self, (x + 0xc) * 8 + 0x28, py + 8, 0x27, 1, 0, 0);
                    sprintf(buf + 0xc, data_0217bb20, rec[3]);
                } else if (lang == 5) {
                    TextListMenu_AddListIcon(self, (x + 0xe) * 8 + 0x28, py + 8, 0x27, 1, 0, 0);
                    sprintf(buf + 0xe, data_0217bb30, rec[3]);
                } else if (lang == 1) {
                    TextListMenu_AddListIcon(self, (x + 0xd) * 8 + 0x28, py + 8, 0x27, 1, 0, 0);
                    sprintf(buf + 0xd, data_0217bb40, rec[3]);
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
                TextListMenu_AddLine(self, x + 2, y, s_FmtString, data_0214ad00[f - 0xad]);
            } else if (lang == 3) {
                TextListMenu_AddLine(self, x + 2, y, s_FmtString, data_0214ad24[f - 0xad]);
            } else if (lang == 4) {
                TextListMenu_AddLine(self, x + 2, y, s_FmtString, data_0214ad48[f - 0xad]);
            } else if (lang == 5) {
                TextListMenu_AddLine(self, x + 2, y, s_FmtString, data_0214ad6c[f - 0xad]);
            } else if (lang == 1) {
                TextListMenu_AddLine(self, x + 2, y, s_FmtString, data_0214ad90[f - 0xad]);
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
extern char data_0217ba04[];
extern char data_0217ba0c[];
extern char data_0217ba14[];
extern char data_0217ba1c[];
extern char data_0217ba24[];
extern char data_0217ba2c[];
extern char data_0217ba34[];
extern char data_0217ba3c[];
extern char data_0217ba44[];
extern char data_0217ba4c[];
extern char data_0217ba54[];
extern char data_0217ba5c[];
extern char data_0217ba64[];
extern char data_0217ba6c[];
extern char data_0217ba74[];
extern char data_0217ba7c[];
extern char data_0217ba88[];
extern char data_0217ba90[];
extern char data_0217ba98[];
extern char data_0217baa0[];
extern char data_0217baa8[];
extern char data_0217bab0[];
extern char data_0217bab8[];
extern char data_0217bac0[];
extern char data_0217bac8[];
extern char data_0217bad0[];
extern char data_0217bad8[];
extern char data_0217bae0[];
extern char data_0217bae8[];
extern char data_0217baf0[];
#pragma explicit_zero_data on
extern void *const data_0214ad00[] = {
    (void *)data_0217ba04, (void *)data_0217ba0c, (void *)data_0217ba14,
    (void *)data_0217ba1c, (void *)data_0217ba24, (void *)data_0217ba2c,
    (void *)data_0217ba34, (void *)data_0217ba3c, (void *)data_0217ba44,
};
extern void *const data_0214ad24[] = {
    (void *)data_0217ba4c, (void *)data_0217ba54, (void *)data_0217ba5c,
    (void *)data_0217ba1c, (void *)data_0217ba24, (void *)data_0217ba64,
    (void *)data_0217ba34, (void *)data_0217ba6c, (void *)data_0217ba74,
};
extern void *const data_0214ad48[] = {
    (void *)data_0217ba7c, (void *)data_0217ba88, (void *)data_0217ba90,
    (void *)data_0217ba98, (void *)data_0217baa0, (void *)data_0217baa8,
    (void *)data_0217bab0, (void *)data_0217bab8, (void *)data_0217bac0,
};
extern void *const data_0214ad6c[] = {
    (void *)data_0217ba7c, (void *)data_0217ba54, (void *)data_0217bac8,
    (void *)data_0217ba98, (void *)data_0217bad0, (void *)data_0217baa8,
    (void *)data_0217bab0, (void *)data_0217bad8, (void *)data_0217bae0,
};
extern void *const data_0214ad90[] = {
    (void *)data_0217bae8, (void *)data_0217ba54, (void *)data_0217baf0,
    (void *)data_0217ba1c, (void *)data_0217ba24, (void *)data_0217ba64,
    (void *)data_0217ba34, (void *)data_0217ba3c, (void *)data_0217ba74,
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
char data_0217ba04[] = "Mercure";
char data_0217ba0c[] = "V\xc2nus";
char data_0217ba14[] = "Terre";
char data_0217ba1c[] = "Mars";
char data_0217ba24[] = "Jupiter";
char data_0217ba2c[] = "Saturne";
char data_0217ba34[] = "Uranus";
char data_0217ba3c[] = "Neptune";
char data_0217ba44[] = "Pluton";
char data_0217ba4c[] = "Merkur";
char data_0217ba54[] = "Venus";
char data_0217ba5c[] = "Erde";
char data_0217ba64[] = "Saturn";
char data_0217ba6c[] = "Neptun";
char data_0217ba74[] = "Pluto";
char data_0217ba7c[] = "Mercurio";
char data_0217ba88[] = "Venere";
char data_0217ba90[] = "Terra";
char data_0217ba98[] = "Marte";
char data_0217baa0[] = "Giove";
char data_0217baa8[] = "Saturno";
char data_0217bab0[] = "Urano";
char data_0217bab8[] = "Nettuno";
char data_0217bac0[] = "Plutone";
char data_0217bac8[] = "Tierra";
char data_0217bad0[] = "J\xcepiter";
char data_0217bad8[] = "Neptuno";
char data_0217bae0[] = "Plut\xcan";
char data_0217bae8[] = "Mercury";
char data_0217baf0[] = "Earth";
char s_FmtString[] = "%s";
char data_0217bafc[] = "%djour(s) de plus";
char data_0217bb10[] = "noch %d Tag(e)";
char data_0217bb20[] = "Giorni rim: %d";
char data_0217bb30[] = "%dd\xc5" "a(s) m\xbds";
char data_0217bb40[] = "%dmore day(s)";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
