// Candidate for 0x005FE230 CCModule::LoadAreas. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "CSAreaList.h"  // verified class header (tools/adopt.py)


class CCModule {
public:
    char pad0[0x2CC];
    CSAreaList* areaList;
    int LoadAreas();
};

// FUNCTION: 0x005FE230
int CCModule::LoadAreas() {
    return areaList->LoadAreas();
}
