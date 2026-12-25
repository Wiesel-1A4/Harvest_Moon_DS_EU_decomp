// mwcc: 1.2/sp3 -lang c99
// NitroSystem SND fader. mwcc 1.2 emits functions in reverse source order.
#include "nnsys/snd.h"

// 0x02135c34
void NNSi_SndFaderInit(NNSSndFader *fader) {
    fader->origin = fader->target = 0;
    fader->counter = fader->frame = 0;
}

// 0x02135c08
void NNSi_SndFaderSet(NNSSndFader *fader, int target, int frame) {
    fader->origin = NNSi_SndFaderGet(fader);
    fader->target = target;
    fader->frame = frame;
    fader->counter = 0;
}

// 0x02135bd4
int NNSi_SndFaderGet(const NNSSndFader *fader) {
    if (fader->counter >= fader->frame) {
        return fader->target;
    }
    return fader->origin + (fader->target - fader->origin) * fader->counter / fader->frame;
}

// 0x02135bbc
void NNSi_SndFaderUpdate(NNSSndFader *fader) {
    if (fader->counter < fader->frame) {
        fader->counter++;
    }
}

// 0x02135ba4
BOOL NNSi_SndFaderIsFinished(const NNSSndFader *fader) {
    return fader->counter >= fader->frame;
}
