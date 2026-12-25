#include "game/StateMachine.h"
#include "game/UiSprite.h"
#include "game/PlacementNew.h"
#include "game/FieldScene.h"
#include "game/WindowModeMsg.h"

/*
 * State 4 of the state machine (constructor MapAreaView_Construct, vtable vtbl_MapAreaView = {D1
 * MapAreaView_Dtor, D0 MapAreaView_DeletingDtor, MapAreaView_Update, MapAreaView_Draw, State default,
 * MapAreaView_Load, MapAreaView_PostVBlank, MapAreaView_OnNewDay, MapAreaView_Vfunc20, MapAreaView_Vfunc24, FieldStateBase_OnMessage}).
 * Only the fields used by the decompiled functions are named.
 */
struct MapAreaView {
    void *vtable;            /* 0x0000 */
    int id;                  /* 0x0004: 4 */
    StateMachine *owner;     /* 0x0008 */
    u8 unkC[0x1EA4];         /* 0x000C: object (ctor BottomWindow_Construct) */
    int unk1EB0;             /* 0x1EB0 */
    int unk1EB4;             /* 0x1EB4 */
    int unk1EB8;             /* 0x1EB8 */
    u8 unk1EBC;              /* 0x1EBC */
    u8 pad1EBD[3];
    u8 unk1EC0[4];           /* 0x1EC0: object (ctor _ZN3MapC1Ev) */
    int unk1EC4;             /* 0x1EC4 */
};

/* Object with vtable _ZTV12UiButtonBase+0x8 = {D1 _ZN12UiButtonBaseD1Ev, D0 _ZN12UiButtonBaseD0Ev, _ZN12UiButtonBase4DrawEv,
   _ZN12UiButtonBase6UpdateEv, _ZN12UiButtonBase7VFunc10Ev}. */
struct UiButtonBaseView {
    void *vtable;            /* 0x00 */
    int unk4;                /* 0x04: x (fx 24.8) */
    int unk8;                /* 0x08: y */
    u8 unkC[2];              /* 0x0C */
    u8 flags;                /* 0x0E: bit 0 set by UiPos_SetShown */
    u8 unkF[5];              /* 0x0F */
    void *unk14;             /* 0x14 */
    u8 unk18[0x18];          /* 0x18 */
    u8 unk30[4];             /* 0x30: object */
};

class UiButtonBaseViewV {
public:
    virtual ~UiButtonBaseViewV();
    virtual void vfunc08();
    virtual void vfunc0C();
    virtual void vfunc10();
};

/* The buttons of the view (UiButtonBase objects at 0x1DB0, 0x1DF0, 0x1E20, 0x1E50, 0x1E80; their
   UiPos at +4) and the map at 0x1EC0. */
#define MAV_BUTTON(self, off) ((UiButtonBaseViewV *)((u8 *)(self) + (off)))
#define MAV_POS(self, off) ((UiButtonBaseView *)((u8 *)(self) + (off)))
#define MAV_MAP(self) ((Map *)(self)->unk1EC0)

extern "C" {

struct MavArrowPos {
    u8 x;
    u8 y;
};
extern const MavArrowPos s_MapAreaView_Update_0[];
extern char vtbl_State[];
extern char vtbl_TouchRect[];
extern char vtbl_MapAreaView[];
extern void *vtbl_BottomWindow[];
extern char vtbl_WindowModeMsg[];
extern void *vtbl_ConsObj[];
extern char _ZTV12UiButtonBase[];
extern char _ZTV12UiButtonBase[];
extern char _ZTV11UiTouchBase[];
extern char _ZTV13UiTouchButton[];
extern char _ZTV13UiTouchButton[];
extern char vtbl_FieldStateBase[];
extern char s_ArrowCells[];
extern char s_TabPalette[];
extern char s_BuildPlacement_Construct_FR[];
extern volatile u8 g_TouchFlags;
extern u16 g_TouchY;
extern u16 g_TouchX;
extern char g_MapIcons[];
extern char g_SubOamBuffer[];
extern char g_SpriteGfxCache[];
extern u8 g_SpriteMgr[];
extern char g_ObjCharSlotsSub[];
int StateMachine_ChangeState(StateMachine *self, int id, StateArg *arg, int arg4);
void State_Dtor(void *self);
int MapAreaView_MapIndex(int n);
const int *MinRef_Int(const int *a, const int *b);
const int *MaxRef_Int(const int *a, const int *b);
void UiPos_SetShown(UiButtonBaseView *self, BOOL b);
BOOL InRange_U16(const u16 *v, const u16 *min, const u16 *max);
void *_ZN12UiButtonBaseD0Ev(void *self);
void IArrayU16_DtorBody(void *self);
void SizeBase_Dtor(void *self);
void *_ZN12UiButtonBaseD1Ev(void *self);
void TouchArea_UpdateAt(void *self, int x, int y);
void UiButtonSprite_ConstructAt(void);
void UiButtonSprite_ConstructAt2(void);
void CellSprite_SetAnimation(void);
void CellSprite_LoadCells(void);
void BottomWindow_Construct(void);
void BottomWindow_DestroyMode(void *self);
BOOL BottomWindow_Update(void *self);
void BottomWindow_Draw(void *self);
void BottomWindow_LoadScreen(void *self);
void BottomWindow_ModeVfunc14(void *self);
void Oam_SetDefaultAffine(void *oam);
void ConsObj_Construct(void);
void ConsObj_Free(void *self);
void ConsObj_Load(void);
Item *Player_GetTool(void);
Item *Player_GetAccessory(void);
void Field_AttachMap(void);
void Field_DetachMap(int);
void Fade_Start(int a0, int a1, int a2);
int Fade_IsActive(int);
void _ZdlPv(void *p);
void Pal_LoadObj(void);
void Tint_SetSubEnabled(int);
void Sound_PlaySeq(int seq, int a1);
void MapIcons_Draw(void *self, void *map);
void MapIcons_SetSubMap(void);
void MapIcons_ClearSubMap(void *p);
void FarmAnimal_ListDraw(void *self, void *map);
void FarmAnimal_ListLoadGfx(void);
void FarmAnimal_ListResetShown(void *p);
BOOL FarmAnimal_ListSelectAt(void *list, s16 x, s16 y);
void FarmAnimal_ListSendSelected(void *list, s16 x, s16 y);
void FarmAnimal_ListClearSelection(void *);
void SpriteWork_LoadGfx(void);
void SpriteWork_Draw(void *self, void *map);
void SpriteWork_ResetShown(void *p);
void Fatigue_Add(int n);
void Fishing_InitAt(void *self, void *map, int x, int y);
void Fishing_Draw(void *self);
void _ZN3MapC1Ev(void);
void _ZN3MapD1Ev(void *map);
void Map_Update(void *map);
void Map_UploadBg(void *self);
void Map_Load(void *self, int, int);
void Map_CenterOn(void *self, int, int);
void Map_StartWeather(void *self);
void Map_DrawObjects(void *map);
void HumanNpcList_CheckOnMap(void);
void HumanNpcList_ResetShown(void *p);
void HumanNpcList_Draw(void *self, void *map);
void Pets_Draw(void *self, void *map);
void Pets_CheckOnMap(void);
void Pets_ResetShown(void *p);
BOOL Pets_FindNear(void *self, int map, int x, int y);
void Pets_SendSelectedTo(void *self, int x, int y);
BOOL Player_TryPickUp(void *self, int map, int x, int y);
void Player_LoadHeldItemGfxSub(void);
void PlayerEvent_Nop(void *p);
void Prowler_LoadGfx(void);
void Prowler_ResetShown(void *p);
void WildAnimalList_Spawn(void);
void WildAnimalList_ResetShown(void *p);
void WildAnimalList_Draw(void *self, void *map);
void ObjCharSlots_Init(void);
void SpriteGfxCache_ReleaseScreen(void *, int);
void SpriteMgr_SetScroll(void *mgr, int x, int y);
void SpriteMgr_Add(void *, int, int, void *, int);
void SpriteMgr_Flush(void *mgr);
void SpritePal_LoadFieldPalettes(void);
void SpriteAnim_TickLoop(void **p);
void ObjGfx_LoadCommon(void);
BOOL ScriptRunner_IsRunning(ScriptRunner *self);
void GXS_SetGraphicsMode(void);

}  // extern "C"
/* The first object of the TU's .data (0x02174900), defined before the functions so the shared .data
   section starts with it; MapAreaView_Update's statics follow at +0x10 (globals_data.md [DR3]). */
namespace dp_head {
extern "C" {
u32 data_02174900[] = {0xffff0000, 0, 2, 4};
}
}  // namespace dp_head
extern "C" {
namespace constgd {
extern "C" GameData *const g_GameData;
}

/* FieldScene pointer after the map (MapAreaView+0x4470). */
#define MAV_SCENE(self) (*(FieldScene **)((u8 *)(self) + 0x4470))

/* Inlined destructor chain of state 4: saves the view position, members, field-state base, State. */
static inline void MapAreaView_Destroy(MapAreaView *self) {
    self->vtable = vtbl_MapAreaView;
    /* `v` declared before `pos` but assigned after it: pos is coloured first (ROM pos r5 / v r6) */
    int v;
    S16Pos *pos = g_GameData->unk7818;
    v = self->unk1EB4 >> 8;
    pos[MapAreaView_MapIndex(self->unk1EB0)].x = v;
    v = self->unk1EB8 >> 8;
    pos[MapAreaView_MapIndex(self->unk1EB0)].y = v;
    FarmAnimal_ListResetShown(MAV_SCENE(self)->animals);
    HumanNpcList_ResetShown(&MAV_SCENE(self)->npcs);
    WildAnimalList_ResetShown(MAV_SCENE(self)->ents35EC);
    SpriteWork_ResetShown(&MAV_SCENE(self)->workers);
    Prowler_ResetShown(MAV_SCENE(self)->ent35F4);
    Pets_ResetShown(MAV_SCENE(self)->ent34);
    PlayerEvent_Nop(MAV_SCENE(self)->player);
    MapIcons_ClearSubMap(g_MapIcons);
    Tint_SetSubEnabled(0);
    Field_DetachMap(0);
    SpriteGfxCache_ReleaseScreen(g_SpriteGfxCache, 0);
    _ZN3MapD1Ev(self->unk1EC0);
    *(void **)((u8 *)self + 0x1DA4) = vtbl_ConsObj;
    ConsObj_Free(&((u8 *)self)[0x1DA4]);  /* another spelling than the store: not CSE'd */
    self->vtable = vtbl_FieldStateBase;
    BottomWindow_ChangeMode((BottomWindow *)self->unkC, 0, WindowNoneMsg());
    *(void **)self->unkC = vtbl_BottomWindow;
    BottomWindow_DestroyMode(self->unkC);
    IArrayU16_DtorBody((u8 *)self + 0x24);
    SizeBase_Dtor((u8 *)self + 0x18);
    State_Dtor(self);
}

/* Index into GameData::unk7818 (9 x {s16 x, s16 y}) for `n`. */
// 0x02004070
int MapAreaView_MapIndex(int n) {
    switch (n) {
    case 0:
        return 0;
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
        return 3;
    case 4:
        return 4;
    case 6:
        return 5;
    case 7:
        return 6;
    case 8:
        return 7;
    case 9:
        return 8;
    }
    return 1;
}

}  // extern "C"

/* Typed prototypes of the callees (the asm blocks of this file keep the void declarations). */
namespace mavc {
extern "C" void BottomWindow_Construct(void *self);
extern "C" void ConsObj_Construct(void *self);
extern "C" void UiButtonSprite_ConstructAt(void *self, int a1, int a2, int a3, int x, int y);
extern "C" void UiButtonSprite_ConstructAt2(void *self, int a1, int a2, int a3, int x, int y);
extern "C" void _ZN3MapC1Ev(void *self);
extern "C" void GXS_SetGraphicsMode(int mode);
extern "C" void ObjGfx_LoadCommon(int a);
extern "C" void SpritePal_LoadFieldPalettes(int a);
extern "C" void ObjCharSlots_Init(void *a, int b, int c);
extern "C" void ConsObj_Load(void *self, int index, int tileSlot, int palSlot, int mainScreen);
extern "C" void CellSprite_LoadCells(void *self, void *res, int a2);
extern "C" void CellSprite_SetAnimation(void *self, void *cells, int a2, int a3);
extern "C" void Pal_LoadObj(const void *src, u32 offset, u32 size, int mainScreen);
extern "C" void Field_AttachMap(void *map, int a);
extern "C" void FarmAnimal_ListLoadGfx(void *list, void *map, int a, void *scene);
extern "C" void HumanNpcList_CheckOnMap(void *list, void *map, int a);
extern "C" void WildAnimalList_Spawn(void *p, void *scene, int a);
extern "C" void SpriteWork_LoadGfx(void *p, void *scene, int a);
extern "C" void Prowler_LoadGfx(void *p, void *scene, int a);
extern "C" void Pets_CheckOnMap(void *p, void *map, int a);
extern "C" void Player_LoadHeldItemGfxSub(void *player);
extern "C" void MapIcons_SetSubMap(void *p, void *map);
extern "C" void Fade_Start(int a0, int a1, int a2);
}

/* Touch button layout (UiButton: sprite, touch area at +0x30). */
struct MavTouch {
    void *vtable;  /* 0x30 */
    s16 x;         /* 0x34 */
    s16 y;         /* 0x36 */
    s16 w;         /* 0x38 */
    s16 h;         /* 0x3A */
    int state;     /* 0x3C */
};
struct MavButton {
    u8 sprite[0x30];
    MavTouch touch;
};

/* Clamp through MinRef_Int / MaxRef_Int with lo and hi taken by value (the stack copies are made in the inline). */
static inline int MavClamp2(const int &v, int lo, int hi) { return *MaxRef_Int(&lo, MinRef_Int(&v, &hi)); }
#define MAV_REG_DB_DISPCNT (*(volatile u32 *)0x04001000)
#define MAV_REG_DB_BG0CNT (*(volatile u16 *)0x04001008)
#define MAV_REG_DB_BG1CNT (*(volatile u16 *)0x0400100a)
#define MAV_REG_DB_BG2CNT (*(volatile u16 *)0x0400100c)

extern "C" {

/*
 * Constructor of state 4: the scroll buttons, the map of the area in the argument at the saved view
 * position (clamped to the map), the sub-screen BGs, the entities attached to the map.
 */
// 0x020040f4
MapAreaView *MapAreaView_Construct(MapAreaView *self, StateMachine *owner, StateArg *arg, FieldScene *scene) {
    self->vtable = vtbl_State;
    self->id = 4;
    self->owner = owner;
    self->vtable = vtbl_FieldStateBase;
    mavc::BottomWindow_Construct(self->unkC);
    self->vtable = vtbl_MapAreaView;
    mavc::ConsObj_Construct((u8 *)self + 0x1DA4);
    {
        MavButton *b = (MavButton *)((u8 *)self + 0x1DB0);
        mavc::UiButtonSprite_ConstructAt(b, 1, 0, 0, 0x10, 0xb4);
        b->touch.vtable = (_ZTV11UiTouchBase + 0x8);
        b->touch.x = -0x10;
        b->touch.y = -0xc;
        b->touch.w = 0x20;
        b->touch.h = 0x18;
        b->touch.state = 0;
        *(void **)((u8 *)self + 0x1DB0) = (_ZTV12UiButtonBase + 0x8);
        b->touch.vtable = (_ZTV12UiButtonBase + 0x24);
        *(void **)((u8 *)self + 0x1DB0) = (_ZTV13UiTouchButton + 0x8);
        b->touch.vtable = (_ZTV13UiTouchButton + 0x24);
    }
    mavc::UiButtonSprite_ConstructAt2((u8 *)self + 0x1DF0, 5, 0, 1, 0x7f, 0x10);
    mavc::UiButtonSprite_ConstructAt2((u8 *)self + 0x1E20, 6, 0, 1, 0x7f, 0xb0);
    mavc::UiButtonSprite_ConstructAt2((u8 *)self + 0x1E50, 7, 0, 1, 0xf0, 0x5f);
    mavc::UiButtonSprite_ConstructAt2((u8 *)self + 0x1E80, 8, 0, 1, 0x10, 0x5f);
    self->unk1EB0 = arg->sub.unk0;
    S16Pos *pos = g_GameData->unk7818;
    self->unk1EB4 = pos[MapAreaView_MapIndex(self->unk1EB0)].x << 8;
    pos = g_GameData->unk7818;
    self->unk1EB8 = pos[MapAreaView_MapIndex(self->unk1EB0)].y << 8;
    self->unk1EBC = 0;
    mavc::_ZN3MapC1Ev(self->unk1EC0);
    MAV_SCENE(self) = scene;
    mavc::GXS_SetGraphicsMode(0);
    MAV_REG_DB_DISPCNT = (MAV_REG_DB_DISPCNT & ~0x1f00) | (0x1f << 8);
    MAV_REG_DB_BG1CNT = (u16)((MAV_REG_DB_BG1CNT & 0x43) | (1 << 14) | (0 << 7) | (0 << 8) | (2 << 2) | (0 << 13));
    MAV_REG_DB_BG1CNT = (u16)((MAV_REG_DB_BG1CNT & ~3) | 3);
    MAV_REG_DB_BG0CNT = (u16)((MAV_REG_DB_BG0CNT & 0x43) | (1 << 14) | (1 << 7) | (2 << 8) | (4 << 2) | (1 << 13));
    MAV_REG_DB_BG0CNT = (u16)((MAV_REG_DB_BG0CNT & ~3) | 3);
    MAV_REG_DB_BG2CNT = (u16)((MAV_REG_DB_BG2CNT & 0x43) | (1 << 14) | (1 << 7) | (4 << 8) | (4 << 2));
    MAV_REG_DB_BG2CNT = (u16)((MAV_REG_DB_BG2CNT & ~3) | 1);
    mavc::ObjGfx_LoadCommon(0);
    mavc::SpritePal_LoadFieldPalettes(0);
    mavc::ObjCharSlots_Init(g_ObjCharSlotsSub, 0x138, 0x3ff);
    mavc::ConsObj_Load(&((u8 *)self)[0x1DA4], 0, 1, 2, 0);
    mavc::CellSprite_LoadCells(&((u8 *)self)[0x1DB0], (void *)((u32)self + 0x1DA4), 2);
    mavc::CellSprite_SetAnimation(&((u8 *)self)[0x1DF0], s_ArrowCells, 0, 0);
    mavc::CellSprite_SetAnimation(&((u8 *)self)[0x1E20], s_ArrowCells, 1, 0);
    mavc::CellSprite_SetAnimation(&((u8 *)self)[0x1E50], s_ArrowCells, 2, 0);
    mavc::CellSprite_SetAnimation(&((u8 *)self)[0x1E80], s_ArrowCells, 3, 0);
    mavc::Pal_LoadObj(s_TabPalette, 0, s_BuildPlacement_Construct_FR - s_TabPalette, 0);
    Map_Load(self->unk1EC0, self->unk1EB0, 0);
    mavc::Field_AttachMap(self->unk1EC0, 0);
    Tint_SetSubEnabled(1);
    self->unk1EB8 = MavClamp2(self->unk1EB8, 0x6000, (MAV_MAP(self)->height << 11) - 0x6000);
    self->unk1EB4 = MavClamp2(self->unk1EB4, 0x8000, (MAV_MAP(self)->width << 11) - 0x8000);
    Map_CenterOn(self->unk1EC0, self->unk1EB4, self->unk1EB8);
    Map_StartWeather(self->unk1EC0);
    mavc::FarmAnimal_ListLoadGfx(scene->animals, self->unk1EC0, 0, scene);
    mavc::HumanNpcList_CheckOnMap(&scene->npcs, self->unk1EC0, 0);
    mavc::WildAnimalList_Spawn(scene->ents35EC, scene, 0);
    mavc::SpriteWork_LoadGfx(&scene->workers, scene, 0);
    mavc::Prowler_LoadGfx(scene->ent35F4, scene, 0);
    mavc::Pets_CheckOnMap(scene->ent34, self->unk1EC0, 0);
    mavc::Player_LoadHeldItemGfxSub(scene->player);
    mavc::MapIcons_SetSubMap(g_MapIcons, self->unk1EC0);
    mavc::Fade_Start(1, 1, 0);
    return self;
}
// 0x020045d0
const int *MinRef_Int(const int *a, const int *b) {
    return (*a < *b) ? a : b;
}

/* max by reference (ties: b) */
// 0x020045e4
const int *MaxRef_Int(const int *a, const int *b) {
    return (*a > *b) ? a : b;
}

// 0x020045f8
void _ZN14UiButtonSpriteD1Ev(void *self) {
}

// 0x020045fc
void _ZN13UiTouchButtonD1Ev(void *self) {
}

/* D1 of the class with vtable vtbl_ConsObj */
// 0x02004600
void *ConsObj_Dtor(void *self) {
    *(void **)self = vtbl_ConsObj;
    ConsObj_Free(self);
    return self;
}

/* D1 of the class with vtable vtbl_WindowModeMsg */
// 0x02004620
void *WindowModeMsg_Dtor(void *self) {
    return self;
}

/* D1 of the class with vtable vtbl_BottomWindow */
// 0x02004624
void *BottomWindow_Dtor(void *self) {
    *(void **)self = vtbl_BottomWindow;
    BottomWindow_DestroyMode(self);
    IArrayU16_DtorBody((u8 *)self + 0x18);
    SizeBase_Dtor((u8 *)self + 0xc);
    return self;
}

// 0x02004654
MapAreaView *MapAreaView_Dtor(MapAreaView *self) {
    MapAreaView_Destroy(self);
    return self;
}

// 0x020047fc
MapAreaView *MapAreaView_DeletingDtor(MapAreaView *self) {
    MapAreaView_Destroy(self);
    _ZdlPv(self);
    return self;
}

// 0x020049ac
void MapAreaView_Draw(MapAreaView *self, FieldScene *scene) {
    BottomWindow_Draw(self->unkC);
    Oam_SetDefaultAffine(g_SubOamBuffer);
    Map_CenterOn(self->unk1EC0, self->unk1EB4, self->unk1EB8);
    Map_Update(self->unk1EC0);
    MAV_BUTTON(self, 0x1DB0)->vfunc08();
    MAV_BUTTON(self, 0x1DF0)->vfunc08();
    MAV_BUTTON(self, 0x1E20)->vfunc08();
    MAV_BUTTON(self, 0x1E80)->vfunc08();
    MAV_BUTTON(self, 0x1E50)->vfunc08();
    UiPos_SetShown(MAV_POS(self, 0x1DF4), self->unk1EB8 > 0x6000);
    UiPos_SetShown(MAV_POS(self, 0x1E24), (MAV_MAP(self)->height << 11) - 0x6000 > self->unk1EB8);
    UiPos_SetShown(MAV_POS(self, 0x1E54), (MAV_MAP(self)->width << 11) - 0x8000 > self->unk1EB4);
    UiPos_SetShown(MAV_POS(self, 0x1E84), self->unk1EB4 > 0x8000);
    SpriteMgr_Flush(g_SpriteMgr);
    SpriteMgr_SetScroll(g_SpriteMgr, MAV_MAP(self)->scrollX >> 8, MAV_MAP(self)->scrollY >> 8);
    ((FsEntity *)scene->player)->Draw(self->unk1EC0);
    if (self->unk1EC4 == *(int *)((Player *)scene->player)->fishing.unk4) {
        Fishing_Draw(scene->player + 0x248);
    }
    FarmAnimal_ListDraw(scene->animals, self->unk1EC0);
    HumanNpcList_Draw(&scene->npcs, self->unk1EC0);
    WildAnimalList_Draw(scene->ents35EC, self->unk1EC0);
    SpriteWork_Draw(&scene->workers, self->unk1EC0);
    ((FsEntity *)scene->ent35F4)->Draw(self->unk1EC0);
    Pets_Draw(scene->ent34, self->unk1EC0);
    Map_DrawObjects(self->unk1EC0);
    MapIcons_Draw(g_MapIcons, self->unk1EC0);
}

// 0x02004bc4
void UiPos_SetShown(UiButtonBaseView *self, BOOL b) {
    if (b) {
        self->flags |= 1;
    } else {
        self->flags &= ~1;
    }
}

// 0x02004bdc
void _ZN14UiButtonSprite4DrawEv(UiButtonBaseView *self) {
    if (self->unk14 == NULL) {
        return;
    }
    SpriteAnim_TickLoop(&self->unk14);
    SpriteMgr_Add(g_SpriteMgr, 0, 0, &self->unk4, 0);
}

/* vtable _ZTV12UiButtonBase+0x8 slot 2 */
// 0x02004c24
void _ZN12UiButtonBase4DrawEv(UiButtonBaseView *self) {
    ((UiButtonBaseViewV *)self)->vfunc10();
    if (self->unk14 == NULL) {
        return;
    }
    SpriteAnim_TickLoop(&self->unk14);
    SpriteMgr_Add(g_SpriteMgr, 0, 0, &self->unk4, 0);
}

}  // extern "C"

/* UiButtonBase slot 4 (empty pressed effect): key function, emits UiButtonBase's vtable [TH]. */
// 0x02004c78
void UiButtonBase::VFunc10() {
}

extern "C" {

/* state 4: vfunc14 */
// 0x02004c7c
void MapAreaView_Load(MapAreaView *self) {
    BottomWindow_LoadScreen(self->unkC);
    Map_UploadBg(self->unk1EC0);
}

/* state 4: vfunc18 */
// 0x02004c98
void MapAreaView_PostVBlank(MapAreaView *self, u8 *ctx) {
    if (Fade_IsActive(0) == 0 && self->unk1EBC) {
        if (ctx[0xc09] != 5 || ctx[0x8fa] != 1) {
            FarmAnimal_ListClearSelection(ctx + 0x35c8);
            StateArg arg;
            arg.unk0 = 0;
            StateMachine_ChangeState(self->owner, 3, &arg, 0);
            return;
        }
    }
    BottomWindow_ModeVfunc14(self->unkC);
}

}  // extern "C"

/* Touch rectangle (vtable vtbl_TouchRect, TouchRect_Dtor below), as BpTouchRect in src/build_placement_02009f88.cpp. */
struct MavTouchRect {
    void *vtable;
    u16 x;
    u16 y;
    u16 w;
    u16 h;
    MavTouchRect(u16 x, u16 y, u16 w, const u16 &h) : vtable(vtbl_TouchRect), x(x), y(y), w(w), h(h) {}
    BOOL ContainsX(const u16 &px) {
        u16 right = x + w - 1;
        return InRange_U16(&px, &x, &right);
    }
    BOOL ContainsY(const u16 &py) {
        u16 bottom = y + h - 1;
        return InRange_U16(&py, &y, &bottom);
    }
    BOOL Contains(const u16 &px, const u16 &py) { return ContainsX(px) && ContainsY(py); }
};

/* UiButtonBase slots as seen by the update (slot 3: pressed). */
class MavButtonV {
public:
    virtual ~MavButtonV();
    virtual void Draw();
    virtual BOOL Update();
};

/* v clamped to [lo, hi] through the by-reference min/max. */
static inline int MavClamp(int lo, int v, int hi) {
    return *MaxRef_Int(&lo, MinRef_Int(&v, &hi));
}

/* Initial value of the scroll speed: a call, so `speed` is a dynamically initialised static with the
   compiler's guard (.bss g_MavClamp_0), globals_data.md [DR3]. */
static inline int MavSpeedInit(int v) { return v; }

/* Field scene bytes used by the update (player at +0x5C4). */
#define MAV_FS(scene, T, off) (*(T *)((u8 *)(scene) + (off)))


#pragma explicit_zero_data on
extern "C" {
/*
 * Update of state 4: the bottom window, the close button (fade out), the arrow touch areas scroll the
 * view; a touch with the fishing rod / pet whistle(?) / hand acts at the touched map position.
 */
// 0x02004d18
BOOL MapAreaView_Update(MapAreaView *self, FieldScene *scene) {
    static u16 w = 0x18;
    static u16 h = 0x18;
    if (BottomWindow_Update(self->unkC) == 0) {
    BOOL ok = TRUE;
    if (Fade_IsActive(0) == 0 && self->unk1EBC == 0 && !ScriptRunner_IsRunning(&scene->runner)) {
        if (((MavButtonV *)((u8 *)self + 0x1DB0))->Update()) {
            ok = FALSE;
        }
        if (MAV_FS(self, int, 0x1dec) == 1) {
            Sound_PlaySeq(0x6d, 2);
            Fade_Start(6, 1, 0);
            self->unk1EBC = 1;
            return TRUE;
        }
        if (self->unk1EBC == 0) {
            if (g_TouchFlags & 0x10) {
                for (u32 i = 0; i < 4; i++) {
                    if (MavTouchRect(s_MapAreaView_Update_0[i].x, s_MapAreaView_Update_0[i].y, w, h)
                            .Contains(g_TouchX, g_TouchY)) {
                        static int speed = MavSpeedInit(0x200);
                        switch (i) {
                        case 0:
                            self->unk1EB8 = MavClamp(0x6000, self->unk1EB8 - speed, (MAV_MAP(self)->height << 11) - 0x6000);
                            break;
                        case 1:
                            self->unk1EB8 = MavClamp(0x6000, self->unk1EB8 + speed, (MAV_MAP(self)->height << 11) - 0x6000);
                            break;
                        case 2:
                            self->unk1EB4 = MavClamp(0x8000, self->unk1EB4 - speed, (MAV_MAP(self)->width << 11) - 0x8000);
                            break;
                        case 3:
                            self->unk1EB4 = MavClamp(0x8000, self->unk1EB4 + speed, (MAV_MAP(self)->width << 11) - 0x8000);
                            break;
                        }
                        return FALSE;
                    }
                }
            }
            if ((g_TouchFlags & 8) && ok) {
                int tx = (MAV_MAP(self)->scrollX + (g_TouchX << 8)) >> 12;
                int ty = (MAV_MAP(self)->scrollY + (g_TouchY << 8)) >> 12;
                Item acc = *Player_GetAccessory();
                switch (acc.id) {
                case 0x12f: {
                    Item tool = *Player_GetTool();
                    MAV_FS(scene, u8, 0x8e0) = ok;
                    if (MAV_FS(scene, u8, 0xc09) == 0) {
                        if (tool.id != 1) {
                            MAV_FS(scene, int, 0x8ac) = tx;
                            MAV_FS(scene, int, 0x8b0) = ty;
                            switch (g_GameData->entityPos[0].dir) {
                            case 0:
                                MAV_FS(scene, int, 0x8b0)++;
                                break;
                            case 2:
                                MAV_FS(scene, int, 0x8b0)--;
                                break;
                            case 1:
                                MAV_FS(scene, int, 0x8ac)--;
                                break;
                            case 3:
                                MAV_FS(scene, int, 0x8ac)++;
                                break;
                            }
                            MAV_FS(scene, void *, 0x8cc) = self->unk1EC0;
                            MAV_FS(scene, int, 0x8c0) = self->unk1EC4;
                            MAV_FS(scene, u16, 0x8bc) = g_TouchX + (MAV_MAP(self)->scrollX >> 8);
                            MAV_FS(scene, u16, 0x8be) = g_TouchY + (MAV_MAP(self)->scrollY >> 8);
                        } else {
                            Fishing_InitAt(scene->player + 0x248, self->unk1EC0, tx << 12, ty << 12);
                            MAV_FS(scene, int, 0x810) = self->unk1EC4;
                        }
                        return FALSE;
                    }
                    break;
                }
                case 0x12c:
                    if (MAV_FS(scene, u8, 0xc09) == 0 && Player_TryPickUp(scene->player, self->unk1EC4, tx, ty)) {
                        Fatigue_Add(1);
                    }
                    break;
                case 0x128: {
                    int py;
                    int px = g_TouchX + (MAV_MAP(self)->scrollX >> 8);
                    py = g_TouchY + (MAV_MAP(self)->scrollY >> 8);
                    if (!Pets_FindNear(scene->ent34, self->unk1EC4, px, py)) {
                        Pets_SendSelectedTo(scene->ent34, px, py);
                    } else if (FarmAnimal_ListSelectAt(scene->animals, px, py)) {
                        FarmAnimal_ListSendSelected(scene->animals, px, py);
                    }
                    break;
                }
                }
                return TRUE;
            }
        }
    }
    return FALSE;
    }
    return TRUE;
}
}  // extern "C"
#pragma explicit_zero_data reset
extern "C" {

/* min <= v <= max (u16) */
// 0x020052f0
BOOL InRange_U16(const u16 *v, const u16 *min, const u16 *max) {
    BOOL r = FALSE;
    if (*min <= *v && *v <= *max) {
        r = TRUE;
    }
    return r;
}

/* D1 of the class with vtable vtbl_TouchRect */
// 0x02005310
void *TouchRect_Dtor(void *self) {
    return self;
}

/* vtable _ZTV12UiButtonBase+0x8 slot 3 */
// 0x02005314
void _ZN12UiButtonBase6UpdateEv(UiButtonBaseView *self) {
    TouchArea_UpdateAt(self->unk30, self->unk4 >> 8, self->unk8 >> 8);
}

/* state 4: vfunc1C */
// 0x02005330
void MapAreaView_OnNewDay(MapAreaView *self) {
    Map_Load(self->unk1EC0, self->unk1EC4, 0);
    Map_CenterOn(self->unk1EC0, self->unk1EB4, self->unk1EB8);
    Map_StartWeather(self->unk1EC0);
    Tint_SetSubEnabled(1);
}

/* D0 of the class with vtable _ZTV12UiButtonBase+0x8 */
// 0x02005374
void *_ZN12UiButtonBaseD0Ev(void *self) {
    _ZdlPv(self);
    return self;
}

// 0x02005388
void IArrayU16_DtorBody(void *self) {
}

// 0x0200538c
void SizeBase_Dtor(void *self) {
}

/* D1 of the class with vtable _ZTV11UiTouchBase+0x8 */
// 0x02005390
void *_ZN11UiTouchBaseD1Ev(void *self) {
    return self;
}

/* D0 of the class with vtable _ZTV11UiTouchBase+0x8 */
// 0x02005394
void *_ZN11UiTouchBaseD0Ev(void *self) {
    _ZdlPv(self);
    return self;
}

/* D1 of the class with vtable _ZTV12UiButtonBase+0x8 */
// 0x020053a8
void *_ZN12UiButtonBaseD1Ev(void *self) {
    return self;
}

/* D0 of the class with vtable vtbl_ConsObj */
// 0x020053ac
void *ConsObj_DeletingDtor(void *self) {
    *(void **)self = vtbl_ConsObj;
    ConsObj_Free(self);
    _ZdlPv(self);
    return self;
}

/* D0 of the class with vtable vtbl_WindowModeMsg */
// 0x020053d4
void *WindowModeMsg_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

/* D0 of the class with vtable vtbl_BottomWindow */
// 0x020053e8
void *BottomWindow_DeletingDtor(void *self) {
    *(void **)self = vtbl_BottomWindow;
    BottomWindow_DestroyMode(self);
    _ZdlPv(self);
    return self;
}

/* state 4: vfunc24 */
// 0x02005410
void *MapAreaView_Vfunc24(MapAreaView *self) {
    return self->unk1EC0;
}

/* state 4: vfunc20 */
// 0x02005418
void *MapAreaView_Vfunc20(MapAreaView *self) {
    return self->unk1EC0;
}

/* D0 of the class with vtable vtbl_TouchRect */
// 0x02005420
void *TouchRect_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

}  // extern "C"

/*
 * Never called: makes mwcc emit UiTouchBase's vtable (no key function) [TH]; dead-stripped at
 * link. The UiButtonBase thunks (0x02005434 D0, 0x02005444 D1) are compiler-generated at the end
 * of the file, the two vtables after all other .data (game/UiSprite.h).
 */
static void EmitVtables(void *p) {
    new (p) UiTouchBase;
}

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
struct DpBytes1 { u8 b[1]; };  /* byte table outside a char-array section */
struct DpBytes3 { u8 b[3]; };  /* byte table outside a char-array section */
extern "C" {
void TouchRect_Dtor(void);
void TouchRect_DeletingDtor(void);
void MapAreaView_Dtor(void);
void MapAreaView_DeletingDtor(void);
void MapAreaView_Update(void);
void MapAreaView_Draw(void);
void State_DefaultDrawMain(void);
void MapAreaView_Load(void);
void MapAreaView_PostVBlank(void);
void MapAreaView_OnNewDay(void);
void MapAreaView_Vfunc20(void);
void MapAreaView_Vfunc24(void);
void FieldStateBase_OnMessage(void);
void State_DeletingDtor(void);
void State_DefaultUpdate(void);
void State_DefaultDrawSub(void);
void State_DefaultVBlank(void);
void State_DefaultPostVBlank(void);
void State_DefaultOnNewDay(void);
void State_DefaultVfunc20(void);
void State_DefaultVfunc24(void);
void State_DefaultOnMessage(void);
void BottomWindow_Dtor(void);
void BottomWindow_DeletingDtor(void);
void WindowModeMsg_Dtor(void);
void WindowModeMsg_DeletingDtor(void);
void ConsObj_Dtor(void);
void ConsObj_DeletingDtor(void);
void _ZN12UiButtonBaseD1Ev(void);
void _ZN12UiButtonBaseD0Ev(void);
void _ZN12UiButtonBase4DrawEv(void);
void _ZN12UiButtonBase6UpdateEv(void);
void _ZN12UiButtonBase7VFunc10Ev(void);
void _ZThn48_N12UiButtonBaseD1Ev(void);
void _ZThn48_N12UiButtonBaseD0Ev(void);
void _ZN11UiTouchBaseD1Ev(void);
void _ZN11UiTouchBaseD0Ev(void);
#pragma explicit_zero_data on
extern const u32 s_MapAreaView_Update_0[] = {
    0xa8740074, 0x54e85400,
};
u32 data_02174918[] = {
    0x00000000, 0x00000000,
};
void *vtbl_TouchRect[] = {
    (void *)TouchRect_Dtor, (void *)TouchRect_DeletingDtor, NULL,
    NULL,
};
void *vtbl_MapAreaView[] = {
    (void *)MapAreaView_Dtor, (void *)MapAreaView_DeletingDtor, (void *)MapAreaView_Update,
    (void *)MapAreaView_Draw, (void *)State_DefaultDrawMain, (void *)MapAreaView_Load,
    (void *)MapAreaView_PostVBlank, (void *)MapAreaView_OnNewDay, (void *)MapAreaView_Vfunc20,
    (void *)MapAreaView_Vfunc24, (void *)FieldStateBase_OnMessage, NULL,
    NULL, NULL, (void *)State_DeletingDtor,
    (void *)State_DefaultUpdate, (void *)State_DefaultDrawSub, (void *)State_DefaultDrawMain,
    (void *)State_DefaultVBlank, (void *)State_DefaultPostVBlank, (void *)State_DefaultOnNewDay,
    (void *)State_DefaultVfunc20, (void *)State_DefaultVfunc24, (void *)State_DefaultOnMessage,
    NULL, NULL,
};
void *vtbl_BottomWindow[] = {
    (void *)BottomWindow_Dtor, (void *)BottomWindow_DeletingDtor, NULL,
    NULL,
};
void *vtbl_WindowModeMsg[] = {
    (void *)WindowModeMsg_Dtor, (void *)WindowModeMsg_DeletingDtor, NULL,
    NULL,
};
void *vtbl_ConsObj[] = {
    (void *)ConsObj_Dtor, (void *)ConsObj_DeletingDtor,
};
/* then the compiler's _ZTV12UiButtonBase (0x021749C0) and _ZTV11UiTouchBase (0x021749EC) */
/* .bss: only speed's guard (0x021BF908); g_SceneManager..g_FileLanguage belong to earlier TUs (crt0 / scene manager users): delinks .bss start:0x021bf908. */
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
