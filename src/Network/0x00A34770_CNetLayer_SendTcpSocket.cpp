// Candidate for 0x00A34770 CNetLayer::SendTcpSocket. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CNetLayerInternal {
public:
    int SendTcpSocket(unsigned int index, void* data, int size);
};

class CNetLayer {
public:
    char pad0[8];
    CNetLayerInternal* internal;
    int SendTcpSocket(int socketIndex, void* data, int length);
};

// FUNCTION: 0x00A34770
int CNetLayer::SendTcpSocket(int socketIndex, void* data, int length)
{
    return internal->SendTcpSocket(socketIndex, data, length);
}
