#include "game/UiScreen.h"
#include "game/MenuState.h"
#include "game/TextPrinter.h"
#include "game/data_table.h"

/* Members of MusicPlayer with their real types (the shared struct keeps byte arrays). */
#define E20C_SCREEN(self) (((MenuState *)(self))->screen)
#define E20C_WINDOW(self) ((TextWindow *)(self)->obj27AC)
#define E20C_TEXT(self) ((TextRenderer *)&(self)->obj2D84)
#define E20C_OBJ(self, i) ((IconSpriteView *)((u8 *)&(self)->elems[0].obj + (i) * 32))
#define E20C_OBJ2(self, i) ((IconSpriteView *)&((u8 *)&(self)->elems[0].obj)[(i) * 32])
#define E20C_OBJ3(self, i) ((IconSpriteView *)((u8 *)&(self)->elems[0].obj + (u32)(i) * 32))
#define E20C_B2(self) (&(self)->button2400)

extern "C" {
void MenuState_Construct(void *self, StateMachine *owner, int id, int screen);
void *__cxa_vec_ctor(void *array, u32 count, u32 size, void *ctor, void *dtor);
void TextWindow_Construct(TextWindow *self, int main);
void TextRenderer_Construct(TextRenderer *self, int main);
BOOL GameFlag_Test(int flag);
void TextWindow_Setup(TextWindow *win, int x, int y, int w, int h, int rows);
void TextWindow_FillFrame(TextWindow *win, u16 *screen, int a2);
void TextWindow_SetScrollSpeed(TextWindow *win, int a1, int a2);
void TextRenderer_SetArea1Chr(TextRenderer *self, u16 chr);
void TextRenderer_UseArea1(TextRenderer *self);
void TextWindow_AddItem(TextWindow *win, void *item);
u16 Sprite_GetEndTile(IconSpriteView *self);
/* printf-like (variadic) */
int TextRenderer_Print(TextRenderer *self, void *screen, int x, int y, const char *fmt, ...);
void G2x_SetBlendAlpha_(u32 *ptr, int plane1, int plane2, int ev1, int ev2);
void MIi_CpuCopyFast(const void *src, void *dst, u32 size);
u16 MusicPlayer_GetUnk8(void);
void Fade_Start(int a0, int a1, int a2);
extern char s_Txt_MusicPlayer_Construct_0[];
extern u32 g_VramFreeOffset;
extern char s_Txt_MusicPlayer_Construct_1[];
extern char s_TextBoxScreen[];
extern char s_WindowMode1Cells[];
void MusicPlayer_SetUnk8(u16 bgm);
int Sound_PlaySeq(int se, int a1);
int MenuState_Update(void *self, void *scene);
void TextWindow_Update(TextWindow *win, int a1);
void MusicPlayer_SelectSong(MusicPlayer *self, int row);
void Sound_SetTrackPitch(int a0, int a1);
void MusicPlayer_HighlightRow(MusicPlayer *self, int row);
int FieldScene_GetBgm(void *scene);
void MusicPlayer_PlayBgm(MusicPlayer *self, int bgm);
extern char g_TouchFlags[];
extern char g_TouchX[];
extern char g_TouchY[];

extern char vtbl_HeapArrayU8[];
extern char vtbl_MusicPlayer[];
void MusicPlayerEntry_Dtor(MusicPlayerEntry *self);
MusicPlayerEntry *MusicPlayerEntry_Construct(MusicPlayerEntry *self);
void SizeBase_Dtor(void *self);
void HeapArrayU16_Dtor2(void *self);
void MenuState_DtorBody(MusicPlayer *self);
void MenuState_Draw(MusicPlayer *self);
void MenuState_Load(MusicPlayer *self);
void MenuState_PostVBlank(MusicPlayer *self, int arg);
void TextWindow_Draw(void *self, int a1);
void TextWindow_LoadVram(void *self);
void __cxa_vec_cleanup(void *array, int count, int size, void (*dtor)(void *));

/*
 * Draft of MusicPlayer_Construct (DIFF 40.3%, size 0x614 vs 0x62c). Differences: the PostText message gets
 * text/vptr/8 in r4/r1/r0 (ROM: r8/r5/r4 with the vptr/type stores after the temporary's zeroing),
 * because mwcc keeps the second button pointer (self + 0x2400) alive in r5 and reuses it for
 * unk2480 / &button2400 / its touch fields (ROM recomputes `add rX, r6, #0x2400` and instead reuses
 * the constants 8 and 0x18 left in r4); the screen address self + 0x1DB0 is CSE'd across the
 * element loop into a stack slot (ROM recomputes it); in the loop &elems[i].obj becomes one hoisted
 * pointer induction variable (ROM: offset i * 32 in a stack slot, base self + 0x2490 re-added).
 * Spill slots of i / tile / c0 / c1 already match with `u16 c1; u16 c0;` declared before `tile`.
 * [UX] now 99.2 % (3 lines): the Sprite_GetEndTile argument spelled through a `const u8 *` base (the
 * third spelling keeps the shared i * 32 IV); `u32 tile = (u16)(...)` (4-byte spilled local: its
 * reload is no longer ordered after the outgoing-argument store). [VX] MATCH: `c0 = chr; c1 = chr + 1;`
 * written inside the j loop (loop-invariant, hoisted into the preheader after `j = 0` and the field
 * address hoists - the c1 spill store then follows `mov sb, #0; add r8, r6, #0x3ac` as in the ROM).
 */

namespace mpret {
extern "C" ConsObj *ConsObj_Construct(ConsObj *self);
extern "C" ConsMsgObj *ConsMsg_Init(ConsMsgObj *msg);
extern "C" TextWindow *TextWindow_Construct(TextWindow *self, int main);
extern "C" TextRenderer *TextRenderer_Construct(TextRenderer *self, int main);
}

// 0x0204e20c
/* draft: */
MusicPlayer *MusicPlayer_Construct(MusicPlayer *self, StateMachine *owner) {
    MenuState_Construct(self, owner, 0x3d, 1);
    self->vtable = vtbl_MusicPlayer;
    mpret::ConsObj_Construct(&self->res23B4);
    UI_BUTTON_CONSTRUCT(p, self->button23C0, (_ZTV13UiTouchButton + 0x8), (_ZTV13UiTouchButton + 0x24));
    UI_BUTTON_CONSTRUCT(p, self->button2400, (_ZTV13UiTouchButton + 0x8), (_ZTV13UiTouchButton + 0x24));
    mpret::ConsObj_Construct(&self->res2444);
    UiButtonSprite_Construct2(&self->obj2450);
    __cxa_vec_ctor(self->elems, 25, sizeof(MusicPlayerEntry), (void *)MusicPlayerEntry_Construct, (void *)MusicPlayerEntry_Dtor);
    mpret::TextWindow_Construct(E20C_WINDOW(self), 0);
    mpret::TextRenderer_Construct(E20C_TEXT(self), 0);
    mpret::ConsMsg_Init(&self->text2DB8);
    StateMachine_PostText(owner, s_Txt_MusicPlayer_Construct_0, 0, 0, 0);
    ConsMsg_LoadBlock(&self->text2DB8, 3, 4);
    ConsObj_LoadSub(&self->res2444, 0x17, 8, 1, 1);
    CellSprite_LoadCells(&self->obj2450, &self->res2444, 0);
    self->unk2480 = 0x78;
    self->obj2450.pos.x = self->unk2480 << 8;
    self->obj2450.pos.y = 0x5000;
    self->obj2450.pos.flagsE |= 4;
    self->unk2482 = 0x1000;
    ConsObj_Load(&self->res23B4, 4, self->res2444.NextTileSlot(), 3, 0);
    CellSprite_LoadCells(E20C_B2(self), &self->res23B4, 1);
    E20C_B2(self)->pos.x = 0x1000;
    E20C_B2(self)->pos.y = 0xb400;
    E20C_B2(self)->touch.x = -0x10;
    E20C_B2(self)->touch.y = -0xc;
    E20C_B2(self)->touch.w = 0x20;
    E20C_B2(self)->touch.h = 0x18;
    CellSprite_LoadCells(&self->button23C0, &self->res23B4, 0);
    self->button23C0.pos.x = 0x1000;
    self->button23C0.pos.y = 0x9c00;
    self->button23C0.touch.x = -0x10;
    self->button23C0.touch.y = -0xc;
    self->button23C0.touch.w = 0x20;
    self->button23C0.touch.h = 0x18;
    for (int i = 0; i < 25; i++) {
        self->elems[i].enabled = GameFlag_Test(i + 0x2e);
    }
    TextWindow_Setup(E20C_WINDOW(self), 4, 8, 0x1c, 0x10, 0x34);
    TextWindow_FillFrame(E20C_WINDOW(self), &E20C_SCREEN(self).arr.At(0), 1);
    TextWindow_SetScrollSpeed(E20C_WINDOW(self), 0x10, 0);
    TextRenderer_SetArea1Chr(E20C_TEXT(self), g_VramFreeOffset >> 5);
    TextRenderer_UseArea1(E20C_TEXT(self));
    u16 c1;
    u16 c0;
    u32 tile = (u16)(self->res23B4.tileSlot + self->res23B4.tileBlocks);
    for (int i = 0; i < 25; i++) {
        if (self->elems[i].enabled) {
            Icon_LoadGraphic(E20C_OBJ(self, i), 0x21, i, tile, i, 0);
            self->elems[i].obj.pos.x = 0x2800;
            self->elems[i].obj.pos.y = ((i * 2 + 1) * 8 + 8) << 8;
            self->elems[i].obj.pos.unkC = 3;
            TextWindow_AddItem(E20C_WINDOW(self), E20C_OBJ2(self, i));
            tile = Sprite_GetEndTile((IconSpriteView *)((const u8 *)&self->elems[0].obj + i * 32));
            TextRenderer_Print(E20C_TEXT(self), E20C_WINDOW(self), 6, i * 2 + 1, ConsMsg_Get(&self->text2DB8, i + 2));
        } else {
            int chr = TextRenderer_Print(E20C_TEXT(self), E20C_WINDOW(self), 6, i * 2 + 1, s_Txt_MusicPlayer_Construct_1);
            for (int j = 0; j < 20; j += 2) {
                c0 = chr;
                c1 = chr + 1;
                ((ScreenBuf *)E20C_WINDOW(self))->Set(j + 8, i * 2 + 1, c0);
                ((ScreenBuf *)E20C_WINDOW(self))->Set(j + 8, i * 2 + 2, c1);
            }
        }
    }
    G2x_SetBlendAlpha_((u32 *)0x04001050, 0, 2, 0x10, 0);
    MIi_CpuCopyFast(s_TextBoxScreen, &((IArray<u16> *)((u8 *)self + 0x1db0))->At(0), s_WindowMode1Cells - s_TextBoxScreen);
    self->selected = 0x1a;
    self->state = 0;
    self->closing = 0;
    self->savedBgm = MusicPlayer_GetUnk8();
    Fade_Start(2, 1, 0);
    return self;
}

// 0x0204e838
void MusicPlayerEntry_Dtor(MusicPlayerEntry *self) {
}

// 0x0204e83c
MusicPlayerEntry *MusicPlayerEntry_Construct(MusicPlayerEntry *self) {
    UiIconSprite_Construct(&self->obj);
    return self;
}


// 0x0204e854
MusicPlayer *MusicPlayer_Dtor(MusicPlayer *self) {
    self->vtable = vtbl_MusicPlayer;
    *(vu16 *)0x04001050 = 0;
    self->text2DB8.Destroy();
    HeapArrayU8_Destroy(&self->obj2D84);
    HeapArrayU16_Dtor2(self->obj2D78);
    SizeBase_Dtor(self->obj2D6C);
    HeapArrayU16_Dtor2(self->obj27B8);
    SizeBase_Dtor(self->obj27AC);
    __cxa_vec_cleanup(self->elems, 25, sizeof(MusicPlayerEntry), (void (*)(void *))MusicPlayerEntry_Dtor);
    self->res2444.Destroy();
    self->res23B4.Destroy();
    MenuState_DtorBody(self);
    return self;
}

// 0x0204e968
MusicPlayer *MusicPlayer_DeletingDtor(MusicPlayer *self) {
    self->vtable = vtbl_MusicPlayer;
    *(vu16 *)0x04001050 = 0;
    self->text2DB8.Destroy();
    HeapArrayU8_Destroy(&self->obj2D84);
    HeapArrayU16_Dtor2(self->obj2D78);
    SizeBase_Dtor(self->obj2D6C);
    HeapArrayU16_Dtor2(self->obj27B8);
    SizeBase_Dtor(self->obj27AC);
    __cxa_vec_cleanup(self->elems, 25, sizeof(MusicPlayerEntry), (void (*)(void *))MusicPlayerEntry_Dtor);
    self->res2444.Destroy();
    self->res23B4.Destroy();
    MenuState_DtorBody(self);
    _ZdlPv(self);
    return self;
}

/* Pitch reset of the music track (scene record +0x7A0). */
static inline void MP_CheckPitch(void *scene) {
    u8 *p = *(u8 **)((u8 *)scene + 0x7a0);
    if (p[0x1d] / 5 * 4 <= p[3]) {
        Sound_SetTrackPitch(0, -0x20);
    }
}

// 0x0204ea84
/* Update: exit button, intro (text, sprite slide-in with the blend), then song selection by touch. */
int MusicPlayer_Update(MusicPlayer *self, void *scene) {
    if (Fade_IsActive(0)) {
        return 0;
    }
    self->button2400.VCall3();
    if (self->button2400.touch.state == 1) {
        MusicPlayer_SetUnk8(self->savedBgm);
        Sound_PlaySeq(0x6d, 2);
        self->closing = 1;
        Fade_Start(7, 1, 0);
        return 0;
    }
    if (MenuState_Update(self, scene)) {
        return 0;
    }
    switch (self->state) {
    case 0:
        StateMachine_Post(self->owner, 8, (u32)ConsMsg_Get(&self->text2DB8, 0), 2, 1, 0);
        self->state++;
        return 0;
    case 1: {
        self->unk2480 += 8;
        self->obj2450.pos.x = self->unk2480 << 8;
        self->unk2482 -= 0x100;
        s16 v = self->unk2482 >> 8;
        if (v < 0) {
            v = 0;
        }
        *(vu16 *)0x04001052 = v | ((0x10 - v) << 8);
        if (v <= 0) {
            self->state++;
        }
        return 0;
    }
    }
    TextWindow_Update(E20C_WINDOW(self), 1);
    if ((*(u8 *)g_TouchFlags & 8) && (*(u16 *)g_TouchX >> 3) >= 4 && (*(u16 *)g_TouchX >> 3) < 0x1c) {
        u32 row = ((*(u16 *)g_TouchY >> 3) - 9) >> 1;
        if (row < 7) {
            MusicPlayer_SelectSong(self, row + (E20C_WINDOW(self)->scrollY >> 4));
            MP_CheckPitch(scene);
            return 0;
        }
    }
    self->button23C0.VCall3();
    if (self->button23C0.touch.state == 2) {
        Sound_PlaySeq(0x6d, 2);
        MusicPlayer_HighlightRow(self, 0x1a);
        MusicPlayer_PlayBgm(self, FieldScene_GetBgm(scene));
        MP_CheckPitch(scene);
        StateMachine_Post(self->owner, 8, (u32)ConsMsg_Get(&self->text2DB8, 1), 0, 0, 0);
        return 0;
    }
    return 0;
}

// 0x0204edf4
void MusicPlayer_Draw(MusicPlayer *self) {
    MenuState_Draw(self);
    self->button23C0.VCall2();
    E20C_B2(self)->VCall2();
    self->obj2450.VCall2();
    TextWindow_Draw(self->obj27AC, 1);
}

// 0x0204ee48
void MusicPlayer_Load(MusicPlayer *self) {
    MenuState_Load(self);
    TextWindow_LoadVram(self->obj27AC);
}

// 0x0204ee64
void MusicPlayer_PostVBlank(MusicPlayer *self, int arg) {
    if (Fade_IsActive(0)) {
        return;
    }
    if (self->closing) {
        StateArg a;
        a.unk0 = 0;
        StateMachine_ChangeState(self->owner, 0x38, &a, 0);
        return;
    }
    MenuState_PostVBlank(self, arg);
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void MusicPlayer_Dtor(void);
void MusicPlayer_DeletingDtor(void);
void MusicPlayer_Update(void);
void MusicPlayer_Draw(void);
void State_DefaultDrawMain(void);
void MusicPlayer_Load(void);
void MusicPlayer_PostVBlank(void);
void State_DefaultOnNewDay(void);
void State_DefaultVfunc20(void);
void State_DefaultVfunc24(void);
void MenuState_OnMessage(void);
void StateMsg_Dtor(void);
void StateMsg_DeletingDtor(void);
void ConsMsg_Dtor(void);
void ConsMsg_DeletingDtor(void);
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
void HeapArrayU8_Dtor(void);
void HeapArrayU8_DeletingDtor(void);
void HeapArrayU8_Begin(void);
void HeapArrayU8_BeginConst(void);
void HeapArrayU8_End(void);
void HeapArrayU8_EndConst(void);
void HeapArrayU8_Size(void);
void HeapArrayU8_At(void);
void HeapArrayU8_AtConst(void);
void HeapArrayU8_Offset(void);
void HeapArrayU16_Dtor(void);
void HeapArrayU16_DeletingDtor(void);
void _ZN9HeapArrayItE5BeginEv(void);
void _ZNK9HeapArrayItE5BeginEv(void);
void _ZN9HeapArrayItE3EndEv(void);
void _ZNK9HeapArrayItE3EndEv(void);
void _ZNK9HeapArrayItE4SizeEv(void);
void _ZN9HeapArrayItE2AtEi(void);
void _ZNK9HeapArrayItE2AtEi(void);
void _ZNK9HeapArrayItE6OffsetEv(void);
#pragma explicit_zero_data on
u32 data_02181898[] = {
    0xffff0000, 0x00000000, 0x00000002, 0x00000004, 0x00000000, 0x00000000,
};
void *vtbl_MusicPlayer[] = {
    (void *)MusicPlayer_Dtor, (void *)MusicPlayer_DeletingDtor, (void *)MusicPlayer_Update,
    (void *)MusicPlayer_Draw, (void *)State_DefaultDrawMain, (void *)MusicPlayer_Load,
    (void *)MusicPlayer_PostVBlank, (void *)State_DefaultOnNewDay, (void *)State_DefaultVfunc20,
    (void *)State_DefaultVfunc24, (void *)MenuState_OnMessage, NULL,
    NULL, (void *)StateMsg_Dtor, (void *)StateMsg_DeletingDtor,
    NULL, NULL, (void *)ConsMsg_Dtor,
    (void *)ConsMsg_DeletingDtor, NULL, NULL,
    (void *)ConsObj_Dtor, (void *)ConsObj_DeletingDtor, NULL,
    NULL, (void *)_ZN12UiButtonBaseD1Ev, (void *)_ZN12UiButtonBaseD0Ev,
    (void *)_ZN12UiButtonBase4DrawEv, (void *)_ZN12UiButtonBase6UpdateEv, (void *)_ZN12UiButtonBase7VFunc10Ev,
    NULL, NULL, (void *)_ZThn48_N12UiButtonBaseD1Ev,
    (void *)_ZThn48_N12UiButtonBaseD0Ev, NULL, NULL,
    (void *)_ZN11UiTouchBaseD1Ev, (void *)_ZN11UiTouchBaseD0Ev, NULL,
    NULL, (void *)HeapArrayU8_Dtor, (void *)HeapArrayU8_DeletingDtor,
    (void *)HeapArrayU8_Begin, (void *)HeapArrayU8_BeginConst, (void *)HeapArrayU8_End,
    (void *)HeapArrayU8_EndConst, (void *)HeapArrayU8_Size, (void *)HeapArrayU8_At,
    (void *)HeapArrayU8_AtConst, (void *)HeapArrayU8_Offset, NULL,
    NULL, (void *)HeapArrayU16_Dtor, (void *)HeapArrayU16_DeletingDtor,
    (void *)_ZN9HeapArrayItE5BeginEv, (void *)_ZNK9HeapArrayItE5BeginEv, (void *)_ZN9HeapArrayItE3EndEv,
    (void *)_ZNK9HeapArrayItE3EndEv, (void *)_ZNK9HeapArrayItE4SizeEv, (void *)_ZN9HeapArrayItE2AtEi,
    (void *)_ZNK9HeapArrayItE2AtEi, (void *)_ZNK9HeapArrayItE6OffsetEv,
};
U8Table<4> s_Txt_MusicPlayer_Construct_0 = { {
    0, 0, 0, 0,
} };
CharTable<4> s_Txt_MusicPlayer_Construct_1 = { "? \0" };
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
