extern int DAT_00B58DF4;

#include <CNetLayer.h>

// FUNCTION: 0x00A34080
int CNetLayer::CancelJoin()
{
    if (joinInProgress == 0)
        return 0;
    hostConnected = 0;
    joinInProgress = 0;
    joinResultReady = 0;
    joinResult = 0;
    field431e8 = DAT_00B58DF4;
    joinEndpointId = DAT_00B58DF4;
    joinDeadlineTick = 0;
    return 1;
}
