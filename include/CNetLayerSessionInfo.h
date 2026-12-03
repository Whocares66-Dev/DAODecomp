#pragma once

#include "ECBase/ECString.h"

class CNetLayerSessionListEntry;

class CNetLayerSessionInfo
{
  public:
    CNetLayerSessionInfo();
    ~CNetLayerSessionInfo();
    CNetLayerSessionInfo *AssignFromListEntry(const CNetLayerSessionListEntry *entry);

  private:
    int sessionId;
    unsigned char minPlayers;
    unsigned char maxPlayers;
    char playerCount;
    char sessionFlags;
    ECBase::ECString first;
    int protocolVersion;
    int gameType;
    int pvpSetting;
    unsigned char isActive;
    char isPrivate;
    char pad0[0x34 - 0x32];
    ECBase::ECString second;
    ECBase::ECString third;
    short difficulty;
    int buildVersion;
    int regionId;
};
