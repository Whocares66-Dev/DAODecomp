extern unsigned int DAT_00B58E08;

#include <CNetLayer.h>

// FUNCTION: 0x00A34BE0
int CNetLayer::SendDatagram(int endpointId, void* data, unsigned int length, int kind, int port)
{
    if (length <= DAT_00B58E08) {
        length = length;
        return SendToEndpoint(endpointId, data, length, kind, port);
    }
    return 0;
}
