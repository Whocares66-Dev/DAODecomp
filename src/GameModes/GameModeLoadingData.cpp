#include "GameModeLoadingData.h"
#include "GameModeLoading.h"

// From src/GameModes/0x006C5110_GameModeLoadingData_InitDefaults.cpp
// FUNCTION: 0x006C5110
void GameModeLoadingData::InitDefaults()
{
    flag8 = false;
    moduleName.Assign(L"");
    arrivalPoint.areaTag.Assign(L"");
    saveSlot = 0;
    saveKind = 0;
    copyToPath.Assign(L"");
    saveName.Assign(L"");
}
