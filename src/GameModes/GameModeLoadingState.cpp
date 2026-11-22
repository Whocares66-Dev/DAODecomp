#include "../../include/GameModeLoadingState.h"
// Keep the consolidated header's string layout and out-of-line lifetime calls.
#define wstring VC8WString
#include "ECBase/ECString.h"
#undef wstring



extern const wchar_t DAT_00adef14[];

// From src/GameModes/0x006C50B0_GameModeLoadingState_Begin.cpp
// FUNCTION: 0x006C50B0
void GameModeLoadingState::Begin()
{
    if (this->begun == 0) {
        this->failCode = 0;
        this->saveSlot = 0;
        this->saveKind = 0;
        ((ECBase::ECString*)&this->copyToPath)->Assign(DAT_00adef14);
        ((ECBase::ECString*)&this->moduleName)->Assign(DAT_00adef14);
        this->listSwapStep = 0;
        this->gameLoadStep = 0;
        this->saveStep = 0;
        this->areaStep = 0;
        this->loadedFromSave = 0;
        this->begun = 1;
    }
}

// From src/GameModes/0x006C5170_GameModeLoadingState_GameModeLoadingState.cpp
// FUNCTION: 0x006C5170
GameModeLoadingState::~GameModeLoadingState()
{
}

// From src/GameModes/0x006C5470_GameModeLoadingState_GameModeLoadingState.cpp
// FUNCTION: 0x006C5470
GameModeLoadingState::GameModeLoadingState() : begun(0)
{
    this->failCode = 0;
    this->saveSlot = 0;
    this->saveKind = 0;
    ((ECBase::ECString*)&this->copyToPath)->Assign(DAT_00adef14);
    ((ECBase::ECString*)&this->moduleName)->Assign(DAT_00adef14);
    this->listSwapStep = 0;
    this->gameLoadStep = 0;
    this->saveStep = 0;
    this->areaStep = 0;
    this->loadedFromSave = 0;
}

