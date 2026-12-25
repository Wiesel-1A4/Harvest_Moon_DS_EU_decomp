// Field clock display (game/ClockHud.h), part 2: the info panels below the clock (mode 0 pedometer,
// mode 1 counters, mode 2 friendship of the talked-to character), number drawing, slide-in setup
// and the screen initialisation (/sconmap per-language file s_HudScreenPaths).

#include "types.h"
#include "game/GameData.h"
#include "game/File.h"
#include "game/ClockHud.h"
#include "game/npc.h"
#include "game/ListMenu.h"

extern "C" {

extern const int s_HudNpcIdLast;  /* last human NPC entity */
extern const int s_HudNpcIdFirst;  /* first human NPC entity */
extern const char *s_HudScreenPaths[];  /* screen file per language */
extern GameData *g_GameData;
BOOL InRange_IntE(const int &v, const int &lo, const int &hi);
int Stamina_GetMax(void);
int Stamina_Get(void);
int Player_GetUnk29(void);
int Player_GetUnkF(void);
int FileObj_Seek(FileObj *file, int offset, int whence);
void Pal_LoadBg(void *src, int a1, int size, int a3);
void ClockHud_DrawDate(void);
void ClockHud_SetupStepsPanel(void);
void ClockHud_DrawSteps(void);
void ClockHud_SetupStaminaPanel(void);
void ClockHud_DrawStamina(void);
void ClockHud_SetupFriendPanel(void);
BOOL ClockHud_IsSpriteId(int id);
void ClockHud_UpdateFriendPanel(void);
void ClockHud_DrawNumber(u16 *dst, u32 value, int width);
void ClockHud_FillBlank(u16 *dst, int n);
void ClockHud_DrawFrame(u16 *dst);
void ClockHud_SetMode(int mode);
void ClockHud_Init(int a);
void MI_DmaFill32(u32 dmaNo, void *dest, u32 data, u32 size);
void MIi_CpuClear16(u16 data, void *destp, u32 size);

}  // extern "C"

/* BG tile numbers depend on the language (0 = the first font set). */
static inline int LangTile(int a, int b) {
    return g_GameData->language ? b : a;
}

static inline int DigitTile() {
    return g_GameData->language ? 0x27 : 0x20;
}

/* NitroSDK G2 window helpers. */
static inline void SetWnd0(int x1, int y1, int x2, int y2) {
    *(volatile u16 *)0x04000040 = (u16)(((x1 << 8) & 0xff00) | (x2 & 0xff));
    *(volatile u16 *)0x04000044 = (u16)(((y1 << 8) & 0xff00) | (y2 & 0xff));
}

static inline void SetWnd1(int x1, int y1, int x2, int y2) {
    *(volatile u16 *)0x04000042 = (u16)(((x1 << 8) & 0xff00) | (x2 & 0xff));
    *(volatile u16 *)0x04000046 = (u16)(((y1 << 8) & 0xff00) | (y2 & 0xff));
}

/* Window 0/1 inside: all planes with effects, outside: all but BG3, both windows visible. */
static inline void SetupWindows() {
    *(volatile u16 *)0x04000048 = (*(volatile u16 *)0x04000048 & ~0x3f) | 0x3f;
    *(volatile u16 *)0x04000048 = (*(volatile u16 *)0x04000048 & ~0x3f00) | 0x3f00;
    *(volatile u16 *)0x0400004A = (*(volatile u16 *)0x0400004A & ~0x3f) | 0x37;
    REG_DISPCNT_HUD = (REG_DISPCNT_HUD & ~0xe000) | 0x6000;
}

#define CLOCKHUD_PANEL ((u16 *)0x06003542)

extern "C" {

// 0x02121874
void ClockHud_SetupStepsPanel(void) {
    u16 *row = CLOCKHUD_PANEL;
    row[0] = LangTile(0x39, 0x48);
    row[1] = LangTile(0x39, 0x48) + 1;
    row[2] = LangTile(0x39, 0x48) + 2;
    row[3] = LangTile(0x39, 0x48) + 3;
    row[4] = LangTile(0x39, 0x48) + 4;
    row[5] = LangTile(0x39, 0x48) + 5;
    row[6] = LangTile(0x39, 0x48) + 6;
    row[7] = LangTile(0x39, 0x48) + 7;
    ClockHud_DrawSteps();
}

// 0x021219c4
void ClockHud_DrawSteps(void) {
    ClockHud_DrawNumber((u16 *)0x06003584, Pedometer_GetSteps(), 10);
}

// 0x021219e4
void ClockHud_SetupStaminaPanel(void) {
    u16 *row = CLOCKHUD_PANEL;
    row[0] = LangTile(0x2a, 0x31);
    row[1] = LangTile(0x2a, 0x31) + 1;
    row[2] = LangTile(0x2a, 0x31) + 2;
    row[3] = LangTile(0x2a, 0x31) + 3;
    row[7] = LangTile(0x1f, 0x26);
    row[0x20] = LangTile(0x2e, 0x36);
    row[0x21] = LangTile(0x2e, 0x36) + 1;
    row[0x22] = LangTile(0x2e, 0x36) + 2;
    row[0x23] = LangTile(0x2e, 0x36) + 3;
    row[0x27] = LangTile(0x1f, 0x26);
    ClockHud_DrawStamina();
}

// 0x02121b78
void ClockHud_DrawStamina(void) {
    u16 *row = CLOCKHUD_PANEL;
    ClockHud_DrawNumber(row + 4, Stamina_Get(), 3);
    ClockHud_DrawNumber(row + 8, Stamina_GetMax(), 3);
    ClockHud_DrawNumber(row + 0x24, Player_GetUnkF(), 3);
    ClockHud_DrawNumber(row + 0x28, Player_GetUnk29(), 3);
}

// 0x02121be4
void ClockHud_SetupFriendPanel(void) {
    u16 *row = CLOCKHUD_PANEL;
    row[0] = LangTile(0x31, 0x3a);
    row[1] = LangTile(0x31, 0x3a) + 1;
    row[2] = LangTile(0x31, 0x3a) + 2;
    row[3] = LangTile(0x31, 0x3a) + 3;
    row[4] = LangTile(0x31, 0x3a) + 4;
    row[5] = LangTile(0x31, 0x3a) + 5;
    row[0x20] = LangTile(0x35, 0x40);
    row[0x21] = LangTile(0x35, 0x40) + 1;
    row[0x22] = LangTile(0x35, 0x40) + 2;
    row[0x23] = LangTile(0x35, 0x40) + 3;
    row[0x24] = LangTile(0x35, 0x40) + 4;
    row[0x25] = LangTile(0x35, 0x40) + 5;
    row[0x26] = LangTile(0x35, 0x40) + 6;
    row[0x27] = LangTile(0x35, 0x40) + 7;
    ClockHud_UpdateFriendPanel();
}

// 0x02121e20
BOOL ClockHud_IsSpriteId(int id) {
    if (id >= 0x53 && id < 0xa7) {
        return TRUE;
    }
    return id == 0xae;
}

/* Per-frame handler of mode 2: hearts (bachelorettes only) and friendship of the NPC g_ClockHud.unk8. */
// 0x02121e44
void ClockHud_UpdateFriendPanel(void) {
    u32 id = g_ClockHud.unk8;  /* u32: InRange_IntE gets a converted temporary */
    int heart = -1;
    int friendship = -1;
    if (InRange_IntE(id, s_HudNpcIdFirst, s_HudNpcIdLast)) {
        NpcRef ref(id);
        if (IsBachelorette(id)) {
            heart = ref.GetAffection();
        }
        friendship = ref.GetFriendship();
    } else if (ClockHud_IsSpriteId(id)) {
        SpriteRef ref;
        SpriteRef_Init(&ref, id);
        friendship = ref.Data()->vfunc08();
        SpriteRef_Destroy(&ref);
    }
    if (heart >= 0) {
        ClockHud_DrawNumber((u16 *)0x0600354E, heart, 5);
    } else {
        ClockHud_FillBlank((u16 *)0x0600354E, 5);
    }
    if (friendship >= 0) {
        ClockHud_DrawNumber((u16 *)0x06003592, friendship, 3);
    } else {
        ClockHud_FillBlank((u16 *)0x06003592, 3);
    }
}

/* [LX] helper LXD: the ROM's `mov lr, r1` copy of value before the % chain is the in-place `value %= 10;` right after the tens statement (both divisions share one magic literal). */
// 0x02121f50
void ClockHud_PutTwoDigits(u16 *dst, u32 value, int zero) {
    int tens = DigitTile() + value / 10;
    value %= 10;
    if (tens == DigitTile() && zero == 0) {
        tens = 1;
    }
    dst[0] = tens;
    dst[1] = value + DigitTile();
}
// 0x02121fe0
void ClockHud_DrawNumber(u16 *dst, u32 value, int width) {
    u16 digits[10];
    int n = 0;
    do {
        digits[n] = value % 10;
        value /= 10;
        n++;
    } while (value != 0);
    for (; width > n; width--) {
        *dst++ = 1;
    }
    while (n > 0) {
        n--;
        *dst++ = digits[n] + DigitTile();
    }
}

// 0x021220a0
void ClockHud_FillBlank(u16 *dst, int n) {
    for (; n != 0; n--) {
        *dst++ = LangTile(0x3c, 0x50);
    }
}

// 0x021220e4
void ClockHud_DrawFrame(u16 *dst) {
    dst[0] = 2;
    dst[0x20] = 8;
    dst[0x40] = 8;
    dst[0x60] = 5;
    dst++;
    for (int i = 0; i < 11; i++) {
        dst[0] = 3;
        dst[0x20] = 1;
        dst[0x40] = 1;
        dst[0x60] = 6;
        dst++;
    }
    if (((u32)dst & 0x1f) == 0) {
        dst += 0x3e0;
    }
    dst[0] = 4;
    dst[0x20] = 9;
    dst[0x40] = 9;
    dst[0x60] = 7;
}

// 0x0212215c
void ClockHud_ClearPanel(u16 *dst) {
    for (int i = 0; i < 4; i++) {
        MIi_CpuClear16(0, dst, 0x1a);
        dst += 0x20;
    }
}

// 0x02122194
void ClockHud_ClearPanelRows(void) {
    u16 *dst = (u16 *)0x06003500;
    for (int i = 0; i < 4; i++) {
        MIi_CpuClear16(0, dst, 0x1a);
        dst += 0x20;
    }
}

// 0x021221d0
void ClockHud_ShowPanel(int mode, u32 a) {
    g_ClockHud.unk8 = a;
    if (g_ClockHud.flags & 0x20) {
        g_ClockHud.flags = (u8)(g_ClockHud.flags | 8) & ~0x10;
        SetWnd0(0, 0xa0, 0x68, 0xc0);
        SetWnd1(0xa0, 0, 0, 0xc0);
        SetupWindows();
        if (mode != 4) {
            g_ClockHud.prevMode = mode;
        }
        return;
    }
    if (mode != 4) {
        ClockHud_SetMode(mode);
    }
}

// 0x02122288
void ClockHud_SetMode(int mode) {
    g_ClockHud.mode = mode;
    SetWnd0(0, 0xb0, 0x68, 0xb0);
    SetWnd1(0xa0, 0, 0, 0xc0);
    SetupWindows();
    ClockHud_DrawFrame((u16 *)0x06003500);
    switch (g_ClockHud.mode) {
    case 0:
        ClockHud_SetupStepsPanel();
        break;
    case 1:
        ClockHud_SetupStaminaPanel();
        break;
    case 2:
        ClockHud_SetupFriendPanel();
        break;
    }
    g_ClockHud.flags |= 0x38;
    g_ClockHud.window = 0;
}

// 0x02122368
void ClockHud_Hide(void) {
    if (g_ClockHud.flags & 1) {
        g_ClockHud.flags = (u8)(g_ClockHud.flags | 2) & ~4;
    }
}

// 0x02122390
void ClockHud_Show(void) {
    if (g_ClockHud.flags & 1) {
        return;
    }
    ClockHud_Init(1);
    g_ClockHud.flags |= 7;
}

// 0x021223c4
void ClockHud_Init(int a) {
    MI_DmaFill32(3, (void *)0x06003000, 0, 0x1000);
    const char *path = s_HudScreenPaths[g_GameData->language - 1];
    FileObj file;
    file.Open(path);
    u32 offset;
    file.Read(4, &offset);
    FileObj_Seek(&file, offset, 0);
    u8 palette[0x20];
    file.Read(0x20, palette);
    Pal_LoadBg(palette, 0, 0x20, 1);
    file.Read((LangTile(0x3d, 0x51) + 0x14) * 0x20, (void *)0x06004000);
    volatile u16 *bg3cnt = (volatile u16 *)0x0400000E;
    *bg3cnt = (*bg3cnt & 0x43) | 0x4604;
    *bg3cnt = *bg3cnt & ~3;
    if (a == 0) {
        *(volatile u32 *)0x0400001C = 0x1fc0004;
    } else {
        *(volatile u32 *)0x0400001C = 0x1dc0004;
    }
    ClockHud_DrawFrame((u16 *)0x06003528);
    ClockHud_DrawDate();
    if (g_ClockHud.mode != 4) {
        ClockHud_DrawFrame((u16 *)0x06003500);
    }
    switch (g_ClockHud.mode) {
    case 0:
        ClockHud_SetupStepsPanel();
        break;
    case 1:
        ClockHud_SetupStaminaPanel();
        break;
    case 2:
        ClockHud_SetupFriendPanel();
        break;
    }
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void _ZN11ClosingFileD1Ev(void);
void _ZN11ClosingFileD0Ev(void);
void _ZN2vt15PureVirtualBaseD1Ev(void);
void _ZN2vt15PureVirtualBaseD0Ev(void);
extern char s_Txt_ClockHud_Init_0_EN[];
extern char s_Txt_ClockHud_Init_0_FR[];
extern char s_Txt_ClockHud_Init_0_DE[];
extern char s_Txt_ClockHud_Init_0_IT[];
extern char s_Txt_ClockHud_Init_0_ES[];
#pragma explicit_zero_data on
u32 data_0218c6a4[] = {
    0xffff0000, 0x00000002,
};
// first word: last human NPC entity (the others are unread id constants)
int s_HudNpcIdLast[] = {
     51,   4, 174,  83,  83, 166,   0,
};
int s_HudNpcIdFirst = 1;
// by GameData::language - 1
const char *s_HudScreenPaths[] = {
                     s_Txt_ClockHud_Init_0_EN,                  s_Txt_ClockHud_Init_0_FR,
                     s_Txt_ClockHud_Init_0_DE,                  s_Txt_ClockHud_Init_0_IT,
                     s_Txt_ClockHud_Init_0_ES,                                      NULL,
                                         NULL,        (const char *)_ZN11ClosingFileD1Ev,
           (const char *)_ZN11ClosingFileD0Ev,                                      NULL,
                                         NULL, (const char *)_ZN2vt15PureVirtualBaseD1Ev,
    (const char *)_ZN2vt15PureVirtualBaseD0Ev,                                      NULL,
                                         NULL,
};
char s_Txt_ClockHud_Init_0_EN[] = "/sconmap/sconmap_E.bin";
char s_Txt_ClockHud_Init_0_FR[] = "/sconmap/sconmap_F.bin";
char s_Txt_ClockHud_Init_0_DE[] = "/sconmap/sconmap_G.bin";
char s_Txt_ClockHud_Init_0_IT[] = "/sconmap/sconmap_I.bin";
char s_Txt_ClockHud_Init_0_ES[] = "/sconmap/sconmap_S.bin";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
