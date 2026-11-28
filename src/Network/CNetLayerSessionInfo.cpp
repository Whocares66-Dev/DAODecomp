#include "VC8StringOperations.h"
#include "CNetLayerSessionInfo.h"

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
CNetLayerSessionInfo *CNetLayerSessionInfo::AssignFromListEntry(void *entry)
{
    unk0 = ((CNetLayerSessionInfo *)(*(char **)((char *)entry + 0x5c)))->unk0;
    unk4 = ((CNetLayerSessionInfo *)(*(char **)((char *)entry + 0x5c)))->unk4;
    unk5 = ((CNetLayerSessionInfo *)(*(char **)((char *)entry + 0x5c)))->unk5;
    unk6 = ((CNetLayerSessionInfo *)(*(char **)((char *)entry + 0x5c)))->unk6;
    unk7 = ((CNetLayerSessionInfo *)(*(char **)((char *)entry + 0x5c)))->unk7;
    first = ((CNetLayerSessionInfo *)(*(char **)((char *)entry + 0x5c)))->first;
    unk24 = ((CNetLayerSessionInfo *)(*(char **)((char *)entry + 0x5c)))->unk24;
    unk28 = ((CNetLayerSessionInfo *)(*(char **)((char *)entry + 0x5c)))->unk28;
    unk2C = ((CNetLayerSessionInfo *)(*(char **)((char *)entry + 0x5c)))->unk2C;
    unk30 = ((CNetLayerSessionInfo *)(*(char **)((char *)entry + 0x5c)))->unk30;
    second = ((CNetLayerSessionInfo *)(*(char **)((char *)entry + 0x5c)))->second;
    third = ((CNetLayerSessionInfo *)(*(char **)((char *)entry + 0x5c)))->third;
    unk6C = ((CNetLayerSessionInfo *)(*(char **)((char *)entry + 0x5c)))->unk6C;
    unk70 = ((CNetLayerSessionInfo *)(*(char **)((char *)entry + 0x5c)))->unk70;
    unk74 = ((CNetLayerSessionInfo *)(*(char **)((char *)entry + 0x5c)))->unk74;
    unk31 = ((CNetLayerSessionInfo *)(*(char **)((char *)entry + 0x5c)))->unk31;
    return this;
}
