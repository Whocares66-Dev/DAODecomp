// Candidate for 0x00A33E60 CNetLayer::QueueReceivedDatagram. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CNetLayerInternal {
public:
    int QueueReceivedDatagram(void* data, int size, unsigned int endpointId);
};

struct CNetLayerData {
    int pad0[2];
    CNetLayerInternal* internal;
};

// keeps its own CNetLayer: C2065 'CNetLayer_data' : undeclared identifier
class CNetLayer {
public:
    int QueueReceivedDatagram(void* data, unsigned int size);
private:
    CNetLayerData CNetLayer_data;
};

// FUNCTION: 0x00A33E60
int CNetLayer::QueueReceivedDatagram(void* data, unsigned int size)
{
    return CNetLayer_data.internal->QueueReceivedDatagram(data, size, 0);
}
