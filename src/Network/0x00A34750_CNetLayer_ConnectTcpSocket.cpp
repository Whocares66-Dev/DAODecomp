// Candidate for 0x00A34750 CNetLayer::ConnectTcpSocket. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CNetLayerInternal {
public:
    int ConnectTcpSocket(int socketIndex, void* host, int port);
};

struct CNetLayerData {
    int pad0[2];
    CNetLayerInternal* internal;
};

// keeps its own CNetLayer: C2065 'CNetLayer_data' : undeclared identifier
class CNetLayer {
public:
    int ConnectTcpSocket(int socketIndex, void* host, int port);
    CNetLayerData CNetLayer_data;
};

// FUNCTION: 0x00A34750
int CNetLayer::ConnectTcpSocket(int socketIndex, void* host, int port)
{
    return CNetLayer_data.internal->ConnectTcpSocket(socketIndex, host, port);
}
