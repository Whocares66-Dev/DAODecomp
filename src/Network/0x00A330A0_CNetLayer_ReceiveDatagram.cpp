class CNetLayerInternal {
public:
    int ReceiveDatagram(int kind, int socket, int unused, int consume);
};

#include <CNetLayer.h>

// FUNCTION: 0x00A330A0
int CNetLayer::ReceiveDatagram(int kind, int socket, int unused, int consume)
{
    if (initialized == 1)
        return internal->ReceiveDatagram(kind, socket, unused, consume);
    return 0;
}
