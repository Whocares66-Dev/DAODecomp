#include "CNetLayerInternal.h"  // verified class header (tools/adopt.py)
extern int DAT_00B58DF4;



#include <CNetLayer.h>

// FUNCTION: 0x00A33E00
int CNetLayer::FindOrAddEndpoint(int kind, void* address, int flags, unsigned int port)
{
    int result = internal->FindOrAddEndpoint(kind, address, flags, port);
    if (result == DAT_00B58DF4) {
        PurgeStaleEndpoints();
        result = internal->FindOrAddEndpoint(kind, address, flags, port);
    }
    return result;
}
