// The original translation unit of CNetLayerPlayerInfo (0x00A41680..0x00A417C0).

#include "PCH/CorePCH.h"
#include "ECBase/ECString.h"
#include "CNetLayerPlayerInfo.h"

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

// FUNCTION: 0x00A41710
CNetLayerPlayerInfo::CNetLayerPlayerInfo()
{
    this->Clear();
}
