#include "ECBase/ECString.h"

// All seven members call the engine pool string constructor/destructor.
#include "CNetLayerPlayerInfo.h"


extern wchar_t DAT_00adef14;

// From src/Network/0x00A32DE0_CNetLayerPlayerInfo_CNetLayerPlayerInfo.cpp
// FUNCTION: 0x00A32DE0
CNetLayerPlayerInfo::~CNetLayerPlayerInfo()
{
}

// From src/Network/0x00A41680_CNetLayerPlayerInfo_Clear.cpp
// FUNCTION: 0x00A41680
void CNetLayerPlayerInfo::Clear()
{
    this->inUse = 0;
    this->name4.Assign(&DAT_00adef14);
    this->unk20 = 0;
    this->unk28 = 0;
    this->unk2c = 0;
    this->unk50 = 0;
    this->unk54 = 0;
    this->unk58 = 0;
    this->unk5c = 0;
    this->str60.Assign(&DAT_00adef14);
    this->str98.Assign(&DAT_00adef14);
    this->strD8.Assign(&DAT_00adef14);
    this->unkF8 = 0;
    this->str7c.Assign(&DAT_00adef14);
    this->unkF4 = 0;
    this->unkB4 = 0;
    this->unkB8 = 0;
    this->unkFC = 0;
}

// From src/Network/0x00A41710_CNetLayerPlayerInfo_CNetLayerPlayerInfo.cpp
// FUNCTION: 0x00A41710
CNetLayerPlayerInfo::CNetLayerPlayerInfo()
{
    this->Clear();
}


