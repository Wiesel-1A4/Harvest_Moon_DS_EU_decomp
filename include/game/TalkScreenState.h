#ifndef GAME_TALKSCREENSTATE_H
#define GAME_TALKSCREENSTATE_H

#include "game/TalkState.h"
#include "game/U16Buf.h"

/*
 * Talk window with its own 32 x 24 BG0 screen (copied from the screen table s_WindowFrameTemplates),
 * created by SpriteMapScreen_Init / _ZN10SellMenu60C1EP12StateMachine. Two variants over the TalkState constructor
 * TalkState_ConstructBase and destructor TalkState_BaseDtor:
 *  - mainScreen = 1, screen on the sub engine: ctor TalkScreenSub_Construct, vtable vtbl_TalkScreenSub = {D1
 *    TalkScreenSub_Dtor, D0 TalkScreenSub_DeletingDtor, TalkScreenSub_Update, TalkScreenSub_Draw, TalkScreenSub_DrawMain,
 *    TalkScreenSub_VBlank, TalkScreenSub_PostVBlank, State defaults, TalkState::OnMessage TalkState_OnMessage};
 *  - mainScreen = 0, screen on the main engine, display swap (POWCNT1 bit 15) cleared while it
 *    exists: ctor TalkScreenMain_Construct, vtable vtbl_TalkScreenMain = {D1 TalkScreenMain_Dtor, D0 TalkScreenMain_DeletingDtor,
 *    TalkScreenMain_Update, TalkScreenMain_Draw, TalkScreenMain_DrawMain, TalkScreenMain_VBlank, TalkScreenMain_PostVBlank, ...}.
 */
struct TalkScreenState : TalkState {
    U16Buf<768> screen;  /* 0x1F00 */
};

TS_ASSERT_OFFSET(TalkScreenState, screen, 0x1F00);

#endif
