#define DAO_WSTRING_CONCAT_OPERATIONS
#include "ECBase/ECString.h"
#undef DAO_WSTRING_CONCAT_OPERATIONS
#include "../../include/GameModeLoadingData.h"

// From src/GameModes/0x006C5110_GameModeLoadingData_InitDefaults.cpp
// FUNCTION: 0x006C5110
void GameModeLoadingData::InitDefaults()
{
    flag8 = false;
    reinterpret_cast<ECBase::ECString&>(moduleName).Assign(L"");
    reinterpret_cast<ECBase::ECString&>(arrivalPoint.areaTag).Assign(L"");
    saveSlot = 0;
    saveKind = 0;
    reinterpret_cast<ECBase::ECString&>(copyToPath).Assign(L"");
    reinterpret_cast<ECBase::ECString&>(saveName).Assign(L"");
}

// From src/GameModes/0x006C5510_GameModeLoadingData_GameModeLoadingData_load.cpp
// FUNCTION: 0x006C5510
GameModeLoadingData::GameModeLoadingData(int kind, unsigned char flag, void* name)
{
    InitDefaults();
    kind4 = kind;
    flag8 = flag;
    moduleName = *(std::wstring*)name;
}

// From src/GameModes/0x006C5640_GameModeLoadingData_GameModeLoadingData_transition.cpp
// FUNCTION: 0x006C5640
GameModeLoadingData::GameModeLoadingData(int kind, void* request)
{
    InitDefaults();
    baseData[0] = kind;
    arrivalPoint = request;
}

// From src/GameModes/0x006C56F0_GameModeLoadingData_GameModeLoadingData_save.cpp
// FUNCTION: 0x006C56F0
GameModeLoadingData::GameModeLoadingData(int kind, int a, int b, void* name, void* desc)
    : moduleName(), arrivalPoint(), copyToPath(), saveName()
{
    InitDefaults();
    kind4 = kind;
    saveSlot = a;
    saveKind = b;
    copyToPath = *(std::wstring*)name;
    saveName = *(std::wstring*)desc;
}

// Preserve the original destructor's omitted derived vftable store.  The
// constructors above still emit their normal vftable initialization.
class __declspec(novtable) GameModeLoadingData;

// From src/GameModes/0x006C55C0_GameModeLoadingData_GameModeLoadingData.cpp
// FUNCTION: 0x006C55C0
GameModeLoadingData::~GameModeLoadingData() {}

