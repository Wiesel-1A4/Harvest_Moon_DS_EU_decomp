#include "game/UiScreen.h"

extern "C" {
extern const u8 s_MusicPlayer_SelectSong_0[];  /* per item, passed to MusicPlayer_PlayBgm */

void MusicPlayer_HighlightRow(MusicPlayer *self, int index);
void MusicPlayer_PlayBgm(MusicPlayer *self, int bgm);
void ScreenBuf_SetPalette(void *self, int a1, int a2, int a3, int a4, int a5);
void Sound_LoadWaveArc(int bgm);
int Sound_PlaySeq(int bgm, int a1);
int Sound_StopSeq(int a0, int bgm);
void Sound_RestoreHeapState(int handle);
void Sound_PlayStream(int a0);
void Sound_StopStream(int a0);

// 0x0204eecc
void MusicPlayer_SelectSong(MusicPlayer *self, int index) {
    if (!self->elems[index].enabled || self->selected == index) {
        return;
    }
    MusicPlayer_HighlightRow(self, index);
    StateMachine_Post(self->owner, 8, (u32)ConsMsg_Get(&self->text2DB8, index + 0x1c), 0, 0, 0);
    MusicPlayer_PlayBgm(self, s_MusicPlayer_SelectSong_0[index]);
}

// 0x0204ef8c
void MusicPlayer_HighlightRow(MusicPlayer *self, int index) {
    if (self->selected != 0x1a) {
        ScreenBuf_SetPalette(self->obj27AC, 6, self->selected * 2 + 1, 0x18, 2, 0);
    }
    self->selected = index;
    if (index == 0x1a) {
        return;
    }
    ScreenBuf_SetPalette(self->obj27AC, 6, index * 2 + 1, 0x18, 2, 1);
}

// 0x0204f020
void MusicPlayer_PlayBgm(MusicPlayer *self, int bgm) {
    u16 cur = self->savedBgm;
    if (bgm == cur) {
        return;
    }
    int zero = 0;
    if (cur == 0x21) {
        Sound_StopStream(zero);
    } else {
        Sound_RestoreHeapState(Sound_StopSeq(zero, zero));
    }
    self->savedBgm = bgm;
    if (bgm == 0x21) {
        Sound_PlayStream(0);
        return;
    }
    Sound_LoadWaveArc(bgm);
    Sound_PlaySeq(bgm, 0);
}

}  // extern "C"

/* .rodata of the TU, defined after the functions (an initialiser seen before a use is folded). */
extern "C" const u8 s_MusicPlayer_SelectSong_0[] = {
    0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x1f,
    0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x2e, 0x2f, 0x26, 0x27, 0x28, 0x29,
    0x30, 0, 0, 0, 0, 0, 0, 0, 4, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 3, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0,
};
