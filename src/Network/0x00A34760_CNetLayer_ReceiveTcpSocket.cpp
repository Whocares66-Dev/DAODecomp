// Candidate for 0x00A34760 CNetLayer::ReceiveTcpSocket. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CNetLayerInternal {
public:
    int ReceiveTcpSocket(void* socketIndex, void* buffer, void* length);
};

class CNetLayer {
public:
    int unk0;
    int unk4;
    CNetLayerInternal* internal;

    int ReceiveTcpSocket(void* socketIndex, void* buffer, void* length);
};

// FUNCTION: 0x00A34760
int CNetLayer::ReceiveTcpSocket(void* socketIndex, void* buffer, void* length)
{
    return internal->ReceiveTcpSocket(socketIndex, buffer, length);
}
