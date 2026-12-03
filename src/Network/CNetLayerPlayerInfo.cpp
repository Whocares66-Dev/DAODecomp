#include "ECBase/ECString.h"

// All seven members call the engine pool string constructor/destructor.
#include "CNetLayerPlayerInfo.h"

// From src/Network/0x00A32DE0_CNetLayerPlayerInfo_CNetLayerPlayerInfo.cpp
// FUNCTION: 0x00A32DE0
CNetLayerPlayerInfo::~CNetLayerPlayerInfo()
{
}

// From src/Network/0x00A41680_CNetLayerPlayerInfo_Clear.cpp
// FUNCTION: 0x00A41680
void CNetLayerPlayerInfo::Clear()
{
    inUse = 0;
    name4.Assign(L"");
    language = 0;
    isGameMaster = 0;
    isPlayer = 0;
    flags50 = 0;
    flags54 = 0;
    flags58 = 0;
    flags5c = 0;
    str60.Assign(L"");
    str98.Assign(L"");
    strD8.Assign(L"");
    expansionFlagsF8 = 0;
    str7c.Assign(L"");
    expansionFlagsF4 = 0;
    statusB4 = 0;
    stateB8 = 0;
    portFC = 0;
}

// From src/Network/0x00A41710_CNetLayerPlayerInfo_CNetLayerPlayerInfo.cpp
// FUNCTION: 0x00A41710
CNetLayerPlayerInfo::CNetLayerPlayerInfo()
{
    this->Clear();
}
