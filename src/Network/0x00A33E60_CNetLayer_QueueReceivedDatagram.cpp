// Candidate for 0x00A33E60 CNetLayer::QueueReceivedDatagram. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "CNetLayerInternal.h"  // verified class header (tools/adopt.py)

struct CNetLayerData {
    int pad0[2];
    CNetLayerInternal* internal;
};

// keeps its own CNetLayer: C2065 'CNetLayer_data' : undeclared identifier
class CNetLayer {
public:
    void QueueReceivedDatagram(void* data, unsigned int size);
private:
    CNetLayerData CNetLayer_data;
};

// FUNCTION: 0x00A33E60
void CNetLayer::QueueReceivedDatagram(void* data, unsigned int size)
{
    CNetLayer_data.internal->QueueReceivedDatagram(data, size, 0);
}
