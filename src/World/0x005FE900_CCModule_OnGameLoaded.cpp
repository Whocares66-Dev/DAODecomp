#include "SmartData/Attribute.h"
#include "CGameObject.h"  // verified class header (tools/adopt.py)
#include "CResIFO.h"  // verified class header (tools/adopt.py)
class CCModule : public CGameObject, public CResIFO {
public:
    char pad0[0xA4];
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

