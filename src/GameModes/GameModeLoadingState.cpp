#include "GameModeLoadingState.h"
#include "ECBase/ECString.h"

// From src/GameModes/0x006C50B0_GameModeLoadingState_Begin.cpp
// FUNCTION: 0x006C50B0
void GameModeLoadingState::Begin()
{
    if (this->begun == 0)
    {
        this->failCode = 0;
        this->saveSlot = 0;
        this->saveKind = 0;
        ((ECBase::ECString *)&this->copyToPath)->Assign(L"");
        ((ECBase::ECString *)&this->moduleName)->Assign(L"");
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
    ((ECBase::ECString *)&this->copyToPath)->Assign(L"");
    ((ECBase::ECString *)&this->moduleName)->Assign(L"");
    this->listSwapStep = 0;
    this->gameLoadStep = 0;
    this->saveStep = 0;
    this->areaStep = 0;
    this->loadedFromSave = 0;
}

// FUNCTION: 0x00537F80
void GameModeLoadingState::SetGameLoadStep(int step)
{
    gameLoadStep = step;
}

void GameModeLoadingState::SetListSwapStep(int value)
{
    listSwapStep = value;
}

void GameModeLoadingState::SetSaveStep(int value)
{
    saveStep = value;
}

// folded in the exe with Stub::SetDword_0x74 (0x006C5100)
void GameModeLoadingState::SetAreaStep(int value)
{
    areaStep = value;
}
