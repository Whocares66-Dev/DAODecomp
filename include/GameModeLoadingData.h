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
    // Loading-specific fields; the shared GameModeData base is only a vptr.
    union {
        int baseData[2];
        struct
        {
            int kind4;
            unsigned char flag8;
            char pad9[3];
        };
    };
    ECBase::ECString moduleName;
    int pad28[2];
    ArrivalPoint arrivalPoint;
    int saveSlot;
    int saveKind;
    ECBase::ECString copyToPath;
    ECBase::ECString saveName;
};
