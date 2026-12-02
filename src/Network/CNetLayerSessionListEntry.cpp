#include "VC8StringOperations.h"
#include "CNetLayerSessionListEntry.h"

extern unsigned int DAT_00B58DF4;

// From
// src/Network/0x00A34C40_CNetLayerSessionListEntry_CNetLayerSessionListEntry.cpp
// FUNCTION: 0x00A34C40
CNetLayerSessionListEntry::~CNetLayerSessionListEntry()
{
    CNetLayerSessionInfo *info = sessionInfo;
    if (info != 0)
    {
        info->~CNetLayerSessionInfo();
        ::operator delete(info);
        sessionInfo = 0;
    }
}
