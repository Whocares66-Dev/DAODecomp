#pragma once
#include "ECBase/ECString.h"

class GameModeLoadingState
{
  public:
    void SetListSwapStep(int);
    void SetSaveStep(int); // 0x0089AFA0
    __forceinline int GetFailCode() const
    {
        return failCode;
    }
    __forceinline int GetListSwapStep() const
    {
        return listSwapStep;
    }
    void SetGameLoadStep(int); // ICF-folded with Graphics::ISceneInstance::SetLayout 0x00537F80
    void SetAreaStep(int);
    void Begin();
    ~GameModeLoadingState();
    GameModeLoadingState();
    int failCode;                 // +0x0
    unsigned char begun;          // +0x4
    char pad_0005[0x3];           // +0x5 unproven
    int saveSlot;                 // +0x8
    int saveKind;                 // +0xC
    ECBase::ECString copyToPath;  // +0x10
    ECBase::ECString saveName;    // +0x2C
    ECBase::ECString moduleName;  // +0x48
    int gameLoadStep;             // +0x64
    unsigned char loadedFromSave; // +0x68
    char pad_0069[0x3];           // +0x69 unproven
    int listSwapStep;             // +0x6C
    int saveStep;                 // +0x70
    int areaStep;                 // +0x74
};
