#pragma once
#include "ECBase/ECString.h"
#include "GameModeData.h"
#include "ArrivalPoint.h"

class GameModeLoadingData : public GameModeData
{
  public:
    virtual ~GameModeLoadingData();
    virtual GameModeLoadingData *vf14();
    void InitDefaults();
    GameModeLoadingData(int kind, unsigned char flag, ECBase::ECString *name);
    GameModeLoadingData(int kind, ArrivalPoint *request);
    GameModeLoadingData(int kind, int a, int b, const ECBase::ECString &path, const ECBase::ECString &name);
    int kind4;                   // +0x04
    unsigned char flag8;         // +0x08
    ECBase::ECString moduleName; // +0x0C
    int pad28[2];                // +0x28
    ArrivalPoint arrivalPoint;   // +0x30
    int saveSlot;                // +0xD0
    int saveKind;                // +0xD4
    ECBase::ECString copyToPath; // +0xD8
    ECBase::ECString saveName;   // +0xF4
};
