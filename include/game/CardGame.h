#ifndef GAME_CARDGAME_H
#define GAME_CARDGAME_H

#include "types.h"
#include "game/UiScreen.h"

/*
 * Card mini-games of the card game screen (CardTable.h, states 0x68..0x6A). Cards are the
 * parts 0..51 of cons_obj entry 0x33 (13 per suit, rank = card % 13, rank 0 = ace counts
 * highest); Rand_UpTo(0x33) draws a random card. The games live inside the screen (members
 * at +0x29C4 and +0x2B78); graphics are loaded with CardTable_LoadPart.
 */

/* Cell animation of an ButtonSpriteView (+0x14): word 0 = current cell data, byte 0x17 = playing. */
static inline BOOL Sprite_Playing(ButtonSpriteView *spr) {
    return spr->unk14[0x17];
}

/* Starts animation `anim` of a cell sprite. */
static inline void Sprite_SetAnim(ButtonSpriteView *spr, int anim) {
    SpriteAnim_Play(spr->unk14, anim, 0);
}

/* Shows or hides a sprite. */
static inline void Sprite_Show(ButtonSpriteView *spr, int show) {
    UiPos_SetShown(&spr->pos, show);
}

/* High-low game: guess whether the second card is higher, lower or the same (0x174 bytes,
   ctor HighLowGame_Construct, dtor HighLowGame_Dtor). */
struct HighLowGame {
    ConsObj cards[2];     /* 0x000: card graphics (dealer, player) */
    ButtonSpriteView cardSpr[2];   /* 0x018 */
    ConsObj res78;        /* 0x078: "higher" button */
    ButtonSpriteView spr84;        /* 0x084 */
    ConsObj resB4;        /* 0x0B4: "lower" button */
    ButtonSpriteView sprC0;        /* 0x0C0 */
    ConsObj resF0;        /* 0x0F0: "same" button */
    ButtonSpriteView sprFC;        /* 0x0FC */
    ConsObj res12C;       /* 0x12C: OK button */
    ButtonSpriteView spr138;       /* 0x138 */
    s8 card0;                 /* 0x168 */
    s8 card1;                 /* 0x169 */
    s8 state0;                /* 0x16A: first card flip (0..4) */
    s8 state1;                /* 0x16B: 0 = choosing, 1..5 second card flip, 6 = done */
    s8 result;                /* 0x16C: 0 higher, 1 lower, 2 same */
    s8 choice;                /* 0x16D */
    s8 timer;                 /* 0x16E */
    s8 blink;                 /* 0x16F: OK button press animation */
    s8 outcome;               /* 0x170: 1 won, 2 lost, 3 won (same) */
    u8 pad171[3];
};

typedef char __check_HighLowGame_size[(sizeof(HighLowGame) == 0x174) ? 1 : -1];

/* Pick-a-higher-card game: four cards against the dealer's (0x1B4 bytes, ctor PickCardGame_Construct,
   dtor PickCardGame_Dtor). */
struct PickCardGame {
    ConsObj cards[5];     /* 0x000: [0] dealer */
    ButtonSpriteView cardSpr[5];   /* 0x03C */
    ConsObj res12C;       /* 0x12C: OK button */
    ButtonSpriteView spr138;       /* 0x138 */
    ConsObj res168;       /* 0x168: cursor */
    ButtonSpriteView spr174;       /* 0x174 */
    s8 result;                /* 0x1A4: 1 won, 2 lost */
    s8 cursor;                /* 0x1A5: 0..3 */
    s8 timer;                 /* 0x1A6 */
    s8 decided;               /* 0x1A7 */
    s8 card[5];               /* 0x1A8 */
    s8 state[5];              /* 0x1AD: card flip state (0..5) */
    s8 blink;                 /* 0x1B2 */
    u8 pad1B3;
};

typedef char __check_PickCardGame_size[(sizeof(PickCardGame) == 0x1B4) ? 1 : -1];

/* Rank (0..12) of a card. */
static inline s8 CardRank(s8 card) {
    if (card >= 39) {
        card = card - 39;
    } else if (card >= 26) {
        card = card - 26;
    } else if (card >= 13) {
        card = card - 13;
    }
    return card;
}

#endif
