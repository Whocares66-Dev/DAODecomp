// The original translation unit of the object 0x00A32B50..0x00A32CB0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "VC8StringOperations.h"
#include "CNetLayerSessionInfo.h"
#include "CNetLayerSessionListEntry.h"

extern const unsigned int DAT_00B58DF4;

// From src/Network/0x00A32B50_CNetLayerSessionInfo_CNetLayerSessionInfo.cpp
// FUNCTION: 0x00A32B50
CNetLayerSessionInfo::CNetLayerSessionInfo()
{
    minPlayers = (unsigned char)255;
    maxPlayers = (unsigned char)255;
    sessionId = 0;
    playerCount = 0;
    sessionFlags = 0;
    protocolVersion = 1;
    gameType = 0;
    pvpSetting = 0;
    isActive = 1;
    difficulty = 0;
}

// From
// src/Network/0x00A32BE0_CNetLayerSessionListEntry_CNetLayerSessionListEntry.cpp
// FUNCTION: 0x00A32BE0
CNetLayerSessionListEntry::CNetLayerSessionListEntry()
{
    endpointId = DAT_00B58DF4;
    portEndpointId = DAT_00B58DF4;
    unk24 = 0;
    memset(pingSendTicks, 0, sizeof(pingSendTicks));
    memset(pingReplyTicks, 0, sizeof(pingReplyTicks));
    pingTotal = 0;
    pingCount = 0;
    pingStarted = 0;
    pingDeadlineTick = 0xffffffff;
    sessionInfo = new CNetLayerSessionInfo();
    mark = 0;
    unk68 = 0;
    unk6C = 0;
}
