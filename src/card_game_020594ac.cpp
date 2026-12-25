// Matching game of the card screen (CardGame.h): card flips, dealing, the opponent's memory.

#include "game/Screen54608.h"
#include "game/data_table.h"

extern "C" {

extern s8 s_CardMatchMemoryChance[];  /* [level][5] opponent: chance (%) to remember history[1..4] */
void CardMatch_SwapCards(s8 *a, s8 *b);
void CardMatch_UpdateMarks(CardTable *self);
BOOL Rand_Chance(u32 percent);

/* Rank of a card (as CardRank, written with a separate result). */
static inline s8 Rank(s8 card) {
    s8 rank;
    if (card >= 39) {
        rank = card - 39;
    } else if (card >= 26) {
        rank = card - 26;
    } else if (card >= 13) {
        rank = card - 13;
    } else {
        rank = card;
    }
    return rank;
}

// 0x020594ac
void CardMatch_UpdateCard(CardTable *self, int i) {
    if (self->state[i] == 1) {
        Sprite_SetAnim(&self->arr2DD0[i], 1);
        self->state[i] = 2;
    } else if (self->state[i] == 2) {
        if (!Sprite_Playing(&self->arr2DD0[i])) {
            self->state[i] = 3;
        }
    } else if (self->state[i] == 3) {
        ConsObj_LoadPartCells(&self->arr2D28[i], 0x33, self->cards[i], 0x20);
        CellSprite_LoadCells(&self->arr2DD0[i], &self->arr2D28[i], 2);
        self->state[i] = 4;
        self->history[4] = self->history[3];
        self->history[3] = self->history[2];
        self->history[2] = self->history[1];
        self->history[1] = self->history[0];
        self->history[0] = i;
        if (i == self->history[1]) {
            self->history[1] = -1;
        }
        if (i == self->history[2]) {
            self->history[2] = -1;
        }
        if (i == self->history[3]) {
            self->history[3] = -1;
        }
        if (i == self->history[4]) {
            self->history[4] = -1;
        }
        if (!Rand_Chance(s_CardMatchMemoryChance[self->level * 5 + 1])) {
            self->history[1] = -1;
        }
        if (!Rand_Chance(s_CardMatchMemoryChance[self->level * 5 + 2])) {
            self->history[2] = -1;
        }
        if (!Rand_Chance(s_CardMatchMemoryChance[self->level * 5 + 3])) {
            self->history[3] = -1;
        }
        if (!Rand_Chance(s_CardMatchMemoryChance[self->level * 5 + 4])) {
            self->history[4] = -1;
        }
        CardMatch_UpdateMarks(self);
    } else if (self->state[i] == 4) {
        if (!Sprite_Playing(&self->arr2DD0[i])) {
            Sprite_SetAnim(&self->arr2DD0[i], 0);
            self->state[i] = 5;
        }
    } else if (self->state[i] == 6) {
        Sprite_SetAnim(&self->arr2DD0[i], 1);
        self->state[i] = 7;
    } else if (self->state[i] == 7) {
        if (!Sprite_Playing(&self->arr2DD0[i])) {
            self->state[i] = 8;
        }
    } else if (self->state[i] == 8) {
        ConsObj_LoadPartCells(&self->arr2D28[i], 0x33, 0x35, 0x20);
        CellSprite_LoadCells(&self->arr2DD0[i], &self->arr2D28[i], 2);
        self->state[i] = 9;
    } else if (self->state[i] == 9) {
        if (!Sprite_Playing(&self->arr2DD0[i])) {
            Sprite_SetAnim(&self->arr2DD0[i], 0);
            self->state[i] = 10;
        }
    } else if (self->state[i] == 11) {
        Sprite_SetAnim(&self->arr2DD0[i], 1);
        self->state[i] = 12;
    } else if (self->state[i] == 12) {
        if (!Sprite_Playing(&self->arr2DD0[i])) {
            self->state[i] = 13;
        }
    } else if (self->state[i] == 13) {
        Sprite_Show(&self->arr2DD0[i], 0);
        self->state[i] = 14;
    }
}

// 0x02059890
void CardMatch_DealCards(CardTable *self) {
    s8 usedRank[13] = {0};
    s8 used[52] = {0};
    s8 i;
    s8 rank;
    s8 suit;
    s8 n;
    s8 card;
    s8 card2;

    for (i = 0; i < 6; i++) {
        rank = Rand_UpTo(12);
        while (TRUE) {
            if (usedRank[rank] == 0) {
                usedRank[rank] = 1;
                suit = Rand_UpTo(3);
                n = 0;
                while (TRUE) {
                    card = suit * 13 + rank;
                    if (used[card] == 0) {
                                        used[card] = 1;
                        self->cards[i * 2 + n] = card;
                        n++;
                                    }
                    if (n == 2) {
                        break;
                    }
                    suit++;
                    if (suit == 4) {
                        suit = 0;
                    }
                }
                break;
            }
            rank++;
            if (rank == 13) {
                rank = 0;
            }
        }
    }
    card = Rand_UpTo(0x33);
    while (TRUE) {
        if (used[card] == 0) {
            used[card] = 1;
            self->cards[12] = card;
            card = CardRank(card);
            break;
        }
        card++;
        if (card == 0x34) {
            card = 0;
        }
    }
    card2 = Rand_UpTo(0x33);
    while (TRUE) {
        if (used[card2] == 0 && card != Rank(card2)) {
            used[card2] = 1;
            self->cards[13] = card2;
            break;
        }
        card2++;
        if (card2 == 0x34) {
            card2 = 0;
        }
    }
    for (i = 0; i < 100; i++) {
        s8 a = Rand_UpTo(13);
        s8 b = Rand_UpTo(13);
        CardMatch_SwapCards(&self->cards[a], &self->cards[b]);
    }
}

// 0x02059b64
void CardMatch_SwapCards(s8 *a, s8 *b) {
    s8 t = *a;
    *a = *b;
    *b = t;
}

// 0x02059b78
void CardMatch_UpdateMarks(CardTable *self) {
    if (self->showMarks == 0) {
        return;
    }
    if (self->history[0] != -1) {
        UiPos_SetShown(&self->arr3190[0].pos, 1);
        if (self->history[0] == 0) {
            self->arr3190[0].pos.x = 0x2000;
            self->arr3190[0].pos.y = 0x2800;
        } else if (self->history[0] == 1) {
            self->arr3190[0].pos.x = 0x5000;
            self->arr3190[0].pos.y = 0x2800;
        } else if (self->history[0] == 2) {
            self->arr3190[0].pos.x = 0x8000;
            self->arr3190[0].pos.y = 0x2800;
        } else if (self->history[0] == 3) {
            self->arr3190[0].pos.x = 0xb000;
            self->arr3190[0].pos.y = 0x2800;
        } else if (self->history[0] == 4) {
            self->arr3190[0].pos.x = 0xe000;
            self->arr3190[0].pos.y = 0x2800;
        } else if (self->history[0] == 5) {
            self->arr3190[0].pos.x = 0x2000;
            self->arr3190[0].pos.y = 0x6000;
        } else if (self->history[0] == 6) {
            self->arr3190[0].pos.x = 0x5000;
            self->arr3190[0].pos.y = 0x6000;
        } else if (self->history[0] == 7) {
            self->arr3190[0].pos.x = 0x8000;
            self->arr3190[0].pos.y = 0x6000;
        } else if (self->history[0] == 8) {
            self->arr3190[0].pos.x = 0xb000;
            self->arr3190[0].pos.y = 0x6000;
        } else if (self->history[0] == 9) {
            self->arr3190[0].pos.x = 0x2000;
            self->arr3190[0].pos.y = 0x9800;
        } else if (self->history[0] == 10) {
            self->arr3190[0].pos.x = 0x5000;
            self->arr3190[0].pos.y = 0x9800;
        } else if (self->history[0] == 11) {
            self->arr3190[0].pos.x = 0x8000;
            self->arr3190[0].pos.y = 0x9800;
        } else if (self->history[0] == 12) {
            self->arr3190[0].pos.x = 0xb000;
            self->arr3190[0].pos.y = 0x9800;
        } else if (self->history[0] == 13) {
            self->arr3190[0].pos.x = 0xe000;
            self->arr3190[0].pos.y = 0x9800;
        }
    } else {
        UiPos_SetShown(&self->arr3190[0].pos, 0);
    }
    if (self->history[1] != -1) {
        UiPos_SetShown(&self->arr3190[1].pos, 1);
        if (self->history[1] == 0) {
            self->arr3190[1].pos.x = 0x2000;
            self->arr3190[1].pos.y = 0x2800;
        } else if (self->history[1] == 1) {
            self->arr3190[1].pos.x = 0x5000;
            self->arr3190[1].pos.y = 0x2800;
        } else if (self->history[1] == 2) {
            self->arr3190[1].pos.x = 0x8000;
            self->arr3190[1].pos.y = 0x2800;
        } else if (self->history[1] == 3) {
            self->arr3190[1].pos.x = 0xb000;
            self->arr3190[1].pos.y = 0x2800;
        } else if (self->history[1] == 4) {
            self->arr3190[1].pos.x = 0xe000;
            self->arr3190[1].pos.y = 0x2800;
        } else if (self->history[1] == 5) {
            self->arr3190[1].pos.x = 0x2000;
            self->arr3190[1].pos.y = 0x6000;
        } else if (self->history[1] == 6) {
            self->arr3190[1].pos.x = 0x5000;
            self->arr3190[1].pos.y = 0x6000;
        } else if (self->history[1] == 7) {
            self->arr3190[1].pos.x = 0x8000;
            self->arr3190[1].pos.y = 0x6000;
        } else if (self->history[1] == 8) {
            self->arr3190[1].pos.x = 0xb000;
            self->arr3190[1].pos.y = 0x6000;
        } else if (self->history[1] == 9) {
            self->arr3190[1].pos.x = 0x2000;
            self->arr3190[1].pos.y = 0x9800;
        } else if (self->history[1] == 10) {
            self->arr3190[1].pos.x = 0x5000;
            self->arr3190[1].pos.y = 0x9800;
        } else if (self->history[1] == 11) {
            self->arr3190[1].pos.x = 0x8000;
            self->arr3190[1].pos.y = 0x9800;
        } else if (self->history[1] == 12) {
            self->arr3190[1].pos.x = 0xb000;
            self->arr3190[1].pos.y = 0x9800;
        } else if (self->history[1] == 13) {
            self->arr3190[1].pos.x = 0xe000;
            self->arr3190[1].pos.y = 0x9800;
        }
    } else {
        UiPos_SetShown(&self->arr3190[1].pos, 0);
    }
    if (self->history[2] != -1) {
        UiPos_SetShown(&self->arr3190[2].pos, 1);
        if (self->history[2] == 0) {
            self->arr3190[2].pos.x = 0x2000;
            self->arr3190[2].pos.y = 0x2800;
        } else if (self->history[2] == 1) {
            self->arr3190[2].pos.x = 0x5000;
            self->arr3190[2].pos.y = 0x2800;
        } else if (self->history[2] == 2) {
            self->arr3190[2].pos.x = 0x8000;
            self->arr3190[2].pos.y = 0x2800;
        } else if (self->history[2] == 3) {
            self->arr3190[2].pos.x = 0xb000;
            self->arr3190[2].pos.y = 0x2800;
        } else if (self->history[2] == 4) {
            self->arr3190[2].pos.x = 0xe000;
            self->arr3190[2].pos.y = 0x2800;
        } else if (self->history[2] == 5) {
            self->arr3190[2].pos.x = 0x2000;
            self->arr3190[2].pos.y = 0x6000;
        } else if (self->history[2] == 6) {
            self->arr3190[2].pos.x = 0x5000;
            self->arr3190[2].pos.y = 0x6000;
        } else if (self->history[2] == 7) {
            self->arr3190[2].pos.x = 0x8000;
            self->arr3190[2].pos.y = 0x6000;
        } else if (self->history[2] == 8) {
            self->arr3190[2].pos.x = 0xb000;
            self->arr3190[2].pos.y = 0x6000;
        } else if (self->history[2] == 9) {
            self->arr3190[2].pos.x = 0x2000;
            self->arr3190[2].pos.y = 0x9800;
        } else if (self->history[2] == 10) {
            self->arr3190[2].pos.x = 0x5000;
            self->arr3190[2].pos.y = 0x9800;
        } else if (self->history[2] == 11) {
            self->arr3190[2].pos.x = 0x8000;
            self->arr3190[2].pos.y = 0x9800;
        } else if (self->history[2] == 12) {
            self->arr3190[2].pos.x = 0xb000;
            self->arr3190[2].pos.y = 0x9800;
        } else if (self->history[2] == 13) {
            self->arr3190[2].pos.x = 0xe000;
            self->arr3190[2].pos.y = 0x9800;
        }
    } else {
        UiPos_SetShown(&self->arr3190[2].pos, 0);
    }
    if (self->history[3] != -1) {
        UiPos_SetShown(&self->arr3190[3].pos, 1);
        if (self->history[3] == 0) {
            self->arr3190[3].pos.x = 0x2000;
            self->arr3190[3].pos.y = 0x2800;
        } else if (self->history[3] == 1) {
            self->arr3190[3].pos.x = 0x5000;
            self->arr3190[3].pos.y = 0x2800;
        } else if (self->history[3] == 2) {
            self->arr3190[3].pos.x = 0x8000;
            self->arr3190[3].pos.y = 0x2800;
        } else if (self->history[3] == 3) {
            self->arr3190[3].pos.x = 0xb000;
            self->arr3190[3].pos.y = 0x2800;
        } else if (self->history[3] == 4) {
            self->arr3190[3].pos.x = 0xe000;
            self->arr3190[3].pos.y = 0x2800;
        } else if (self->history[3] == 5) {
            self->arr3190[3].pos.x = 0x2000;
            self->arr3190[3].pos.y = 0x6000;
        } else if (self->history[3] == 6) {
            self->arr3190[3].pos.x = 0x5000;
            self->arr3190[3].pos.y = 0x6000;
        } else if (self->history[3] == 7) {
            self->arr3190[3].pos.x = 0x8000;
            self->arr3190[3].pos.y = 0x6000;
        } else if (self->history[3] == 8) {
            self->arr3190[3].pos.x = 0xb000;
            self->arr3190[3].pos.y = 0x6000;
        } else if (self->history[3] == 9) {
            self->arr3190[3].pos.x = 0x2000;
            self->arr3190[3].pos.y = 0x9800;
        } else if (self->history[3] == 10) {
            self->arr3190[3].pos.x = 0x5000;
            self->arr3190[3].pos.y = 0x9800;
        } else if (self->history[3] == 11) {
            self->arr3190[3].pos.x = 0x8000;
            self->arr3190[3].pos.y = 0x9800;
        } else if (self->history[3] == 12) {
            self->arr3190[3].pos.x = 0xb000;
            self->arr3190[3].pos.y = 0x9800;
        } else if (self->history[3] == 13) {
            self->arr3190[3].pos.x = 0xe000;
            self->arr3190[3].pos.y = 0x9800;
        }
    } else {
        UiPos_SetShown(&self->arr3190[3].pos, 0);
    }
    if (self->history[4] != -1) {
        UiPos_SetShown(&self->arr3190[4].pos, 1);
        if (self->history[4] == 0) {
            self->arr3190[4].pos.x = 0x2000;
            self->arr3190[4].pos.y = 0x2800;
        } else if (self->history[4] == 1) {
            self->arr3190[4].pos.x = 0x5000;
            self->arr3190[4].pos.y = 0x2800;
        } else if (self->history[4] == 2) {
            self->arr3190[4].pos.x = 0x8000;
            self->arr3190[4].pos.y = 0x2800;
        } else if (self->history[4] == 3) {
            self->arr3190[4].pos.x = 0xb000;
            self->arr3190[4].pos.y = 0x2800;
        } else if (self->history[4] == 4) {
            self->arr3190[4].pos.x = 0xe000;
            self->arr3190[4].pos.y = 0x2800;
        } else if (self->history[4] == 5) {
            self->arr3190[4].pos.x = 0x2000;
            self->arr3190[4].pos.y = 0x6000;
        } else if (self->history[4] == 6) {
            self->arr3190[4].pos.x = 0x5000;
            self->arr3190[4].pos.y = 0x6000;
        } else if (self->history[4] == 7) {
            self->arr3190[4].pos.x = 0x8000;
            self->arr3190[4].pos.y = 0x6000;
        } else if (self->history[4] == 8) {
            self->arr3190[4].pos.x = 0xb000;
            self->arr3190[4].pos.y = 0x6000;
        } else if (self->history[4] == 9) {
            self->arr3190[4].pos.x = 0x2000;
            self->arr3190[4].pos.y = 0x9800;
        } else if (self->history[4] == 10) {
            self->arr3190[4].pos.x = 0x5000;
            self->arr3190[4].pos.y = 0x9800;
        } else if (self->history[4] == 11) {
            self->arr3190[4].pos.x = 0x8000;
            self->arr3190[4].pos.y = 0x9800;
        } else if (self->history[4] == 12) {
            self->arr3190[4].pos.x = 0xb000;
            self->arr3190[4].pos.y = 0x9800;
        } else if (self->history[4] == 13) {
            self->arr3190[4].pos.x = 0xe000;
            self->arr3190[4].pos.y = 0x9800;
        }
    } else {
        UiPos_SetShown(&self->arr3190[4].pos, 0);
    }
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
#pragma explicit_zero_data on
/* Per opponent level, 5 bytes: chances (%) to keep history[1..4] (read at level * 5 + 1..4). */
extern const S8Table<44> s_CardMatchMemoryChance = { {
    100, 100,  40,  40,  40, 100, 100,  70,  70,  50, 100, 100, 100, 100,  50,   0,
      0,   0,   0,   0,   4,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
      0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
} };
extern const u32 s_CT_PostMenuC_0[] = {
    0x00000000, 0x00000002, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000003, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000005, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000004, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
};
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
