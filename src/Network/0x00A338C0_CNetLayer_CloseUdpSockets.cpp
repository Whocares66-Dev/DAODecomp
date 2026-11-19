// Candidate for 0x00A338C0 CNetLayer::CloseUdpSockets. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CNetLayerInternal {
public:
    int CloseUdpSockets(int kind);
};

struct CNetLayerData {
    int pad0[2];
    CNetLayerInternal* internal;
};

// keeps its own CNetLayer: C2065 'CNetLayer_data' : undeclared identifier
class CNetLayer {
public:
    int CloseUdpSockets(int kind);
private:
    CNetLayerData CNetLayer_data;
};

// FUNCTION: 0x00A338C0
int CNetLayer::CloseUdpSockets(int kind)
{
    return CNetLayer_data.internal->CloseUdpSockets(kind);
}
