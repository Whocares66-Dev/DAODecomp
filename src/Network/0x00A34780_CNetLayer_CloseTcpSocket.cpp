// Candidate for 0x00A34780 CNetLayer::CloseTcpSocket. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CNetLayerInternal {
public:
    int CloseTcpSocket(unsigned int index);
};

struct CNetLayerData {
    int pad0[2];
    CNetLayerInternal* internal;
};

// keeps its own CNetLayer: C2065 'CNetLayer_data' : undeclared identifier
class CNetLayer {
public:
    int CloseTcpSocket(int socketIndex);
private:
    CNetLayerData CNetLayer_data;
};

// FUNCTION: 0x00A34780
int CNetLayer::CloseTcpSocket(int socketIndex)
{
    return CNetLayer_data.internal->CloseTcpSocket(socketIndex);
}
