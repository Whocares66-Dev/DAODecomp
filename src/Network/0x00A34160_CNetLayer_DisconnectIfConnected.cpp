#include <CNetLayer.h>

// FUNCTION: 0x00A34160
int CNetLayer::DisconnectIfConnected()
{
    if (IsConnectedToHost() == 0)
        return 0;
    DisconnectFromHost();
    return 1;
}
