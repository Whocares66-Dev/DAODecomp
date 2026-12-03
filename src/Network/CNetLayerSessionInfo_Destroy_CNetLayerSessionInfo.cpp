// The original translation unit of the object 0x00A32CB0..0x00A32DE0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "VC8StringOperations.h"
#include "CNetLayerSessionInfo.h"
#include "CNetLayerSessionListEntry.h"

// From src/Network/0x00A32CB0_CNetLayerSessionInfo_CNetLayerSessionInfo.cpp
// FUNCTION: 0x00A32CB0
CNetLayerSessionInfo::~CNetLayerSessionInfo()
{
}

// From src/Network/0x00A32D20_CNetLayerSessionInfo_AssignFromListEntry.cpp
// FUNCTION: 0x00A32D20
CNetLayerSessionInfo *CNetLayerSessionInfo::AssignFromListEntry(const CNetLayerSessionListEntry *entry)
{
    sessionId = entry->sessionInfo->sessionId;
    minPlayers = entry->sessionInfo->minPlayers;
    maxPlayers = entry->sessionInfo->maxPlayers;
    playerCount = entry->sessionInfo->playerCount;
    sessionFlags = entry->sessionInfo->sessionFlags;
    first = entry->sessionInfo->first;
    protocolVersion = entry->sessionInfo->protocolVersion;
    gameType = entry->sessionInfo->gameType;
    pvpSetting = entry->sessionInfo->pvpSetting;
    isActive = entry->sessionInfo->isActive;
    second = entry->sessionInfo->second;
    third = entry->sessionInfo->third;
    difficulty = entry->sessionInfo->difficulty;
    buildVersion = entry->sessionInfo->buildVersion;
    regionId = entry->sessionInfo->regionId;
    isPrivate = entry->sessionInfo->isPrivate;
    return this;
}
