// Candidate for 0x00A347B0 CNetLayer::CloseUdpSocketsIfInitialized.

#include "CNetLayerInternal.h"  // verified class header (tools/adopt.py)


struct CNetLayerData {
    int pad0[2];
    CNetLayerInternal* internal;
};

// keeps its own CNetLayer: C2065 'CNetLayer_data' : undeclared identifier
class CNetLayer {
public:
    int CloseUdpSocketsIfInitialized(int kind);
private:
    CNetLayerData CNetLayer_data;
};

// FUNCTION: 0x00A347B0
int CNetLayer::CloseUdpSocketsIfInitialized(int kind)
{
    if (CNetLayer_data.internal != 0)
        return CNetLayer_data.internal->CloseUdpSockets(kind);
    return 0;
}
