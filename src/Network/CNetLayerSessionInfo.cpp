#include "VC8StringOperations.h"
#include "CNetLayerSessionInfo.h"
#include "CNetLayerSessionListEntry.h"

// From src/Network/0x00A32B50_CNetLayerSessionInfo_CNetLayerSessionInfo.cpp
// FUNCTION: 0x00A32B50
CNetLayerSessionInfo::CNetLayerSessionInfo()
{
    unk4 = (unsigned char)255;
    unk5 = (unsigned char)255;
    unk0 = 0;
    unk6 = 0;
    unk7 = 0;
    unk24 = 1;
    unk28 = 0;
    unk2C = 0;
    unk30 = 1;
    unk6C = 0;
}

// From src/Network/0x00A32CB0_CNetLayerSessionInfo_CNetLayerSessionInfo.cpp
// FUNCTION: 0x00A32CB0
CNetLayerSessionInfo::~CNetLayerSessionInfo()
{
}

// From src/Network/0x00A32D20_CNetLayerSessionInfo_AssignFromListEntry.cpp
// FUNCTION: 0x00A32D20
CNetLayerSessionInfo *CNetLayerSessionInfo::AssignFromListEntry(const CNetLayerSessionListEntry *entry)
{
    unk0 = entry->sessionInfo->unk0;
    unk4 = entry->sessionInfo->unk4;
    unk5 = entry->sessionInfo->unk5;
    unk6 = entry->sessionInfo->unk6;
    unk7 = entry->sessionInfo->unk7;
    first = entry->sessionInfo->first;
    unk24 = entry->sessionInfo->unk24;
    unk28 = entry->sessionInfo->unk28;
    unk2C = entry->sessionInfo->unk2C;
    unk30 = entry->sessionInfo->unk30;
    second = entry->sessionInfo->second;
    third = entry->sessionInfo->third;
    unk6C = entry->sessionInfo->unk6C;
    unk70 = entry->sessionInfo->unk70;
    unk74 = entry->sessionInfo->unk74;
    unk31 = entry->sessionInfo->unk31;
    return this;
}
