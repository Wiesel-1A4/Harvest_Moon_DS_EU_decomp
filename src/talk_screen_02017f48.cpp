/* Talk window with its own screen, sub-engine variant: constructor and destructors (TalkScreenState.h). */

#include "game/TalkScreenState.h"

extern "C" {

extern const void *s_WindowFrameTemplates[];
extern char _ZTVN2vt9U16Buf768E[];
extern char _ZTVN2vt9U16Buf768E[];
extern char vtbl_LocalU16Buffer[];
extern char vtbl_TalkScreenSub[];
void IArrayU16_DtorBody(void *self);
void SizeBase_Dtor(void *self);
SizeBase *SizeBase_Construct(void *self, int width, int height);
void ArrayU16x768_Construct(void *self);
TalkState *TalkState_ConstructBase(TalkState *self, StateMachine *owner, int id, int mainScreen, int a4);
TalkState *TalkState_BaseDtor(TalkState *self);
void SubScreen_InitDisplay(void);
void _ZdlPv(void *p);
void MIi_CpuCopyFast(const void *src, void *dst, u32 size);

// 0x02017f48
TalkScreenState *TalkScreenSub_Construct(TalkScreenState *self, StateMachine *owner, int id, int a3, int screen) {
    TalkState_ConstructBase(self, owner, id, 1, a3);
    self->vtable = vtbl_TalkScreenSub;
    SCREEN_CONSTRUCT(self->screen);
    self->owner->unk28 = 1;
    SubScreen_InitDisplay();
    U16BUF_COPY(s_WindowFrameTemplates[screen], self->screen);
    return self;
}

// 0x02018014
TalkScreenState *TalkScreenSub_Dtor(TalkScreenState *self) {
    U16BUF_DESTROY(self->screen);
    TalkState_BaseDtor(self);
    return self;
}

// 0x02018040
TalkScreenState *TalkScreenSub_DeletingDtor(TalkScreenState *self) {
    U16BUF_DESTROY(self->screen);
    TalkState_BaseDtor(self);
    _ZdlPv(self);
    return self;
}

// 0x02018074
TalkScreenState *TalkScreenSub_DtorBody(TalkScreenState *self) {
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
void TalkScreenSub_Dtor(void);
void TalkScreenSub_DeletingDtor(void);
void TalkScreenSub_Update(void);
void TalkScreenSub_Draw(void);
void TalkScreenSub_DrawMain(void);
void TalkScreenSub_VBlank(void);
void TalkScreenSub_PostVBlank(void);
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
u32 data_021773b8[] = {
    0x00000000, 0x00000000,
};
void *vtbl_TalkScreenSub[] = {
    (void *)TalkScreenSub_Dtor, (void *)TalkScreenSub_DeletingDtor, (void *)TalkScreenSub_Update,
    (void *)TalkScreenSub_Draw, (void *)TalkScreenSub_DrawMain, (void *)TalkScreenSub_VBlank,
    (void *)TalkScreenSub_PostVBlank, (void *)State_DefaultOnNewDay, (void *)State_DefaultVfunc20,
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
    NULL, NULL, (void *)0x4,
    (void *)0x2,
};
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
