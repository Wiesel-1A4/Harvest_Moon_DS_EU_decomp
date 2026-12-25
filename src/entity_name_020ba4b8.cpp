#include "game/GameData.h"
#include "game/npc.h"
#include "game/cons_msg.h"

/*
 * Entity names: player-given names (GameData::names, see EntityNames) and the fixed names from
 * cons_msg group 0 block 11 (string i belongs to entity tbl_EntityNameIds[i], s_EntityNameIds).
 */

extern "C" {

extern const int s_EntityNameIds[];          /* tbl_EntityNameIds: 236 entity ids */
extern const char *const data_0218a75c[];  /* per language (1..5) */
extern const int data_0218a770;
extern const int data_0218a774;
extern const char *const data_0218a778[];  /* per language: sprintf formats */
extern const char *const data_0218a78c[];
extern const char *const data_0218a7a0[];
extern const char *const data_0218a7b4[];
extern const char *const data_0218a7c8[];
extern const char *const data_0218a7dc[];
extern const char *const data_0218a7f0[];
extern const char *const data_0218a804[];
extern const char *const data_0218a818[];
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
    if (IsInRange(index, data_0218a770, data_0218a774)) {
        ConsMsgObj msg;
        ConsMsg_LoadBlock(&msg, 0, 0xB);
        return ConsMsg_Get(&msg, index + 0xEC);
    }
    return data_0218a75c[g_GameData->language - 1];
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
        sprintf(buf, data_0218a78c[lang - 1], ConsMsg_Get(&msg, v + 0x196));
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
        sprintf(buf, data_0218a7a0[lang - 1], ConsMsg_Get(&msg, v + 0x196));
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
        sprintf(buf, data_0218a778[lang - 1], a, ConsMsg_Get(&msg, v + 0x196));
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
        sprintf(buf1, data_0218a7dc[g_GameData->language - 1]);
        lang = g_GameData->language;
        sprintf(buf2, data_0218a7f0[lang - 1], ConsMsg_Get(&msg, v + 0x196));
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
        sprintf(buf1, data_0218a804[g_GameData->language - 1]);
        lang = g_GameData->language;
        sprintf(buf2, data_0218a818[lang - 1], ConsMsg_Get(&msg, v + 0x196));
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
        sprintf(buf1, data_0218a7b4[lang - 1], ConsMsg_Get(&msg, GameVar86_Get() + 0x126));
        lang = g_GameData->language;
        sprintf(buf2, data_0218a7c8[lang - 1], ConsMsg_Get(&msg, v + 0x196));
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
extern char data_0218a84c[];
extern char data_0218a858[];
extern char data_0218a864[];
extern char data_0218a870[];
extern char data_0218a880[];
extern char data_0218a88c[];
extern char data_0218a898[];
extern char data_0218a8a8[];
extern char data_0218a8bc[];
extern char data_0218a8cc[];
extern char data_0218a8dc[];
extern char data_0218a8e8[];
extern char data_0218a8f4[];
extern char data_0218a900[];
extern char data_0218a914[];
extern char data_0218a920[];
extern char data_0218a930[];
extern char data_0218a93c[];
extern char data_0218a948[];
extern char data_0218a958[];
extern char data_0218a964[];
extern char data_0218a974[];
extern char data_0218a984[];
extern char data_0218a988[];
extern char data_0218a990[];
extern char data_0218a99c[];
extern char data_0218a9a8[];
extern char data_0218a9b8[];
extern char data_0218a9c0[];
extern char data_0218a9c8[];
extern char data_0218a9d0[];
extern char data_0218a9d8[];
extern char data_0218a9e0[];
extern char data_0218a9ec[];
extern char data_0218a9f8[];
extern char data_0218aa04[];
extern char data_0218aa10[];
#pragma explicit_zero_data on
u32 data_0218a3a0[] = {
    0x00000052,
};
u32 data_0218a3a4[] = {
    0x00000037, 0x00000000,
};
u32 s_EntityNameIds[] = {
    0x00000002, 0x00000003, 0x00000004, 0x00000005, 0x00000006, 0x00000007, 0x00000008, 0x00000009,
    0x0000000a, 0x0000000b, 0x0000000c, 0x0000000d, 0x0000000e, 0x0000000f, 0x00000010, 0x00000011,
    0x00000012, 0x00000013, 0x00000014, 0x00000015, 0x00000016, 0x00000017, 0x00000018, 0x00000019,
    0x0000001a, 0x0000001b, 0x0000001c, 0x0000001d, 0x0000001e, 0x0000001f, 0x00000020, 0x00000021,
    0x00000022, 0x00000023, 0x00000024, 0x00000025, 0x00000026, 0x00000027, 0x00000028, 0x00000029,
    0x0000002a, 0x0000002b, 0x0000002c, 0x0000011a, 0x0000002d, 0x0000002e, 0x0000002f, 0x00000030,
    0x00000031, 0x00000032, 0x00000033, 0x00000053, 0x00000054, 0x00000055, 0x00000056, 0x00000057,
    0x00000058, 0x00000059, 0x0000005a, 0x0000005b, 0x0000005c, 0x0000005d, 0x0000005e, 0x0000005f,
    0x00000060, 0x00000061, 0x00000062, 0x00000063, 0x00000064, 0x00000065, 0x00000066, 0x00000067,
    0x00000068, 0x00000069, 0x0000006a, 0x0000006b, 0x0000006c, 0x0000006d, 0x0000006e, 0x0000006f,
    0x00000070, 0x00000071, 0x00000072, 0x00000073, 0x00000074, 0x00000075, 0x00000076, 0x00000077,
    0x00000078, 0x00000079, 0x0000007a, 0x0000007b, 0x0000007c, 0x0000007d, 0x0000007e, 0x0000007f,
    0x00000080, 0x00000081, 0x00000082, 0x00000083, 0x00000084, 0x00000085, 0x00000086, 0x00000087,
    0x00000088, 0x00000089, 0x0000008a, 0x0000008b, 0x0000008c, 0x0000008d, 0x0000008e, 0x0000008f,
    0x00000090, 0x00000091, 0x00000092, 0x00000093, 0x00000094, 0x00000095, 0x00000096, 0x00000097,
    0x00000098, 0x00000099, 0x0000009a, 0x0000009b, 0x0000009c, 0x0000009d, 0x0000009e, 0x0000009f,
    0x000000a0, 0x000000a1, 0x000000a2, 0x000000a3, 0x000000a4, 0x000000a5, 0x000000a6, 0x000000a7,
    0x000000a8, 0x000000a9, 0x000000aa, 0x000000ab, 0x000000ac, 0x000000ad, 0x000000ae, 0x000000eb,
    0x000000ec, 0x000000ed, 0x000000ee, 0x000000ef, 0x000000f0, 0x000000f1, 0x000000f2, 0x000000f3,
    0x000000f4, 0x000000f5, 0x000000f6, 0x000000f7, 0x000000f8, 0x000000f9, 0x000000fa, 0x000000fb,
    0x000000fc, 0x000000fd, 0x000000fe, 0x000000ff, 0x00000100, 0x00000101, 0x00000102, 0x00000103,
    0x00000104, 0x00000105, 0x00000106, 0x00000107, 0x00000108, 0x00000109, 0x0000010a, 0x0000010b,
    0x0000010c, 0x0000010d, 0x0000010e, 0x0000010f, 0x00000110, 0x00000111, 0x00000112, 0x000000c3,
    0x000000c4, 0x000000c5, 0x000000c6, 0x000000c7, 0x000000c8, 0x000000c9, 0x000000ca, 0x000000cb,
    0x000000cc, 0x000000cd, 0x000000ce, 0x000000cf, 0x000000d0, 0x000000d1, 0x000000d2, 0x000000d3,
    0x000000d4, 0x000000d5, 0x000000d6, 0x000000d7, 0x000000d8, 0x000000d9, 0x000000da, 0x000000db,
    0x000000dc, 0x000000dd, 0x000000de, 0x000000df, 0x000000e0, 0x000000e1, 0x000000e2, 0x000000e3,
    0x000000e4, 0x000000e5, 0x000000e6, 0x000000e7, 0x000000e8, 0x000000e9, 0x000000ea, 0x00000115,
    0x00000116, 0x00000117, 0x00000118, 0x00000119, 0x0000011b, 0x0000011c, 0x0000011d, 0x0000011e,
    0x0000011f, 0x00000120, 0x00000121, 0x00000122,
};
void *data_0218a75c[] = {
    (void *)data_0218a84c, (void *)data_0218a858, (void *)data_0218a864,
    (void *)data_0218a870, (void *)data_0218a880,
};
u32 data_0218a770[] = {
    0x00000000,
};
u32 data_0218a774[] = {
    0x00000039,
};
void *data_0218a778[] = {
    (void *)data_0218a88c, (void *)data_0218a898, (void *)data_0218a8a8,
    (void *)data_0218a8bc, (void *)data_0218a8cc,
};
void *data_0218a78c[] = {
    (void *)data_0218a8dc, (void *)data_0218a8e8, (void *)data_0218a8f4,
    (void *)data_0218a900, (void *)data_0218a914,
};
void *data_0218a7a0[] = {
    (void *)data_0218a920, (void *)data_0218a930, (void *)data_0218a93c,
    (void *)data_0218a948, (void *)data_0218a958,
};
void *data_0218a7b4[] = {
    (void *)data_0218a88c, (void *)data_0218a898, (void *)data_0218a964,
    (void *)data_0218a974, (void *)data_0218a8cc,
};
void *data_0218a7c8[] = {
    (void *)data_0218a984, (void *)data_0218a984, (void *)data_0218a984,
    (void *)data_0218a984, (void *)data_0218a984,
};
void *data_0218a7dc[] = {
    (void *)data_0218a988, (void *)data_0218a990, (void *)data_0218a99c,
    (void *)data_0218a9a8, (void *)data_0218a9b8,
};
void *data_0218a7f0[] = {
    (void *)data_0218a9c0, (void *)data_0218a9c8, (void *)data_0218a9c0,
    (void *)data_0218a9d0, (void *)data_0218a9d8,
};
void *data_0218a804[] = {
    (void *)data_0218a9e0, (void *)data_0218a9ec, (void *)data_0218a9f8,
    (void *)data_0218aa04, (void *)data_0218aa10,
};
void *data_0218a818[] = {
    (void *)data_0218a9c0, (void *)data_0218a9c8, (void *)data_0218a9c0,
    (void *)data_0218a9d0, (void *)data_0218a9d8, NULL,
    NULL, (void *)ConsMsg_Dtor, (void *)ConsMsg_DeletingDtor,
};
char data_0218a84c[] = "Empty Can";
char data_0218a858[] = "Bo\xc6te vide";
char data_0218a864[] = "Leere Dose";
char data_0218a870[] = "Lattina vuota";
char data_0218a880[] = "Lata vac\xc5" "a";
char data_0218a88c[] = "%s's Farm";
char data_0218a898[] = "La ferme %s de";
char data_0218a8a8[] = "Bauernhof %s von";
char data_0218a8bc[] = "Fattoria %s di";
char data_0218a8cc[] = "La granja de %s";
char data_0218a8dc[] = "Learner Lv";
char data_0218a8e8[] = "D\xc2" "butant n.";
char data_0218a8f4[] = "Anf\xbfnger Lv";
char data_0218a900[] = "Principiante Liv";
char data_0218a914[] = "Alumno Nv";
char data_0218a920[] = "Apprentice Lv";
char data_0218a930[] = "Apprenti n.";
char data_0218a93c[] = "Lehrling Lv";
char data_0218a948[] = "Apprendista Liv";
char data_0218a958[] = "Aprendiz Nv";
char data_0218a964[] = "Bauernhof%s von";
char data_0218a974[] = "Fattoria%s di";
char data_0218a984[] = "%s";
char data_0218a988[] = "Learner";
char data_0218a990[] = "D\xc2" "butant";
char data_0218a99c[] = "Anf\xbfnger";
char data_0218a9a8[] = "Principiante";
char data_0218a9b8[] = "Alumno";
char data_0218a9c0[] = "Lv %s";
char data_0218a9c8[] = "n. %s";
char data_0218a9d0[] = "Liv %s";
char data_0218a9d8[] = "Nv %s";
char data_0218a9e0[] = "Apprentice";
char data_0218a9ec[] = "Apprenti";
char data_0218a9f8[] = "Lehrling";
char data_0218aa04[] = "Apprendista";
char data_0218aa10[] = "Aprendiz";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
