#include "CNetLayerPlayerInfo.h"  // verified class header (tools/adopt.py)
#define DAOH_NOUNION
#define DAOH_HAS_CNetLayerPlayerInfo
#include <CNetLayer.h>

// FUNCTION: 0x00A337B0
int CNetLayer::GetPlayerEndpointId(int playerIndex, int* outEndpointId)
{
    if (players[playerIndex].inUse != 0) {
        unsigned int w = players[playerIndex].unk24;
        if (*(int*)((char*)this + w * 0x950 + 0x18) != 0) {
            *outEndpointId = *(int*)((char*)this + w * 0x950 + 0x20);
            return 1;
        }
    }
    return 0;
}
