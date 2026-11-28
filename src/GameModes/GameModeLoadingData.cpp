#include "ECBase/ECString.h"
#include "GameModeData.h"

// The loading-data constructors and ArrivalPoint constructor both call
// ECString::ECString (0x004C0D90) for their string members.
class ArrivalPoint
{
  public:
    int areaResRef[0x44 / 4];
    ECBase::ECString areaTag;
    ECBase::ECString waypointTag;
    int flags7C;
    int pad80[4];
    int pad90[4];
    ArrivalPoint();
    ~ArrivalPoint();
    void *operator=(void *src);
};

class GameModeLoadingData : public GameModeData
{
  public:
    virtual ~GameModeLoadingData();
    virtual int vf14();
    void InitDefaults();
    GameModeLoadingData(int kind, unsigned char flag, void *name);
    GameModeLoadingData(int kind, void *request);
    GameModeLoadingData(int kind, int a, int b, void *name, void *desc);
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

// From
// src/GameModes/0x006C5510_GameModeLoadingData_GameModeLoadingData_load.cpp
// FUNCTION: 0x006C5510
GameModeLoadingData::GameModeLoadingData(int kind, unsigned char flag, void *name)
{
    InitDefaults();
    kind4 = kind;
    flag8 = flag;
    moduleName = *(ECBase::ECString *)name;
}

// From
// src/GameModes/0x006C5640_GameModeLoadingData_GameModeLoadingData_transition.cpp
// FUNCTION: 0x006C5640
GameModeLoadingData::GameModeLoadingData(int kind, void *request)
{
    InitDefaults();
    baseData[0] = kind;
    arrivalPoint = request;
}

// From
// src/GameModes/0x006C56F0_GameModeLoadingData_GameModeLoadingData_save.cpp
// FUNCTION: 0x006C56F0
GameModeLoadingData::GameModeLoadingData(int kind, int a, int b, void *name, void *desc)
    : moduleName(), arrivalPoint(), copyToPath(), saveName()
{
    InitDefaults();
    kind4 = kind;
    saveSlot = a;
    saveKind = b;
    copyToPath = *(ECBase::ECString *)name;
    saveName = *(ECBase::ECString *)desc;
}

// Preserve the original destructor's omitted derived vftable store.  The
// constructors above still emit their normal vftable initialization.
class __declspec(novtable) GameModeLoadingData;

// From src/GameModes/0x006C55C0_GameModeLoadingData_GameModeLoadingData.cpp
// FUNCTION: 0x006C55C0
GameModeLoadingData::~GameModeLoadingData()
{
}

// From src/GameModes/0x006C58C0_GameModeLoading_IsInterruptible.cpp
class GameModeLoading
{
  public:
    char pad0[0x148];
    bool unk148;
    bool IsInterruptible();
};
// FUNCTION: 0x006C58C0
bool GameModeLoading::IsInterruptible()
{
    return unk148;
}
