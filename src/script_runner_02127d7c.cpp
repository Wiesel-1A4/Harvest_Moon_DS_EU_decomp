#include "game/GameData.h"
#include "game/ScriptVM.h"

extern "C" {

extern const char *const tbl_ScriptFileByLang[];  /* script/Script{E,F,G,I,S,US}.bin by language - 1 */
extern char vtbl_ScriptRunner[];               /* ScriptRunner vtable */
extern GameData *g_GameData;
void *_Znwm(u32 size);
void _ZdlPv(void *p);
ScriptArchive *ScriptArchive_Construct(ScriptArchive *self, const char *path);
ScriptVM *ScriptVM_Construct(ScriptVM *self);
void ScriptVM_BaseDtor(ScriptVM *self);
void GX_SetBankForLCDC(int banks);

// 0x02127d7c
ScriptRunner *ScriptRunner_Construct(ScriptRunner *self) {
    ScriptVM_Construct(self);
    *(void **)self = vtbl_ScriptRunner;
    self->waitCount = 0;
    self->waitFrames = -1;
    self->language = 0;
    self->context = 0;
    self->archive = NULL;
    GX_SetBankForLCDC(0x10);
    return self;
}

// 0x02127dc0
void ScriptRunner_OpenArchive(ScriptRunner *self) {
    if (self->archive != NULL) {
        delete self->archive;
        self->archive = NULL;
    }
    ScriptArchive *archive = (ScriptArchive *)_Znwm(sizeof(ScriptArchive));
    if (archive != NULL) {
        archive = ScriptArchive_Construct(archive, tbl_ScriptFileByLang[g_GameData->language - 1]);
    }
    self->archive = archive;
    self->language = g_GameData->language;
}

// 0x02127e40
ScriptRunner *ScriptRunner_Dtor(ScriptRunner *self) {
    ScriptVM_BaseDtor(self);
    return self;
}

// 0x02127e54
ScriptRunner *ScriptRunner_DeletingDtor(ScriptRunner *self) {
    ScriptVM_BaseDtor(self);
    _ZdlPv(self);
    return self;
}

// 0x02127e70
ScriptRunner *ScriptRunner_BaseDtor(ScriptRunner *self) {
    ScriptVM_BaseDtor(self);
    return self;
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void HeapArrayChar_Dtor(void);
void HeapArrayChar_DeletingDtor(void);
void HeapArrayChar_Begin(void);
void HeapArrayChar_BeginConst(void);
void HeapArrayChar_End(void);
void HeapArrayChar_EndConst(void);
void HeapArrayChar_Size(void);
void HeapArrayChar_At(void);
void HeapArrayChar_AtConst(void);
void HeapArrayChar_Offset(void);
void IArrayChar_Dtor(void);
void IArrayChar_DeletingDtor(void);
void DayStamp_Dtor(void);
void DayStamp_DeletingDtor(void);
void _ZN2vt15PureVirtualBaseD1Ev(void);
void _ZN2vt15PureVirtualBaseD0Ev(void);
void ScriptRunner_Dtor(void);
void ScriptRunner_DeletingDtor(void);
void _ZN8ScriptVM3RunEv(void);
void _ZN12ScriptRunner10CallNativeEi(void);
void _ZN12ScriptRunner6OnLoadEv(void);
void _ZN12ScriptRunner8OnUpdateEv(void);
extern char s_ScriptPathE[];
extern char s_ScriptPathF[];
extern char s_ScriptPathG[];
extern char s_ScriptPathI[];
extern char s_ScriptPathS[];
extern char s_ScriptPathUS[];
#pragma explicit_zero_data on
u32 s_ScriptRunner_CallNative_1[] = {
    0xffff0000, 0x00000002,
};
// EntityId ranges read by scriptvm_021280a0.cpp: farm animals 0x37..0x52, villagers 1..0x33, status 0x53..0xAE
int s_FarmAnimalIdLast[] = {
    82,  0,
};
int s_VillagerIdLast = 51;
int s_StatusEntityIdFirst = 83;
int s_VillagerIdFirst[] = {
      1,  83, 166,
};
int s_FarmAnimalIdFirst = 55;
int s_StatusEntityIdLast[] = {
    174,   4,
};
// by GameData::language - 1; unreferenced vtable copies follow the six paths
const char *tbl_ScriptFileByLang[] = {
               s_ScriptPathE,            s_ScriptPathF,
               s_ScriptPathG,            s_ScriptPathI,
               s_ScriptPathS,            s_ScriptPathUS,
                                         NULL,                                      NULL,
                                         NULL,          (const char *)HeapArrayChar_Dtor,
     (const char *)HeapArrayChar_DeletingDtor,         (const char *)HeapArrayChar_Begin,
       (const char *)HeapArrayChar_BeginConst,           (const char *)HeapArrayChar_End,
         (const char *)HeapArrayChar_EndConst,          (const char *)HeapArrayChar_Size,
               (const char *)HeapArrayChar_At,       (const char *)HeapArrayChar_AtConst,
           (const char *)HeapArrayChar_Offset,                                      NULL,
                                         NULL,             (const char *)IArrayChar_Dtor,
        (const char *)IArrayChar_DeletingDtor,                                      NULL,
                                         NULL,                                      NULL,
                                         NULL,                                      NULL,
                                         NULL,                                      NULL,
                                         NULL,                                      NULL,
                                         NULL,               (const char *)DayStamp_Dtor,
          (const char *)DayStamp_DeletingDtor,                                      NULL,
                                         NULL, (const char *)_ZN2vt15PureVirtualBaseD1Ev,
    (const char *)_ZN2vt15PureVirtualBaseD0Ev,                                      NULL,
                                         NULL,                                      NULL,
                                         NULL,
};
void *vtbl_ScriptRunner[] = {
    (void *)ScriptRunner_Dtor, (void *)ScriptRunner_DeletingDtor, (void *)_ZN8ScriptVM3RunEv,
    (void *)_ZN12ScriptRunner10CallNativeEi, (void *)_ZN12ScriptRunner6OnLoadEv, (void *)_ZN12ScriptRunner8OnUpdateEv,
};
char s_ScriptPathE[] = "script/ScriptE.bin";
char s_ScriptPathF[] = "script/ScriptF.bin";
char s_ScriptPathG[] = "script/ScriptG.bin";
char s_ScriptPathI[] = "script/ScriptI.bin";
char s_ScriptPathS[] = "script/ScriptS.bin";
char s_ScriptPathUS[] = "script/ScriptUS.bin";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
