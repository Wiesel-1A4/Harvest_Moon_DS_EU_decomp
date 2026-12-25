#ifndef GAME_MAP_ID_H
#define GAME_MAP_ID_H

/*
 * Map numbers (slots of map/map.bin, EntityPos::map). Named after the area tables of
 * src/map_area_020eb1c4.cpp and after who lives or works there according to the schedules
 * (src/npc_schedule/); the doors between them (s_MapWarps) agree. The purpose of MAP_VILLA_0D (a room
 * of the villa), MAP_2F (off the mountain path) and MAP_37 (off the farm) is not known yet.
 */
enum MapId {
    MAP_NONE = -1,                /* away: on no map */

    /* outside */
    MAP_VILLA_FRONT = 0x00,
    MAP_FARM = 0x01,
    MAP_VILLAGE = 0x02,
    MAP_BEACH_ROAD = 0x03,
    MAP_BEACH = 0x04,
    MAP_BOAT_LANDING = 0x05,
    MAP_LAKE = 0x06,
    MAP_MOUNTAIN_PATH = 0x07,
    MAP_VESTA_FARM = 0x08,
    MAP_FOREST = 0x09,

    /* Romana's villa */
    MAP_VILLA_HALL = 0x0A,
    MAP_ROMANA_ROOM = 0x0B,
    MAP_SEBASTIAN_ROOM = 0x0C,
    MAP_VILLA_0D = 0x0D,
    MAP_VILLA_UPSTAIRS = 0x0E,
    MAP_LUMINA_ROOM = 0x0F,

    /* houses of the valley */
    MAP_WITCH_PRINCESS_HOUSE = 0x10,
    MAP_WALLY_HOUSE = 0x11,
    MAP_WALLY_HOUSE_BEDROOM = 0x12,
    MAP_GRANT_HOUSE = 0x13,
    MAP_GRANT_HOUSE_BEDROOM = 0x14,
    MAP_DR_HARDY_HOUSE = 0x15,
    MAP_BLUE_BAR = 0x16,
    MAP_GRIFFIN_ROOM = 0x17,
    MAP_MUFFY_ROOM = 0x18,
    MAP_INN = 0x19,
    MAP_RUBY_ROOM = 0x1A,
    MAP_INN_KITCHEN = 0x1B,
    MAP_INN_UPSTAIRS = 0x1C,      /* to the rooms of Nami and Rock and to the guest rooms */
    MAP_INN_GUEST_HALL = 0x1D,
    MAP_NAMI_ROOM = 0x1E,
    MAP_ROCK_ROOM = 0x1F,
    MAP_INN_MEN_ROOM = 0x20,      /* guests from Mineral Town: Cliff, Dr. Trent, Gray, Kai, Rick */
    MAP_INN_WOMEN_ROOM = 0x21,    /* guests from Mineral Town: Elli, Popuri, Ann, Karen */
    MAP_FIREWORKS_HOUSE = 0x22,   /* Kassey and Patrick */
    MAP_CODY_HOUSE = 0x23,
    MAP_DARYL_HOUSE = 0x24,
    MAP_DARYL_CELLAR = 0x25,
    MAP_GUSTAFA_HOUSE = 0x26,
    MAP_VESTA_HOUSE = 0x27,
    MAP_CELIA_ROOM = 0x28,
    MAP_VESTA_SHOP = 0x29,
    MAP_GALEN_HOUSE = 0x2A,
    MAP_BARNEY_HOUSE = 0x2B,      /* Barney and Mimi */
    MAP_CARTER_TENT = 0x2C,
    MAP_SPRITE_TREE = 0x2D,
    MAP_SPRITE_CASINO = 0x2E,
    MAP_2F = 0x2F,

    /* the farm */
    MAP_HOME = 0x30,              /* filled with 0x4A..0x4C by the size of the house */
    MAP_HOME_BASEMENT_1 = 0x31,
    MAP_HOME_BASEMENT_2 = 0x32,
    MAP_HOME_BASEMENT_3 = 0x33,
    MAP_TAKAKURA_HOUSE = 0x34,
    MAP_MUSHROOM_HOUSE = 0x35,
    MAP_FOOD_STORAGE = 0x36,
    MAP_37 = 0x37,
    MAP_COTTAGE = 0x38,

    /* the mines (0x39..0x40) */
    MAP_EXCAVATION_SITE = 0x39,   /* Flora and Carter work here; the ways down to the four mines */
    MAP_MINE_FLOOR_FIRST = 0x3A,
    MAP_KEIRA_ROOM = 0x40,

    /* barns and chicken coops (GameData::farmBuildings) */
    MAP_FARM_BUILDING_FIRST = 0x41,
    MAP_FARM_BUILDING_LAST = 0x47,

    /* the three sizes of the player's house, copied to MAP_HOME */
    MAP_HOME_SMALL = 0x4A,
    MAP_HOME_MIDDLE = 0x4B,
    MAP_HOME_LARGE = 0x4C
};

#endif
