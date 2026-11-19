// Candidate for 0x00A34790 CNetLayer::OpenUdpSocketsIfInitialized. Check: python tools/daocheck.py <this file>

class CNetLayerInternal {
public:
    int OpenUdpSockets(int kind, unsigned int secondPort, unsigned int port, int flag);
};

struct CNetLayerData {
    int pad0[2];
    CNetLayerInternal* internal;
};

// keeps its own CNetLayer: C2065 'CNetLayer_data' : undeclared identifier
class CNetLayer {
public:
    int OpenUdpSocketsIfInitialized(int kind, int a2, int port, int a4);
private:
    CNetLayerData CNetLayer_data;
};

// FUNCTION: 0x00A34790
int CNetLayer::OpenUdpSocketsIfInitialized(int kind, int a2, int port, int a4)
{
    if (CNetLayer_data.internal != 0)
        return CNetLayer_data.internal->OpenUdpSockets(kind, a2, port, a4);
    return 0;
}
