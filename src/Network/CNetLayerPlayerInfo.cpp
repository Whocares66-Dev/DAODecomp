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
    unk20 = 0;
    unk28 = 0;
    unk2c = 0;
    unk50 = 0;
    unk54 = 0;
    unk58 = 0;
    unk5c = 0;
    str60.Assign(L"");
    str98.Assign(L"");
    strD8.Assign(L"");
    unkF8 = 0;
    str7c.Assign(L"");
    unkF4 = 0;
    unkB4 = 0;
    unkB8 = 0;
    unkFC = 0;
}

// From src/Network/0x00A41710_CNetLayerPlayerInfo_CNetLayerPlayerInfo.cpp
// FUNCTION: 0x00A41710
CNetLayerPlayerInfo::CNetLayerPlayerInfo()
{
    this->Clear();
}
