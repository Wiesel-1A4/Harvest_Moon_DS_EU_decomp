/* Talk window with its own screen, main-engine variant: constructor and destructors (TalkScreenState.h). */

#include "game/TalkScreenState.h"

#define REG_POWER_CNT (*(volatile u16 *)0x04000304)

extern "C" {

extern const void *s_WindowFrameTemplates[];
extern char _ZTVN2vt9U16Buf768E[];
extern char _ZTVN2vt9U16Buf768E[];
extern char vtbl_LocalU16Buffer[];
extern char vtbl_TalkScreenMain[];
void IArrayU16_DtorBody(void *self);
void SizeBase_Dtor(void *self);
SizeBase *SizeBase_Construct(void *self, int width, int height);
void ArrayU16x768_Construct(void *self);
TalkState *TalkState_ConstructBase(TalkState *self, StateMachine *owner, int id, int mainScreen, int a4);
TalkState *TalkState_BaseDtor(TalkState *self);
void MainScreen_InitDisplay(void);
void _ZdlPv(void *p);
void MIi_CpuCopyFast(const void *src, void *dst, u32 size);

// 0x02018138
TalkScreenState *TalkScreenMain_Construct(TalkScreenState *self, StateMachine *owner, int id, int a3, int screen) {
    TalkState_ConstructBase(self, owner, id, 0, a3);
    self->vtable = vtbl_TalkScreenMain;
    SCREEN_CONSTRUCT(self->screen);
    self->owner->unk28 = 1;
    MainScreen_InitDisplay();
    U16BUF_COPY(s_WindowFrameTemplates[screen], self->screen);
    REG_POWER_CNT &= ~0x8000;
    return self;
}

// 0x02018218
TalkScreenState *TalkScreenMain_Dtor(TalkScreenState *self) {
    self->vtable = vtbl_TalkScreenMain;
    REG_POWER_CNT |= 0x8000;
    U16BUF_DESTROY(self->screen);
    TalkState_BaseDtor(self);
    return self;
}

// 0x02018264
TalkScreenState *TalkScreenMain_DeletingDtor(TalkScreenState *self) {
    self->vtable = vtbl_TalkScreenMain;
    REG_POWER_CNT |= 0x8000;
    U16BUF_DESTROY(self->screen);
    TalkState_BaseDtor(self);
    _ZdlPv(self);
    return self;
}

// 0x020182b8
TalkScreenState *TalkScreenMain_DtorBody(TalkScreenState *self) {
    self->vtable = vtbl_TalkScreenMain;
    REG_POWER_CNT |= 0x8000;
    U16BUF_DESTROY(self->screen);
    TalkState_BaseDtor(self);
    return self;
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void TalkScreenMain_Dtor(void);
void TalkScreenMain_DeletingDtor(void);
void TalkScreenMain_Update(void);
void TalkScreenMain_Draw(void);
void TalkScreenMain_DrawMain(void);
void TalkScreenMain_VBlank(void);
void TalkScreenMain_PostVBlank(void);
void State_DefaultOnNewDay(void);
void State_DefaultVfunc20(void);
void State_DefaultVfunc24(void);
void TalkState_OnMessage(void);
void _ZN2vt9U16Buf768D1Ev(void);
void _ZN2vt9U16Buf768D0Ev(void);
void _ZN2vt9U16Buf7683PtrEi(void);
void _ZNK2vt9U16Buf7683PtrEi(void);
void _ZN2vt9U16Buf7684DataEv(void);
void _ZNK2vt9U16Buf7684DataEv(void);
void _ZNK2vt9U16Buf7688ByteSizeEv(void);
void _ZThn12_N2vt9U16Buf768D1Ev(void);
void _ZThn12_N2vt9U16Buf768D0Ev(void);
void _ZN5ArrayItLi768EE5BeginEv(void);
void _ZNK5ArrayItLi768EE5BeginEv(void);
void _ZN5ArrayItLi768EE3EndEv(void);
void _ZNK5ArrayItLi768EE3EndEv(void);
void _ZNK5ArrayItLi768EE4SizeEv(void);
void _ZN5ArrayItLi768EE2AtEi(void);
void _ZNK5ArrayItLi768EE2AtEi(void);
void _ZNK5ArrayItLi768EE6OffsetEv(void);
void ScreenBuf_Dtor(void);
void ScreenBuf_DeletingDtor(void);
void ArrayU16x768_Dtor(void);
void ArrayU16x768_DeletingDtor(void);
void Vt02174c8c_Dtor(void);
void Vt02174c8c_DeletingDtor(void);
void SizeBase_VDtor(void);
void SizeBase_DeletingDtor(void);
#pragma explicit_zero_data on
u32 data_021774e4[] = {
    0x00000000, 0x00000000,
};
void *vtbl_TalkScreenMain[] = {
    (void *)TalkScreenMain_Dtor, (void *)TalkScreenMain_DeletingDtor, (void *)TalkScreenMain_Update,
    (void *)TalkScreenMain_Draw, (void *)TalkScreenMain_DrawMain, (void *)TalkScreenMain_VBlank,
    (void *)TalkScreenMain_PostVBlank, (void *)State_DefaultOnNewDay, (void *)State_DefaultVfunc20,
    (void *)State_DefaultVfunc24, (void *)TalkState_OnMessage, NULL,
    NULL, (void *)_ZN2vt9U16Buf768D1Ev, (void *)_ZN2vt9U16Buf768D0Ev,
    (void *)_ZN2vt9U16Buf7683PtrEi, (void *)_ZNK2vt9U16Buf7683PtrEi, (void *)_ZN2vt9U16Buf7684DataEv,
    (void *)_ZNK2vt9U16Buf7684DataEv, (void *)_ZNK2vt9U16Buf7688ByteSizeEv, NULL,
    NULL, (void *)_ZThn12_N2vt9U16Buf768D1Ev, (void *)_ZThn12_N2vt9U16Buf768D0Ev,
    (void *)_ZN5ArrayItLi768EE5BeginEv, (void *)_ZNK5ArrayItLi768EE5BeginEv, (void *)_ZN5ArrayItLi768EE3EndEv,
    (void *)_ZNK5ArrayItLi768EE3EndEv, (void *)_ZNK5ArrayItLi768EE4SizeEv, (void *)_ZN5ArrayItLi768EE2AtEi,
    (void *)_ZNK5ArrayItLi768EE2AtEi, (void *)_ZNK5ArrayItLi768EE6OffsetEv, NULL,
    NULL, (void *)ScreenBuf_Dtor, (void *)ScreenBuf_DeletingDtor,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, (void *)ArrayU16x768_Dtor, (void *)ArrayU16x768_DeletingDtor,
    (void *)_ZN5ArrayItLi768EE5BeginEv, (void *)_ZNK5ArrayItLi768EE5BeginEv, (void *)_ZN5ArrayItLi768EE3EndEv,
    (void *)_ZNK5ArrayItLi768EE3EndEv, (void *)_ZNK5ArrayItLi768EE4SizeEv, (void *)_ZN5ArrayItLi768EE2AtEi,
    (void *)_ZNK5ArrayItLi768EE2AtEi, (void *)_ZNK5ArrayItLi768EE6OffsetEv, NULL,
    NULL, (void *)Vt02174c8c_Dtor, (void *)Vt02174c8c_DeletingDtor,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, (void *)SizeBase_VDtor, (void *)SizeBase_DeletingDtor,
    NULL, NULL,
};
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
