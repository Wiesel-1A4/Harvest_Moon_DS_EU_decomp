// Key pad and touch screen input (.bss 0x021C0E94).

#include "types.h"

/* NitroSDK touch panel sample (TP_GetCalibratedPoint) and calibration (TP_GetUserInfo). */
struct TPData {
    u16 x;
    u16 y;
    u16 touch;
    u16 validity;
};

struct TPCalibrateParam {
    s16 x0;
    s16 y0;
    s16 xDotSize;
    s16 yDotSize;
};

/* NitroSDK PAD_Read (nitro/PAD_pad.h): REG_KEYINPUT plus the X/Y buttons from the ARM7. */
#define PAD_ALL_MASK 0x2fff
static inline u16 PAD_Read(void) {
    return (u16)(((*(volatile u16 *)0x04000130 | *(volatile u16 *)0x027fffa8) ^ PAD_ALL_MASK) &
                 PAD_ALL_MASK);
}

/*
 * Key pad and touch screen state (.bss 0x021C0E94, 0x54 bytes), updated once per frame by
 * Input_Update. The key masks use the REG_KEYINPUT bits (+ X 0x400 / Y 0x800).
 */
struct InputState {
    u8 touch;            /* 0x00: bits 0-1 validity, 2 repeat, 3 touched this frame, 4 touching, 5 released */
    u8 touchPad;         /* 0x01: touch zones act as keys (Input_TouchPadToKeys) */
    u16 released;        /* 0x02: keys released this frame */
    u16 held;            /* 0x04: keys held */
    u16 pressed;         /* 0x06: keys pressed this frame */
    u16 touchY;          /* 0x08 */
    u16 repeat;          /* 0x0A: keys repeated (after 15 frames, then every 6) */
    u16 touchX;          /* 0x0C */
    TPData samples[5];   /* 0x0E: auto sampling buffer */
    TPData cur;          /* 0x36: calibrated point */
    TPData prev;         /* 0x3E: previous frame */
    u16 touchHeld;       /* 0x46: touch repeat: touching */
    u16 touchDelay;      /* 0x48: touch repeat: first delay counter */
    u16 touchRate;       /* 0x4A: touch repeat: rate counter */
    u16 keys;            /* 0x4C: keys read this frame */
    u16 keyDelay;        /* 0x4E: key repeat: first delay counter */
    u16 keyRate;         /* 0x50: key repeat: rate counter */
    u16 repeatKey;       /* 0x52: keys being repeated */
};

extern "C" {

extern InputState g_TouchFlags;
void Input_TouchPadToKeys(void);
void OS_Terminate(void);
void TP_Init(void);
BOOL TP_GetUserInfo(TPCalibrateParam *calibrate);
void TP_SetCalibrateParam(const TPCalibrateParam *param);
void TP_RequestAutoSamplingStartAsync(u16 vcount, u16 frequence, TPData samplingBufs[], u16 bufSize);
u16 TP_GetLatestIndexInAuto(void);
void TP_GetCalibratedPoint(TPData *disp, const TPData *raw);
void TP_WaitBusy(u32 command_flgs);
u32 TP_CheckError(u32 command_flgs);

// 0x020bea98
void Input_InitTouch(void) {
    TPCalibrateParam param;

    TP_Init();
    if (!TP_GetUserInfo(&param)) {
        OS_Terminate();
    }
    TP_SetCalibrateParam(&param);
}

// 0x020beac8
void Input_StartTouchSampling(void) {
    TP_RequestAutoSamplingStartAsync(0, 4, g_TouchFlags.samples, 5);
    TP_WaitBusy(2);
    if (TP_CheckError(2)) {
        OS_Terminate();
    }
}

// 0x020beb04
void Input_Update(void) {
    TPData *buf;
    int base;
    int i;
    InputState *s;
    TPData *cur;
    u16 touch;
    u16 prevTouch;

    g_TouchFlags.prev.x = g_TouchFlags.cur.x;
    g_TouchFlags.prev.y = g_TouchFlags.cur.y;
    g_TouchFlags.prev.touch = g_TouchFlags.cur.touch;
    g_TouchFlags.prev.validity = g_TouchFlags.cur.validity;
    base = TP_GetLatestIndexInAuto() - 3;
    for (i = 0; i < 4; i++) {
        int k = base + i;
        cur = &g_TouchFlags.cur;
        buf = g_TouchFlags.samples;
        s = &g_TouchFlags;
        if (buf[k].touch == 0) {
            s->cur.touch = 0;
        } else {
            if (k < 0) {
                k += 5;
            }
            if (buf[k].validity == 0) {
                TP_GetCalibratedPoint(cur, &buf[k]);
            }
        }
    }
    g_TouchFlags.touchX = g_TouchFlags.cur.x;
    g_TouchFlags.touchY = g_TouchFlags.cur.y;
    touch = g_TouchFlags.cur.touch;
    g_TouchFlags.touch = touch << 4;
    prevTouch = g_TouchFlags.prev.touch;
    if (prevTouch == 0 && touch == 1) {
        g_TouchFlags.touch |= 8;
    }
    if (prevTouch == 1 && touch == 0) {
        g_TouchFlags.touch |= 0x20;
    }
    if (g_TouchFlags.touchHeld == 0) {
        if (touch == 1) {
            g_TouchFlags.touchHeld = 1;
        }
    } else if (touch == 1) {
        if (g_TouchFlags.touchDelay < 0xf) {
            g_TouchFlags.touchDelay++;
        } else if (g_TouchFlags.touchRate < 5) {
            g_TouchFlags.touchRate++;
        } else {
            g_TouchFlags.touchRate = 0;
            g_TouchFlags.touch |= 4;
        }
    } else {
        g_TouchFlags.touchHeld = 0;
        g_TouchFlags.touchDelay = 0;
        g_TouchFlags.touchRate = 0;
    }
    g_TouchFlags.touch |= g_TouchFlags.cur.validity;
    g_TouchFlags.keys = PAD_Read() & PAD_ALL_MASK;
    {
        u16 old = g_TouchFlags.held;
        int changed = g_TouchFlags.keys ^ old;
        g_TouchFlags.pressed = g_TouchFlags.keys & changed;
        g_TouchFlags.released = old & changed;
    }
    g_TouchFlags.held = g_TouchFlags.keys;
    if (g_TouchFlags.repeatKey == 0) {
        if (g_TouchFlags.pressed != 0) {
            g_TouchFlags.keyDelay = 0;
            g_TouchFlags.keyRate = 0;
            g_TouchFlags.repeatKey = g_TouchFlags.pressed;
        }
    } else if (g_TouchFlags.keys == g_TouchFlags.repeatKey) {
        if (g_TouchFlags.keyDelay < 0xf) {
            g_TouchFlags.keyDelay++;
            g_TouchFlags.repeat = 0;
        } else if (g_TouchFlags.keyRate < 5) {
            g_TouchFlags.keyRate++;
            g_TouchFlags.repeat = 0;
        } else {
            g_TouchFlags.keyRate = 0;
            g_TouchFlags.repeat = g_TouchFlags.repeatKey;
        }
    } else if (g_TouchFlags.repeatKey == 0) {
        g_TouchFlags.repeatKey = 0;
        g_TouchFlags.repeat = 0;
    } else {
        g_TouchFlags.repeatKey = g_TouchFlags.keys;
        g_TouchFlags.keyDelay = 0;
        g_TouchFlags.keyRate = 0;
        g_TouchFlags.repeat = 0;
    }
    if (g_TouchFlags.touchPad) {
        Input_TouchPadToKeys();
    }
}

// 0x020bed90
void Input_Clear(void) {
    g_TouchFlags.touchX = 0;
    g_TouchFlags.touchY = 0;
    g_TouchFlags.touch = 0;
    g_TouchFlags.pressed = 0;
    g_TouchFlags.held = 0;
    g_TouchFlags.repeat = 0;
    g_TouchFlags.released = 0;
    g_TouchFlags.touchPad = 0;
}

/* Touching the zone counts as the key `bit` (pressed / held / released like the touch). */
#define TOUCH_KEY(bit)                                   \
    do {                                                 \
        if (g_TouchFlags.touch & 8) {                   \
            g_TouchFlags.pressed |= (bit);              \
        } else if (g_TouchFlags.touch & 0x10) {         \
            g_TouchFlags.held |= (bit);                 \
        } else if (g_TouchFlags.touch & 0x20) {         \
            g_TouchFlags.released |= (bit);             \
        }                                                \
        return;                                          \
    } while (0)

// 0x020bedc0
void Input_TouchPadToKeys(void) {
    u16 x = g_TouchFlags.touchX;

    if (x >= 0x48 && x <= 0x6e && g_TouchFlags.touchY <= 0x18) {
        TOUCH_KEY(0x40);
    }
    if (x >= 0x48 && x <= 0x6e && g_TouchFlags.touchY >= 0x28 && g_TouchFlags.touchY <= 0x40) {
        TOUCH_KEY(0x80);
    }
    if (x >= 0x38 && x <= 0x50 && g_TouchFlags.touchY >= 0x10 && g_TouchFlags.touchY <= 0x30) {
        TOUCH_KEY(0x20);
    }
    if (x >= 0x60 && x <= 0x78 && g_TouchFlags.touchY >= 0x10 && g_TouchFlags.touchY <= 0x30) {
        TOUCH_KEY(0x10);
    }
    if (x >= 0xac && x <= 0xc4 && g_TouchFlags.touchY >= 0x10 && g_TouchFlags.touchY <= 0x30) {
        TOUCH_KEY(1);
    }
    if (x >= 0x94 && x <= 0xac && g_TouchFlags.touchY >= 0x20 && g_TouchFlags.touchY <= 0x40) {
        TOUCH_KEY(2);
    }
    if (x >= 0x94 && x <= 0xac && g_TouchFlags.touchY <= 0x20) {
        TOUCH_KEY(0x400);
    }
    if (x >= 0x7c && x <= 0x94 && g_TouchFlags.touchY >= 0x10 && g_TouchFlags.touchY <= 0x30) {
        TOUCH_KEY(0x800);
    }
    if (x >= 8 && x <= 0x38 && g_TouchFlags.touchY <= 0x20) {
        TOUCH_KEY(0x200);
    }
    if (x >= 0xc8 && x <= 0xf8 && g_TouchFlags.touchY <= 0x20) {
        TOUCH_KEY(0x100);
    }
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
struct DpBytes1 { u8 b[1]; };  /* byte table outside a char-array section */
struct DpBytes3 { u8 b[3]; };  /* byte table outside a char-array section */
extern "C" {
#pragma explicit_zero_data on
DpBytes1 g_TouchFlags;
DpBytes3 g_MenuTabState_Construct_0;
u16 g_KeysHeld[1];
u16 g_KeysPressed[1];
u16 g_TouchY[1];
u16 g_KeysRepeated[1];
u16 g_TouchX[1];
u16 data_021c0ea2[20];
u16 data_021c0eca[15];
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
