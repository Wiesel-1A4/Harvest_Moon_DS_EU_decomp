#include "game/GameData.h"
#include "game/npc.h"
#include "game/cons_msg.h"

/*
 * Entity names: player-given names (GameData::names, see EntityNames) and the fixed names from
 * cons_msg group 0 block 11 (string i belongs to entity tbl_EntityNameIds[i], s_EntityNameIds).
 */

extern "C" {

extern const int s_EntityNameIds[];          /* tbl_EntityNameIds: 236 entity ids */
extern const char *const s_EmptyCanNames[];  /* per language (1..5) */
extern const int s_FishNameIndexFirst;
extern const int s_FishNameIndexLast;
extern const char *const s_PlayerTitle_Format_0[];  /* per language: sprintf formats */
extern const char *const s_PlayerTitle_Format_1[];
extern const char *const s_PlayerTitle_Format_2[];
extern const char *const s_PlayerTitle_FormatLines_0[];
extern const char *const s_PlayerTitle_FormatLines_1[];
extern const char *const s_PlayerTitle_FormatLines_2[];
extern const char *const s_PlayerTitle_FormatLines_3[];
extern const char *const s_PlayerTitle_FormatLines_4[];
extern const char *const s_PlayerTitle_FormatLines_5[];
extern const char data_0218a83c[];         /* "??" */
extern GameData *g_GameData;
int PlayerTitle_GetLevel();
int GameVar86_Get();
int Item_GetNameStr(const Item *item);
void MIi_CpuClear32(u32 value, void *dest, u32 size);
int sprintf(char *buf, const char *fmt, ...);
char *strncpy(char *dst, const char *src, u32 n);

char *EntityName_Slot(int slot);
char *TextSlot_Get(int i);
void EntityName_Clear(int slot);
void EntityName_Copy(int slot, const char *name);
void TextSlot_Clear(int i);
void TextSlot_Write(int i, const char *text);

}  // extern "C"

BOOL IsInRange(const int &v, const int &lo, const int &hi);

extern "C" {

// 0x020ba4b8
char *EntityName_Get(int slot) {
    return EntityName_Slot(slot);
}

// 0x020ba4c4
char *EntityName_Slot(int slot) {
    return g_GameData->names.names[slot];
}

// 0x020ba4e0
char *TextSlot_Lookup(int i) {
    return TextSlot_Get(i);
}

// 0x020ba4ec
char *TextSlot_Get(int i) {
    return (char *)&g_GameData->names + (0x260 + i * 32);  // names.texts[i]
}

// 0x020ba510
void EntityName_Set(int slot, const char *name) {
    EntityName_Clear(slot);
    EntityName_Copy(slot, name);
}

// 0x020ba530
void EntityName_Clear(int slot) {
    MIi_CpuClear32(0, EntityName_Slot(slot), 0x10);
}

// 0x020ba54c
void EntityName_Copy(int slot, const char *name) {
    strncpy(EntityName_Slot(slot), name, 0xF);
}

// 0x020ba568
void TextSlot_Set(int i, const char *text) {
    TextSlot_Clear(i);
    TextSlot_Write(i, text);
}

// 0x020ba588
void TextSlot_Clear(int i) {
    MIi_CpuClear32(0, TextSlot_Get(i), 0x20);
}

// 0x020ba5a4
void TextSlot_Write(int i, const char *text) {
    strncpy(TextSlot_Get(i), text, 0x1F);
}

// 0x020ba5c0
void TextSlot_Reset(int i) {
    TextSlot_Clear(i);
}

}  // extern "C"

/* Slot in GameData::names of an entity with a player-given name, -1 otherwise. */
// 0x020ba5cc
int Entity_GetNameSlot(int entity) {
    switch (entity) {
    case 0x113:
        return 0;
    case 0x114:
        return 2;
    case 0:
        return 1;
    case 1:
        return 3;
    case 0x34:
        return 4;
    case 0x35:
        return 5;
    case 0x36:
        return 6;
    case 0x37:
        return 7;
    case 0x38:
        return 8;
    case 0x39:
        return 9;
    case 0x3A:
        return 10;
    case 0x3B:
        return 11;
    case 0x3C:
        return 12;
    case 0x3D:
        return 13;
    case 0x3E:
        return 14;
    case 0x3F:
        return 15;
    case 0x40:
        return 16;
    case 0x41:
        return 17;
    case 0x42:
        return 18;
    case 0x43:
        return 19;
    case 0x44:
        return 20;
    case 0x45:
        return 21;
    case 0x46:
        return 22;
    case 0x47:
        return 23;
    case 0x48:
        return 24;
    case 0x49:
        return 25;
    case 0x4A:
        return 26;
    case 0x4B:
        return 27;
    case 0x4C:
        return 28;
    case 0x4D:
        return 29;
    case 0x4E:
        return 30;
    case 0x4F:
        return 31;
    case 0x50:
        return 32;
    case 0x51:
        return 33;
    case 0x52:
        return 34;
    }
    return -1;
}

extern "C" {

void _Z18Entity_GetNameSloti(void);  // Entity_GetNameSlot

/* Entity_GetName(int entity): player-given name, else the fixed name from cons_msg (0/11); unknown
 * entities get the fullwidth "??????" literal (a literal, not the extern: its address is loaded into r4
 * before the inline ConsMsg destructor, as in the ROM). */
}  // extern "C"
/* The file's first .data object, defined before the function so the shared .data section comes before
   the fallback string literal (section creation order, globals_data.md [DR3]). */
namespace dp_def {
extern "C" {
u32 data_0218a39c[] = {
    0xffff0000,
};
}
}  // namespace dp_def
// 0x020ba7c8
const char *Entity_GetName(int entity) {
    int slot = Entity_GetNameSlot(entity);
    if (slot != -1) {
        return EntityName_Get(slot);
    }
    ConsMsgObj msg;
    ConsMsg_LoadBlock(&msg, 0, 0xB);
    for (int i = 0; i < 0xEC; i++) {
        if (entity == s_EntityNameIds[i]) {
            return ConsMsg_Get(&msg, i);
        }
    }
    return "\x81H\x81H\x81H\x81H\x81H\x81H";
}
extern "C" {

}  // extern "C"

extern "C" {

// 0x020ba87c
int EntityName_GetItemName(s16 id) {
    Item item = {0, 0, 0};
    item.id = id;
    return Item_GetNameStr(&item);
}

// 0x020ba8a0
const char *EntityName_GetFishName(int index) {
    if (IsInRange(index, s_FishNameIndexFirst, s_FishNameIndexLast)) {
        ConsMsgObj msg;
        ConsMsg_LoadBlock(&msg, 0, 0xB);
        return ConsMsg_Get(&msg, index + 0xEC);
    }
    return s_EmptyCanNames[g_GameData->language - 1];
}

}  // extern "C"

// 0x020ba954
BOOL IsInRange(const int &v, const int &lo, const int &hi) {
    return lo <= v && v <= hi;
}

// 0x020ba974
void Entity_SetName(int entity, const char *name) {
    int slot = Entity_GetNameSlot(entity);
    if (slot == -1) {
        return;
    }
    EntityName_Set(slot, name);
}

extern "C" {

// 0x020ba998
void PlayerTitle_Format(char *buf) {
    int v = PlayerTitle_GetLevel();
    int lang;
    const char *a;
    ConsMsgObj msg;
    ConsMsg_LoadBlock(&msg, 0, 0xB);
    switch (v) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        lang = g_GameData->language;
        sprintf(buf, s_PlayerTitle_Format_1[lang - 1], ConsMsg_Get(&msg, v + 0x196));
        break;
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
        lang = g_GameData->language;
        sprintf(buf, s_PlayerTitle_Format_2[lang - 1], ConsMsg_Get(&msg, v + 0x196));
        break;
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
    case 30:
    case 31:
    case 32:
    case 33:
    case 34:
    case 35:
    case 36:
    case 37:
    case 38:
    case 39:
    case 40:
        lang = g_GameData->language;
        a = ConsMsg_Get(&msg, GameVar86_Get() + 0x126);
        sprintf(buf, s_PlayerTitle_Format_0[lang - 1], a, ConsMsg_Get(&msg, v + 0x196));
        break;
    }
}

// 0x020bab6c
void PlayerTitle_FormatLines(char *buf1, char *buf2) {
    int v = PlayerTitle_GetLevel();
    int lang;
    ConsMsgObj msg;
    ConsMsg_LoadBlock(&msg, 0, 0xB);
    switch (v) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        sprintf(buf1, s_PlayerTitle_FormatLines_2[g_GameData->language - 1]);
        lang = g_GameData->language;
        sprintf(buf2, s_PlayerTitle_FormatLines_3[lang - 1], ConsMsg_Get(&msg, v + 0x196));
        break;
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
        sprintf(buf1, s_PlayerTitle_FormatLines_4[g_GameData->language - 1]);
        lang = g_GameData->language;
        sprintf(buf2, s_PlayerTitle_FormatLines_5[lang - 1], ConsMsg_Get(&msg, v + 0x196));
        break;
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
    case 30:
    case 31:
    case 32:
    case 33:
    case 34:
    case 35:
    case 36:
    case 37:
    case 38:
    case 39:
    case 40:
        lang = g_GameData->language;
        sprintf(buf1, s_PlayerTitle_FormatLines_0[lang - 1], ConsMsg_Get(&msg, GameVar86_Get() + 0x126));
        lang = g_GameData->language;
        sprintf(buf2, s_PlayerTitle_FormatLines_1[lang - 1], ConsMsg_Get(&msg, v + 0x196));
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
void ConsMsg_Dtor(void);
void ConsMsg_DeletingDtor(void);
extern char s_Txt_EmptyCanNames_EN[];
extern char s_Txt_EmptyCanNames_FR[];
extern char s_Txt_EmptyCanNames_DE[];
extern char s_Txt_EmptyCanNames_IT[];
extern char s_Txt_EmptyCanNames_ES[];
extern char s_Txt_PlayerTitle_FormatLines_0[];
extern char s_Txt_PlayerTitle_FormatLines_1[];
extern char s_Txt_PlayerTitle_FormatLines_2[];
extern char s_Txt_PlayerTitle_FormatLines_3[];
extern char s_Txt_PlayerTitle_FormatLines_4[];
extern char s_Txt_PlayerTitle_FormatLines_5[];
extern char s_Txt_PlayerTitle_FormatLines_6[];
extern char s_Txt_PlayerTitle_FormatLines_7[];
extern char s_Txt_PlayerTitle_FormatLines_8[];
extern char s_Txt_PlayerTitle_FormatLines_9[];
extern char s_Txt_PlayerTitle_FormatLines_10[];
extern char s_Txt_PlayerTitle_FormatLines_11[];
extern char s_Txt_PlayerTitle_FormatLines_12[];
extern char s_Txt_PlayerTitle_FormatLines_13[];
extern char s_Txt_PlayerTitle_FormatLines_14[];
extern char s_Txt_PlayerTitle_FormatLines_15[];
extern char s_Txt_PlayerTitle_FormatLines_16[];
extern char s_Fmt_PlayerTitle_FormatLines_0[];
extern char s_Txt_PlayerTitle_FormatLines_17[];
extern char s_Txt_PlayerTitle_FormatLines_18[];
extern char s_Txt_PlayerTitle_FormatLines_19[];
extern char s_Txt_PlayerTitle_FormatLines_20[];
extern char s_Txt_PlayerTitle_FormatLines_21[];
extern char s_Txt_PlayerTitle_FormatLines_22[];
extern char s_Txt_PlayerTitle_FormatLines_23[];
extern char s_Txt_PlayerTitle_FormatLines_24[];
extern char s_Txt_PlayerTitle_FormatLines_25[];
extern char s_Txt_PlayerTitle_FormatLines_26[];
extern char s_Txt_PlayerTitle_FormatLines_27[];
extern char s_Txt_PlayerTitle_FormatLines_28[];
extern char s_Txt_PlayerTitle_FormatLines_29[];
extern char s_Txt_PlayerTitle_FormatLines_30[];
#pragma explicit_zero_data on
// farm animal ids 0x37..0x52, read by time_util_020badb8.cpp
int s_AnimalTextIdLast = 82;
int s_AnimalTextIdFirst[] = {
    55,  0,
};
// entity of each name string of cons_msg block 11; fish names follow from string 0xEC
int s_EntityNameIds[] = {
    0x002, 0x003, 0x004, 0x005, 0x006, 0x007, 0x008, 0x009, 0x00A, 0x00B, 0x00C, 0x00D, 0x00E, 0x00F,
    0x010, 0x011, 0x012, 0x013, 0x014, 0x015, 0x016, 0x017, 0x018, 0x019, 0x01A, 0x01B, 0x01C, 0x01D,
    0x01E, 0x01F, 0x020, 0x021, 0x022, 0x023, 0x024, 0x025, 0x026, 0x027, 0x028, 0x029, 0x02A, 0x02B,
    0x02C, 0x11A, 0x02D, 0x02E, 0x02F, 0x030, 0x031, 0x032, 0x033, 0x053, 0x054, 0x055, 0x056, 0x057,
    0x058, 0x059, 0x05A, 0x05B, 0x05C, 0x05D, 0x05E, 0x05F, 0x060, 0x061, 0x062, 0x063, 0x064, 0x065,
    0x066, 0x067, 0x068, 0x069, 0x06A, 0x06B, 0x06C, 0x06D, 0x06E, 0x06F, 0x070, 0x071, 0x072, 0x073,
    0x074, 0x075, 0x076, 0x077, 0x078, 0x079, 0x07A, 0x07B, 0x07C, 0x07D, 0x07E, 0x07F, 0x080, 0x081,
    0x082, 0x083, 0x084, 0x085, 0x086, 0x087, 0x088, 0x089, 0x08A, 0x08B, 0x08C, 0x08D, 0x08E, 0x08F,
    0x090, 0x091, 0x092, 0x093, 0x094, 0x095, 0x096, 0x097, 0x098, 0x099, 0x09A, 0x09B, 0x09C, 0x09D,
    0x09E, 0x09F, 0x0A0, 0x0A1, 0x0A2, 0x0A3, 0x0A4, 0x0A5, 0x0A6, 0x0A7, 0x0A8, 0x0A9, 0x0AA, 0x0AB,
    0x0AC, 0x0AD, 0x0AE, 0x0EB, 0x0EC, 0x0ED, 0x0EE, 0x0EF, 0x0F0, 0x0F1, 0x0F2, 0x0F3, 0x0F4, 0x0F5,
    0x0F6, 0x0F7, 0x0F8, 0x0F9, 0x0FA, 0x0FB, 0x0FC, 0x0FD, 0x0FE, 0x0FF, 0x100, 0x101, 0x102, 0x103,
    0x104, 0x105, 0x106, 0x107, 0x108, 0x109, 0x10A, 0x10B, 0x10C, 0x10D, 0x10E, 0x10F, 0x110, 0x111,
    0x112, 0x0C3, 0x0C4, 0x0C5, 0x0C6, 0x0C7, 0x0C8, 0x0C9, 0x0CA, 0x0CB, 0x0CC, 0x0CD, 0x0CE, 0x0CF,
    0x0D0, 0x0D1, 0x0D2, 0x0D3, 0x0D4, 0x0D5, 0x0D6, 0x0D7, 0x0D8, 0x0D9, 0x0DA, 0x0DB, 0x0DC, 0x0DD,
    0x0DE, 0x0DF, 0x0E0, 0x0E1, 0x0E2, 0x0E3, 0x0E4, 0x0E5, 0x0E6, 0x0E7, 0x0E8, 0x0E9, 0x0EA, 0x115,
    0x116, 0x117, 0x118, 0x119, 0x11B, 0x11C, 0x11D, 0x11E, 0x11F, 0x120, 0x121, 0x122,
};
const char *s_EmptyCanNames[] = {
    s_Txt_EmptyCanNames_EN, s_Txt_EmptyCanNames_FR, s_Txt_EmptyCanNames_DE, s_Txt_EmptyCanNames_IT,
    s_Txt_EmptyCanNames_ES,
};
int s_FishNameIndexFirst = 0;
int s_FishNameIndexLast = 57;
const char *s_PlayerTitle_Format_0[] = {
    s_Txt_PlayerTitle_FormatLines_0, s_Txt_PlayerTitle_FormatLines_1, s_Txt_PlayerTitle_FormatLines_2,
    s_Txt_PlayerTitle_FormatLines_3, s_Txt_PlayerTitle_FormatLines_4,
};
const char *s_PlayerTitle_Format_1[] = {
    s_Txt_PlayerTitle_FormatLines_5, s_Txt_PlayerTitle_FormatLines_6, s_Txt_PlayerTitle_FormatLines_7,
    s_Txt_PlayerTitle_FormatLines_8, s_Txt_PlayerTitle_FormatLines_9,
};
const char *s_PlayerTitle_Format_2[] = {
    s_Txt_PlayerTitle_FormatLines_10, s_Txt_PlayerTitle_FormatLines_11,
    s_Txt_PlayerTitle_FormatLines_12, s_Txt_PlayerTitle_FormatLines_13,
    s_Txt_PlayerTitle_FormatLines_14,
};
const char *s_PlayerTitle_FormatLines_0[] = {
     s_Txt_PlayerTitle_FormatLines_0,  s_Txt_PlayerTitle_FormatLines_1,
    s_Txt_PlayerTitle_FormatLines_15, s_Txt_PlayerTitle_FormatLines_16,
     s_Txt_PlayerTitle_FormatLines_4,
};
const char *s_PlayerTitle_FormatLines_1[] = {
    s_Fmt_PlayerTitle_FormatLines_0, s_Fmt_PlayerTitle_FormatLines_0, s_Fmt_PlayerTitle_FormatLines_0,
    s_Fmt_PlayerTitle_FormatLines_0, s_Fmt_PlayerTitle_FormatLines_0,
};
const char *s_PlayerTitle_FormatLines_2[] = {
    s_Txt_PlayerTitle_FormatLines_17, s_Txt_PlayerTitle_FormatLines_18,
    s_Txt_PlayerTitle_FormatLines_19, s_Txt_PlayerTitle_FormatLines_20,
    s_Txt_PlayerTitle_FormatLines_21,
};
const char *s_PlayerTitle_FormatLines_3[] = {
    s_Txt_PlayerTitle_FormatLines_22, s_Txt_PlayerTitle_FormatLines_23,
    s_Txt_PlayerTitle_FormatLines_22, s_Txt_PlayerTitle_FormatLines_24,
    s_Txt_PlayerTitle_FormatLines_25,
};
const char *s_PlayerTitle_FormatLines_4[] = {
    s_Txt_PlayerTitle_FormatLines_26, s_Txt_PlayerTitle_FormatLines_27,
    s_Txt_PlayerTitle_FormatLines_28, s_Txt_PlayerTitle_FormatLines_29,
    s_Txt_PlayerTitle_FormatLines_30,
};
const char *s_PlayerTitle_FormatLines_5[] = {
      s_Txt_PlayerTitle_FormatLines_22,   s_Txt_PlayerTitle_FormatLines_23,
      s_Txt_PlayerTitle_FormatLines_22,   s_Txt_PlayerTitle_FormatLines_24,
      s_Txt_PlayerTitle_FormatLines_25,                               NULL,
                                  NULL,         (const char *)ConsMsg_Dtor,
    (const char *)ConsMsg_DeletingDtor,
};
char s_Txt_EmptyCanNames_EN[] = "Empty Can";
char s_Txt_EmptyCanNames_FR[] = "Bo\xc6te vide";
char s_Txt_EmptyCanNames_DE[] = "Leere Dose";
char s_Txt_EmptyCanNames_IT[] = "Lattina vuota";
char s_Txt_EmptyCanNames_ES[] = "Lata vac\xc5" "a";
char s_Txt_PlayerTitle_FormatLines_0[] = "%s's Farm";
char s_Txt_PlayerTitle_FormatLines_1[] = "La ferme %s de";
char s_Txt_PlayerTitle_FormatLines_2[] = "Bauernhof %s von";
char s_Txt_PlayerTitle_FormatLines_3[] = "Fattoria %s di";
char s_Txt_PlayerTitle_FormatLines_4[] = "La granja de %s";
char s_Txt_PlayerTitle_FormatLines_5[] = "Learner Lv";
char s_Txt_PlayerTitle_FormatLines_6[] = "D\xc2" "butant n.";
char s_Txt_PlayerTitle_FormatLines_7[] = "Anf\xbfnger Lv";
char s_Txt_PlayerTitle_FormatLines_8[] = "Principiante Liv";
char s_Txt_PlayerTitle_FormatLines_9[] = "Alumno Nv";
char s_Txt_PlayerTitle_FormatLines_10[] = "Apprentice Lv";
char s_Txt_PlayerTitle_FormatLines_11[] = "Apprenti n.";
char s_Txt_PlayerTitle_FormatLines_12[] = "Lehrling Lv";
char s_Txt_PlayerTitle_FormatLines_13[] = "Apprendista Liv";
char s_Txt_PlayerTitle_FormatLines_14[] = "Aprendiz Nv";
char s_Txt_PlayerTitle_FormatLines_15[] = "Bauernhof%s von";
char s_Txt_PlayerTitle_FormatLines_16[] = "Fattoria%s di";
char s_Fmt_PlayerTitle_FormatLines_0[] = "%s";
char s_Txt_PlayerTitle_FormatLines_17[] = "Learner";
char s_Txt_PlayerTitle_FormatLines_18[] = "D\xc2" "butant";
char s_Txt_PlayerTitle_FormatLines_19[] = "Anf\xbfnger";
char s_Txt_PlayerTitle_FormatLines_20[] = "Principiante";
char s_Txt_PlayerTitle_FormatLines_21[] = "Alumno";
char s_Txt_PlayerTitle_FormatLines_22[] = "Lv %s";
char s_Txt_PlayerTitle_FormatLines_23[] = "n. %s";
char s_Txt_PlayerTitle_FormatLines_24[] = "Liv %s";
char s_Txt_PlayerTitle_FormatLines_25[] = "Nv %s";
char s_Txt_PlayerTitle_FormatLines_26[] = "Apprentice";
char s_Txt_PlayerTitle_FormatLines_27[] = "Apprenti";
char s_Txt_PlayerTitle_FormatLines_28[] = "Lehrling";
char s_Txt_PlayerTitle_FormatLines_29[] = "Apprendista";
char s_Txt_PlayerTitle_FormatLines_30[] = "Aprendiz";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
