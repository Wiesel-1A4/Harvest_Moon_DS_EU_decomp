#include "game/BuildPlacement.h"
#include "game/GameData.h"
#include "game/data_table.h"

/* The first object of the TU's .data (0x02175450), defined before the functions so the shared .data section
   starts with it; BuildPlacement_HandleInput's statics follow at +0x10 (globals_data.md [DR3]). */
namespace dp_def {
extern "C" {
u32 data_02175450[] = {0xffff0000, 0, 2, 4};
}
}  // namespace dp_def

/* Position block of the marker sprite (UiPos at +4). */
struct BpSpritePos {
    void *vtable;
    s32 x;
    s32 y;
    int unk8;
    u8 unkC;
};

#define REG_DB_DISPCNT (*(vu32 *)0x04001000)
#define REG_DB_BG0CNT (*(vu16 *)0x04001008)
#define REG_DB_BG1CNT (*(vu16 *)0x0400100a)
#define REG_DB_BG2CNT (*(vu16 *)0x0400100c)
#define REG_DB_BG3CNT (*(vu16 *)0x0400100e)
#define REG_DB_BG3OFS (*(vu32 *)0x0400101c)

extern "C" {

extern char vtbl_State[];
extern char vtbl_BottomWindow[];
extern char vtbl_WindowModeMsg[];
extern char vtbl_ConsObj[];
extern char vtbl_BuildPlacement[];
extern char vtbl_FieldStateBase[];
extern char s_ArrowCells[];
extern char s_TabTiles[];
extern char s_TabTiles_FR[];
extern char s_TabPalette[];
extern char s_TabScreen[];
extern GameData *g_GameData;
extern char g_SpriteGfxCache[];
extern char g_ObjCharSlotsSub[];
void State_Dtor(void *self);
void IArrayU16_DtorBody(void *self);
void SizeBase_Dtor(void *self);
void UiButtonSprite_Construct2(void *self);
void UiButtonSprite_ConstructAt2(void *self, int id, int a, int b, int x, int y);
void CellSprite_SetAnimation(void *self, const void *cells, int a2, int a3);
void CellSprite_LoadCells(void *self, ConsObj *res, int a2);
void BottomWindow_Construct(void *self);
void BottomWindow_DestroyMode(void *self);
void Field_AttachMap(void *map, int a1);
void Field_DetachMap(int);
void Fade_Start(int a0, int a1, int a2);
void _ZdlPv(void *p);
void Pal_LoadBg(const void *src, int a1, int size, int a3);
void Pal_LoadObj(const void *src, int a1, int size, int a3);
void Tint_SetSubEnabled(int);
void BuildCursor_Init(void);
int BuildCursor_GetBuilding(void);
int BuildCursor_GetVariant(void);
int BuildCursor_GetX(void);
int BuildCursor_GetY(void);
void _ZN3MapC1Ev(void *map);
void _ZN3MapD1Ev(void *map);
void Map_Load(void *map, int a1, int a2);
void Map_CenterOn(void *map, int x, int y);
void Map_StartWeather(void *map);
void ObjCharSlots_Init(void *alloc, int a1, int a2);
u16 ObjCharSlots_Alloc(void *alloc, int n);
void SpriteGfxCache_ReleaseScreen(void *, int);
void SpritePal_LoadFieldPalettes(int a0);
void ObjGfx_LoadCommon(int a0);
void GXS_SetGraphicsMode(int mode);
void *G2S_GetBG3ScrPtr(void);
void GXS_LoadBG3Char(const void *src, u32 offset, u32 size);
void MI_DmaFill32(u32 dma, void *dst, u32 data, u32 size);

/* Inlined destructor chain of state 0x67 (members, field-state base, State). */
static inline void BuildPlacement_DestroyInline(BuildPlacement *self) {
    self->vtable = vtbl_BuildPlacement;
    Tint_SetSubEnabled(0);
    Field_DetachMap(0);
    SpriteGfxCache_ReleaseScreen(g_SpriteGfxCache, 0);
    _ZN3MapD1Ev(self->map);
    self->cells.vtable = vtbl_ConsObj;
    ConsObj_Free(&self->cells);
    self->vtable = vtbl_FieldStateBase;
    BottomWindow_ChangeMode((BottomWindow *)self->unkC, 0, WindowNoneMsg());
    *(void **)self->unkC = vtbl_BottomWindow;
    BottomWindow_DestroyMode(self->unkC);
    IArrayU16_DtorBody(self->unk24);
    SizeBase_Dtor(self->unk18);
    State_Dtor(self);
}

}  // extern "C"
namespace bpcret {
extern "C" ConsObj *BottomWindow_Construct(void *self);
extern "C" ConsObj *ConsObj_Construct(ConsObj *self);
extern "C" ConsObj *UiButtonSprite_Construct2(void *self);
extern "C" ConsObj *UiButtonSprite_ConstructAt2(void *self, int id, int a, int b, int x, int y);
extern "C" ConsObj *_ZN3MapC1Ev(void *map);
extern "C" ConsObj *BuildCursor_Init(void);
}

extern "C" {
/* Constructor. The class-pointer return views (bpcret::) move mwcc's 100-pcode block split to the ROM's place (scheduling.md [TL], [DR3]). */
// 0x02009f88
BuildPlacement *BuildPlacement_Construct(BuildPlacement *self, StateMachine *owner) {
    self->vtable = vtbl_State;
    self->id = 0x67;
    self->owner = owner;
    self->vtable = vtbl_FieldStateBase;
    bpcret::BottomWindow_Construct(self->unkC);
    self->vtable = vtbl_BuildPlacement;
    bpcret::ConsObj_Construct(&self->cells);
    bpcret::UiButtonSprite_Construct2(&self->marker);
    bpcret::UiButtonSprite_ConstructAt2(&self->arrows[0], 5, 0, 1, 0x7f, 0x10);
    bpcret::UiButtonSprite_ConstructAt2(&self->arrows[1], 6, 0, 1, 0x7f, 0xb0);
    bpcret::UiButtonSprite_ConstructAt2(&self->arrows[2], 7, 0, 1, 0xf0, 0x5f);
    bpcret::UiButtonSprite_ConstructAt2(&self->arrows[3], 8, 0, 1, 0x10, 0x5f);
    bpcret::_ZN3MapC1Ev(self->map);
    bpcret::BuildCursor_Init();
    GXS_SetGraphicsMode(0);
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | 0x1f00;
    REG_DB_BG1CNT = (u16)((REG_DB_BG1CNT & 0x43) | (2 << 2) | 0x4000);
    REG_DB_BG1CNT = (u16)((REG_DB_BG1CNT & ~3) | 3);
    REG_DB_BG0CNT = (u16)((REG_DB_BG0CNT & 0x43) | 0x290 | 0x6000);
    REG_DB_BG0CNT = (u16)((REG_DB_BG0CNT & ~3) | 3);
    REG_DB_BG2CNT = (u16)((REG_DB_BG2CNT & 0x43) | 0x4490);
    REG_DB_BG2CNT = (u16)((REG_DB_BG2CNT & ~3) | 1);
    REG_DB_BG3CNT = (u16)((REG_DB_BG3CNT & 0x43) | 0x204 | 0x400);
    REG_DB_BG3CNT = (u16)((REG_DB_BG3CNT & ~3) | 0);
    REG_DB_BG3OFS = 0;
    MI_DmaFill32(3, G2S_GetBG3ScrPtr(), 0, 0x800);
    if (g_GameData->language == 2) {
        GXS_LoadBG3Char(s_TabTiles_FR, 0, (s_TabPalette - 0x460) - s_TabTiles);
    } else {
        GXS_LoadBG3Char(s_TabTiles, 0, (s_TabPalette - 0x460) - s_TabTiles);
    }
    int size = s_TabScreen - s_TabPalette;
    Pal_LoadBg(s_TabPalette, 0, size, 0);
    Pal_LoadObj(s_TabPalette, 0, size, 0);
    ObjGfx_LoadCommon(0);
    SpritePal_LoadFieldPalettes(0);
    ObjCharSlots_Init(g_ObjCharSlotsSub, 0x138, 0x3ff);
    CellSprite_SetAnimation(&self->arrows[0], s_ArrowCells, 0, 0);
    CellSprite_SetAnimation(&self->arrows[1], s_ArrowCells, 1, 0);
    CellSprite_SetAnimation(&self->arrows[2], s_ArrowCells, 2, 0);
    CellSprite_SetAnimation(&self->arrows[3], s_ArrowCells, 3, 0);
    self->markerId = BuildCursor_GetBuilding();
    if (self->markerId != 0xff) {
        u16 tile = ObjCharSlots_Alloc(g_ObjCharSlotsSub, 0x64);
        ConsObj_LoadFarmBuilding(&self->cells, self->markerId, BuildCursor_GetVariant(), tile, 4);
        CellSprite_LoadCells(&self->marker, &self->cells, 0);
        int y = BuildCursor_GetY();
        int x = BuildCursor_GetX();
        ((BpSpritePos *)&self->marker)->x = x << 8;
        ((BpSpritePos *)&self->marker)->y = y << 8;
        ((BpSpritePos *)&self->marker)->unkC = 1;
    }
    Map_Load(self->map, 1, 0);
    Field_AttachMap(self->map, 0);
    Tint_SetSubEnabled(1);
    self->scrollX = 0x8000;
    self->scrollY = 0x6000;
    Map_CenterOn(self->map, self->scrollX, self->scrollY);
    Map_StartWeather(self->map);
    self->phase = 0;
    Fade_Start(1, 1, 0);
    return self;
}

/* State 0x67 D1 */
// 0x0200a384
BuildPlacement *BuildPlacement_Dtor(BuildPlacement *self) {
    BuildPlacement_DestroyInline(self);
    return self;
}

/* State 0x67 D0 */
// 0x0200a454
BuildPlacement *BuildPlacement_DeletingDtor(BuildPlacement *self) {
    BuildPlacement_DestroyInline(self);
    _ZdlPv(self);
    return self;
}

}  // extern "C"

/* ---- 0x0200A52C..0x0200BEA0 (was src/build_placement_0200a52c.cpp; one TU with the constructor: the .data/.rodata ranges interleave, docs/idioms/globals_data.md [DR3]) ---- */

extern "C" {

extern WindowMode4Data s_BuildPlacement_Update_FR;
extern char vtbl_StateMsg[];
extern char s_Txt_BuildPlacement_Update_FR[];
extern char s_Txt_BuildPlacement_Update_DE[];
extern char s_Txt_BuildPlacement_Update_IT[];
extern char s_Txt_BuildPlacement_Update_ES[];
extern char s_Txt_BuildPlacement_Update_EN[];
extern char s_Txt_BuildPlacement_Update_1_FR[];
extern char s_Txt_BuildPlacement_Update_1_DE[];
extern char s_Txt_BuildPlacement_Update_1_IT[];
extern char s_Txt_BuildPlacement_Update_1_ES[];
extern char s_Txt_BuildPlacement_Update_1_EN[];
extern char s_Txt_BuildPlacement_Update_2_FR[];
extern char s_Txt_BuildPlacement_Update_2_DE[];
extern char s_Txt_BuildPlacement_Update_2_IT[];
extern char s_Txt_BuildPlacement_Update_2_ES[];
extern char s_Txt_BuildPlacement_Update_2_EN[];
extern char s_Txt_BuildPlacement_Update_3_FR[];
extern char s_Txt_BuildPlacement_Update_3_DE[];
extern char s_Txt_BuildPlacement_Update_3_IT[];
extern char s_Txt_BuildPlacement_Update_3_ES[];
extern char s_Txt_BuildPlacement_Update_3_EN[];
extern char s_Txt_BuildPlacement_Update_4_FR[];
extern char s_Txt_BuildPlacement_Update_5_FR[];
extern char s_Txt_BuildPlacement_Update_6_FR[];
extern char s_Txt_BuildPlacement_Update_4_DE[];
extern char s_Txt_BuildPlacement_Update_5_DE[];
extern char s_Txt_BuildPlacement_Update_6_DE[];
extern char s_Txt_BuildPlacement_Update_4_IT[];
extern char s_Txt_BuildPlacement_Update_5_IT[];
extern char s_Txt_BuildPlacement_Update_6_IT[];
extern char s_Txt_BuildPlacement_Update_4_ES[];
extern char s_Txt_BuildPlacement_Update_5_ES[];
extern char s_Txt_BuildPlacement_Update_4_EN[];
extern char s_Txt_BuildPlacement_Update_5_EN[];
extern char s_Txt_BuildPlacement_Update_7_FR[];
extern char s_Txt_BuildPlacement_Update_7_DE[];
extern char s_Txt_BuildPlacement_Update_7_IT[];
extern char s_Txt_BuildPlacement_Update_6_ES[];
extern char s_Txt_BuildPlacement_Update_6_EN[];
extern char s_Txt_BuildPlacement_Update_8_FR[];
extern char s_Txt_BuildPlacement_Update_8_DE[];
extern char s_Txt_BuildPlacement_Update_8_IT[];
extern char s_Txt_BuildPlacement_Update_7_ES[];
extern char s_Txt_BuildPlacement_Update_7_EN[];
extern char s_Txt_BuildPlacement_Update_9_FR[];
extern char s_Txt_BuildPlacement_Update_10_FR[];
extern char s_Txt_BuildPlacement_Update_9_DE[];
extern char s_Txt_BuildPlacement_Update_10_DE[];
extern char s_Txt_BuildPlacement_Update_9_IT[];
extern char s_Txt_BuildPlacement_Update_10_IT[];
extern char s_Txt_BuildPlacement_Update_8_ES[];
extern char s_Txt_BuildPlacement_Update_9_ES[];
extern char s_Txt_BuildPlacement_Update_8_EN[];
extern char s_Txt_BuildPlacement_Update_9_EN[];
extern GameData *g_GameData;
extern char g_SubOamBuffer[];
extern char g_SpriteMgr[];
void UiPos_SetShown(void *self, bool b);
int BuildPlacement_HandleInput(BuildPlacement *self);
int BottomWindow_Update(void *self);
void BottomWindow_Draw(void *self);
void BottomWindow_LoadScreen(void *self);
void Oam_SetDefaultAffine(void *);
int Fade_IsActive(int a0);
void BuildCursor_Update(void *scene, void *map, int *x, int *y);
int BuildCursor_GetX(void);
int BuildCursor_GetY(void);
int BuildCursor_GetResult(void);
void BuildCursor_ClearResult(void);
void Map_Update(void *map);
void Map_UploadBg(void *map);
void Map_CenterOn(void *map, int x, int y);
void Map_DrawObjects(void *map);
void SpriteMgr_SetScroll(void *, int, int);
void SpriteMgr_Add(void *, int, int, void *, int);
void SpriteMgr_Flush(void *);

}  // extern "C"
 /* 0x0200a52c: 96.0%. Everything matches except the ten message-0xA posts (menu from
 * template s_BuildPlacement_Update_FR with a title and two choices): the ROM loads the second choice (w[1])
 * before the first but stores the first one first, and stores the vtable before `add r0, sp,
 * #d.unk8`; every order of the 6 constructor statements (720 tried), copy orders, param orders,
 * by-value template, pointer/reference aliases and casted vtable stores give the same
 * instructions in another schedule. Text messages (u32 text local + StateMachine_Post(.., 2, 1, 1))
 * and all stack slots match. Needs `}  // extern "C"` around the helper when enabled. */
/*
 * Message 0xA: opens a WindowMode4 menu from a template with a title (t0) and two choices
 * (t1, t2); the template is copied and filled in inside the constructor, then copied
 * member-wise into the message (as StateMenu4Msg in name_entry_020191c8.cpp).
 */
struct StateMenu4Msg {
    void *vtable;  /* 0x00: vtbl_StateMsg */
    int type;      /* 0x04: 0xA */
    u32 unk0;      /* 0x08: WindowMode4Data */
    u32 unk4;      /* 0x0C */
    U32x4 unk8;    /* 0x10 */
    u32 unk18;     /* 0x20 */
    u8 pad24[4];

    StateMenu4Msg(const WindowMode4Data &tmpl, const char *t0, const char *t1, const char *t2) {
        WindowMode4Data d = tmpl;
        u32 x = (u32)t2;
        d.unk8.w[0] = (u32)t1;
        d.unk0 = (u32)t0;
        *(void **)this = vtbl_StateMsg;
        type = 0xa;
        d.unk8.w[1] = x;
        d.unk8.w[1] = (int)x;
        d.unk18 = 1;
        unk0 = d.unk0;
        unk4 = d.unk4;
        unk8 = d.unk8;
        unk18 = d.unk18;
    }
};

static inline int StateMachine_PostMenu(StateMachine *sm, const WindowMode4Data &tmpl, const char *t0,
                                        const char *t1, const char *t2) {
    StateMenu4Msg msg(tmpl, t0, t1, t2);
    return StateMachine_Message(sm, (StateMsg *)&msg);
}

extern "C" {
// 0x0200a52c
int BuildPlacement_Update(BuildPlacement *self, void *scene) {
    if (BottomWindow_Update(self->unkC)) {
        return 1;
    }
    if (Fade_IsActive(0)) {
        return 1;
    }
    switch (self->phase) {
    case 0:
        BuildCursor_ClearResult();
        self->phase = 1;
        break;
    case 1:
        if (BuildPlacement_HandleInput(self)) {
            return 1;
        }
        BuildCursor_Update(scene, self->map, &self->scrollX, &self->scrollY);
        switch (BuildCursor_GetResult()) {
        case 0:
            break;
        case 1:
            if (self->markerId != 0xff) {
                if (g_GameData->language == 2) {
                    u32 text = (u32)s_Txt_BuildPlacement_Update_FR;
                    StateMachine_Post(self->owner, 8, text, 2, 1, 1);
                } else if (g_GameData->language == 3) {
                    u32 text = (u32)s_Txt_BuildPlacement_Update_DE;
                    StateMachine_Post(self->owner, 8, text, 2, 1, 1);
                } else if (g_GameData->language == 4) {
                    u32 text = (u32)s_Txt_BuildPlacement_Update_IT;
                    StateMachine_Post(self->owner, 8, text, 2, 1, 1);
                } else if (g_GameData->language == 5) {
                    u32 text = (u32)s_Txt_BuildPlacement_Update_ES;
                    StateMachine_Post(self->owner, 8, text, 2, 1, 1);
                } else if (g_GameData->language == 1) {
                    u32 text = (u32)s_Txt_BuildPlacement_Update_EN;
                    StateMachine_Post(self->owner, 8, text, 2, 1, 1);
                }
            } else {
                if (g_GameData->language == 2) {
                    u32 text = (u32)s_Txt_BuildPlacement_Update_1_FR;
                    StateMachine_Post(self->owner, 8, text, 2, 1, 1);
                } else if (g_GameData->language == 3) {
                    u32 text = (u32)s_Txt_BuildPlacement_Update_1_DE;
                    StateMachine_Post(self->owner, 8, text, 2, 1, 1);
                } else if (g_GameData->language == 4) {
                    u32 text = (u32)s_Txt_BuildPlacement_Update_1_IT;
                    StateMachine_Post(self->owner, 8, text, 2, 1, 1);
                } else if (g_GameData->language == 5) {
                    u32 text = (u32)s_Txt_BuildPlacement_Update_1_ES;
                    StateMachine_Post(self->owner, 8, text, 2, 1, 1);
                } else if (g_GameData->language == 1) {
                    u32 text = (u32)s_Txt_BuildPlacement_Update_1_EN;
                    StateMachine_Post(self->owner, 8, text, 2, 1, 1);
                }
            }
            self->phase = 0;
            break;
        case 2:
            if (self->markerId != 0xff) {
                if (g_GameData->language == 2) {
                    u32 text = (u32)s_Txt_BuildPlacement_Update_2_FR;
                    StateMachine_Post(self->owner, 8, text, 2, 1, 1);
                } else if (g_GameData->language == 3) {
                    u32 text = (u32)s_Txt_BuildPlacement_Update_2_DE;
                    StateMachine_Post(self->owner, 8, text, 2, 1, 1);
                } else if (g_GameData->language == 4) {
                    u32 text = (u32)s_Txt_BuildPlacement_Update_2_IT;
                    StateMachine_Post(self->owner, 8, text, 2, 1, 1);
                } else if (g_GameData->language == 5) {
                    u32 text = (u32)s_Txt_BuildPlacement_Update_2_ES;
                    StateMachine_Post(self->owner, 8, text, 2, 1, 1);
                } else if (g_GameData->language == 1) {
                    u32 text = (u32)s_Txt_BuildPlacement_Update_2_EN;
                    StateMachine_Post(self->owner, 8, text, 2, 1, 1);
                }
                self->phase = 0;
            }
            break;
        case 3:
            if (self->markerId != 0xff) {
                if (g_GameData->language == 2) {
                    u32 text = (u32)s_Txt_BuildPlacement_Update_3_FR;
                    StateMachine_Post(self->owner, 8, text, 2, 1, 1);
                } else if (g_GameData->language == 3) {
                    u32 text = (u32)s_Txt_BuildPlacement_Update_3_DE;
                    StateMachine_Post(self->owner, 8, text, 2, 1, 1);
                } else if (g_GameData->language == 4) {
                    u32 text = (u32)s_Txt_BuildPlacement_Update_3_IT;
                    StateMachine_Post(self->owner, 8, text, 2, 1, 1);
                } else if (g_GameData->language == 5) {
                    u32 text = (u32)s_Txt_BuildPlacement_Update_3_ES;
                    StateMachine_Post(self->owner, 8, text, 2, 1, 1);
                } else if (g_GameData->language == 1) {
                    u32 text = (u32)s_Txt_BuildPlacement_Update_3_EN;
                    StateMachine_Post(self->owner, 8, text, 2, 1, 1);
                }
                self->phase = 2;
            }
            break;
        case 4:
        case 5:
            self->phase = 2;
            break;
        case 6:
            self->phase = 4;
            break;
        }
        break;
    case 2:
        if (self->markerId != 0xff) {
            if (g_GameData->language == 2) {
                StateMachine_PostMenu(self->owner, s_BuildPlacement_Update_FR, s_Txt_BuildPlacement_Update_6_FR, s_Txt_BuildPlacement_Update_5_FR, s_Txt_BuildPlacement_Update_4_FR);
            } else if (g_GameData->language == 3) {
                StateMachine_PostMenu(self->owner, s_BuildPlacement_Update_FR, s_Txt_BuildPlacement_Update_6_DE, s_Txt_BuildPlacement_Update_5_DE, s_Txt_BuildPlacement_Update_4_DE);
            } else if (g_GameData->language == 4) {
                StateMachine_PostMenu(self->owner, s_BuildPlacement_Update_FR, s_Txt_BuildPlacement_Update_6_IT, s_Txt_BuildPlacement_Update_5_IT, s_Txt_BuildPlacement_Update_4_IT);
            } else if (g_GameData->language == 5) {
                StateMachine_PostMenu(self->owner, s_BuildPlacement_Update_FR, s_Txt_BuildPlacement_Update_5_ES, s_Txt_BuildPlacement_Update_4_ES, s_Txt_BuildPlacement_Update_4_IT);
            } else if (g_GameData->language == 1) {
                StateMachine_PostMenu(self->owner, s_BuildPlacement_Update_FR, s_Txt_BuildPlacement_Update_5_EN, s_Txt_BuildPlacement_Update_4_EN, s_Txt_BuildPlacement_Update_4_IT);
            }
        } else {
            if (g_GameData->language == 2) {
                StateMachine_PostMenu(self->owner, s_BuildPlacement_Update_FR, s_Txt_BuildPlacement_Update_7_FR, s_Txt_BuildPlacement_Update_5_FR, s_Txt_BuildPlacement_Update_4_FR);
            } else if (g_GameData->language == 3) {
                StateMachine_PostMenu(self->owner, s_BuildPlacement_Update_FR, s_Txt_BuildPlacement_Update_7_DE, s_Txt_BuildPlacement_Update_5_DE, s_Txt_BuildPlacement_Update_4_DE);
            } else if (g_GameData->language == 4) {
                StateMachine_PostMenu(self->owner, s_BuildPlacement_Update_FR, s_Txt_BuildPlacement_Update_7_IT, s_Txt_BuildPlacement_Update_5_IT, s_Txt_BuildPlacement_Update_4_IT);
            } else if (g_GameData->language == 5) {
                StateMachine_PostMenu(self->owner, s_BuildPlacement_Update_FR, s_Txt_BuildPlacement_Update_6_ES, s_Txt_BuildPlacement_Update_4_ES, s_Txt_BuildPlacement_Update_4_IT);
            } else if (g_GameData->language == 1) {
                StateMachine_PostMenu(self->owner, s_BuildPlacement_Update_FR, s_Txt_BuildPlacement_Update_6_EN, s_Txt_BuildPlacement_Update_4_EN, s_Txt_BuildPlacement_Update_4_IT);
            }
        }
        self->phase = 3;
        break;
    case 3:
        if (StateMachine_Post(self->owner, 2) == 0) {
            if (self->markerId != 0xff || BuildCursor_GetResult() != 5) {
                if (g_GameData->language == 2) {
                    u32 text = (u32)s_Txt_BuildPlacement_Update_8_FR;
                    StateMachine_Post(self->owner, 8, text, 2, 1, 1);
                } else if (g_GameData->language == 3) {
                    u32 text = (u32)s_Txt_BuildPlacement_Update_8_DE;
                    StateMachine_Post(self->owner, 8, text, 2, 1, 1);
                } else if (g_GameData->language == 4) {
                    u32 text = (u32)s_Txt_BuildPlacement_Update_8_IT;
                    StateMachine_Post(self->owner, 8, text, 2, 1, 1);
                } else if (g_GameData->language == 5) {
                    u32 text = (u32)s_Txt_BuildPlacement_Update_7_ES;
                    StateMachine_Post(self->owner, 8, text, 2, 1, 1);
                } else if (g_GameData->language == 1) {
                    u32 text = (u32)s_Txt_BuildPlacement_Update_7_EN;
                    StateMachine_Post(self->owner, 8, text, 2, 1, 1);
                }
            }
            self->phase = 4;
            return 0;
        }
        if (g_GameData->language == 2) {
            if (self->markerId != 0xff) {
                u32 text = (u32)s_Txt_BuildPlacement_Update_9_FR;
                StateMachine_Post(self->owner, 8, text, 2, 1, 1);
            } else {
                u32 text = (u32)s_Txt_BuildPlacement_Update_10_FR;
                StateMachine_Post(self->owner, 8, text, 2, 1, 1);
            }
            self->phase = 0;
        } else if (g_GameData->language == 3) {
            if (self->markerId != 0xff) {
                u32 text = (u32)s_Txt_BuildPlacement_Update_9_DE;
                StateMachine_Post(self->owner, 8, text, 2, 1, 1);
            } else {
                u32 text = (u32)s_Txt_BuildPlacement_Update_10_DE;
                StateMachine_Post(self->owner, 8, text, 2, 1, 1);
            }
            self->phase = 0;
        } else if (g_GameData->language == 4) {
            if (self->markerId != 0xff) {
                u32 text = (u32)s_Txt_BuildPlacement_Update_9_IT;
                StateMachine_Post(self->owner, 8, text, 2, 1, 1);
            } else {
                u32 text = (u32)s_Txt_BuildPlacement_Update_10_IT;
                StateMachine_Post(self->owner, 8, text, 2, 1, 1);
            }
            self->phase = 0;
        } else if (g_GameData->language == 5) {
            if (self->markerId != 0xff) {
                u32 text = (u32)s_Txt_BuildPlacement_Update_8_ES;
                StateMachine_Post(self->owner, 8, text, 2, 1, 1);
            } else {
                u32 text = (u32)s_Txt_BuildPlacement_Update_9_ES;
                StateMachine_Post(self->owner, 8, text, 2, 1, 1);
            }
            self->phase = 0;
        } else if (g_GameData->language == 1) {
            if (self->markerId != 0xff) {
                u32 text = (u32)s_Txt_BuildPlacement_Update_8_EN;
                StateMachine_Post(self->owner, 8, text, 2, 1, 1);
            } else {
                u32 text = (u32)s_Txt_BuildPlacement_Update_9_EN;
                StateMachine_Post(self->owner, 8, text, 2, 1, 1);
            }
            self->phase = 0;
        }
        break;
    case 4:
        return 0;
    }
    return 1;
}



/* State 0x67 vfunc0C: draws the map view, the scroll arrows and the marker. */
// 0x0200bcd0
void BuildPlacement_Draw(BuildPlacement *self) {
    BottomWindow_Draw(self->unkC);
    Oam_SetDefaultAffine(g_SubOamBuffer);
    Map_CenterOn(self->map, self->scrollX, self->scrollY);
    Map_Update(self->map);
    ((ButtonSpriteRawV *)&self->arrows[0])->vfunc08();
    ((ButtonSpriteRawV *)&self->arrows[1])->vfunc08();
    ((ButtonSpriteRawV *)&self->arrows[3])->vfunc08();
    ((ButtonSpriteRawV *)&self->arrows[2])->vfunc08();
    UiPos_SetShown(self->arrows[0].sprite, self->scrollY > 0x6000);
    UiPos_SetShown(self->arrows[1].sprite, (self->height << 11) - 0x6000 > self->scrollY);
    UiPos_SetShown(self->arrows[2].sprite, (self->width << 11) - 0x8000 > self->scrollX);
    UiPos_SetShown(self->arrows[3].sprite, self->scrollX > 0x8000);
    if (self->markerId != 0xff) {
        int y = BuildCursor_GetY();
        int x = BuildCursor_GetX();
        ((int *)self->marker.sprite)[0] = x << 8;
        ((int *)self->marker.sprite)[1] = y << 8;
        SpriteMgr_Add(g_SpriteMgr, 0, 0, self->marker.sprite, 0);
    }
    SpriteMgr_Flush(g_SpriteMgr);
    SpriteMgr_SetScroll(g_SpriteMgr, self->unk1EBC >> 8, self->unk1EC0 >> 8);
    Map_DrawObjects(self->map);
}

/* State 0x67 vfunc14 */
// 0x0200be80
void BuildPlacement_Load(BuildPlacement *self) {
    BottomWindow_LoadScreen(self->unkC);
    Map_UploadBg(self->map);
}

}  // extern "C"

/* ---- 0x0200BEA0..0x0200C190 (was src/build_placement_0200bea0.cpp) ---- */

extern "C" {

extern char vtbl_TouchRect[];  /* TouchRect vtable */

/* Arrow touch rectangles {x, y} (u8 pairs), up/down/right/left. */
struct BpArrowPos {
    u8 x;
    u8 y;
};
extern const BpArrowPos s_BuildPlacementArrowPos[];

extern volatile u8 g_TouchFlags;
extern u16 g_KeysPressed;
extern u16 g_TouchY;
extern u16 g_KeysRepeated;
extern u16 g_TouchX;
const int *MinRef_Int(const int *a, const int *b);
const int *MaxRef_Int(const int *a, const int *b);
BOOL InRange_U16(const u16 *v, const u16 *min, const u16 *max);

}  // extern "C"

/* Touch rectangle (vtable vtbl_TouchRect), as TouchRectH in src/bottom_window_0202258c.cpp. */
struct BpTouchRect {
    void *vtable;
    u16 x;
    u16 y;
    u16 w;
    u16 h;
// VAR
    BpTouchRect(u16 x, u16 y, u16 w, const u16 &h) : vtable(vtbl_TouchRect), x(x), y(y), w(w), h(h) {}
// VAR-END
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

/* v clamped to [lo, hi] through the by-reference min/max. */
static inline int BpClamp(int lo, int v, int hi) {
    return *MaxRef_Int(&lo, MinRef_Int(&v, &hi));
}

extern "C" {

/* Arrow touches / keys scroll the view; TRUE if any direction was pressed. */
}  // extern "C"
/* Initial value of the scroll speed: a function call, so `speed` is a dynamically initialised static with
   the compiler's guard (.bss 0x021BF90C). */
static inline int BpSpeedInit(int v) { return v; }
#pragma explicit_zero_data on
extern "C" {
// 0x0200bea0
BOOL BuildPlacement_HandleInput(BuildPlacement *self) {
    static u16 w = 0x18;
    static u16 h = 0x18;
    u32 mask = 0;
    if (g_TouchFlags & 0xc) {
        for (u32 i = 0; i < 4; i++) {
            if (BpTouchRect(s_BuildPlacementArrowPos[i].x, s_BuildPlacementArrowPos[i].y, w, h)
                    .Contains(g_TouchX, g_TouchY)) {
                mask += 1 << i;
            }
        }
    } else if (self->markerId == 0xff) {
        u16 keys = g_KeysPressed | g_KeysRepeated;
        if (keys & 0x40) {
            mask += 1;
        }
        if (keys & 0x80) {
            mask += 2;
        }
        if (keys & 0x20) {
            mask += 4;
        }
        if (keys & 0x10) {
            mask += 8;
        }
    }
    static int speed = BpSpeedInit(0x1000);
    if (mask & 1) {
        self->scrollY = BpClamp(0x6000, self->scrollY - speed, (self->height << 11) - 0x6000);
    }
    if (mask & 2) {
        self->scrollY = BpClamp(0x6000, self->scrollY + speed, (self->height << 11) - 0x6000);
    }
    if (mask & 4) {
        self->scrollX = BpClamp(0x8000, self->scrollX - speed, (self->width << 11) - 0x8000);
    }
    if (mask & 8) {
        self->scrollX = BpClamp(0x8000, self->scrollX + speed, (self->width << 11) - 0x8000);
    }
    return mask != 0;
}
}  // extern "C"
#pragma explicit_zero_data reset
extern "C" {

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void TouchRect_Dtor(void);
void TouchRect_DeletingDtor(void);
void BuildPlacement_Dtor(void);
void BuildPlacement_DeletingDtor(void);
void BuildPlacement_Update(void);
void BuildPlacement_Draw(void);
void State_DefaultDrawMain(void);
void BuildPlacement_Load(void);
void BuildPlacement_PostVBlank(void);
void State_DefaultOnNewDay(void);
void State_DefaultVfunc20(void);
void State_DefaultVfunc24(void);
void FieldStateBase_OnMessage(void);
void State_DeletingDtor(void);
void State_DefaultUpdate(void);
void State_DefaultDrawSub(void);
void State_DefaultVBlank(void);
void State_DefaultPostVBlank(void);
void State_DefaultOnMessage(void);
void StateMsg_Dtor(void);
void StateMsg_DeletingDtor(void);
void BottomWindow_Dtor(void);
void BottomWindow_DeletingDtor(void);
void WindowModeMsg_Dtor(void);
void WindowModeMsg_DeletingDtor(void);
void ConsObj_Dtor(void);
void ConsObj_DeletingDtor(void);
#pragma explicit_zero_data on
extern const u32 s_BuildPlacement_Update_FR[] = {
    0x00000000, 0x00000002, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000004, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000004, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000006, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000005, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000003, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000002, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
};
/* {x, y} of the four scroll arrows (up, down, left, right); 24x24 touch cells. */
extern const BpArrowPos s_BuildPlacementArrowPos[] = {
    { 116,   0 },
    { 116, 168 },
    {   0,  84 },
    { 232,  84 },
};
extern const MenuTemplates s_MenuTemplates_02148688 = { { { 0, 3 }, { 0, 2 }, { 0, 4 } }, { { 4 }, { 6 }, { 5 }, { 3 }, { 2 } } };
/* Weak TouchRect vtable copy of this TU (the linker uses src/map_area_view_02004070.cpp's, vtbl_TouchRect). */
void *data_02175468[] = {
    NULL, NULL, (void *)TouchRect_Dtor, (void *)TouchRect_DeletingDtor, NULL, NULL,
};
void *vtbl_BuildPlacement[] = {
    (void *)BuildPlacement_Dtor, (void *)BuildPlacement_DeletingDtor, (void *)BuildPlacement_Update,
    (void *)BuildPlacement_Draw, (void *)State_DefaultDrawMain, (void *)BuildPlacement_Load,
    (void *)BuildPlacement_PostVBlank, (void *)State_DefaultOnNewDay, (void *)State_DefaultVfunc20,
    (void *)State_DefaultVfunc24, (void *)FieldStateBase_OnMessage, NULL,
    NULL, NULL, (void *)State_DeletingDtor,
    (void *)State_DefaultUpdate, (void *)State_DefaultDrawSub, (void *)State_DefaultDrawMain,
    (void *)State_DefaultVBlank, (void *)State_DefaultPostVBlank, (void *)State_DefaultOnNewDay,
    (void *)State_DefaultVfunc20, (void *)State_DefaultVfunc24, (void *)State_DefaultOnMessage,
    NULL, NULL, (void *)StateMsg_Dtor,
    (void *)StateMsg_DeletingDtor, NULL, NULL,
    (void *)BottomWindow_Dtor, (void *)BottomWindow_DeletingDtor, NULL,
    NULL, (void *)WindowModeMsg_Dtor, (void *)WindowModeMsg_DeletingDtor,
    NULL, NULL, (void *)ConsObj_Dtor,
    (void *)ConsObj_DeletingDtor,
};
char s_Txt_BuildPlacement_Update_FR[] = "Non.\nCet espace est d\xc2j\xbc utilis\xc2.\nRegarde.\x05";
char s_Txt_BuildPlacement_Update_DE[] = "Nein.\nPlatz ist schon besetzt!\nPass auf!\x05";
char s_Txt_BuildPlacement_Update_IT[] = "No.\nQuella zona \xc1 gi\xbc occupata.\nGuarda.\x05";
char s_Txt_BuildPlacement_Update_ES[] = "No.\nEse espacio ya fue usado.\nMira.\x05";
char s_Txt_BuildPlacement_Update_EN[] = "No.\nThat space is used already.\nLook.\x05";
char s_Txt_BuildPlacement_Update_1_FR[] = "H\xc2 ! \nTu ne peux pas d\xc2molir \xc0" "a.\x05";
char s_Txt_BuildPlacement_Update_1_DE[] = "Hey, Kumpel. Der Abriss ist\nnicht m\xccglich!\x05";
char s_Txt_BuildPlacement_Update_1_IT[] = "Ehi, amico. \nNon puoi demolirlo.\x05";
char s_Txt_BuildPlacement_Update_1_ES[] = "Oye, amigo.\nNo puedes demoler eso.\x05";
char s_Txt_BuildPlacement_Update_1_EN[] = "Hey, dude. \nYou can't demolish that.\x05";
char s_Txt_BuildPlacement_Update_2_FR[] = "Le sol de cet espace n'est pas\nadapt\xc2 \xbc cette construction.\x05";
char s_Txt_BuildPlacement_Update_2_DE[] = "Der Boden hier ist nicht\ndaf\xd0r geeignet!\x05";
char s_Txt_BuildPlacement_Update_2_IT[] = "La terra in quella zona non \xc1\nadatta per quella costruzione.\x05";
char s_Txt_BuildPlacement_Update_2_ES[] = "La tierra en ese espacio no\nsirve para construir eso.\x05";
char s_Txt_BuildPlacement_Update_2_EN[] = "The soil in that space is not\nsuitable to build that.\x05";
char s_Txt_BuildPlacement_Update_3_FR[] = "Cet emplacement convient-il ?\x05";
char s_Txt_BuildPlacement_Update_3_DE[] = "Alles auf dieser Position\nwird entfernt. In Ordnung?\x05";
char s_Txt_BuildPlacement_Update_3_IT[] = "Eliminer\xc9 tutto ci\xc9 che\nsi trova gi\xbc su quel terreno.\x05";
char s_Txt_BuildPlacement_Update_3_ES[] = "Se eliminar\xbd todo lo que hay\nen esta parte del terreno.\x05";
char s_Txt_BuildPlacement_Update_3_EN[] = "The existing building will be\nremoved. Is that okay?\x05";
char s_Txt_BuildPlacement_Update_4_FR[] = "Non";
char s_Txt_BuildPlacement_Update_5_FR[] = "Oui";
char s_Txt_BuildPlacement_Update_6_FR[] = "Construire ici ?";
char s_Txt_BuildPlacement_Update_4_DE[] = "Nein";
char s_Txt_BuildPlacement_Update_5_DE[] = "Ja";
char s_Txt_BuildPlacement_Update_6_DE[] = "Hier bauen?";
char s_Txt_BuildPlacement_Update_4_IT[] = "No";
char s_Txt_BuildPlacement_Update_5_IT[] = "S\xc4";
char s_Txt_BuildPlacement_Update_6_IT[] = "Costruire qui?";
char s_Txt_BuildPlacement_Update_4_ES[] = "S\xc5";
char s_Txt_BuildPlacement_Update_5_ES[] = "\xd3Quieres construir aqu\xc5?";
char s_Txt_BuildPlacement_Update_4_EN[] = "Yes";
char s_Txt_BuildPlacement_Update_5_EN[] = "Build it here?";
char s_Txt_BuildPlacement_Update_7_FR[] = "D\xc2truire ?";
char s_Txt_BuildPlacement_Update_7_DE[] = "Abrei\xbb" "en?";
char s_Txt_BuildPlacement_Update_7_IT[] = "Demolire?";
char s_Txt_BuildPlacement_Update_6_ES[] = "\xd3" "Demoler?";
char s_Txt_BuildPlacement_Update_6_EN[] = "Demolish it?";
char s_Txt_BuildPlacement_Update_8_FR[] = "OK, commen\xc0ons.\x05";
char s_Txt_BuildPlacement_Update_8_DE[] = "Ich verstehe.\x05";
char s_Txt_BuildPlacement_Update_8_IT[] = "Ok, mettiamoci al lavoro.\x05";
char s_Txt_BuildPlacement_Update_7_ES[] = "De acuerdo, comencemos.\x05";
char s_Txt_BuildPlacement_Update_7_EN[] = "Okay, let's get started.\x05";
char s_Txt_BuildPlacement_Update_9_FR[] = "O\xcd veux-tu placer \xc0" "a ?\x05";
char s_Txt_BuildPlacement_Update_10_FR[] = "Choisis un emplacement.\x05";
char s_Txt_BuildPlacement_Update_9_DE[] = "Wo soll es dann hin?\x05";
char s_Txt_BuildPlacement_Update_10_DE[] = "Was willst du abrei\xbb" "en?\x05";
char s_Txt_BuildPlacement_Update_9_IT[] = "Allora dove vuoi metterlo?\x05";
char s_Txt_BuildPlacement_Update_10_IT[] = "Cosa vuoi demolire?\x05";
char s_Txt_BuildPlacement_Update_8_ES[] = "\xd3" "D\xcande lo quieres?\x05";
char s_Txt_BuildPlacement_Update_9_ES[] = "\xd3Qu\xc2 quieres demoler?\x05";
char s_Txt_BuildPlacement_Update_8_EN[] = "Where do you want it then?\x05";
char s_Txt_BuildPlacement_Update_9_EN[] = "What do you want to demolish?\x05";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
