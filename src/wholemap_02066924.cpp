// Harvest Sprite map selection screen (SpriteHelpers.h): Update (asm) and virtual functions.

#include "game/SpriteHelpers.h"
#include "game/GameData.h"
#include "game/UiScreenMsg.h"

extern "C" {

extern WindowMode4Data s_wholemap_02066924_ES;
extern char vtbl_StateMsg[];
extern char s_Txt_wholemap_02066924_FR[];
extern char s_Txt_wholemap_02066924_1_FR[];
extern char s_Txt_wholemap_02066924_2_FR[];
extern char s_Txt_wholemap_02066924_DE[];
extern char s_Txt_wholemap_02066924_1_DE[];
extern char s_Txt_wholemap_02066924_2_DE[];
extern char s_Txt_wholemap_02066924_IT[];
extern char s_Txt_wholemap_02066924_1_IT[];
extern char s_Txt_wholemap_02066924_2_IT[];
extern char s_Txt_wholemap_02066924_ES[];
extern char s_Txt_wholemap_02066924_1_ES[];
extern char s_Txt_wholemap_02066924_EN[];
extern char s_Txt_wholemap_02066924_1_EN[];
extern char s_Txt_SpriteMapScreen_Update_0[];
extern char s_Txt_SpriteMapScreen_Update_1[];
extern char s_Txt_SpriteMapScreen_Update_2[];
extern char s_Txt_SpriteMapScreen_Update_3[];
extern char s_Txt_SpriteMapScreen_Update_4[];
extern char s_Txt_SpriteMapScreen_Update_5[];
extern char s_Txt_SpriteMapScreen_Update_6[];
extern char s_Txt_SpriteMapScreen_Update_7[];
extern char s_Txt_SpriteMapScreen_Update_8[];
extern char s_Txt_SpriteMapScreen_Update_9[];
extern char s_Txt_SpriteMapScreen_Update_10[];
extern char s_Txt_SpriteMapScreen_Update_EN[];
extern char s_Txt_SpriteMapScreen_Update_1_EN[];
extern char s_Txt_SpriteMapScreen_Update_2_EN[];
extern char s_Txt_SpriteMapScreen_Update_3_EN[];
extern char s_Txt_SpriteMapScreen_Update_4_EN[];
extern char s_Txt_SpriteMapScreen_Update_11[];
extern char s_Txt_SpriteMapScreen_Update_12[];
extern char s_Txt_SpriteMapScreen_Update_13[];
extern char s_Txt_SpriteMapScreen_Update_14[];
extern char s_Txt_SpriteMapScreen_Update_5_EN[];
extern u8 g_ChosenMapCount;    /* number of chosen maps */
extern u8 g_ChosenMaps[];  /* chosen maps (1..10, 0xFF = none) */
extern u8 g_TouchFlags;
extern u16 g_KeysHeld;
extern u16 g_KeysPressed;
extern u16 g_TouchY;
extern u16 g_KeysRepeated;
extern u16 g_TouchX;
int TalkScreenSub_Update(TalkScreenState *self, int arg);
u8 SpriteMapScreen_CountMarks(SpriteMapScreen *self);
void SpriteMapScreen_PostCountText(SpriteMapScreen *self);
void Fade_Start(int a0, int a1, int a2);
extern GameData *g_GameData;
void TalkScreenSub_Draw(TalkScreenState *self);
void TalkScreenSub_DrawMain(TalkScreenState *self, int arg);
void TalkScreenSub_VBlank(TalkScreenState *self, int arg);
void TalkScreenSub_PostVBlank(TalkScreenState *self, int arg);

/*
 * Draft of SpriteMapScreen_Update (SpriteMapScreen Update), 96.6% (fmatch): control flow, stack slots,
 * literal pools and all message-8 posts match. Left: the ten message-10 posts (MapMenuMsg):
 * the ROM gives t2 r0 and t3 r6 and stores the vptr before `add r0, sp, #d.unk8`, this source
 * gives t2 r6 / t3 r0 (fill order w[1] before w[0]: 96.5%). Vptr loaded last only when the
 * constructor stores it after filling the template copy; the UiScreenMsg.h StateMenu4Msg
 * (vptr in the init list) loads it second (92%).
 */

/* Message 8 with a constant text (no buttons), loaded before the vptr: text through a local. */
#define MAP_TEXT(t)                                           \
    do {                                                      \
        u32 text = (u32)(t);                                  \
        StateMachine_Post(self->owner, 8, text, 0, 0, 0);     \
    } while (0)

/* Message 8 in the current language, tested in the order 2, 3, 4, 5, 1. */
#define MAP_TEXT_23451(t2, t3, t4, t5, t1)           \
    do {                                             \
        if (g_GameData->language == 2) {          \
            MAP_TEXT(t2);                            \
        } else if (g_GameData->language == 3) {   \
            MAP_TEXT(t3);                            \
        } else if (g_GameData->language == 4) {   \
            MAP_TEXT(t4);                            \
        } else if (g_GameData->language == 5) {   \
            MAP_TEXT(t5);                            \
        } else if (g_GameData->language == 1) {   \
            MAP_TEXT(t1);                            \
        }                                            \
    } while (0)

/* Message 8 in the current language, tested in the order 1, 2, 3, 4, 5. */
#define MAP_TEXT_12345(t1, t2, t3, t4, t5)           \
    do {                                             \
        if (g_GameData->language == 1) {          \
            MAP_TEXT(t1);                            \
        } else if (g_GameData->language == 2) {   \
            MAP_TEXT(t2);                            \
        } else if (g_GameData->language == 3) {   \
            MAP_TEXT(t3);                            \
        } else if (g_GameData->language == 4) {   \
            MAP_TEXT(t4);                            \
        } else if (g_GameData->language == 5) {   \
            MAP_TEXT(t5);                            \
        }                                            \
    } while (0)

/* Confirmation menu (message 10, template s_wholemap_02066924_ES) in the current language. */
#define MAP_CONFIRM()                                                                                 \
    do {                                                                                              \
        if (g_GameData->language == 2) {                                                           \
            MapMenu_Post(self->owner, s_wholemap_02066924_ES, s_Txt_wholemap_02066924_2_FR, s_Txt_wholemap_02066924_1_FR, s_Txt_wholemap_02066924_FR); \
        } else if (g_GameData->language == 3) {                                                    \
            MapMenu_Post(self->owner, s_wholemap_02066924_ES, s_Txt_wholemap_02066924_2_DE, s_Txt_wholemap_02066924_1_DE, s_Txt_wholemap_02066924_DE); \
        } else if (g_GameData->language == 4) {                                                    \
            MapMenu_Post(self->owner, s_wholemap_02066924_ES, s_Txt_wholemap_02066924_2_IT, s_Txt_wholemap_02066924_1_IT, s_Txt_wholemap_02066924_IT); \
        } else if (g_GameData->language == 5) {                                                    \
            MapMenu_Post(self->owner, s_wholemap_02066924_ES, s_Txt_wholemap_02066924_1_ES, s_Txt_wholemap_02066924_ES, s_Txt_wholemap_02066924_IT); \
        } else if (g_GameData->language == 1) {                                                    \
            MapMenu_Post(self->owner, s_wholemap_02066924_ES, s_Txt_wholemap_02066924_1_EN, s_Txt_wholemap_02066924_EN, s_Txt_wholemap_02066924_IT); \
        }                                                                                             \
    } while (0)

/* Message 10 built from the template (vptr stored after the type and the filled-in copy). */
struct MapMenuMsg {
    void *vtable;  /* 0x00: vtbl_StateMsg */
    int type;      /* 0x04: 10 */
    u32 unk0;      /* 0x08 */
    u32 unk4;      /* 0x0C */
    U32x4 unk8;    /* 0x10 */
    u32 unk18;     /* 0x20 */
    u8 pad24[4];

    MapMenuMsg(const WindowMode4Data &tmpl, const char *t1, const char *t2, const char *t3) {
        WindowMode4Data d = tmpl;
        u32 x = (u32)t3;
        d.unk8.w[0] = (u32)t2;
        d.unk0 = (u32)t1;
        vtable = vtbl_StateMsg;
        type = 10;
        d.unk8.w[1] = x;
        d.unk8.w[1] = (int)x;
        d.unk18 = 0;
        unk0 = d.unk0;
        unk4 = d.unk4;
        unk8 = d.unk8;
        unk18 = d.unk18;
    }
};

inline int MapMenu_Post(StateMachine *sm, const WindowMode4Data &tmpl, const char *t1, const char *t2,
                        const char *t3) {
    MapMenuMsg msg(tmpl, t1, t2, t3);
    return StateMachine_Message(sm, (StateMsg *)&msg);
}

/* Shows or hides a map mark (keeps the element address + 4). */
static inline void Mark_Show(ButtonSpriteView *spr, int show) {
    UiPos_SetShown(&spr->pos, show);
}

#define MapTouched(x, y, left, top, right, bottom) \
    ((int)(x) >= (left) && (int)(x) < (right) && (int)(y) >= (top) && (int)(y) < (bottom))

/*
 * Update: the map chosen for the sprites (cursor unk3440: maps 1..10 on the touch screen / with
 * the d-pad, 9 = confirm); g_ChosenMaps lists the chosen maps (one only for value 4/5).
 */
// 0x02066924
int SpriteMapScreen_Update(SpriteMapScreen *self, int arg) {
    if (TalkScreenSub_Update(self, arg)) {
        return 1;
    }
    if (Fade_IsActive(0)) {
        return 0;
    }
    if (StateMachine_Post(self->owner, 2) == 0) {
        self->done = 1;
        self->nextState = 0x51;
        Fade_Start(6, 1, 1);
        Fade_Start(6, 1, 0);
        for (u8 i = 0; i < 7; i++) {
            s8 v;
            switch (g_ChosenMaps[i]) {
            case 1:
                v = 0;
                break;
            case 2:
                v = 1;
                break;
            case 3:
                v = 9;
                break;
            case 4:
                v = 7;
                break;
            case 5:
                v = 2;
                break;
            case 6:
                v = 8;
                break;
            case 7:
                v = 3;
                break;
            case 8:
                v = 6;
                break;
            case 10:
                v = 4;
                break;
            default:
                v = -1;
                break;
            }
            s8 *rec = (s8 *)g_GameData->unk5A34;
            if (rec[2] == -1) {
                rec[i + 5] = v;
            } else {
                rec[i + 0xe] = v;
            }
        }
    }
    if ((g_TouchFlags & 8) && self->unk3444 == 0) {
        self->unk3142 = 0;
        u16 x = g_TouchX;
        if (x >= 0x20) {
            u16 y = g_TouchY;
            if (MapTouched(x, y, 0x20, 0, 0x4a, 0x2d)) {
                self->unk3440 = 1;
            } else if (MapTouched(x, y, 0x4a, 0, 0x87, 0x2d)) {
                self->unk3440 = 2;
            } else if (MapTouched(x, y, 0x87, 0, 0xc4, 0x2d)) {
                self->unk3440 = 3;
            } else if (MapTouched(x, y, 0xc4, 0, 0x100, 0x2d)) {
                self->unk3440 = 4;
            } else if (MapTouched(x, y, 0x20, 0x2d, 0x9a, 0x61)) {
                self->unk3440 = 5;
            } else if (MapTouched(x, y, 0x9a, 0x2d, 0x100, 0x61)) {
                self->unk3440 = 6;
            } else if (MapTouched(x, y, 0x20, 0x61, 0x9a, 0x96)) {
                self->unk3440 = 7;
            } else if (MapTouched(x, y, 0x9a, 0x61, 0x100, 0x96)) {
                self->unk3440 = 8;
            } else if (MapTouched(x, y, 0x20, 0x96, 0x55, 0xc0)) {
                self->unk3440 = 9;
                if (SpriteMapScreen_CountMarks(self)) {
                    if ((self->value == 4 || self->value == 5) && SpriteMapScreen_CountMarks(self) > 1) {
                        return 1;
                    }
                    MAP_CONFIRM();
                    self->unk3142 = 1;
                } else {
                    MAP_TEXT_23451(s_Txt_SpriteMapScreen_Update_0, s_Txt_SpriteMapScreen_Update_1, s_Txt_SpriteMapScreen_Update_2, s_Txt_SpriteMapScreen_Update_3, s_Txt_SpriteMapScreen_Update_4);
                    self->unk3142 = 1;
                }
                CellSprite_LoadCells(&self->spr3410, &self->res31F4, 4);
                UiPos_SetShown(&self->spr3200.pos, 0);
                return 1;
            } else if (MapTouched(x, y, 0x55, 0x96, 0x89, 0xc0)) {
                self->unk3440 = 10;
            } else {
                return 1;
            }
            CellSprite_LoadCells(&self->spr3410, &self->res31F4, 3);
            UiPos_SetShown(&self->spr3200.pos, 1);
            switch (self->value) {
            case 1:
                if (self->unk3440 == 1 || self->unk3440 == 6 || self->unk3440 == 10) {
                    return 1;
                }
                break;
            case 3:
                if (self->unk3440 == 1 || self->unk3440 == 6 || self->unk3440 == 10) {
                    return 1;
                }
                break;
            case 4:
                if (self->unk3440 == 1 || self->unk3440 == 2) {
                    return 1;
                }
                break;
            case 6:
                if (self->unk3440 == 1 || self->unk3440 == 6 || self->unk3440 == 10) {
                    return 1;
                }
                break;
            }
            ButtonSpriteView *m = &self->marks[self->unk3440 - 1];
            if (m->pos.flagsE & 1) {
                UiPos_SetShown(&m->pos, 0);
                int i = 0;
                                for (; i < g_ChosenMapCount; i++) {
                    if (g_ChosenMaps[i] == self->unk3440) {
                        break;
                    }
                }
                if (i != g_ChosenMapCount) {
                    for (; i < g_ChosenMapCount; i++) {
                        g_ChosenMaps[i] = g_ChosenMaps[i + 1];
                    }
                }
                g_ChosenMaps[g_ChosenMapCount] = 0xff;
                g_ChosenMapCount--;
            } else {
                if (self->value == 4 || self->value == 5) {
                    if (g_ChosenMapCount != 0) {
                        g_ChosenMapCount--;
                        Mark_Show(&self->marks[g_ChosenMaps[g_ChosenMapCount] - 1], 0);
                    } else {
                        Mark_Show(&self->marks[g_ChosenMaps[g_ChosenMapCount] - 1], 0);
                    }
                }
                self->unk3444 = 0;
                Mark_Show(&self->marks[self->unk3440 - 1], 1);
                CellSprite_LoadCells(&self->spr3200, &self->res31F4, 1);
            }
            int i = 0;
                        for (; i < g_ChosenMapCount; i++) {
                if (g_ChosenMaps[i] == self->unk3440) {
                    break;
                }
            }
            if (i == g_ChosenMapCount) {
                g_ChosenMaps[g_ChosenMapCount] = self->unk3440;
                g_ChosenMapCount++;
            }
        }
    } else {
        u16 keys = g_KeysPressed | g_KeysRepeated;
        if (keys) {
            CellSprite_LoadCells(&self->spr3410, &self->res31F4, 3);
            UiPos_SetShown(&self->spr3200.pos, 1);
            self->unk3142 = 0;
        }
        if (self->unk3444 != 0) {
            if (!(g_KeysHeld & 1)) {
                if (self->value == 4 || self->value == 5) {
                    if (g_ChosenMapCount != 0) {
                        g_ChosenMapCount--;
                        Mark_Show(&self->marks[g_ChosenMaps[g_ChosenMapCount] - 1], 0);
                    } else {
                        Mark_Show(&self->marks[g_ChosenMaps[g_ChosenMapCount] - 1], 0);
                    }
                }
                self->unk3444 = 0;
                Mark_Show(&self->marks[self->unk3440 - 1], 1);
                CellSprite_LoadCells(&self->spr3200, &self->res31F4, 1);
                int i = 0;
                                for (; i < g_ChosenMapCount; i++) {
                    if (g_ChosenMaps[i] == self->unk3440) {
                        break;
                    }
                }
                if (i == g_ChosenMapCount) {
                    g_ChosenMaps[g_ChosenMapCount] = self->unk3440;
                    g_ChosenMapCount++;
                }
            }
        } else {
            switch (self->unk3440) {
            case 1:
                if (keys & 0x40) {
                    self->unk3440 = 9;
                } else if (keys & 0x80) {
                    self->unk3440 = 5;
                } else if (keys & 0x20) {
                    self->unk3440 = 4;
                } else if (keys & 0x10) {
                    self->unk3440 = 2;
                }
                break;
            case 2:
                if (keys & 0x40) {
                    self->unk3440 = 9;
                } else if (keys & 0x80) {
                    self->unk3440 = 5;
                } else if (keys & 0x20) {
                    self->unk3440 = 1;
                } else if (keys & 0x10) {
                    self->unk3440 = 3;
                }
                break;
            case 3:
                if (keys & 0x40) {
                    self->unk3440 = 10;
                } else if (keys & 0x80) {
                    self->unk3440 = 6;
                } else if (keys & 0x20) {
                    self->unk3440 = 2;
                } else if (keys & 0x10) {
                    self->unk3440 = 4;
                }
                break;
            case 4:
                if (keys & 0x40) {
                    self->unk3440 = 10;
                } else if (keys & 0x80) {
                    self->unk3440 = 6;
                } else if (keys & 0x20) {
                    self->unk3440 = 3;
                } else if (keys & 0x10) {
                    self->unk3440 = 1;
                }
                break;
            case 5:
                if (keys & 0x40) {
                    self->unk3440 = 2;
                } else if (keys & 0x80) {
                    self->unk3440 = 7;
                } else if (keys & 0x20) {
                    self->unk3440 = 6;
                } else if (keys & 0x10) {
                    self->unk3440 = 6;
                }
                break;
            case 6:
                if (keys & 0x40) {
                    self->unk3440 = 4;
                } else if (keys & 0x80) {
                    self->unk3440 = 8;
                } else if (keys & 0x20) {
                    self->unk3440 = 5;
                } else if (keys & 0x10) {
                    self->unk3440 = 5;
                }
                break;
            case 7:
                if (keys & 0x40) {
                    self->unk3440 = 5;
                } else if (keys & 0x80) {
                    self->unk3440 = 9;
                } else if (keys & 0x20) {
                    self->unk3440 = 8;
                } else if (keys & 0x10) {
                    self->unk3440 = 8;
                }
                break;
            case 8:
                if (keys & 0x40) {
                    self->unk3440 = 6;
                } else if (keys & 0x80) {
                    self->unk3440 = 10;
                } else if (keys & 0x20) {
                    self->unk3440 = 7;
                } else if (keys & 0x10) {
                    self->unk3440 = 7;
                }
                break;
            case 9:
                if (keys & 0x40) {
                    self->unk3440 = 7;
                } else if (keys & 0x80) {
                    self->unk3440 = 2;
                } else if (keys & 0x20) {
                    self->unk3440 = 10;
                } else if (keys & 0x10) {
                    self->unk3440 = 10;
                }
                break;
            case 10:
                if (keys & 0x40) {
                    self->unk3440 = 7;
                } else if (keys & 0x80) {
                    self->unk3440 = 2;
                } else if (keys & 0x20) {
                    self->unk3440 = 9;
                } else if (keys & 0x10) {
                    self->unk3440 = 9;
                }
                break;
            }
            self->lastMoveKeys = keys;
        }
        if (g_KeysPressed & 1) {
            u16 sel = self->unk3440;
            if (sel == 9) {
                if (SpriteMapScreen_CountMarks(self)) {
                    if ((self->value == 4 || self->value == 5) && SpriteMapScreen_CountMarks(self) > 1) {
                        return 1;
                    }
                    MAP_CONFIRM();
                    self->unk3142 = 1;
                } else {
                    MAP_TEXT_23451(s_Txt_SpriteMapScreen_Update_0, s_Txt_SpriteMapScreen_Update_1, s_Txt_SpriteMapScreen_Update_5, s_Txt_SpriteMapScreen_Update_3, s_Txt_SpriteMapScreen_Update_4);
                    self->unk3142 = 1;
                }
            } else {
                switch (self->value) {
                case 1:
                    if (sel == 1 || sel == 6 || sel == 10) {
                        return 1;
                    }
                    break;
                case 3:
                    if (sel == 1 || sel == 6 || sel == 10) {
                        return 1;
                    }
                    break;
                case 4:
                    if (sel == 1 || sel == 2) {
                        return 1;
                    }
                    break;
                case 6:
                    if (sel == 1 || sel == 6 || sel == 10) {
                        return 1;
                    }
                    break;
                }
                ButtonSpriteView *m = &self->marks[sel - 1];
                if (m->pos.flagsE & 1) {
                    UiPos_SetShown(&m->pos, 0);
                    int i = 0;
                                        for (; i < g_ChosenMapCount; i++) {
                        if (g_ChosenMaps[i] == self->unk3440) {
                            break;
                        }
                    }
                    if (i != g_ChosenMapCount) {
                        for (; i < g_ChosenMapCount; i++) {
                            g_ChosenMaps[i] = g_ChosenMaps[i + 1];
                        }
                    }
                    g_ChosenMaps[g_ChosenMapCount] = 0xff;
                    g_ChosenMapCount--;
                } else {
                    self->unk3444 = 1;
                    CellSprite_LoadCells(&self->spr3200, &self->res31F4, 2);
                }
            }
        }
        if (g_KeysPressed & 2) {
            self->done = 1;
            self->nextState = 0x4f;
            Fade_Start(6, 1, 1);
            Fade_Start(6, 1, 0);
            return 1;
        }
    }
    switch (self->unk3440) {
    case 1:
        self->spr3200.SetPos(0x3600, 0x1800);
        break;
    case 2:
        self->spr3200.SetPos(0x6800, 0x1800);
        break;
    case 3:
        self->spr3200.SetPos(0xa300, 0x1800);
        break;
    case 4:
        self->spr3200.SetPos(0xe200, 0x1800);
        break;
    case 5:
        self->spr3200.SetPos(0x5c00, 0x4b00);
        break;
    case 6:
        self->spr3200.SetPos(0xd200, 0x4b00);
        break;
    case 7:
        self->spr3200.SetPos(0x5c00, 0x7d00);
        break;
    case 8:
        self->spr3200.SetPos(0xd200, 0x7d00);
        break;
    case 9:
        CellSprite_LoadCells(&self->spr3410, &self->res31F4, 4);
        UiPos_SetShown(&self->spr3200.pos, 0);
        break;
    case 10:
        self->spr3200.SetPos(0x6c00, 0xae00);
        break;
    }
    if (self->unk3142 == 0) {
        u16 sel = self->unk3440;
        if (sel == 9) {
            MAP_TEXT_12345(s_Txt_SpriteMapScreen_Update_6, s_Txt_SpriteMapScreen_Update_7, s_Txt_SpriteMapScreen_Update_8, s_Txt_SpriteMapScreen_Update_9, s_Txt_SpriteMapScreen_Update_10);
        } else {
            switch (self->value) {
            case 1:
                if (sel == 1 || sel == 6 || sel == 10) {
                    MAP_TEXT_12345(s_Txt_SpriteMapScreen_Update_EN, s_Txt_SpriteMapScreen_Update_1_EN, s_Txt_SpriteMapScreen_Update_8, s_Txt_SpriteMapScreen_Update_2_EN, s_Txt_SpriteMapScreen_Update_3_EN);
                } else {
                    SpriteMapScreen_PostCountText(self);
                }
                break;
            case 3:
                if (sel == 1 || sel == 6 || sel == 10) {
                    MAP_TEXT_12345(s_Txt_SpriteMapScreen_Update_EN, s_Txt_SpriteMapScreen_Update_1_EN, s_Txt_SpriteMapScreen_Update_4_EN, s_Txt_SpriteMapScreen_Update_2_EN, s_Txt_SpriteMapScreen_Update_3_EN);
                } else {
                    SpriteMapScreen_PostCountText(self);
                }
                break;
            case 4:
                if ((u16)(sel + 0xffff) <= 1) {
                    MAP_TEXT_12345(s_Txt_SpriteMapScreen_Update_EN, s_Txt_SpriteMapScreen_Update_1_EN, s_Txt_SpriteMapScreen_Update_4_EN, s_Txt_SpriteMapScreen_Update_2_EN, s_Txt_SpriteMapScreen_Update_3_EN);
                } else {
                    MAP_TEXT_12345(s_Txt_SpriteMapScreen_Update_11, s_Txt_SpriteMapScreen_Update_12, s_Txt_SpriteMapScreen_Update_1, s_Txt_SpriteMapScreen_Update_13, s_Txt_SpriteMapScreen_Update_14);
                }
                break;
            case 5:
                MAP_TEXT_12345(s_Txt_SpriteMapScreen_Update_11, s_Txt_SpriteMapScreen_Update_12, s_Txt_SpriteMapScreen_Update_1, s_Txt_SpriteMapScreen_Update_13, s_Txt_SpriteMapScreen_Update_14);
                break;
            case 6:
                if (sel == 1 || sel == 6 || sel == 10) {
                    MAP_TEXT_12345(s_Txt_SpriteMapScreen_Update_EN, s_Txt_SpriteMapScreen_Update_1_EN, s_Txt_SpriteMapScreen_Update_4_EN, s_Txt_SpriteMapScreen_Update_5_EN, s_Txt_SpriteMapScreen_Update_3_EN);
                } else {
                    SpriteMapScreen_PostCountText(self);
                }
                break;
            }
        }
        self->unk3142 = 1;
    }
    return 0;
}



// 0x02069168
void SpriteMapScreen_DrawMain(SpriteMapScreen *self, int arg) {
    TalkScreenSub_DrawMain(self, arg);
}

// 0x02069174
void SpriteMapScreen_Draw(SpriteMapScreen *self) {
    int i;
    TalkScreenSub_Draw(self);
    ((UiDrawable *)&self->spr3200)->VCall2();
    for (i = 0; i < 10; i++) {
        ((UiDrawable *)&self->marks[i])->VCall2();
    }
    ((UiDrawable *)&self->spr3410)->VCall2();
}

// 0x020691d4
void SpriteMapScreen_Load(SpriteMapScreen *self, int arg) {
    TalkScreenSub_VBlank(self, arg);
}

// 0x020691e0
void SpriteMapScreen_ChangeState(SpriteMapScreen *self, int arg) {
    if (Fade_IsActive(0)) {
        return;
    }
    if (self->done) {
        StateArg sa;
        sa.sub.unk0 = self->value;
        sa.unk0 = 3;
        StateMachine_ChangeState(self->owner, self->nextState, &sa, 0);
        return;
    }
    TalkScreenSub_PostVBlank(self, arg);
}

// 0x02069258
u8 SpriteMapScreen_CountMarks(SpriteMapScreen *self) {
    u8 n = 0;
    int i;
    for (i = 0; i < 10; i++) {
        if (self->marks[i].pos.flagsE & 1) {
            n++;
        }
    }
    return n;
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
#pragma explicit_zero_data on
extern const u32 s_wholemap_02066924_ES[] = {
    0x00000000, 0x00000002, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000004,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000003,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000002,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000006,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000005,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
};
char s_Txt_wholemap_02066924_FR[] = "Non";
char s_Txt_wholemap_02066924_1_FR[] = "Oui";
char s_Txt_wholemap_02066924_2_FR[] = "Cette carte est-elle OK ?";
char s_Txt_wholemap_02066924_DE[] = "Nein";
char s_Txt_wholemap_02066924_1_DE[] = "Ja";
char s_Txt_wholemap_02066924_2_DE[] = "Ist diese Karte in Ordnung?";
char s_Txt_wholemap_02066924_IT[] = "No";
char s_Txt_wholemap_02066924_1_IT[] = "S\xc4";
char s_Txt_wholemap_02066924_2_IT[] = "Va bene questa mappa?";
char s_Txt_wholemap_02066924_ES[] = "S\xc5";
char s_Txt_wholemap_02066924_1_ES[] = "\xd3" "Est\xbd bien este mapa?";
char s_Txt_wholemap_02066924_EN[] = "Yes";
char s_Txt_wholemap_02066924_1_EN[] = "Is this map okay?";
char s_Txt_SpriteMapScreen_Update_0[] = "Choisis une carte !";
char s_Txt_SpriteMapScreen_Update_1[] = "W\xbfhle jetzt die Gebiete,\nin denen die Erntewichtel\narbeiten sollen. \x81\x99";
char s_Txt_SpriteMapScreen_Update_2[] = "Seleziona un'area!";
char s_Txt_SpriteMapScreen_Update_3[] = "\xd4Selecciona un mapa!";
char s_Txt_SpriteMapScreen_Update_4[] = "Select a map!";
char s_Txt_SpriteMapScreen_Update_5[] = "Seleziona una mappa!";
char s_Txt_SpriteMapScreen_Update_6[] = "If you want to quit, here\x81\x99";
char s_Txt_SpriteMapScreen_Update_7[] = "Tu peux quitter ici. \x81\x99";
char s_Txt_SpriteMapScreen_Update_8[] = "Hier gibt es nichts zu\ntun.";
char s_Txt_SpriteMapScreen_Update_9[] = "Se vuoi uscire, tocca qui\no premi il pulsante B.";
char s_Txt_SpriteMapScreen_Update_10[] = "Si quieres salir, aqu\xc5. \x81\x99";
char s_Txt_SpriteMapScreen_Update_EN[] = "You can't select this map\x81\x99";
char s_Txt_SpriteMapScreen_Update_1_EN[] = "Tu ne peux choisir cette\ncarte.";
char s_Txt_SpriteMapScreen_Update_2_EN[] = "Non puoi selezionare questa\nmappa.";
char s_Txt_SpriteMapScreen_Update_3_EN[] = "No puedes seleccionar este\nmapa.\x81\x99";
char s_Txt_SpriteMapScreen_Update_4_EN[] = "Karte nicht w\xbfhlbar! \x81\x99";
char s_Txt_SpriteMapScreen_Update_11[] = "Select one map\x81\x99";
char s_Txt_SpriteMapScreen_Update_12[] = "Choisis une carte. \x81\x99";
char s_Txt_SpriteMapScreen_Update_13[] = "Seleziona una mappa.";
char s_Txt_SpriteMapScreen_Update_14[] = "Selecciona un mapa. \x81\x99";
char s_Txt_SpriteMapScreen_Update_5_EN[] = "Non puoi selezionare\nquest'area.";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
