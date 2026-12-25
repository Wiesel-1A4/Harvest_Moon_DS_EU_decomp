#ifndef GAME_NPC_H
#define GAME_NPC_H

#include "game/GameData.h"

/*
 * Handle to a human NPC's relationship record (GameData::npc[id - 1], entity ids 1..0x33).
 * Usually built on the stack (`NpcRef ref(id); ref.GetFriendship()`).
 */
struct NpcRef {
    int id;

    NpcRef(int id);
    u8 GetBirthday();
    u8 GetFriendship();
    int GetAffection();  /* 0..65535 (callers compare it signed) */
    bool GetFlag0();
    bool GetFlag1();
    bool GetFlag2();
    u8 GetCounter();
    bool GetDailyFlag();
    void SetFriendship(int value);
    u8 AddFriendship(int amount);
    void SetAffection(int value);
    int AddAffection(int amount);
    void SetFlags(int, int b);
    void SetFlag2(int value);
    void ClearDailyFlag();
};

/*
 * Entity ids of the player, the child and the villagers (names: cons_msg group 0 block 11 via
 * s_EntityNameIds). Other ranges: 0x34..0x36 pets, 0x37..0x52 farm animals, 0x53..0xA6 Harvest
 * Sprites (7 teams of 12), 0xA7..0xAE Guts .. Baby, 0xAF..0xB2 wild animals, 0xB3..0xC2 mine
 * creatures (FieldScene_GetEntity). Not used by the matched code
 * (which spells the numbers); for new code.
 */
enum EntityId {
    ENTITY_PLAYER = 0x00, ENTITY_CHILD = 0x01,
    ENTITY_CELIA = 0x02, ENTITY_MUFFY = 0x03, ENTITY_NAMI = 0x04, ENTITY_ROMANA = 0x05,
    ENTITY_SEBASTIAN = 0x06, ENTITY_LUMINA = 0x07, ENTITY_WALLY = 0x08, ENTITY_CHRIS = 0x09,
    ENTITY_GRANT = 0x0A, ENTITY_KATE = 0x0B, ENTITY_HUGH = 0x0C, ENTITY_CARTER = 0x0D,
    ENTITY_FLORA = 0x0E, ENTITY_VESTA = 0x0F, ENTITY_MARLIN = 0x10, ENTITY_RUBY = 0x11,
    ENTITY_ROCK = 0x12, ENTITY_DR_HARDY = 0x13, ENTITY_GALEN = 0x14, ENTITY_NINA = 0x15,
    ENTITY_DARYL = 0x16, ENTITY_CODY = 0x17, ENTITY_GUSTAFA = 0x18, ENTITY_GRIFFIN = 0x19,
    ENTITY_VAN = 0x1A, ENTITY_KASSEY = 0x1B, ENTITY_PATRICK = 0x1C, ENTITY_MURREY = 0x1D,
    ENTITY_TAKAKURA = 0x1E, ENTITY_MUKUMUKU = 0x1F, ENTITY_DANIEL = 0x20, ENTITY_BARNEY = 0x21,
    ENTITY_MIMI = 0x22, ENTITY_POPURI = 0x23, ENTITY_ANN = 0x24, ENTITY_KAREN = 0x25,
    ENTITY_ELLI = 0x26, ENTITY_MARY = 0x27, ENTITY_KAI = 0x28, ENTITY_CLIFF = 0x29,
    ENTITY_RICK = 0x2A, ENTITY_DR_TRENT = 0x2B, ENTITY_GRAY = 0x2C, ENTITY_HARVEST_GODDESS = 0x2D,
    ENTITY_THOMAS = 0x2E, ENTITY_GOTZ = 0x2F, ENTITY_GOURMET = 0x30, ENTITY_LEIA = 0x31,
    ENTITY_KEIRA = 0x32, ENTITY_WITCH_PRINCESS = 0x33,
    ENTITY_NPC_END = 0x34,     /* end of the HumanNpc ids (every HumanNpcList loop stops here) */
    ENTITY_POS_COUNT = 0xC3,   /* GameData::entityPos size */
    ENTITY_NONE = 0xC4         /* "no character" in the talk window */
};

/* Entity is one of the 14 marriage candidates (Celia..Flora, Popuri..Mary, Goddess, Leia, Keira, WP). */
bool IsBachelorette(int entity);

/*
 * Entity ids: 0 player, 1 child, 0x02-0x33 villagers, 0x37-0x52 farm animals, 0x53.. sprites etc.
 * Index into per-character tables (birthdays s_CharBirthdays ...): entity - 2 for 0x02..0x33,
 * -1 if none (0x0209D6E0).
 */
int Entity_ToCharIndex(int entity);

/* Slot in GameData::names of an entity with a player-given name, -1 otherwise (0x020BA5CC). */
int Entity_GetNameSlot(int entity);
/* Player-given name, else the fixed name from cons_msg group 0 block 11 (0x020BA7C8). */
const char *Entity_GetName(int entity);
/* Sets a player-given name (at most 15 chars); ignored for other entities (0x020BA974). */
void Entity_SetName(int entity, const char *name);

/* Birthday as day of year (season*30 + day), 0xFF if unknown (0x0209DDE8). */
u8 Entity_GetBirthday(int entity);

#endif
