#include "CNetLayerWindow.h"


class CNetLayer {
public:
    int AllocateConnection(int unk14, int unk10, int* outIndex);
private:
    int pad0[3];
    int initialized;
    CNetLayerWindow windows[4];
    int pad1[(0x4323c - 0x2550) / 4];
    unsigned int highestWindowIndex;
};

// FUNCTION: 0x00A337F0
int CNetLayer::AllocateConnection(int unk14, int unk10, int* outIndex)
{
    int freeIndex = -1;
    for (unsigned int i = 0; i < 4; ++i) {
        CNetLayerWindow* w = &windows[i];
        if (w->unk8 == 1 && w->unk10 == unk10 && w->unk14 == unk14) {
            *outIndex = i;
            return 1;
        }
        if (freeIndex == -1 && w->unk8 == 0)
            freeIndex = i;
    }
    if (freeIndex != -1) {
        windows[freeIndex].unk10 = unk10;
        CNetLayerWindow* w = &windows[freeIndex];
        windows[freeIndex].unk8 = 1;
        windows[freeIndex].unkC = freeIndex;
        windows[freeIndex].unk14 = unk14;
        w->StartSendTimer();
        w->StartAckTimer();
        w->StartIdleTimer();
        w->ResetCompressionStreams();
        if (highestWindowIndex < (unsigned int)freeIndex)
            highestWindowIndex = freeIndex;
        *outIndex = freeIndex;
        return 1;
    }
    return 0;
}
