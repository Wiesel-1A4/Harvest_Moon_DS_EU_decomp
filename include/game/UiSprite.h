#ifndef GAME_UISPRITE_H
#define GAME_UISPRITE_H

#include "types.h"

/*
 * The real polymorphic sprite/button hierarchy behind the UiScreen.h views (UiDrawable,
 * IconSpriteView, ButtonSpriteView, UiButton, UiButtonY, IconButton, UiTouchArea), declared only so that
 * the files owning the vtables get them (and the this-adjusting thunks of the multiple-inheritance
 * buttons) emitted by the compiler [TH]. The code keeps using the UiScreen.h views.
 *
 * Every virtual function is declared `inline` and never defined (or has its key function defined
 * in the owning file), so including this header emits nothing: the bodies are extern "C"
 * functions with the mangled names, defined where the original has them. mwcc emits a TU's
 * vtables after all its other .data objects, in reverse declaration order of their classes
 * (keep the declaration order below), and the thunks after all functions.
 *
 * Vtables (src/ui_sprite_02018c90.cpp unless noted):
 *   UiSprite          0x021778BC  root: D1, D0, Draw
 *   UiOamSprite       0x021778A8  OAM sprite base (ctor 0x02018F58)
 *   UiCellSprite      0x02177894  cell-animation sprite base (ctor 0x02018FD0)
 *   ClosingFile       0x02177884  a file object that closes itself (D1/D0 in background_02005454)
 *   UiIconSprite      0x02177870  = IconSpriteView
 *   UiIconButtonBase  0x0217AFF0  (src/list_menu_02030aec.cpp, weak) UiIconSprite + UiTouchBase at +0x1C
 *   UiIconButton      0x02177844  = IconButton: UiIconButtonBase + its own D1/D0/VFunc10
 *   UiButtonSprite    0x02177830  = ButtonSpriteView / ButtonSpriteView
 *   UiTouchButton     0x02177804  = UiButton: UiButtonBase (UiButtonSprite + UiTouchBase at +0x30)
 *   UiTouchButtonUp   0x021777D8  = UiButtonY moving up while pressed (_ZTV15UiTouchButtonUp+0x8)
 *   UiTouchButtonDown 0x021777AC  = UiButtonY moving down while pressed (_ZTV17UiTouchButtonDown+0x8)
 *   UiTouchBase       0x021749EC  (src/map_area_view_02004070.cpp, not emitted here)
 *   UiButtonBase      0x021749C0  (src/map_area_view_02004070.cpp, not emitted here)
 */

class UiSprite {
public:
    inline virtual ~UiSprite();
    virtual void Draw();            /* slot 2: empty (key function, 0x02019144) */
    u8 m04[0x10];                   /* 0x04: UiPos */
};

class UiOamSprite : public UiSprite {
public:
    inline virtual ~UiOamSprite();
    u8 m14[0x8];                    /* 0x14: OAM attributes */
};

class UiCellSprite : public UiSprite {
public:
    inline virtual ~UiCellSprite();
    u8 m14[0x1C];                   /* 0x14: cell animation */
};

#include "game/ClosingFile.h"

class UiIconSprite : public UiOamSprite {
public:
    UiIconSprite();                 /* 0x02018914 (declared so that constructions of derived
                                       classes call it instead of emitting UiOamSprite's vtable) */
    inline virtual ~UiIconSprite();
    virtual void Draw();            /* key function 0x02019038 */
};

class UiTouchBase {
public:
    inline virtual ~UiTouchBase();
    u8 m04[0xC];
};

/* Base of UiIconButton (intermediate vtable 0x0217AFF0, weak copies in src/list_menu_02030aec.cpp
   and at 0x0217CF14; D1/D0 0x020319BC / 0x020319C0, thunks 0x020319D4 / 0x020319E4) [T3]. */
class UiIconButtonBase : public UiIconSprite, public UiTouchBase {
public:
    inline virtual ~UiIconButtonBase();
    inline virtual void Draw();     /* 0x02019080 */
    inline virtual BOOL Update();   /* slot 3, 0x02019064 */
    inline virtual void VFunc10();  /* slot 4: empty, 0x020190C0 */
};

class UiIconButton : public UiIconButtonBase {
public:
    inline virtual ~UiIconButton();
    virtual void VFunc10();         /* slot 4: pressed effect (key function 0x02018CE0) */
};

class UiButtonSprite : public UiCellSprite {
public:
    inline virtual ~UiButtonSprite();
    inline virtual void Draw();
};

class UiButtonBase : public UiButtonSprite, public UiTouchBase {
public:
    UiButtonBase();                 /* declared only: constructions of derived shadows call it
                                       instead of emitting the base vtables (unk_02020200) */
    inline virtual ~UiButtonBase();
    inline virtual void Draw();
    inline virtual BOOL Update();   /* slot 3 */
    virtual void VFunc10();         /* slot 4: pressed effect (key function 0x02004C78) */
};

class UiTouchButton : public UiButtonBase {
public:
    inline virtual ~UiTouchButton();
    virtual void VFunc10();         /* key function 0x02018E80 */
};

class UiTouchButtonUp : public UiTouchButton {
public:
    inline virtual ~UiTouchButtonUp();
    inline virtual BOOL Update();
    virtual void VFunc10();         /* key function 0x02018E98: 3 pixels up while pressed */
    int baseY;                      /* 0x40 */
};

class UiTouchButtonDown : public UiTouchButton {
public:
    inline virtual ~UiTouchButtonDown();
    inline virtual BOOL Update();
    virtual void VFunc10();         /* key function 0x02018EB4: 3 pixels down while pressed */
    int baseY;                      /* 0x40 */
};

typedef char __check_UiIconButton_size[(sizeof(UiIconButton) == 0x2C) ? 1 : -1];
typedef char __check_UiTouchButton_size[(sizeof(UiTouchButton) == 0x40) ? 1 : -1];
typedef char __check_UiTouchButtonUp_size[(sizeof(UiTouchButtonUp) == 0x44) ? 1 : -1];

#endif
