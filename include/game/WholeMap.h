#ifndef GAME_WHOLEMAP_H
#define GAME_WHOLEMAP_H

#include "types.h"
#include "game/MenuTab.h"
#include "game/StorageMenu.h"

/*
 * Area of the whole map (s_WholeMapAreas, 0x2B records): touch rectangle on the map picture
 * (pixels, drawn 0x20 pixels right of the screen origin), the part of map `map` it covers
 * (in units of 8 position units), and the script arguments used to warp there.
 */
struct WholeMapArea {
    u8 x;          /* 0x0: touch rectangle / marker position (pixels, + 0x20) */
    u8 y;          /* 0x1 */
    u8 w;          /* 0x2 */
    u8 h;          /* 0x3 */
    u8 mapX;       /* 0x4: covered part of the map (x 8) */
    u8 mapY;       /* 0x5 */
    u8 mapW;       /* 0x6 */
    u8 mapH;       /* 0x7 */
    s16 warpX;     /* 0x8: passed to ScriptMgr_RunScript */
    s16 warpY;     /* 0xA */
    int map;       /* 0xC: map id */
};

#define WHOLEMAP_NUM_AREAS 0x2B

/* Marker position of a map without an area (s_WholeMapPoints, 0x3D records). */
struct WholeMapPoint {
    u8 x;          /* 0x0: pixels */
    u8 y;          /* 0x1 */
    s16 map;       /* 0x2: map id */
};

#define WHOLEMAP_NUM_POINTS 0x3D

/*
 * State 3: the whole map (pause-menu tab screen, derived from MenuTabState; ctor
 * WholeMap_Construct, vtable vtbl_WholeMap = {D1 WholeMap_Dtor, D0 WholeMap_Delete, Update
 * WholeMap_Update, Draw WholeMap_Draw, State_DefaultDrawMain, WholeMap_Load, WholeMap_ChangeState, State
 * defaults, MenuState_OnMessage}).
 */
struct WholeMapState : MenuTabState {
    int selected;              /* 0x2584: touched area (s_WholeMapAreas index), -1 = none */
    IconSpriteView marker;        /* 0x2588: player position marker */
    ArrU16Buf<768> bg1;        /* 0x25A4: BG1 screen (from s_BuildPlacement_Construct_FR) */
    ArrU16Buf<768> bg2;        /* 0x2BB4: BG2 screen (from s_WholeMap_Construct_1, event marks) */
};

#define WHOLEMAP_ASSERT_OFFSET(field, off) \
    typedef char __check_WholeMapState_##field[((unsigned long)&((WholeMapState *)0)->field == (off)) ? 1 : -1]
WHOLEMAP_ASSERT_OFFSET(selected, 0x2584);
WHOLEMAP_ASSERT_OFFSET(marker, 0x2588);
WHOLEMAP_ASSERT_OFFSET(bg1, 0x25A4);
WHOLEMAP_ASSERT_OFFSET(bg2, 0x2BB4);

#endif
