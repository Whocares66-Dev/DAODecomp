class CNetLayerWindow {
public:
    void StartSendTimer();
    void StartAckTimer();
    void StartIdleTimer();
    void ResetCompressionStreams();
    int pad0[2];
    int state;
    int index;
    int idB;
    int idA;
    int tail[(0x950 - 0x18) / 4];
};

class CNetLayer {
public:
    int AllocateConnection(int idA, int idB, int* outIndex);
private:
    int pad0[3];
    int initialized;
    CNetLayerWindow windows[4];
    int pad1[(0x4323c - 0x2550) / 4];
    unsigned int highestWindowIndex;
};

// FUNCTION: 0x00A337F0
int CNetLayer::AllocateConnection(int idA, int idB, int* outIndex)
{
    int freeIndex = -1;
    for (unsigned int i = 0; i < 4; ++i) {
        CNetLayerWindow* w = &windows[i];
        if (w->state == 1 && w->idB == idB && w->idA == idA) {
            *outIndex = i;
            return 1;
        }
        if (freeIndex == -1 && w->state == 0)
            freeIndex = i;
    }
    if (freeIndex != -1) {
        windows[freeIndex].idB = idB;
        CNetLayerWindow* w = &windows[freeIndex];
        windows[freeIndex].state = 1;
        windows[freeIndex].index = freeIndex;
        windows[freeIndex].idA = idA;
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
