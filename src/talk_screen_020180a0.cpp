/* Talk window with its own screen, sub-engine variant: virtual functions (TalkScreenState.h). */

#include "game/TalkScreenState.h"

extern "C" {

u8 g_TalkScreenSub_Update_0[2];  /* [0] = result of the last update, [1] = the one before */
extern char g_SubOamBuffer[];
int TalkState_Update(TalkState *self, int arg);
void TalkState_DrawMain(TalkState *self, int arg);
void TalkState_Load(TalkState *self);
void TalkState_PostVBlank(TalkState *self);
void Oam_SetDefaultAffine(void *p);
void ScreenBuf_Load(void *buf, void (*load)(const void *, u32, u32), int offset);
BOOL Fade_IsActive(int a0);
void GXS_LoadBG0Scr(const void *src, u32 offset, u32 size);

/* Update: returns 1 while the window was busy in this or the previous frame. */
// 0x020180a0
int TalkScreenSub_Update(TalkScreenState *self, int arg) {
    g_TalkScreenSub_Update_0[1] = g_TalkScreenSub_Update_0[0];
    g_TalkScreenSub_Update_0[0] = TalkState_Update(self, arg);
    if (g_TalkScreenSub_Update_0[1] == 1 || g_TalkScreenSub_Update_0[0] == 1) {
        return 1;
    }
    Fade_IsActive(0);
    return 0;
}

// 0x020180e8
void TalkScreenSub_Draw(TalkScreenState *self) {
    Oam_SetDefaultAffine(g_SubOamBuffer);
}

// 0x020180fc
void TalkScreenSub_DrawMain(TalkScreenState *self, int arg) {
    TalkState_DrawMain(self, arg);
}

// 0x02018108
void TalkScreenSub_VBlank(TalkScreenState *self) {
    TalkState_Load(self);
    ScreenBuf_Load(&self->screen, GXS_LoadBG0Scr, 0);
}

// 0x0201812c
void TalkScreenSub_PostVBlank(TalkScreenState *self) {
    TalkState_PostVBlank(self);
}

}  // extern "C"
