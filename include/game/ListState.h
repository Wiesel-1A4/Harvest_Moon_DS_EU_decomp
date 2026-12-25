#ifndef GAME_LISTSTATE_H
#define GAME_LISTSTATE_H

#include "game/StateMachine.h"
#include "game/cons_msg.h"

/*
 * States 0x6E..0x73: the book / letter / newspaper list screens (titles "Book List",
 * "Letter List", "Newspaper List" in five languages, s_Txt_ReadingList_RebuildPage_FR..). Constructor
 * ReadingList_Construct, vtable vtbl_ReadingList, D1 ReadingList_Dtor, D0 ReadingList_DeletingDtor; derived from the
 * menu-like state base of MenuState_Construct. 0x6E/0x71 = books, 0x6F/0x72 = letters,
 * 0x70/0x73 = newspapers (the second id of each pair shows only the new entries).
 * Only used fields are named.
 */

/* One entry of the list (stride 4). */
struct ListEntry {
    u16 id;    /* 0x0: book / letter / newspaper index */
    u16 pad2;
};

#define LIST_MAX_ENTRIES 375
#define LIST_TEXT_SIZE 12000

struct ReadingList {
    void *vtable;            /* 0x0000 */
    int id;                  /* 0x0004 */
    StateMachine *owner;     /* 0x0008 */
    u8 unkC[0x1D98];         /* 0x000C */
    u8 screen[0xC];          /* 0x1DA4: screen buffer (Array<u16> at +0xC) */
    u8 screenArr[0x610];     /* 0x1DB0 */
    u8 unk23C0[0x40];        /* 0x23C0: button (ctor UiButtonSprite_Construct) */
    u8 unk2400;              /* 0x2400 */
    u8 unk2401[3];
    u8 button2404[0x40];        /* 0x2404: button */
    u8 button2444[0x40];        /* 0x2444: button */
    int selectedId;          /* 0x2484: entries[selected].id */
    int selected;            /* 0x2488: selected list row, -1 = none */
    ListEntry entries[LIST_MAX_ENTRIES]; /* 0x248C */
    u16 count;               /* 0x2A68: number of entries */
    u16 firstChr;             /* 0x2A6A: first character slot of the text rows */
    u8 textWindow[0x1C];        /* 0x2A6C: scrolling text window (ctor TextWindow_Construct) */
    u16 scrollY;             /* 0x2A88: pixels */
    u8 unk2A8A[0x5BA];       /* 0x2A8A */
    u8 textRenderer[0x30];        /* 0x3044: text renderer (ctor TextRenderer_Construct) */
    u16 mode;                /* 0x3074 */
    s16 unk3076;             /* 0x3076 */
    ConsMsgObj titles;         /* 0x3078: entry names */
    ConsMsgObj texts;          /* 0x3080: entry texts (newspapers) */
    char title[0x20];        /* 0x3088: name of the opened entry */
    Array<u8, LIST_TEXT_SIZE> text; /* 0x30A8: text of the opened entry (vtable vtbl_ArrayU8x12000) */
    char *lines[LIST_MAX_ENTRIES]; /* 0x5F8C: lines of `text` */
    int lineCount;           /* 0x6568 */
    u8 unk656C;              /* 0x656C */
    u8 unk656D;
    u16 flaggedLetters;             /* 0x656E: number of letters with flag bit 0 (Letter_Receive) */
    int savedScrollY;        /* 0x6570 */
    int savedSelected;       /* 0x6574 */
};

#define LS_ASSERT_OFFSET(type, field, off) \
    typedef char __check_##type##_##field[((unsigned long)&((type *)0)->field == (off)) ? 1 : -1]
LS_ASSERT_OFFSET(ReadingList, selected, 0x2488);
LS_ASSERT_OFFSET(ReadingList, count, 0x2A68);
LS_ASSERT_OFFSET(ReadingList, scrollY, 0x2A88);
LS_ASSERT_OFFSET(ReadingList, textRenderer, 0x3044);
LS_ASSERT_OFFSET(ReadingList, titles, 0x3078);
LS_ASSERT_OFFSET(ReadingList, text, 0x30A8);
LS_ASSERT_OFFSET(ReadingList, lines, 0x5F8C);
LS_ASSERT_OFFSET(ReadingList, unk656C, 0x656C);
LS_ASSERT_OFFSET(ReadingList, savedSelected, 0x6574);

#endif
