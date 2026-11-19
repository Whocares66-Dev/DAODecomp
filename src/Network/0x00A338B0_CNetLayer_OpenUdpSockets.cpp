// Candidate for 0x00A338B0 CNetLayer::OpenUdpSockets. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CNetLayerInternal {
public:
    int OpenUdpSockets(int kind, unsigned int secondPort, unsigned int port, int flag);
};

#include <CNetLayer.h>

// FUNCTION: 0x00A338B0
int CNetLayer::OpenUdpSockets(int kind, int arg2, int arg3, int port)
{
    return internal->OpenUdpSockets(kind, arg2, arg3, port);
}
