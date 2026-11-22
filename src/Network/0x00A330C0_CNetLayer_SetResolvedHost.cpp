#include "CNetLayerInternal.h"  // verified class header (tools/adopt.py)


#include <CNetLayer.h>

// FUNCTION: 0x00A330C0
void CNetLayer::SetResolvedHost(void* hostent)
{
    internal->SetResolvedHost(hostent);
}
