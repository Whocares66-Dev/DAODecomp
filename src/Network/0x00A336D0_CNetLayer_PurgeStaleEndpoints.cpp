class CNetLayerInternal {
public:
    void ClearEndpointPins();
    int SetEndpointPin(unsigned int endpointId, int pinned);
    void PurgeIdleEndpoints(unsigned int idleSeconds);
};

#include <CNetLayer.h>

// FUNCTION: 0x00A336D0
int CNetLayer::PurgeStaleEndpoints()
{
    internal->ClearEndpointPins();
    int* w = (int*)((char*)this + 0x20);
    int n = 4;
    do {
        if (w[-2] == 1) {
            internal->SetEndpointPin(w[0], 1);
            internal->SetEndpointPin(w[1], 1);
        }
        w += 0x254;
        n = n - 1;
    } while (n != 0);
    internal->PurgeIdleEndpoints(0x1e);
    return n + 1;
}
