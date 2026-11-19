#include <CNetLayer.h>

// FUNCTION: 0x00A35680
int CNetLayer::IsConnectedToHost()
{
    if (hostWindowIndex != -1 && hostConnected != 0)
        return 1;
    return 0;
}
