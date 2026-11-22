// Candidate for 0x005FE460 CCModule::RestoreStateOnAreas. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "CSAreaList.h"  // verified class header (tools/adopt.py)


class CCModule {
public:
    int pad0[0x2CC / 4];
    CSAreaList* areaList;
    void RestoreStateOnAreas();
};

// FUNCTION: 0x005FE460
void CCModule::RestoreStateOnAreas()
{
    areaList->RestoreStateOnAreas();
}
