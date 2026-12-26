/* Talk window with its own screen, main-engine variant: virtual functions (TalkScreenState.h). */

#include "game/TalkScreenState.h"

extern "C" {

u8 g_TalkScreenMain_Update_0[2];  /* [0] = result of the last update, [1] = the one before */
extern char g_MainOamBuffer[];
int TalkState_Update(TalkState *self, int arg);
void TalkState_DrawSub(TalkState *self, int arg);
void TalkState_Load(TalkState *self);
void TalkState_PostVBlank(TalkState *self);
void Oam_SetDefaultAffine(void *p);
void ScreenBuf_Load(void *buf, void (*load)(const void *, u32, u32), int offset);
BOOL Fade_IsActive(int a0);
void GX_LoadBG0Scr(const void *src, u32 offset, u32 size);

/* Update: returns 1 while the window was busy in this or the previous frame. */
// 0x02018304
int TalkScreenMain_Update(TalkScreenState *self, int arg) {
    g_TalkScreenMain_Update_0[1] = g_TalkScreenMain_Update_0[0];
    g_TalkScreenMain_Update_0[0] = TalkState_Update(self, arg);
    if (g_TalkScreenMain_Update_0[1] == 1 || g_TalkScreenMain_Update_0[0] == 1) {
        return 1;
    }
    Fade_IsActive(0);
    return 0;
}

// 0x0201834c
void TalkScreenMain_Draw(TalkScreenState *self, int arg) {
    TalkState_DrawSub(self, arg);
}

// 0x02018358
void TalkScreenMain_DrawMain(TalkScreenState *self) {
    Oam_SetDefaultAffine(g_MainOamBuffer);
}

// 0x0201836c
void TalkScreenMain_VBlank(TalkScreenState *self) {
    TalkState_Load(self);
    ScreenBuf_Load(&self->screen, GX_LoadBG0Scr, 0);
}

// 0x02018390
void TalkScreenMain_PostVBlank(TalkScreenState *self) {
    TalkState_PostVBlank(self);
}

}  // extern "C"
