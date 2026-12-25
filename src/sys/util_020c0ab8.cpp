// Fixed-point helpers, Mover and the VBlank DMA queue (.bss 0x022B6814). The fixed-point helpers own
// no data, so their TU boundary is unknown; they are kept with the DMA queue.

#include "game/Mover.h"

/* VBlank DMA request queue (.bss 0x022B6814): up to 100 copies sent by DmaQueue_Flush. */
struct DmaRequest {
    const void *src;  /* 0x0 */
    void *dst;        /* 0x4 */
    u32 size;         /* 0x8 */
};

extern "C" {

extern u32 g_DmaQueue_Add_0;  /* DMA queue length */
extern DmaRequest g_DmaQueue_Add_1[100];
fx32 FX_Sqrt(fx32 x);
inline fx32 FX_Mul(fx32 v1, fx32 v2) {
    return (fx32)(((s64)v1 * v2 + 0x800LL) >> 12);
}
void MI_DmaCopy32(u32 dmaNo, const void *src, void *dest, u32 size);

// 0x020c0ab8
s16 FxSM_Make16(s16 whole, int frac) {
    s16 sign = 0;
    if (whole < 0) {
        sign = -0x8000;
        whole *= -1;
    }
    return sign | (frac | (whole << 12));
}

// 0x020c0aec
u32 FxSM_Make32(int whole, int frac) {
    u32 sign = 0;
    if (whole < 0) {
        sign = 0x80000000;
        whole *= -1;
    }
    return sign | (frac | (whole << 12));
}

// 0x020c0b14
u32 FxSM_Widen(s16 v) {
    u32 sign = 0;
    if ((v & 0x8000) == 0x8000) {
        v -= 0x8000;
        sign = 0x80000000;
    }
    return sign | v;
}

// 0x020c0b3c
int FxSM_ToInt(int v) {
    int sign = 1;
    if ((v & 0x80000000) == 0x80000000) {
        v -= 0x80000000;
        sign = -1;
    }
    return (v >> 12) * sign;
}

// 0x020c0b5c
fx32 Fx_Distance(int x0, int y0, int x1, int y1) {
    fx32 dx = FxSM_Make32(x0, 0) - FxSM_Make32(x1, 0);
    fx32 dy = FxSM_Make32(y0, 0) - FxSM_Make32(y1, 0);
    return FX_Sqrt(FX_Mul(dx, dx) + FX_Mul(dy, dy));
}

// 0x020c0bdc
BOOL Mover_Step(Mover *m) {
    const Mover *c = m;
    BOOL doneX = c->targetX == c->x;
    BOOL doneY = c->targetY == c->y;
    if (!doneX) {
        if (m->x > m->targetX) {
            m->x -= m->speed;
            if (m->x < m->targetX) {
                m->x = m->targetX;
                doneX = TRUE;
            }
        } else {
            m->x += m->speed;
            if (m->x > m->targetX) {
                m->x = m->targetX;
                doneX = TRUE;
            }
        }
    }
    if (!doneY) {
        if (m->y > m->targetY) {
            m->y -= m->speed;
            if (m->y < m->targetY) {
                m->y = m->targetY;
                doneY = TRUE;
            }
        } else {
            m->y += m->speed;
            if (m->y > m->targetY) {
                m->y = m->targetY;
                doneY = TRUE;
            }
        }
    }
    return doneX && doneY;
}

// 0x020c0cb8
void DmaQueue_Add(const void *src, void *dst, u32 size) {
    u32 n = g_DmaQueue_Add_0;
    if (n >= 100) {
        return;
    }
    g_DmaQueue_Add_1[n].src = src;
    g_DmaQueue_Add_1[n].dst = dst;
    g_DmaQueue_Add_1[n].size = size;
    g_DmaQueue_Add_0 = n + 1;
}

// 0x020c0d08
void DmaQueue_Flush(void) {
    DmaRequest *req = g_DmaQueue_Add_1;
    while (g_DmaQueue_Add_0 != 0) {
        MI_DmaCopy32(3, req->src, req->dst, req->size);
        req++;
        g_DmaQueue_Add_0--;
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
u32 g_DmaQueue_Add_0[1];
u32 g_DmaQueue_Add_1[1];
u32 data_022b681c[1];
u32 data_022b6820[298];
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
