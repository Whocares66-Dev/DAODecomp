#pragma once
#include "ECBase/ECString.h"

#include <string.h>

#include "CNetLayerSessionInfo.h"

class CNetLayerSessionListEntry
{
  public:
    CNetLayerSessionListEntry();
    ~CNetLayerSessionListEntry();
    int endpointId;                    // +0x0
    unsigned int portEndpointId;       // +0x4
    ECBase::ECString name8;            // +0x8
    int unk24;                         // +0x24
    int unk28;                         // +0x28
    unsigned int pingSendTicks[4];     // +0x2C
    unsigned int pingReplyTicks[4];    // +0x3C
    unsigned int pingTotal;            // +0x4C
    unsigned int pingCount;            // +0x50
    int pingStarted;                   // +0x54
    unsigned int pingDeadlineTick;     // +0x58
    CNetLayerSessionInfo *sessionInfo; // +0x5C
    int mark;                          // +0x60
    int unk64;                         // +0x64
    int unk68;                         // +0x68
    int unk6C;                         // +0x6C
    ECBase::ECString displayText;      // +0x70
};
