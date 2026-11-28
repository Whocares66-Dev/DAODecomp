#pragma once

#include <string.h>

#include "CNetLayerSessionInfo.h"

class CNetLayerSessionListEntry
{
  public:
    CNetLayerSessionListEntry();
    ~CNetLayerSessionListEntry();
    int endpointId;                    // +0x0 own, 4 files [type?]; also: int unk0 (used, 1 files),
                                       // unsigned int endpointId (structs.csv, 1 files)
    unsigned int portEndpointId;       // +0x4 own, 3 files
    std::wstring name8;                // +0x8 own, 2 files
    int unk24;                         // +0x24 own, 1 files
    int unk28;                         // +0x28 own, 1 files
    unsigned int pingSendTicks[4];     // +0x2C own, 3 files
    unsigned int pingReplyTicks[4];    // +0x3C own, 3 files
    unsigned int pingTotal;            // +0x4C own, 1 files; also: int pingTotal (used, 1 files)
    unsigned int pingCount;            // +0x50 own, 2 files
    int pingStarted;                   // +0x54 own, 3 files
    unsigned int pingDeadlineTick;     // +0x58 own, 3 files
    CNetLayerSessionInfo *sessionInfo; // +0x5C own, 2 files
    int mark;                          // +0x60 own, 3 files; also: int unk60 (used, 1 files)
    int unk64;                         // +0x64 own, 1 files
    int unk68;                         // +0x68 own, 1 files
    int unk6C;                         // +0x6C own, 1 files
    std::wstring name70;               // +0x70 own, 2 files
};
