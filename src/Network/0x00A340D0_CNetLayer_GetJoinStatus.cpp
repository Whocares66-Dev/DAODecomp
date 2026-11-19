#include <CNetLayer.h>

// FUNCTION: 0x00A340D0
int CNetLayer::GetJoinStatus()
{
    if (IsConnectedToHost() == 0 && joinInProgress == 0)
        return joinStatus;
    return 0;
}
