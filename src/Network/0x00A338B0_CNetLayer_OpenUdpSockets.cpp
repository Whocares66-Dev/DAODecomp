// Candidate for 0x00A338B0 CNetLayer::OpenUdpSockets. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CNetLayerInternal {
public:
    int OpenUdpSockets(int kind, unsigned int secondPort, unsigned int port, int flag);
};

class CNetLayer {
public:
    int OpenUdpSockets(int kind, int arg2, int arg3, int port);
private:
    int pad0[2];
    CNetLayerInternal* internal;
};

// FUNCTION: 0x00A338B0
int CNetLayer::OpenUdpSockets(int kind, int arg2, int arg3, int port)
{
    return internal->OpenUdpSockets(kind, arg2, arg3, port);
}
