#include "game/GameData.h"
#include "game/ScriptVM.h"

void SetEventFlag(u32 id, bool value);

extern "C" {

extern const u32 ScriptRunner_BufferSize;  /* script buffer size (defined at the end: an initialiser seen here is folded) */
extern const char *const tbl_ScriptFileByLang[];  /* script/Script{E,F,G,I,S,US}.bin by language - 1 */
extern GameData *g_GameData;
void *_Znwm(u32 size);
ScriptArchive *ScriptArchive_Construct(ScriptArchive *self, const char *path);
BOOL ScriptVM_Load(ScriptVM *self, const u8 *file);
int _ZN8ScriptVM3RunEv(ScriptVM *self);
int ScriptVM_GetState(ScriptVM *self);
void ScriptVM_Stop(ScriptVM *self);
void DC_FlushRange(const void *p, u32 size);
void MI_DmaFill32(u32 dmaNo, void *dest, u32 data, u32 size);

// 0x02127e84
void ScriptMgr_RunScript(ScriptRunner *self, int index, int a0, int a1, int a2, int a3, int a4, int a5,
                   int a6) {
    self->args[0] = a0;
    self->args[1] = a1;
    self->args[2] = a2;
    self->args[3] = a3;
    self->args[4] = a4;
    self->args[5] = a5;
    self->args[6] = a6;
    if (self->archive != NULL && self->language != g_GameData->language) {
        delete self->archive;
        self->archive = NULL;
    }
    if (self->archive == NULL) {
        ScriptArchive *archive = (ScriptArchive *)_Znwm(sizeof(ScriptArchive));
        if (archive != NULL) {
            archive = ScriptArchive_Construct(archive, tbl_ScriptFileByLang[g_GameData->language - 1]);
        }
        self->archive = archive;
        self->language = g_GameData->language;
    }
    u32 size = (ScriptRunner_BufferSize + 3) & ~3;
    MI_DmaFill32(3, SCRIPT_BUFFER, 0, size);
    DC_FlushRange(SCRIPT_BUFFER, size);
    self->archive->Read(index, size, SCRIPT_BUFFER);
    DC_FlushRange(SCRIPT_BUFFER, size);
    SetEventFlag(index, true);
    self->OnLoad();
    ScriptVM_Load(self, SCRIPT_BUFFER);
}

// 0x02127fec
void _ZN12ScriptRunner6OnLoadEv(ScriptRunner *self) {
}

// 0x02127ff0
BOOL ScriptRunner_Update(ScriptRunner *self) {
    self->OnUpdate();
    if (self->waitFrames != -1) {
        if (self->waitFrames <= self->waitCount++) {
            self->waitFrames = -1;
            self->waitCount = 0;
        }
        return TRUE;
    }
    return _ZN8ScriptVM3RunEv(self) == 1;
}

// 0x02128054
void _ZN12ScriptRunner8OnUpdateEv(ScriptRunner *self) {
}

// 0x02128058
BOOL ScriptRunner_IsRunning(ScriptRunner *self) {
    return ScriptVM_GetState(self) == 1;
}

// 0x02128070
BOOL ScriptRunner_Stop(ScriptRunner *self) {
    ScriptVM_Stop(self);
    return TRUE;
}

// 0x02128080
s32 ScriptVM_PopInt(ScriptVM *self) {
    return self->stack.Pop();
}

}  // extern "C"

extern "C" const u32 ScriptRunner_BufferSize = 0x5800;
