#include "CNetLayerInternal.h"  // verified class header (tools/adopt.py)


#include <CNetLayer.h>

// FUNCTION: 0x00A34430
int CNetLayer::EndResolveHost()
{
    internal->EndResolveHost();
    if (resolvingHost == 0)
        return 0;
    resolvingHost = 0;
    resolveFinished = 0;
    resolveResult = 0;
    resolveDeadlineTick = 0;
    return 1;
}
