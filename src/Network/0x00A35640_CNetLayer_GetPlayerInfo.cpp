// Candidate for 0x00A35640 CNetLayer::GetPlayerInfo. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "CNetLayerPlayerInfo.h"  // verified class header (tools/adopt.py)

#define DAOH_NOUNION
#define DAOH_HAS_CNetLayerPlayerInfo
#include <CNetLayer.h>

// FUNCTION: 0x00A35640
void* CNetLayer::GetPlayerInfo(unsigned int index)
{
    if (index <= 4)
        return this->players + index;
    return 0;
}

