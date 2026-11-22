#include "CGameObject.h"  // verified class header (tools/adopt.py)
class CResGFF {
public:
    virtual ~CResGFF();
};

class CResIFO : public CResGFF {
public:
};

class CCModule : public CGameObject, public CResIFO {
public:
    char pad0[0x154];
    int unk170;
    void RestoreStateOnAreas();
    int OnGameLoaded();
};

// FUNCTION: 0x005FE900
int CCModule::OnGameLoaded()
{
    RestoreStateOnAreas();
    unk170 = 1;
    vf64();
    return 0;
}

